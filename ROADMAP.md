# Roadmap

Work happens on `develop`; everything left to do is in the [TODO](TODO.md).

- **M0 Setup** (done): toolchain, branches, a build from source of all three exes, both games playing from the user's own copy.
- **M1 Comments** (done): only the comments the code rules allow are left, with proof that the code did not change.
- **M2 Controls and window** (in progress): controller-only play with a native DualSense, management keys only on the keyboard, no console window. [Plan](docs/plans/controls.md)
- **M3 Inherited bugs** (paused): every bug from v0.1.4 traced in code and fixed where the port differs from the PS3 code. [Plan](docs/plans/inherited-bugs.md)
- **M4 Shader cache** (planned, after M2): shaders and pipelines ready before play, so a draw is not skipped while they compile. [Plan](docs/plans/shader-cache.md)
- **Launcher** (planned, last): a small launcher that manages everything from one place. [Plan](docs/plans/launcher.md)
