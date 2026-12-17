import collections
import glob
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = r'C:\msys64\clang64\bin'


def nm(paths):
    defined, undef, where = {}, set(), {}
    for k in range(0, len(paths), 200):
        chunk = paths[k:k + 200]
        out = subprocess.run([os.path.join(BIN, 'llvm-nm.exe'), '-g', '-P', '-A'] + chunk, capture_output=True,
                             text=True, errors='replace').stdout
        for l in out.splitlines():
            head, _, rest = l.rpartition(': ')
            f = rest.split()
            if len(f) < 2:
                continue
            name, t = f[0], f[1]
            if t == 'U':
                undef.add(name)
            elif t not in ('w', 'v'):
                defined[name] = t
                where.setdefault(name, head)
    return defined, undef, where


def data_size(obj, sym, cache={}):
    if obj not in cache:
        t = subprocess.run([os.path.join(BIN, 'llvm-objdump.exe'), '-t', '-h', obj], capture_output=True, text=True,
                           errors='replace').stdout
        secs, syms = {}, collections.defaultdict(list)
        for l in t.splitlines():
            m = re.match(r'\s*(\d+)\s+(\S+)\s+([0-9a-fA-F]+)\s+[0-9a-fA-F]+', l)
            if m:
                secs[int(m.group(1)) + 1] = int(m.group(3), 16)
            m = re.match(r'\[\s*\d+\]\(sec\s+(-?\d+)\)\(fl 0x[0-9a-f]+\)\(ty\s+[0-9a-f]+\)\(scl\s+\d+\) \(nx \d\) 0x([0-9a-f]+) (\S+)', l)
            if m and int(m.group(1)) > 0:
                syms[int(m.group(1))].append((int(m.group(2), 16), m.group(3)))
        cache[obj] = (secs, syms)
    secs, syms = cache[obj]
    for sec, lst in syms.items():
        lst = sorted(lst)
        for i, (v, n) in enumerate(lst):
            if n == sym:
                nxt = next((w for w, _ in lst[i + 1:] if w > v), secs.get(sec, v + 16))
                return max(16, nxt - v)
    return 0x100


def demangle(names):
    if not names:
        return {}
    out = subprocess.run([os.path.join(BIN, 'llvm-cxxfilt.exe')], input='\n'.join(names), capture_output=True,
                         text=True, errors='replace').stdout.splitlines()
    return dict(zip(names, out))


def gow2_partner():
    by_name = collections.defaultdict(list)
    for l in open(os.path.join(ROOT, 'work', 'gow1', 'names_src.tsv'), encoding='utf-8'):
        a, _, n = l.strip().partition(' ')
        by_name[n].append(int(a, 16))
    to2 = {}
    for l in open(os.path.join(ROOT, 'work', 'gow2', 'pairs.tsv')).readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        if r[3] != '-':
            to2.setdefault(int(r[3], 16), (int(r[0], 16), r[2]))
    return by_name, to2


def main():
    bd = os.path.join(ROOT, sys.argv[1] if len(sys.argv) > 1 else 'build_b')
    srcs = [l.strip() for l in open(os.path.join(ROOT, 'src', 'gow2', 'shared_files.txt'), encoding='utf-8')
            if l.strip().startswith('src/')]
    for d in ('src/gow2', 'src/engine'):
        for dp, _, fs in os.walk(os.path.join(ROOT, d)):
            srcs += [os.path.relpath(os.path.join(dp, f), ROOT).replace(os.sep, '/') for f in fs if f.endswith('.cpp')]
    g2 = [p for p in (os.path.join(bd, 'CMakeFiles', 'gow2.dir', *(s + '.obj').split('/')) for s in srcs
                      if not s.endswith('link_stubs.cpp')) if os.path.exists(p)]
    g1 = glob.glob(os.path.join(bd, 'CMakeFiles', 'gow1.dir', '**', '*.obj'), recursive=True)
    lib = os.path.join(bd, 'libgowc_platform.a')
    d2, u2, _ = nm(g2 + [lib])
    d1, _, w1 = nm(g1)
    missing = sorted(s for s in u2 if s not in d2 and s in d1)
    dm = demangle(missing)
    by_name, to2 = gow2_partner()
    out = ['#include "gowc/arena.h"', '', 'extern "C" {']
    asm = []
    nf = nd = 0
    for i, s in enumerate(missing):
        t = d1[s]
        nice = dm.get(s, s)
        if t in ('T', 't'):
            base = nice.split('(')[0].replace('gowc::', '')
            key = base.replace('::', '_')
            addr = 0
            for a in by_name.get(key, []):
                if a in to2:
                    addr = to2[a][0]
                    break
            out.append('[[noreturn]] void gow2_missing_%d() { gowc::not_decompiled(0x%08x); }' % (i, addr))
            asm.append('asm(".globl %s\\n.set %s, gow2_missing_%d");' % (s, s, i))
            nf += 1
        else:
            size = data_size(w1[s], s)
            out.append('alignas(16) unsigned char gow2_missing_%d[0x%x];' % (i, size))
            asm.append('asm(".globl %s\\n.set %s, gow2_missing_%d");' % (s, s, i))
            nd += 1
    out += ['}', ''] + asm + ['']
    text = '\n'.join(out)
    dst = os.path.join(ROOT, 'src', 'gow2', 'gen', 'link_stubs.cpp')
    old = open(dst, encoding='utf-8').read() if os.path.exists(dst) else None
    if old != text:
        open(dst, 'w', encoding='utf-8', newline='\n').write(text)
    other = sorted(s for s in u2 if s not in d2 and s not in d1 and (s.startswith(('_ZN4gowc', '_ZNK4gowc', 'fn_', 'g_'))))
    print('gow2 link stubs: %d functions, %d globals%s' % (nf, nd, '' if old != text else ' (unchanged)'))
    if other:
        print('  undefined and not defined by gow1 either (%d): %s' % (len(other), ' '.join(other[:10])))


if __name__ == '__main__':
    main()
