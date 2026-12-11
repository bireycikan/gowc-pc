---
name: project-status
description: Session-start review of the God of War Collection PC port; reports the current milestone or plan step, the build state, the work ahead and open gaps, without writing code.
disable-model-invocation: true
---

Read CLAUDE.md in the project root in full and adopt its rules: the critical rules (no game data in git, the game copy read-only, decompiled code that matches the PS3 code, in-game checks for me), the folder layout, the code rules and the Testing gates. Then read README.md, ROADMAP.md, TODO.md, the active milestone plan it links under `docs/plans/`, and CHANGELOG.md. Read the docs the current step depends on (`docs/ARCHITECTURE.md`, `docs/DECOMP_GUIDE.md` when decompiled code changes, `docs/GAME_COPY.md`, the GOW2 and GAMESEL surveys) and review the code the step touches. If one of the docs CLAUDE.md lists does not exist yet, report it as a gap; do not create it without my approval.

Check the git state: the current branch (work branches off `develop`, never `main`), uncommitted changes, `develop` against `origin/develop`, and the recent commits on `develop` compared to `main`. Make sure no game data is tracked or staged: nothing from `work/`, `build/` or the game copy, no decrypted ELF, extracted asset or licensed SDK file.

Check the build state: whether MSYS2's CLANG64 toolchain is installed (`clang++`, `cmake` and `ninja` under `/c/msys64/clang64/bin`), whether `build/` and `build-release/` are configured, and whether their exes, and those installed in `play/`, are older than the sources changed since. If a run left logs in `play/` or `build/` (`launcher.log`, `gamesel.log`, `gow1.log`, `gow2.log`), read them and name their errors. Note whether `work/bin/` holds the decrypted ELFs the decompilation tools need.

Determine the current project state: which milestone or plan step we are in, the last completed step and the next one.

Before writing any code, briefly report the work ahead and the open gaps:

- incomplete acceptance criteria;
- unrun checks from CLAUDE.md: the build of all four exes, new warnings in changed lines, both games for shared code, the disassembly check for changed decompiled code;
- docs out of sync with the code, and hypotheses the current step relies on;
- code that breaks the CLAUDE.md code rules: a missing address tag, a PC difference without its `PC:` line, comments the rules do not allow, `GOWC_PICK` or `GOWC_GAME` in `src/sdk/` or `src/platform/`, hand edits under `gen/`;
- in-game checks waiting for me;
- open user decisions.

Do not move to the next stage without my approval.
