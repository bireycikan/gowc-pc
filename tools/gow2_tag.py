import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOK = re.compile(r'(\s*)@(lib\s+)?(gow[12])(-inline|-open)?\s+([0-9a-fA-F]{8})(?(2)(\s+\w+)|)')


def gow2_only_lines(lines):
    out = set()
    stack = []
    for i, line in enumerate(lines):
        t = line.strip()
        if t.startswith('#if'):
            if re.match(r'#if\s+GOWC_GAME\s*==\s*2\b', t):
                stack.append('gow2')
            elif re.match(r'#if\s+GOWC_GAME\s*==\s*1\b', t):
                stack.append('gow1')
            else:
                stack.append('other')
        elif t.startswith('#elif') and stack:
            if re.match(r'#elif\s+GOWC_GAME\s*==\s*2\b', t):
                stack[-1] = 'gow2'
            elif re.match(r'#elif\s+GOWC_GAME\s*==\s*1\b', t):
                stack[-1] = 'gow1'
            else:
                stack[-1] = 'other'
        elif t.startswith('#else') and stack:
            if stack[-1] == 'gow1':
                stack[-1] = 'gow2'
            elif stack[-1] == 'gow2':
                stack[-1] = 'gow1'
        elif t.startswith('#endif') and stack:
            stack.pop()
        elif 'gow2' in stack:
            out.add(i)
    return out


def drop_tags(line, addrs):
    if '//' not in line or 'gow2' not in line:
        return line, 0
    cr = '\r' if line.endswith('\r') else ''
    body = line[:-1] if cr else line
    code, com = body.split('//', 1)
    n = [0]

    def fx(m):
        if m.group(3) == 'gow2' and int(m.group(5), 16) in addrs:
            n[0] += 1
            return ''
        return m.group(0)

    com2 = TOK.sub(fx, com)
    if not n[0]:
        return line, 0
    if not com2.strip():
        return code.rstrip() + cr, n[0]
    return code + '//' + com2 + cr, n[0]


def drop_mode(addrs, apply):
    skip = progress.quarantined()
    tot, files_n = 0, 0
    for d, _, fs in os.walk(os.path.join(ROOT, 'src')):
        if os.path.basename(d) == 'gen':
            continue
        for f in sorted(fs):
            p = os.path.join(d, f)
            rel = os.path.relpath(p, ROOT).replace(os.sep, '/')
            if not f.endswith(('.cpp', '.h', '.inc')) or p in skip or rel.startswith('src/gow2/'):
                continue
            text = open(p, encoding='utf-8', errors='surrogateescape', newline='').read()
            if 'gow2' not in text:
                continue
            res = [drop_tags(l, addrs) for l in text.split('\n')]
            k = sum(r[1] for r in res)
            if not k:
                continue
            tot += k
            files_n += 1
            if not apply:
                for l, (nl, c) in zip(text.split('\n'), res):
                    if c:
                        print('%s\n- %s\n+ %s' % (os.path.relpath(p, ROOT), l.strip(), nl.strip()))
                continue
            tmp = p + '.g2tag.tmp'
            open(tmp, 'w', encoding='utf-8', errors='surrogateescape', newline='').write('\n'.join(r[0] for r in res))
            os.replace(tmp, p)
    print('%s: dropped %d tags in %d files' % ('applied' if apply else 'dry run', tot, files_n))


def main():
    apply = '--apply' in sys.argv
    if '--drop' in sys.argv:
        i = sys.argv.index('--drop') + 1
        addrs = set()
        while i < len(sys.argv) and not sys.argv[i].startswith('-'):
            addrs.add(int(sys.argv[i], 16))
            i += 1
        drop_mode(addrs, apply)
        return
    to2 = collections.defaultdict(list)
    cls = {}
    for l in open(os.path.join(ROOT, 'work', 'gow2', 'pairs.tsv')).readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        if r[2] in ('closed', 'open') and r[4] in ('done', 'lib'):
            to2[int(r[3], 16)].append(int(r[0], 16))
            cls[int(r[0], 16)] = r[2]
    funcs1 = {int(l.split('\t')[0], 16) for l in open(os.path.join(ROOT, 'work', 'gow1', 'functions.tsv')).readlines()[1:]}
    gdata = {}
    for l in open(os.path.join(ROOT, 'work', 'gow2', 'gmap.tsv')).readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        if r[3] == '1':
            gdata[int(r[0], 16)] = int(r[1], 16)
    partner = {b: a for a, bs in to2.items() for b in bs}
    funcs2 = {int(l.split('\t')[0], 16) for l in open(os.path.join(ROOT, 'work', 'gow2', 'functions.tsv')).readlines()[1:]}
    skip = progress.quarantined()
    built = set(l.strip().replace(os.sep, '/') for l in open(os.path.join(ROOT, 'src', 'gow2', 'shared_files.txt'))
                if l.strip() and not l.startswith('#'))
    files = []
    for d, _, fs in os.walk(os.path.join(ROOT, 'src')):
        if os.path.basename(d) == 'gen':
            continue
        for f in fs:
            p = os.path.join(d, f)
            if f.endswith(('.cpp', '.h', '.inc')) and p not in skip:
                files.append(p)
    files.sort(key=lambda p: (0 if os.sep + 'sdk' + os.sep in p else 1, p))

    def gow2_tag(lib, b, name=''):
        k = '' if cls[b] == 'closed' else '-open'
        return (' @lib gow2%s %08x%s' % (k, b, name)) if lib else (' @gow2%s %08x' % (k, b))

    def fix(line, have2, add, own=False):
        if '//' not in line:
            return line, 0
        code, com = line.split('//', 1)
        if 'gow' not in com:
            return line, 0
        last = [None, False, '', False]
        n = [0]

        def fx(m):
            lib, game, sfx, a = bool(m.group(2)), m.group(3), m.group(4) or '', int(m.group(5), 16)
            if game == 'gow1':
                last[:] = [a, lib, m.group(6) or '', sfx == '-inline']
                if not add:
                    return m.group(0)
                if a not in funcs1:
                    b = gdata.get(a)
                    if b is None or ('gow2 %08x' % b) in com:
                        return m.group(0)
                    n[0] += 1
                    return m.group(0) + ' @gow2 %08x' % b
                extra = ''.join(gow2_tag(lib, b, m.group(6) or '') .replace('@gow2 ', '@gow2-inline ' if sfx == '-inline' else '@gow2 ')
                                for b in to2.get(a, ()) if b not in have2)
                have2.update(to2.get(a, ()))
                n[0] += bool(extra)
                return m.group(0) + extra
            if a not in funcs2:
                if last[0] is not None and last[0] not in funcs1 and not lib and gdata.get(last[0]) != a:
                    n[0] += 1
                    return ''
                return m.group(0)
            if (own or sfx == '-inline' or lib) and last[0] is None:
                have2.add(a)
                return m.group(0)
            ok = a in partner and (last[0] is None or partner[a] == last[0])
            if not ok:
                n[0] += 1
                return ''
            want = gow2_tag(lib, a, m.group(6) or '')
            if sfx == '-inline' and cls[a] == 'closed':
                want = want.replace('@gow2 ', '@gow2-inline ')
            have2.add(a)
            if m.group(0).strip() == want.strip():
                return m.group(0)
            n[0] += 1
            return m.group(1) + want.strip()
        com2 = TOK.sub(fx, com)
        return code + '//' + com2, n[0]

    tot = collections.Counter()
    for phase in ('sync', 'add'):
        have2 = set()
        if phase == 'add':
            for p in files:
                for m in TOK.finditer(open(p, encoding='utf-8', errors='surrogateescape').read()):
                    if m.group(3) == 'gow2':
                        have2.add(int(m.group(5), 16))
        for p in files:
            text = open(p, encoding='utf-8', errors='surrogateescape', newline='').read()
            if 'gow' not in text:
                continue
            before = set(have2)
            rel = os.path.relpath(p, ROOT).replace(os.sep, '/')
            own = rel.startswith('src/gow2/')
            add = phase == 'add' and (rel.startswith(('src/gow2/', 'src/engine/', 'src/sdk/', 'src/platform/'))
                                      or rel in built)
            lines = text.split(chr(10))
            own2 = set() if own else gow2_only_lines(lines)
            res = [fix(l, have2, add, own or (i in own2)) for i, l in enumerate(lines)]
            k = sum(r[1] for r in res)
            if not k:
                continue
            tot[phase] += k
            tot[phase + ' files'] += 1
            if not apply:
                for l, (nl, c) in zip(text.split('\n'), res):
                    if c:
                        print('%s\n- %s\n+ %s' % (os.path.relpath(p, ROOT), l.strip(), nl.strip()))
                continue
            text2 = open(p, encoding='utf-8', errors='surrogateescape', newline='').read()
            if text2 != text:
                print('changed meanwhile, patched as it is now:', os.path.relpath(p, ROOT))
                have2.clear()
                have2.update(before)
                lines2 = text2.split('\n')
                own2 = set() if own else gow2_only_lines(lines2)
                res = [fix(l, have2, add, own or (i in own2)) for i, l in enumerate(lines2)]
            tmp = p + '.g2tag.tmp'
            open(tmp, 'w', encoding='utf-8', errors='surrogateescape', newline='').write('\n'.join(r[0] for r in res))
            os.replace(tmp, p)
        if not apply:
            break
    print('%s: sync %d tags in %d files; added %d lines in %d files' % (
        'applied' if apply else 'dry run (sync only)', tot['sync'], tot['sync files'], tot['add'], tot['add files']))


if __name__ == '__main__':
    main()
