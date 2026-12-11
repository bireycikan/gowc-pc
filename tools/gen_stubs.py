import bisect
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ps3elf import Elf
import progress

ELF = {'gow1': 'GOW1.elf', 'gow2': 'GOW2.elf', 'gamesel': 'GAMESEL.elf', 'eboot': 'EBOOT.elf'}
DIRS = {'gow1': ('src/gow1', 'src/shared'), 'gow2': ('src/gow2',)}
FN = re.compile(r'\bfn_([0-9a-f]{8})\b')
GV = re.compile(r'\bg_([0-9a-f]{8})\b')
GMAP_CHECKED = {0x006d03ec: 0x008223e4,
                0x006a0fcc: 0x007f2e54, 0x006a0fd0: 0x007f2e58, 0x006a0fd4: 0x007f2e5c, 0x006a0fd8: 0x007f2e60,
                0x006a0fdc: 0x007f2e64, 0x006a0fe0: 0x007f2e4c, 0x006a0ff0: 0x007f2e48, 0x006a0ffc: 0x007f2e50,
                0x00563a1c: 0x007f43b0,
                0x0069e1b4: 0x007f0794,
                0x006d0a18: 0x008226c4,
                0x0052b280: 0x0056b914}
GMAP_SEPARATE = {0x0053aaa4, 0x005622d0, 0x005624c8, 0x0069e7e8}
NAMED_GOW2 = {
    '_ZN4gowc4game18g_behaviour_setupsE': 0x006b9ad8,
    '_ZN4gowc4game18g_creature_ai_poolE': 0x00575204,
}
GMAP_NONE = {0x006a0ff4, 0x006a0ff8, 0x0052b264, 0x005624a4, 0x005624b0, 0x005624b4, 0x005624b8}
GVSZ = re.compile(r'\bg_([0-9a-f]{8})\[(0x[0-9a-fA-F]+|[0-9]+)\]')
GVPICK = re.compile(r'(u64|u32|s32|u16|s16|float)?>?\s+g_([0-9a-f]{8})\[GOWC_PICK\(\s*(0x[0-9a-fA-F]+|[0-9]+)\s*,\s*(0x[0-9a-fA-F]+|[0-9]+)\s*\)\]')
PICKED = set()
PICK_ELEM = {'u64': 8, 'u32': 4, 's32': 4, 'float': 4, 'u16': 2, 's16': 2}


IMPL = re.compile(r'@sdk\s+(\w+)')


def extern_sizes(code, game):
    sizes = {}
    for m in GVSZ.finditer(code):
        sizes[int(m.group(1), 16)] = max(sizes.get(int(m.group(1), 16), 0), int(m.group(2), 0))
    for m in GVPICK.finditer(code):
        n = int(m.group(3 if game == 'gow1' else 4), 0) * PICK_ELEM.get(m.group(1) or '', 1)
        sizes[int(m.group(2), 16)] = max(sizes.get(int(m.group(2), 16), 0), n)
    return sizes


def picked_names(code):
    return {int(m.group(2), 16) for m in GVPICK.finditer(code)}


def sdk_names(game):
    names = {'sys_time_get_timebase_frequency'}
    for l in open(os.path.join(ROOT, 'work', game, 'functions.tsv')).readlines()[1:]:
        r = l.rstrip('\n').split('\t')
        if r[3] == 'import':
            names.add(r[4])
    impl = set()
    for dp, _, files in os.walk(os.path.join(ROOT, 'src')):
        for f in files:
            if f.endswith(('.cpp', '.h')):
                impl.update(IMPL.findall(open(os.path.join(dp, f), encoding='utf-8', errors='replace').read()))
    return names, impl


def gow2_shared():
    out = []
    for dp, _, files in os.walk(os.path.join(ROOT, 'src', 'shared')):
        out += [os.path.join(dp, f) for f in files if f.endswith(('.cpp', '.h', '.inc'))]
    p = os.path.join(ROOT, 'src', 'gow2', 'shared_files.txt')
    if os.path.exists(p):
        out += [os.path.join(ROOT, *l.strip().split('/')) for l in open(p, encoding='utf-8')
                if l.strip().startswith('src/')]
    return out


def scan(game, paths=None):
    fns, gvs, sdk, sizes = {}, {}, set(), {}
    skip = progress.quarantined()
    names, _ = sdk_names(game)
    word = re.compile(r'(' + '|'.join(sorted(names, key=len, reverse=True)) + r')\s*\(')
    if paths is None:
        paths = []
        for d in DIRS[game]:
            for dp, _, files in os.walk(os.path.join(ROOT, d)):
                if os.path.basename(dp) == 'gen':
                    continue
                paths += [os.path.join(dp, f) for f in files if f.endswith(('.cpp', '.h', '.inc'))]
    for p in paths:
        if os.path.normcase(p) in skip or not os.path.exists(p):
            continue
        for i, l in enumerate(open(p, encoding='utf-8', errors='replace')):
            code = l.split('//')[0]
            for m in FN.finditer(code):
                fns.setdefault(int(m.group(1), 16), []).append('%s:%d' % (os.path.relpath(p, ROOT), i + 1))
            if 'extern' in code:
                for a, n in extern_sizes(code, game).items():
                    sizes[a] = max(sizes.get(a, 0), n)
                if game == 'gow2':
                    PICKED.update(picked_names(code))
            for m in GV.finditer(code):
                gvs.setdefault(int(m.group(1), 16), []).append('%s:%d' % (os.path.relpath(p, ROOT), i + 1))
            sdk.update(word.findall(code))
    return fns, gvs, sdk, sizes


GMAP_NOTE = re.compile(r'// gow1 ([0-9a-f]{8}) = gow2 ([0-9a-f]{8})(?! \(near )')


def gmap_from_stubs(text):
    return {int(m.group(1), 16): int(m.group(2), 16) for m in GMAP_NOTE.finditer(text)}


def gow2_maps():
    fmap, gmap = {}, {}
    p = os.path.join(ROOT, 'work', 'gow2', 'pairs.tsv')
    if os.path.exists(p):
        for l in open(p).readlines()[1:]:
            r = l.rstrip('\n').split('\t')
            if r[3] != '-' and r[2] in ('closed', 'open', 'data', 'shape', 'near'):
                fmap.setdefault(int(r[3], 16), int(r[0], 16))
    p = os.path.join(ROOT, 'work', 'gow2', 'gmap.tsv')
    if os.path.exists(p):
        for l in open(p).readlines()[1:]:
            r = l.rstrip('\n').split('\t')
            gmap[int(r[0], 16)] = int(r[1], 16)
    else:
        stubs = os.path.join(ROOT, 'src', 'gow2', 'gen', 'stubs.cpp')
        if os.path.exists(stubs):
            gmap = gmap_from_stubs(open(stubs, encoding='utf-8').read())
    gmap.update(GMAP_CHECKED)
    for a in GMAP_NONE:
        gmap.pop(a, None)
    return fmap, gmap


def main():
    games = sys.argv[1:] or ['gow1', 'gow2']
    bad = 0
    done = progress.tags(skip=progress.quarantined())
    libdone = progress.tags(lib=True, skip=progress.quarantined())
    for game in games:
        fns, gvs, sdk, sizes = scan(game)
        fns1, gvs1, sdk1, sizes1 = scan(game, gow2_shared()) if game == 'gow2' else ({}, {}, set(), {})
        sdk |= sdk1
        fmap, gmap = gow2_maps() if game == 'gow2' else ({}, {})
        if game == 'gow2':
            built = set(os.path.normcase(f) for f in gow2_shared())
            for top in ('gow2', 'sdk', 'platform'):
                for dp, _, files in os.walk(os.path.join(ROOT, 'src', top)):
                    built |= {os.path.normcase(os.path.join(dp, f)) for f in files}
            unbuilt = set()
            for dp, _, files in os.walk(os.path.join(ROOT, 'src')):
                unbuilt |= {os.path.normcase(os.path.join(dp, f)) for f in files} - built
            done = dict(done)
            q = progress.quarantined()

            class Skip:
                def __contains__(self, f):
                    return f in unbuilt or f in q
            done['gow2'] = progress.tags(skip=Skip())['gow2']
        _, impl = sdk_names(game)
        e = Elf(os.path.join(ROOT, 'work', 'bin', ELF[game]))
        data_lo = min(s[0] for s in e.segs if s[0] >= 0x480000)
        mem_end = max(s[0] + len(s[1]) for s in e.segs)
        starts = set(gvs) | {a for a in done[game] if a >= data_lo} | {gmap[a] for a in gvs1 if a in gmap}
        toc_lo = e.toc - 0x8000
        for off in range(0, 0x10000, 4):
            try:
                v = e.u32(toc_lo + off)
            except KeyError:
                continue
            if data_lo <= v < mem_end:
                starts.add(v)
        starts = sorted(starts)
        for a in sorted(set(fns) & done[game]):
            print('relink: fn_%08x is decompiled; update %s' % (a, ', '.join(fns[a][:4])))
            bad += 1
        for a in sorted(set(gvs) & done[game]):
            print('relink: g_%08x is decompiled; update %s' % (a, ', '.join(gvs[a][:4])))
            bad += 1
        out = ['// Generated by tools/gen_stubs.py from the fn_/g_ placeholders used in src/. Do not edit.',
               '// Functions here are not decompiled yet; globals hold the original PS3 initial bytes.',
               '#include "gowc/arena.h"', '', 'extern "C" {', '']
        for a in sorted(set(fns) - done[game] - libdone[game]):
            out.append('[[noreturn]] void fn_%08x() { gowc::not_decompiled(0x%08x); }' % (a, a))
        fn1 = sorted(set(fns1) - done['gow1'] - libdone['gow1'] - set(fns))
        if fn1:
            out.append('// shared GOW1 files: named by their GOW1 address, stopping with the GOW2 one')
        for a in fn1:
            out.append('[[noreturn]] void fn_%08x() { gowc::not_decompiled(0x%08x); }   // gow1 %08x' % (
                a, fmap.get(a, a), a))
        out.append('')
        for n in sorted(sdk - impl):
            out.append('void %s() { gowc::not_implemented("%s"); }' % (n, n))
        out.append('')
        flagged = []
        aliases = []
        unmapped = []

        def storage(name, a, size_hint, note='', cap=0x10000):
            i = bisect.bisect_right(starts, a)
            nxt = starts[i] if i < len(starts) else a + 0x100
            size = max(16, min(nxt - a, 0x10000, cap), size_hint)
            raw = bytearray(size)
            ptrs = 0
            for k in range(0, size, 4):
                try:
                    w = e.read(a + k, 4)
                except KeyError:
                    break
                raw[k:k + 4] = w
                v = int.from_bytes(w, 'big')
                if 0x10000 <= v < mem_end:
                    ptrs += 1
            if ptrs:
                flagged.append(a)
            if any(raw):
                body = ','.join('0x%02x' % b for b in raw.rstrip(b'\0'))
                out.append('alignas(16) unsigned char %s[0x%x] = {%s};%s%s' % (
                    name, size, body, '  // WARNING: holds PS3 addresses' if ptrs else '', note))
            else:
                out.append('alignas(16) unsigned char %s[0x%x];%s' % (name, size, note))
            return size

        span_end, span_at = 0, 0
        spans2 = []
        own2 = []
        for a in sorted(set(gvs) - done[game]):
            if a < span_end:
                aliases.append('asm(".globl g_%08x\\n.set g_%08x, g_%08x+0x%x");' % (a, a, span_at, a - span_at))
                continue
            size = storage('g_%08x' % a, a, sizes.get(a, 0))
            own2.append((a, size))
            if sizes.get(a, 0) > 16:
                span_end, span_at = a + size, a
                spans2.append((a, a + size))
        gv1 = sorted(set(gvs1) - done['gow1'])
        clash = [a for a in gv1 if a in gvs] + [a for a in fn1 if a in fns]
        if clash:
            print('ERROR: a GOW1 placeholder name of a shared file is also a GOW2 one:', ' '.join('%08x' % a for a in clash))
            bad += 1
        if gv1:
            out.append('// shared GOW1 files: g_<gow1 address> with the bytes of its GOW2 counterpart (work/gow2/gmap.tsv)')
        span_end, span_at = 0, 0
        gbases = sorted(gmap)
        e1 = Elf(os.path.join(ROOT, 'work', 'bin', ELF['gow1'])) if gv1 else None
        starts1 = set(gvs1) | set(done['gow1'])
        if e1 is not None:
            for off in range(0, 0x10000, 4):
                try:
                    v = e1.u32(e1.toc - 0x8000 + off)
                except KeyError:
                    continue
                if 0x400000 <= v:
                    starts1.add(v)
        starts1 = sorted(starts1)
        g2own = set(gvs) - done[game]
        for a in gv1:
            if a in gvs:
                continue
            if gmap.get(a) in g2own:
                aliases.append('asm(".globl g_%08x\\n.set g_%08x, g_%08x");   // gow1 %08x = gow2 %08x' % (
                    a, a, gmap[a], a, gmap[a]))
                continue
            if a < span_end:
                aliases.append('asm(".globl g_%08x\\n.set g_%08x, g_%08x+0x%x");' % (a, a, span_at, a - span_at))
                continue
            if a not in gmap and a not in GMAP_NONE and e1 is not None:
                i = bisect.bisect_right(gbases, a) - 1
                if i >= 0 and a - gbases[i] < 0x1000:
                    b2 = gmap[gbases[i]] + (a - gbases[i])
                    n = max(16, sizes1.get(a, 0), 0x40)
                    try:
                        if e1.read(a, n) == e.read(b2, n):
                            gmap[a] = b2
                    except KeyError:
                        pass
                if gmap.get(a) in g2own:
                    aliases.append('asm(".globl g_%08x\\n.set g_%08x, g_%08x");   // gow1 %08x = gow2 %08x (near %08x)' % (
                        a, a, gmap[a], a, gmap[a], gbases[i]))
                    continue
            k = bisect.bisect_right(spans2, (gmap.get(a, -1), 1 << 40)) - 1
            if a in gmap and a not in GMAP_SEPARATE and k >= 0 and spans2[k][0] < gmap[a] < spans2[k][1]:
                aliases.append('asm(".globl g_%08x\\n.set g_%08x, g_%08x+0x%x");   // gow1 %08x = gow2 %08x' % (
                    a, a, spans2[k][0], gmap[a] - spans2[k][0], a, gmap[a]))
                continue
            if a in gmap:
                j = bisect.bisect_right(starts1, a)
                cap = max(16, sizes1.get(a, 0), (starts1[j] - a) if j < len(starts1) else 0x100)
                i2 = bisect.bisect_right(starts, gmap[a])
                ext2 = (starts[i2] - gmap[a]) if i2 < len(starts) else 0
                cap1 = cap
                if cap < ext2 <= 2 * cap + 0x100:
                    cap = ext2
                size = storage('g_%08x' % a, gmap[a], sizes1.get(a, 0), '   // gow1 %08x = gow2 %08x' % (a, gmap[a]), cap)
                size = min(size, cap1)
            else:
                unmapped.append(a)
                size = max(16, sizes1.get(a, 0))
                out.append('alignas(16) unsigned char g_%08x[0x%x];   // gow1 %08x: no GOW2 counterpart known (zero)' % (
                    a, size, a))
            if sizes1.get(a, 0) > 16 and a not in PICKED:
                span_end, span_at = a + size, a
        if game == 'gow2':
            for name, b2 in sorted(NAMED_GOW2.items()):
                at = [(st, sz) for st, sz in own2 if st <= b2 < st + sz]
                if at:
                    st = at[-1][0]
                    aliases.append('asm(".globl %s\\n.set %s, g_%08x+0x%x");   // gow2 %08x (NAMED_GOW2)' % (
                        name, name, st, b2 - st, b2))
                else:
                    storage(name, b2, 16, '   // gow2 %08x (NAMED_GOW2; no GOW2 placeholder holds it)' % b2)
        out += ['', '}  // extern "C"', ''] + aliases + ['']
        gdir = os.path.join(ROOT, 'src', game, 'gen')
        os.makedirs(gdir, exist_ok=True)
        dst = os.path.join(gdir, 'stubs.cpp')
        tmp = dst + '.%d.tmp' % os.getpid()
        open(tmp, 'w', encoding='utf-8', newline='\n').write('\n'.join(out))
        os.replace(tmp, dst)
        print('%s: %d function stubs, %d global placeholders, %d PS3 functions not implemented%s' % (
            game, len(set(fns) - done[game]) + len(fn1), len(set(gvs) - done[game]) + len(gv1), len(sdk - impl),
            (' (%d hold PS3 addresses: %s)' % (len(flagged), ' '.join('g_%08x' % a for a in flagged[:8]))) if flagged else ''))
        if game == 'gow2' and (fns1 or gvs1):
            print('  of them from %d shared GOW1 files: %d functions, %d globals (%d without a GOW2 counterpart: %s)' % (
                len(gow2_shared()), len(fn1), len(gv1), len(unmapped), ' '.join('g_%08x' % a for a in unmapped[:8])))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
