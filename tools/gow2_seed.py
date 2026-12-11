import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gow2_pair
import gow2_tag
import progress

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STUB_MAP = re.compile(r'// gow1 ([0-9a-fA-F]{8}) = gow2 ([0-9a-fA-F]{8})(.*)$')


def scan_stub_gmap(path):
    out = {}
    if not os.path.exists(path):
        return out
    with open(path, encoding='utf-8', errors='surrogateescape') as fh:
        for line in fh:
            m = STUB_MAP.search(line)
            if m and '(near ' not in m.group(3):
                out[int(m.group(1), 16)] = int(m.group(2), 16)
    return out


def bl_targets(a, ws):
    out = []
    for i, w in enumerate(ws):
        if w >> 26 == 18 and not (w & 2):
            t = (a + 4 * i + (((w & 0x03fffffc) ^ 0x02000000) - 0x02000000)) & 0xffffffff
            if (w & 1) or not (a <= t < a + 4 * len(ws)):
                out.append(t)
    return out


def scan_dual_tags(src_dir, funcs1, funcs2, skip=()):
    func_pairs = {}
    glob_pairs = {}
    for d, _, fs in os.walk(src_dir):
        if os.path.basename(d) == 'gen':
            continue
        for f in sorted(fs):
            if not f.endswith(('.cpp', '.h', '.inc')):
                continue
            p = os.path.join(d, f)
            if p in skip:
                continue
            rel = os.path.relpath(p, os.path.dirname(src_dir)).replace(os.sep, '/')
            if rel.startswith('src/gow2/'):
                continue
            with open(p, encoding='utf-8', errors='surrogateescape') as fh:
                text = fh.read()
            if 'gow' not in text:
                continue
            for line in text.splitlines():
                if '//' not in line or 'gow' not in line:
                    continue
                com = line.split('//', 1)[1]
                last_a = None
                for m in gow2_tag.TOK.finditer(com):
                    lib, game, sfx, addr = bool(m.group(2)), m.group(3), m.group(4) or '', int(m.group(5), 16)
                    if game == 'gow1':
                        last_a = addr
                    elif addr in funcs2:
                        if last_a is not None and last_a in funcs1:
                            func_pairs[addr] = (last_a, sfx, rel)
                    else:
                        if last_a is not None and last_a not in funcs1 and not lib:
                            glob_pairs[last_a] = addr
    return func_pairs, glob_pairs


def build_manual_rows(func_pairs, auto_pairs, bl1, bl2, g1_imports, g2_imports, closed_tagged, same_name, known_b2a):
    imp1_by_name = {nm: a for a, nm in g1_imports.items()}
    rows = []
    for b, (a, sfx, rel) in sorted(func_pairs.items()):
        cls, pa = auto_pairs.get(b, ('new', None))
        c1, c2 = bl1(a), bl2(b)
        need_row = cls not in ('closed', 'open') or pa != a
        trusted_callees = []
        if sfx != '-open' and len(c1) == len(c2):
            for t1, t2 in zip(c1, c2):
                if t1 in g1_imports or t2 in g2_imports:
                    continue
                if (t1, t2) in closed_tagged or (t1, t2) in same_name:
                    continue
                trusted_callees.append((t2, t1))
        if trusted_callees:
            need_row = True
        if not need_row:
            continue
        col4 = ''
        if len(c1) != len(c2):
            if not c2:
                col4 = 'none'
            else:
                parts = []
                for t2 in sorted(set(c2)):
                    if t2 in g2_imports and g2_imports[t2] in imp1_by_name:
                        parts.append('%08x=%08x' % (t2, imp1_by_name[g2_imports[t2]]))
                    elif t2 in known_b2a:
                        t1 = known_b2a[t2]
                        bang = '!' if (sfx != '-open' and (t1, t2) not in closed_tagged and (t1, t2) not in same_name) else ''
                        parts.append('%08x=%08x%s' % (t2, t1, bang))
                    else:
                        parts.append('%08x=-' % t2)
                col4 = ','.join(parts)
        elif trusted_callees:
            tmap = dict(trusted_callees)
            seen = {}
            for t1, t2 in zip(c1, c2):
                seen.setdefault(t2, t1)
            parts = []
            for t2 in sorted(seen):
                t1 = seen[t2]
                bang = '!' if tmap.get(t2) == t1 else ''
                parts.append('%08x=%08x%s' % (t2, t1, bang))
            col4 = ','.join(parts)
        rows.append((b, a, 'seeded from ' + rel, col4))
    return rows


def build_gmap_rows(glob_pairs, auto_gmap):
    return [(a, b, 'seeded') for a, b in sorted(glob_pairs.items()) if auto_gmap.get(a) != b]


def read_pairs(path):
    out = {}
    for l in open(path, encoding='utf-8').readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        out[int(r[0], 16)] = (r[2], int(r[3], 16) if r[3] != '-' else None)
    return out


def read_gmap(path):
    out = {}
    for l in open(path, encoding='utf-8').readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        if r[3] == '1':
            out[int(r[0], 16)] = int(r[1], 16)
    return out


def write_manual(path, rows):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('gow2\tgow1\tnote\tcallees\n')
        for b, a, note, col4 in rows:
            if col4:
                f.write('%08x\t%08x\t%s\t%s\n' % (b, a, note, col4))
            else:
                f.write('%08x\t%08x\t%s\n' % (b, a, note))


def write_gmap(path, rows):
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('gow1\tgow2\tnote\n')
        for a, b, note in rows:
            f.write('%08x\t%08x\t%s\n' % (a, b, note))


def main():
    g1, g2 = gow2_pair.Game('gow1'), gow2_pair.Game('gow2')
    ws1 = {a: g1.words(a) for a in g1.funcs}
    ws2 = {b: g2.words(b) for b in g2.funcs}
    bl1 = lambda a: bl_targets(a, ws1[a])
    bl2 = lambda b: bl_targets(b, ws2[b])
    func_pairs, glob_pairs = scan_dual_tags(
        os.path.join(ROOT, 'src'), g1.funcs, g2.funcs, skip=progress.quarantined()
    )
    for a, b in scan_stub_gmap(os.path.join(ROOT, 'src', 'gow2', 'gen', 'stubs.cpp')).items():
        glob_pairs.setdefault(a, b)
    same_name, n1, n2 = gow2_pair.collect_same_name(ROOT)
    by_n1 = collections.defaultdict(list)
    for a, nm in n1.items():
        by_n1[nm].append(a)
    closed_tagged = {(a, b) for b, (a, sfx, _) in func_pairs.items() if sfx != '-open'}
    known_b2a = {b: a for b, (a, _, _) in func_pairs.items()}
    for b, nm in n2.items():
        if b not in known_b2a and nm in by_n1:
            known_b2a[b] = by_n1[nm][0]

    mp = os.path.join(ROOT, 'work', 'gow2', 'pairs_manual.tsv')
    gp = os.path.join(ROOT, 'work', 'gow2', 'gmap_manual.tsv')
    pp = os.path.join(ROOT, 'work', 'gow2', 'pairs.tsv')
    gm = os.path.join(ROOT, 'work', 'gow2', 'gmap.tsv')
    for p in (mp, gp):
        if os.path.exists(p):
            os.remove(p)

    gow2_pair.main()
    rows_by_b = {}
    grows_by_a = {}
    for _ in range(3):
        auto_pairs = read_pairs(pp)
        auto_gmap = read_gmap(gm)
        new_rows = build_manual_rows(
            func_pairs, auto_pairs, bl1, bl2, g1.imports, g2.imports, closed_tagged, same_name, known_b2a
        )
        new_grows = build_gmap_rows(glob_pairs, auto_gmap)
        added = 0
        for row in new_rows:
            if row[0] not in rows_by_b or rows_by_b[row[0]] != row:
                rows_by_b[row[0]] = row
                added += 1
        for row in new_grows:
            if row[0] not in grows_by_a:
                grows_by_a[row[0]] = row
                added += 1
        write_manual(mp, sorted(rows_by_b.values()))
        write_gmap(gp, sorted(grows_by_a.values()))
        gow2_pair.main()
        if not added:
            break
    print('seeded %d manual pairs, %d manual globals' % (len(rows_by_b), len(grows_by_a)))


if __name__ == '__main__':
    main()
