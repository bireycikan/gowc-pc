# M1: Comments

**Status:** in progress on `refactor/comments`. The comment remover is written and tested; its dry run over the whole scope (2026-12-11) removes 50,172 comments and shortens 15,119, and checked in memory, every C++ file's tokens, every address tag and every Python syntax tree stay the same. Next: step 1.

Goal: the code carries no comments but the kinds kept below, and the code itself does not change.

Size (counted 2026-12-11, outside `gen/`): 1467 C++ files, about 404,000 lines. 77,000 lines hold a `//` comment (43,600 whole lines, 33,500 after code) and 259 hold a `/* */` comment. 17,500 of them carry an address tag (5,900 hold nothing else), 9,300 give only a field offset, 144 mark a PC difference, and 1461 files start with a header line. 15 of the decompilation tools read the address tags.

## Steps

### 1. PC differences

Each of the 144 comments that mark a PC difference is rewritten by hand as one `PC: <reason>` line, so the remover keeps it; 58 already are.

Acceptance: every PC difference has one such line, and no other comment starts with `PC:`.

### 2. Removal and proof

`python tools/strip_comments.py --apply`, then `python tools/strip_comments.py --check-against develop` proves that only comments went: each C++ file's tokens (clang's raw token dump, comments and whitespace left out) and address tags, and each Python tool's syntax tree (docstrings left out), are the same as on `develop`. `CMakeLists.txt` is checked by hand: the generated build files are the same.

The decompilation tool that lists the static constructors reads a `;` after their tags, which the remover drops; it reads the bare tag instead.

The file headers named Supermedo's project in every file; the README says the port comes from Supermedo/gowc-pc instead.

The comment check in CLAUDE.md becomes the remover's dry run, which covers every file kind: anything it would remove breaks the rule.

Acceptance: the check and the build pass; the dry run removes nothing.

## Decisions

- Comments are removed from all files as the first milestone after M0 (user, 2026-12-11).
- Kept: the address tags, without the text written after them; the PS3 offsets on struct fields and vtable slots; each PC difference as one `PC:` line. Everything else goes, the PS3 quirk notes and the file headers included (user, 2026-12-11).
- Scope: the C++ code, the Python tools (their docstrings too, so the usage text some tools print goes with them), `CMakeLists.txt`, the Ghidra scripts, the PowerShell and batch scripts, the resource files and `.gitignore` (user, 2026-12-11).
- Left out: AMD's headers under `third_party/`, under AMD's licence, and the files under `gen/`, which the tools write; their comments go when the generator changes (2026-12-11).
- An address tag is every form a tool reads: `@gow1`, `@gow2` and `@gamesel` with `-inline`, `-open` or `-twin`, `@lib <game> <address> <name>`, `@sdk <name>` and `@spu <program> <address>`. A tag inside prose is kept too, so the tools see the same tags (2026-12-11).
- An offset is kept when it starts a comment after a field in a struct, class or union, or after an entry of a braced initializer (vtable instances); a GOW1 / GOW2 pair (`0xa8 / 0xa0`) and a range (`0x30..0x57`) count as one offset (2026-12-11).
- The `//@` lines of the Ghidra scripts are Ghidra's script settings, not comments, and stay (2026-12-11).
