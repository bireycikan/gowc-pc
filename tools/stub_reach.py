import argparse
import os
import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAMES = ('gow1', 'gow2')
SOURCE_DIRS = ('src/gow1/', 'src/gow2/', 'src/shared/')
STORAGE = re.compile(r'alignas\(16\) unsigned char (g_[0-9a-f]{8})\[0x([0-9a-f]+)\]')
ALIAS = re.compile(r'\.set (g_[0-9a-f]{8}), (g_[0-9a-f]{8})(?:\+0x([0-9a-f]+))?"')
EXTERNAL = re.compile(r'^@(g_[0-9a-f]{8}) = external (?:dso_local )?(?:local_unnamed_addr )?(?:global|constant) (.*?)'
                      r'(?:, align \d+)?$', re.M)
GEP = re.compile(r'getelementptr (?:inbounds )?(?:nuw )?(?:nusw )?\(?([^,()]+(?:\([^)]*\))?[^,]*), ptr @(g_[0-9a-f]{8})'
                 r'((?:, i(?:32|64) -?\d+)+)\)?')
MEM = re.compile(r'@llvm\.mem(?:cpy|move|set)[^(]*\((.*)\)')
PRIM = {'i1': (1, 1), 'i8': (1, 1), 'i16': (2, 2), 'i32': (4, 4), 'i64': (8, 8), 'i128': (16, 16), 'half': (2, 2),
        'float': (4, 4), 'double': (8, 8), 'x86_fp80': (16, 16), 'fp128': (16, 16), 'ptr': (8, 8)}


def stub_sizes(text):
    sizes, alias = {}, {}
    for m in STORAGE.finditer(text):
        sizes[m.group(1)] = int(m.group(2), 16)
    for m in ALIAS.finditer(text):
        alias[m.group(1)] = (m.group(2), int(m.group(3) or '0', 16))
    for a, (b, off) in alias.items():
        if b in sizes:
            sizes[a] = sizes[b] - off
    return sizes, alias


def split_top(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '{[<(':
            depth += 1
        elif ch in '}]>)':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def align_up(n, a):
    return (n + a - 1) // a * a


class Types:
    def __init__(self, ir):
        self.defs = {m.group(1): m.group(2).strip() for m in re.finditer(r'^(%[^\s=]+) = type (.*)$', ir, re.M)}
        self.cache = {}

    def size_align(self, t):
        t = t.strip()
        if t not in self.cache:
            self.cache[t] = self._size_align(t)
        return self.cache[t]

    def size(self, t):
        return self.size_align(t)[0]

    def fields(self, t):
        t = self.defs.get(t, t) if t.startswith('%') else t
        packed = t.startswith('<{')
        if not packed and not t.startswith('{'):
            return None, False
        return split_top(t[2:-2] if packed else t[1:-1]), packed

    def _size_align(self, t):
        if t in PRIM:
            return PRIM[t]
        m = re.fullmatch(r'i(\d+)', t)
        if m:
            n = (int(m.group(1)) + 7) // 8
            a = 1
            while a < n and a < 16:
                a *= 2
            return align_up(n, a), a
        if t.startswith('%'):
            d = self.defs.get(t)
            return (0, 1) if d is None or d == 'opaque' else self.size_align(d)
        m = re.fullmatch(r'\[(\d+) x (.*)\]', t)
        if m:
            s, a = self.size_align(m.group(2))
            return int(m.group(1)) * s, a
        m = re.fullmatch(r'<(\d+) x (.*)>', t)
        if m:
            n = int(m.group(1)) * self.size(m.group(2))
            a = 1
            while a < n:
                a *= 2
            return a, a
        fields, packed = self.fields(t)
        if fields is None:
            return 0, 1
        off, most = 0, 1
        for f in fields:
            s, a = self.size_align(f)
            if not packed:
                off = align_up(off, a)
                most = max(most, a)
            off += s
        return (off, 1) if packed else (align_up(off, most), most)

    def gep_offset(self, base, idx):
        off = self.size(base) * idx[0]
        t = base.strip()
        for k in idx[1:]:
            m = re.fullmatch(r'\[(\d+) x (.*)\]', self.defs.get(t, t) if t.startswith('%') else t)
            if m:
                t = m.group(2)
                off += self.size(t) * k
                continue
            fields, packed = self.fields(t)
            if fields is None or k >= len(fields):
                return None
            o = 0
            for f in fields[:k]:
                s, a = self.size_align(f)
                o = o if packed else align_up(o, a)
                o += s
            if not packed:
                o = align_up(o, self.size_align(fields[k])[1])
            off += o
            t = fields[k]
        return off


TYPE = r'(<\d+ x [^>]+>|\[[^\]]+\]|\{[^}]*\}|%"[^"]+"|%[\w.]+|[\w]+)'


def access_size(types, line, gep_at):
    if not line[:gep_at].endswith(', ptr '):
        return 1
    m = re.match(r'\s*%\S+ = load (?:volatile )?' + TYPE + ',', line) or \
        re.match(r'\s*store (?:volatile )?' + TYPE + ' ', line)
    return types.size(m.group(1)) if m else 1


def scan_ir(ir, sizes):
    types = Types(ir)
    reach = defaultdict(lambda: [0, 0])
    for m in EXTERNAL.finditer(ir):
        if m.group(1) in sizes:
            r = reach[m.group(1)]
            r[0] = max(r[0], types.size(m.group(2)))
    for line in ir.splitlines():
        if '@g_' not in line or re.match(r'\s*%\S+ = icmp ', line):
            continue
        mem = MEM.search(line)
        args = split_top(mem.group(1)) if mem else []
        length = re.fullmatch(r'i64 (\d+)', args[2]) if len(args) > 2 else None
        for m in GEP.finditer(line):
            g = m.group(2)
            if g not in sizes:
                continue
            idx = [int(x) for x in re.findall(r'i(?:32|64) (-?\d+)', m.group(3))]
            off = types.gep_offset(m.group(1), idx)
            if off is None:
                continue
            end = off + access_size(types, line, m.start())
            if length and any(m.group(0) in a for a in args[:2]):
                end = max(end, off + int(length.group(1)))
            r = reach[g]
            r[1] = max(r[1], end)
            if off < 0:
                r[1] = max(r[1], sizes[g] + 1)
        for a in args[:2]:
            am = re.search(r'ptr (?:\w+(?:\(\d+\))? )*@(g_[0-9a-f]{8})$', a)
            if am and am.group(1) in sizes and length:
                r = reach[am.group(1)]
                r[1] = max(r[1], int(length.group(1)))
    return reach


def commands(build, game):
    out = subprocess.run(['ninja', '-C', build, '-t', 'commands', game], capture_output=True, text=True, check=True)
    for line in out.stdout.splitlines():
        m = re.search(r' -c (\S+)$', line)
        if m and ' -o ' in line and any(d in m.group(1).replace('\\', '/') for d in SOURCE_DIRS):
            yield m.group(1), line


def emit_ir(build, game, jobs):
    outdir = os.path.join(build, 'stub_reach', game)
    os.makedirs(outdir, exist_ok=True)
    work = []
    for src, line in commands(build, game):
        rel = os.path.relpath(src, ROOT).replace('\\', '/')
        ll = os.path.join(outdir, rel.replace('/', '__') + '.ll')
        cmd = re.sub(r' -MD -MT \S+ -MF \S+', '', line).replace(' -g ', ' ')
        cmd = re.sub(r' -o \S+', ' -S -emit-llvm -w -o "%s"' % ll.replace('\\', '/'), cmd)
        work.append((rel, ll, cmd))

    def run(item):
        rel, ll, cmd = item
        r = subprocess.run(cmd, cwd=build, capture_output=True, text=True)
        return rel, ll, r.returncode, r.stderr

    with ThreadPoolExecutor(jobs) as pool:
        for rel, ll, code, err in pool.map(run, work):
            if code:
                sys.exit('IR for %s failed:\n%s' % (rel, err))
            yield rel, ll


def check(build, game, jobs):
    sizes, alias = stub_sizes(open(os.path.join(ROOT, 'src', game, 'gen', 'stubs.cpp'), encoding='utf-8').read())
    found = defaultdict(lambda: [0, 0, set()])
    for rel, ll in emit_ir(build, game, jobs):
        if rel.endswith('/gen/stubs.cpp'):
            continue
        for g, (decl, reach) in scan_ir(open(ll, encoding='utf-8', errors='replace').read(), sizes).items():
            if max(decl, reach) > sizes[g]:
                f = found[g]
                f[0], f[1] = max(f[0], decl), max(f[1], reach)
                f[2].add(rel)
    for g in sorted(found):
        decl, reach, where = found[g]
        print('%s %s: storage 0x%x, declared 0x%x, reached 0x%x%s  %s' % (
            game, g, sizes[g], decl, reach, ' (in %s+0x%x)' % alias[g] if g in alias else '', ', '.join(sorted(where))))
    return len(found)


def main():
    ap = argparse.ArgumentParser(description='Lists stub globals the code declares or reaches past their storage.')
    ap.add_argument('games', nargs='*', default=list(GAMES), choices=GAMES)
    ap.add_argument('--build', default=os.path.join(ROOT, 'build'))
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 4)
    a = ap.parse_args()
    n = sum(check(a.build, g, a.jobs) for g in a.games)
    print('%d stub globals reached past their storage' % n)
    sys.exit(1 if n else 0)


if __name__ == '__main__':
    main()
