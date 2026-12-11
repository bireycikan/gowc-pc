# CLAUDE.md

## Language

- Talk to the user in **Turkish**.
- Everything in the project is **English**: code, comments, UI strings, commit messages, docs.

## Git

- Commit messages are one subject line (≤72 chars, imperative, Conventional Commits, e.g. `fix: keep the settings menu at full frame rate`): no body, no trailers, no `Co-Authored-By`.
- **Never** commit or push without the user's approval of that change: show the files and the subject, then wait. Every commit and every push needs its own approval.
- The only remote is `origin` (bireycikan/gowc-pc): nothing is merged from or sent to any other repository.
- `main` holds releases, `develop` is the integration branch. Each piece of work gets a new branch off `develop` (`<type>/<topic>`) and is committed there.
- A branch stays local and is never pushed. Once its work is committed, `develop` fast-forwards to it and the branch is deleted.
- Local `develop` and `origin/develop` are always in sync: each fast-forward of `develop` is followed by its push.
- A release moves the CHANGELOG's `[Unreleased]` entries under `[X.Y.Z] — <date>`, raises `GOWC_VERSION` in `CMakeLists.txt`, fast-forwards `main` to `develop` and tags it with an annotated `vX.Y.Z`, then builds the release zip from that tag (Commands) and uploads it to the tag's GitHub release, marked a pre-release unless the user says otherwise.

## Project

God of War Collection PC: a native Windows port of God of War and God of War II from the PS3 God of War Collection (US disc BCUS98229). The PS3 executables are decompiled by hand into C++ that runs on a Direct3D 12 renderer, with the disc's game-select menu redrawn on the PC and a Windows launcher in front of it. The project continues on its own from v0.1.4 (2026-12-10), with its own rules.

Folders:

- `src/shared/`: decompiled code moved out of GOW1 for both games, compiled once per game. `src/gow1/`, `src/gow2/`: per-game code, the game's own PS3-side system code in each one's `system/`. `src/sdk/`: PC versions of the PS3 libraries, one folder per library. `src/platform/`: the Windows side (`window/`, `render/` for D3D12, `input/`, `ui/` for the PC menus, settings, the game copy). `src/gamesel/`: the game-select menu. `src/launcher/`: the launcher. `src/gowc/`: core types and the memory arena.
- `src/gow1/gen/`, `src/gow2/gen/`: link stubs written by the decompilation tools.
- `tools/`: the decompilation tools (Python) and the comment remover. `tools/tests/`: the tools' tests.
- `work/`: decompilation inputs and outputs (decrypted ELFs, function tables), made from the user's own copy. Not in git.
- `build/`: the build. The exes run from here and write `gowc.ini`, their logs (`launcher.log`, `gamesel.log`, `gow1.log`, `gow2.log`), `settings.ini`, `userdata/` and `cache/` next to themselves. Not in git.
- `play/`: the release build installed for playing (Commands). It keeps its own `gowc.ini`, logs, `settings.ini`, `userdata/` and `cache/`, which an install leaves as they are. Not in git.
- `game-iso/`: the game copy, the user's own BCUS98229 disc as a decrypted `.iso`. Not in git.

## Critical rules

1. Game data never goes into git or a release: nothing from the game copy or `work/`, and no file extracted from or made out of game files (ELF bytes, assets, textures, audio, video, game text). The generated stubs under `gen/` are the one exception, and only as the tools write them.
2. Never write into the game copy. The port and the tools only read it.
3. Decompiled code does what the PS3 code does, odd cases included, as its disassembly shows ([decompilation guide](docs/DECOMP_GUIDE.md)). A deliberate PC difference (frame rate, input, display, a bug the port brought in) is marked as one (Code rules, Comments).
4. Claude cannot play the game. Anything that must be seen, heard or felt in game is an in-game check in the TODO for the user and is not done until the user confirms it. The user runs the in-game checks only once all milestones are done; until then every change is checked in code (Testing). Each check names the game, where to go (level, menu, moment), the settings that matter (frame rate cap, resolution, controller) and what should happen, so the user can answer in words. After a run Claude reads the logs in `play/`, or in `build/` after a development build.

## Docs

Each fact lives in one place; other docs link to it instead of repeating it:

- binding rules → this file · playing, settings and building → [README](README.md) · how the port works → [architecture](docs/ARCHITECTURE.md) · how code is decompiled → [decompilation guide](docs/DECOMP_GUIDE.md) · the game copy → [game copy](docs/GAME_COPY.md) · what a PS3 executable holds before it is decompiled (layout, sharing between the games) → [surveys](docs/surveys/) · milestones → [ROADMAP](ROADMAP.md) · goals, steps, decisions and reasons per milestone → [plans](docs/plans/) · everything left to do, in-game checks, user decisions and hypotheses to confirm → [TODO](TODO.md) · what the PS3 code does → the code itself (names, address tags, offset checks) · changes a player notices → [CHANGELOG](CHANGELOG.md)

How docs are written:

- Short, plain sentences. Say a thing once, without filler, history or restating another doc. Lists; tables only for lookups (addresses, offsets, flag bits, key bindings).
- Name code by what it does and, for decompiled code, by its PS3 address (`@gow1 00092de8`), never by path, file name or function name. Allowed: the folders above, the commands the user runs, `CMakeLists.txt`, the files the exes write, CMake options and variables (`GOWC_DEV_COPY`, `GOWC_VERSION`), environment variables and links between docs.
- A reverse-engineering finding that is not proven yet is a hypothesis in the TODO, with its evidence (an address, a disassembly, a data value, a log line). Once proven it goes into the code; once disproven it is deleted.
- Add a new doc only when none of the above fits.

Docs stay this way through every change, so they never need a separate clean-up:

- A change updates the docs it affects in the same step and leaves the lines it touches to this standard; the docs from v0.1.4 are brought to it this way too. A correction replaces the old text, never sits beside it.
- A user decision or correction goes into the doc it belongs to in the same step, never into Claude's memory (`~/.claude/projects/<project>/memory/`), not even a preference. Only plans date decisions.
- A done to-do is deleted. A finished plan step is deleted from its plan (the CHANGELOG and the code keep its facts); open work moves to the TODO; a rule that reaches this file leaves the plan. A plan with nothing of its own left is deleted, and its roadmap row keeps only the status.
- A CHANGELOG entry is one short line per change a player notices, in the player's words, naming the game it affects.
- Before every commit, `git diff <base> -- '*.md' | grep '^+' | grep -oE '[A-Za-z0-9_./\\-]+\.(cpp|h|inc|py|java|ps1|bat|txt)\b' | sort -u` lists the file names the diff adds to docs; replace each that is not `CMakeLists.txt` or part of a command the user runs with what the file does.

## Commands

- Toolchain: MSYS2 (`C:\msys64`) with the CLANG64 packages the [README](README.md#building) names (clang, CMake, Ninja, zlib). From Git Bash, put it first on the path: `export PATH="/c/msys64/clang64/bin:$PATH"`.
- Configure a development build: `cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DGOWC_DEV_COPY=<game copy folder>`. A development build never looks for an update. It finds a folder copy (one with `PS3_GAME` in it) without asking, but not an `.iso`: the `.iso` in `game-iso/` is picked once and kept in `gowc.ini` in `build/`.
- Build all four exes: `cmake --build build --target gow1 gow2 gamesel launcher`. A plain `cmake --build build` builds `gow1` only.
- Check one file without the full build: the `clang++ -fsyntax-only` loop in the [decompilation guide](docs/DECOMP_GUIDE.md) (Done means), with `-DGOWC_GAME=2` for GOW2.
- The decompilation tools (`python tools/ppudis.py`, `python tools/who.py`, `python tools/progress.py`, ...) run from the repo root with plain `python` and need the decrypted ELFs in `work/bin/`; the [decompilation guide](docs/DECOMP_GUIDE.md) lists them.
- Icons: `python tools/make_icons.py` draws the exes' icons into `res/` from shapes alone, no image goes in; `--check` reports any that differ.
- Tools' tests: `python -m unittest discover -s tools/tests`.
- Comment remover: `python tools/strip_comments.py` lists what it would remove (`--report <file>` writes it per line), `--apply` removes it, and `--check-against <ref>` proves that only comments changed since `<ref>` (needs the toolchain on the path).
- Release zip: `cmake -S . -B build-release -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DGOWC_RELEASE=ON`, then `cmake --build build-release --target package` writes `build-release/GOWC-PC-<version>.zip`.
- Play: `cmake --build build-release --target play` (after the release zip's configure step) builds the release exes and installs them into `play/`; then start `play/launcher.exe`. A development build plays from `build/launcher.exe`, `build/gamesel.exe`, `build/gow1.exe` or `build/gow2.exe`.

## Testing

The game code has no automated tests yet (TODO, User decisions); the tools' tests use Python's `unittest`, so they need no package. Every step passes these gates:

- All four exes build, and the lines the change touches add no compiler warnings.
- A change to a tool ships with its tests in the same step, and the tools' tests pass.
- A change to code both games run (`src/shared/`, `src/sdk/`, `src/platform/` and the GOW1 files the gow2 target compiles too) is built and checked for both games.
- Changed decompiled code is read against the PS3 disassembly of each game it runs in when `work/bin/` has the ELFs; without them, the TODO says the change was not checked against it.
- Changed PC code is read against the official docs it relies on (Following the docs).
- What the change does in game is an in-game check in the TODO (critical rule 4), with the frame rate cap it needs: many port bugs show only with an unlocked frame rate. A step and a milestone are done once their code is checked; their in-game checks wait in the TODO.

## Following the docs

PC code follows the current official docs: Microsoft's docs for Direct3D 12, DXGI, Win32, XInput, HID and WinHTTP, and CMake's docs. Where they document a way, that way is used. Read them (search the web when unsure) before writing something Windows or the C++ standard library already covers. No undocumented behavior. PS3 behavior comes from the PS3 code itself, never from a guess.

## Code rules

- C++20, built with MSYS2's clang, CMake and Ninja. A new dependency needs the user's approval, and only when Windows, the C++ standard library or zlib do not cover the need.
- Decompiled code follows the [decompilation guide](docs/DECOMP_GUIDE.md): an address tag on every decompiled function and global, exact PS3 struct layouts with `be<>` / `bep<>` and `GOWC_OFFSET` / `GOWC_SIZE` checks, game memory from the game's own allocators, per-game differences with `GOWC_PICK` or `#if GOWC_GAME`, code nobody has decompiled yet called through `fn_<address>` declarations.
- `GOWC_PICK` and `GOWC_GAME` never appear in `src/sdk/` or `src/platform/`: both are built once for the two games.
- The `@gow2` and `@gow2-open` tags and the files under `gen/` are written by the tools, never by hand.
- Style: 4-space indents, lines up to 120 characters, `snake_case` functions, `g_` globals, `gowc::<subsystem>` namespaces.
- **Comments:** none, in every file kind; names say what code does. Allowed in C++: the address tags the tools read, alone (`// @gow1 0016670c`); the PS3 offset after a struct field or vtable slot, alone (`// 0x1c`, `// 0xa8 / 0xa0` for GOW1 / GOW2); and one `// PC: <reason>` line on each deliberate PC difference in decompiled code, the only code that has them. Before every commit, `python tools/strip_comments.py` must report nothing removed or shortened; `--report <file>` lists what breaks the rule.
