# M0: Setup

**Status:** in progress. `develop` is on `origin` with the docs. The toolchain is installed (MSYS2 in `C:\msys64`: clang 23.1.7, CMake 4.5.1, Ninja 1.13.2), and all three exes build as a development build that reads `game-iso/`. Next: step 1.

Goal: all three exes build from source on this machine, both games play from the user's own copy, and the project runs on its own branches and docs.

## Steps

### 1. First run

The user starts both games from the launcher and plays a few minutes of each (in-game check in the TODO).

Acceptance: the user confirms both games reach gameplay, and `gowc.log` shows no errors.

## Decisions

- Clang 23's C++ library no longer brings in `<cmath>` and `<cstdlib>` through other headers, so five files that used `std::fma`, `std::fmaf` or `std::getenv` without them failed to build; each now includes what it uses (2026-12-11).
