# M1: Comments

**Status:** planned; starts when M0 is done. Next: step 1.

Goal: the code carries no comments but the kinds kept below, and the code itself does not change.

Size (counted 2026-12-11, outside `gen/`): 1467 C++ files, about 404,000 lines. 77,000 lines hold a `//` comment (43,600 whole lines, 33,500 after code) and 259 hold a `/* */` comment. 17,500 of them carry an address tag (5,900 hold nothing else), 9,300 give only a field offset, 144 mark a PC difference, and 1461 files start with a header line. 15 of the decompilation tools read the address tags.

## Steps

### 1. Comment remover

A tool that removes comments with a real lexer for each file kind in scope (C++ string and character literals, raw strings and line continuations; Python strings and docstrings), keeps the kinds kept below, and lists what each file would lose. It has tests for each of those cases.

Acceptance: the tests pass; a dry run over the whole scope.

### 2. PC differences

Each of the 144 comments that mark a PC difference is rewritten by hand as one `PC: <reason>` line, so the remover keeps it.

Acceptance: every PC difference has one such line, and no other comment starts with `PC:`.

### 3. Removal and proof

The tool runs over the scope. Proof that only comments went:

- C++: each file's preprocessed token stream is the same before and after, for both games (`clang++ -E -P`, whitespace ignored).
- Python: each tool's syntax tree is the same, docstrings left out.
- `CMakeLists.txt`: the generated build files are the same.

The file headers named Supermedo's project in every file; the README says the port comes from Supermedo/gowc-pc instead.

Acceptance: the proof and the build pass; the tools still find every address tag; CLAUDE.md's comment check covers every file kind in scope and lists nothing.

## Decisions

- Comments are removed from all files as the first milestone after M0 (user, 2026-12-11).
- Kept: the address tags, without the text written after them; the PS3 offsets on struct fields and vtable slots; each PC difference as one `PC:` line. Everything else goes, the PS3 quirk notes and the file headers included (user, 2026-12-11).
- Scope: the C++ code, the Python tools (their docstrings too, so the usage text some tools print goes with them), `CMakeLists.txt`, the Ghidra scripts, the PowerShell and batch scripts, the resource files and `.gitignore` (user, 2026-12-11).
- Left out: AMD's headers under `third_party/`, under AMD's licence, and the files under `gen/`, which the tools write; their comments go when the generator changes (2026-12-11).
