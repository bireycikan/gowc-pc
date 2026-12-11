# M0: Setup

**Status:** in progress. CLAUDE.md, the session skills and the project docs are written; the toolchain is installed (MSYS2 in `C:\msys64`: clang 23.1.7, CMake 4.5.1, Ninja 1.13.2). Next: step 1.

Goal: all three exes build from source on this machine, both games play from the user's own copy, and the project runs on its own branches and docs.

## Steps

### 1. Branches

`develop` is made from `main`; this session's docs are committed on it and pushed to `origin`, each with the user's approval.

Acceptance: `origin/develop` holds the docs.

### 2. First build

A development build configured with the user's game copy (`GOWC_DEV_COPY`), then all three exes built.

Acceptance: `gow1.exe`, `gow2.exe` and `gamesel.exe` in `build/`, with no build errors.

### 3. First run

The user starts both games from the launcher and plays a few minutes of each (in-game check in the TODO).

Acceptance: the user confirms both games reach gameplay, and `gowc.log` shows no errors.
