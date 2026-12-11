import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ps3elf import Elf
import progress

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = sys.argv[1] if len(sys.argv) > 1 else 'gow1'
e = Elf(os.path.join(ROOT, 'work', 'bin', {'gow1': 'GOW1.elf', 'gow2': 'GOW2.elf'}[GAME]))


def size_of(addr):
    try:
        with open(os.path.join(ROOT, 'work', GAME, 'ghidra_c', '%08x.c' % addr), encoding='utf-8',
                  errors='replace') as f:
            m = re.search(r'size (\d+)', f.readline())
            return int(m.group(1)) if m else None
    except OSError:
        return None


def shape(addr):
    n = size_of(addr)
    if not n or n > 0x400:
        return None
    out = []
    for k in range(0, n, 4):
        w = e.u32(addr + k)
        op = w >> 26
        if op == 18 and not (w & 2):
            li = w & 0x03fffffc
            if li & 0x02000000:
                li -= 0x04000000
            w = ('b', (addr + k + li) & 0xffffffff, w & 1)
        elif op == 16 and not (w & 2):
            pass
        out.append(w)
    return tuple(out)


def main():
    done = progress.tags()[GAME]
    used = set()
    for dp, _, fs in [w for d in ('src/' + GAME, 'src/engine') for w in os.walk(os.path.join(ROOT, d))]:
        if os.sep + 'gen' in dp:
            continue
        for f in fs:
            if f.endswith(('.cpp', '.h')):
                used |= {int(a, 16) for a in re.findall(r'\bfn_([0-9a-f]{8})\b',
                                                         open(os.path.join(dp, f), encoding='utf-8', errors='replace').read())}
    known = {}
    for a in done:
        s = shape(a)
        if s:
            known.setdefault(s, a)
    for a in sorted(used - done):
        s = shape(a)
        if s and s in known:
            print('fn_%08x == @%s %08x' % (a, GAME, known[s]))


main()
