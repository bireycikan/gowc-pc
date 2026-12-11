# M4 Shader cache

**Status:** planned, after the launcher. Its steps are written when it starts, beginning with the measurement in Decisions.

Goal: the shaders and pipelines a game needs are ready before play, so no draw is skipped while they compile.

## Decisions

- A milestone of its own, after the launcher (user, 2026-12-11).
- It starts by measuring: how many draws are skipped while compiling, how many shaders compile and how long pipeline
  creation takes, so the work goes where the cost is (2026-12-11).
- The cache is made on the user's machine from what the game draws and never goes into git or a release, since
  it comes from game files (CLAUDE.md, critical rule 1) (2026-12-11).

## Reasons

- The renderer translates each RSX program to HLSL the first time a draw uses it and compiles it on worker threads;
  until it is ready the draw is skipped. Compiled shaders are kept on disk in `cache/`, pipelines are not.
- The renderer's `[d3d12] frame` log line already counts compiles, skipped draws and draws waiting for shaders, and
  is written for every frame that compiles or waits, so a run's totals come from the log. A run with a filled
  `cache/` compiles almost nothing (GOW1 0, GOW2 3 in the last logs): the measurement needs runs with `cache/`
  emptied. Pipeline creation shows only as the `pso` share of the `[perf]` draw steps.
- A shader's final form depends on draw state, so the variants a game needs cannot all be known before it draws
  them. The likely way is to record what play uses, compile that list at start, and keep pipelines on disk with
  the pipeline library Direct3D 12 documents.
