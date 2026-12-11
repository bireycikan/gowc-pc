# GOW2 survey (2026-11-18)

Tables under `work/gow2/` come from `python tools/gow2_share.py`. The sharing numbers are from the survey date, before
GOW2 was decompiled; `python tools/progress.py` gives the current state.

## Binary
- PPU: dump USRDIR/GOW2.self (read-only); decrypted copy work/bin/GOW2.elf.
- TOC 0x541128. Segments 0x10000+0x4fbd60 (text), 0x510000+0x462988 (data).
- 12,997 functions (and 149 import stubs), 4,882,016 bytes.
- .ctors 0x510004-0x5102a4: 168 entries (GOW1 152). The last entry runs first: 0x25c280 = GOW1 0x166548 (heaps).
- main 0x25c444 (0.971 like GOW1 0x16670c). Imports: the same 149 as GOW1.
- SPU: 3 of 4 ELFs byte-identical to GOW1 (004e5280 = 004a2980 edge zlib, 004ee900 = 004ac000,
  004ffe80 = 004bd580). Renderer SPU 004d7d00 (54544 B) differs from GOW1 00495500 (54304 B).
- work/gow2/tumap.txt: 169 units (tools/tumap.py now knows CTORS 0x5102a0).

## Shared with GOW1 (relocation-insensitive)
| class | funcs | bytes | % of GOW2 |
|---|---|---|---|
| exact (normalized fingerprint) | 8552 | 2,639,664 | 53.0 |
| shape (opcodes, immediates masked) | 859 | 221,732 | 4.5 |
| near (ratio >= 0.85) | 394 | 359,704 | 7.2 |
| new | 3235 | 1,754,796 | 35.3 |

- Exact partners: 7584 done GOW1 functions (2,123,432 B) + 968 SDK/lib (516,232 B). 6056 distinct GOW1 partners.
- 1709 exact functions are tiny (<=16 B, 16,660 B). "Closed" exact (all callees matched too): 7550 / 2,172,404 B.
- At ratio 0.6: near 799 / 518,496 B, new 2830 / 1,596,004 B (32.1%).

## Where (GOW2 addresses)
- 0x10000-0x140000 game code: ~90% new (largest new runs 0x9de08 47.5 KB, 0x346e4, 0x4a478, 0x124a94).
- 0x140000-0x200000 renderer/FIOS/eval/assets (GOW1 0x1fb000-0x2ea000): mostly exact.
- 0x200000-0x2e0000 engine (GOW1 0x112000-0x241000): 40-60% new.
- 0x2e0000-0x3a0000, 0x3c0000-0x4c0000 libs/SCREAM/STL/libc: 95-100% exact.
- 0x3a0000-0x440000 game/AI: 45-52% new.

Per GOW1 source file (583 files): 283 files (1.50 MB) >= 95% shared, 51 not shared at all.
Fully shared files by dir (files, bytes): assets 44/365K, render 29/221K, fx 55/219K, scream 22/167K,
component 25/137K, xml 6/113K, sound 8/71K, xpath 30/65K, engine 23/42K, core 13/27K, wws 5/27K.
Weak: engine 240K exact + 64K shape of 778K; game 58K + 73K of 676K; foe, rope, magic, spu lr1 low;
coll_record 14%, collision 19%, anim_pose 0%. 62 of the 283 fully shared files still use fn_/g_ placeholders
(331 lines) that need names before they can be shared.

## Verified pairs
`tools/gow2_pair.py` re-checks every "exact" pair field by field (the survey's normalization also hid li/lis/ori
immediates, branch displacements and TOC constants) and requires globals and callees to agree:
closed 5494 / 1.17 MB (23.6%), open 2873 / 1.43 MB (28.8%, a callee differs), data 185 / 35 KB, shape 859,
near 394, new 3235. All 168 .ctors thunks are equal, but their bodies are mostly new. Dual tags, the gow2
target, the boot path and the per-game mechanism: [decompilation guide](../DECOMP_GUIDE.md), Code both games share.
`work/gow2/file_split.tsv`: per GOW1 .cpp the closed / open / changed / GOW1-only bytes; 61 files are fully
closed (shared now), 319 hold 589 KB of closed code next to other code (split candidates once moves are allowed).
