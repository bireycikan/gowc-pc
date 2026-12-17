---
name: session-handoff
description: Session-end wrap-up for God of War Collection PC; saves what this session learned where it lasts, brings the docs in step with the code, runs the checks and leaves a report the next session starts from.
disable-model-invocation: true
---

# Session handoff

Run this at the end of a session. A new session started with `/project-status` must find everything it needs in the
repo and in `build/handoff.md`, not in this conversation or a temporary folder.

1. **Collect what changed:** uncommitted changes and local commits not on `origin/main`; the decisions, new rules,
   deferred items and open questions of this conversation; every reverse-engineering finding (addresses, struct
   fields and offsets, globals, what a function does, where GOW1 and GOW2 differ) with its evidence, proven or not.
2. **Save what lives only in temporary places.** Code still needed goes into `src/` or `tools/`; a check worth
   repeating becomes a scenario in `tools/harness/scenarios/`; a proven finding goes into the code (names, types,
   address tags); a repeatable workflow becomes or updates a skill in `.agents/skills/`. One-off experiments are
   dropped. Nothing from the disc dump, the player's copy or their saves enters the repo.
3. **Check the docs.** A change updates the doc it affects: README.md for players and building, the `docs/` guides
   for the harness, the architecture and decompilation, AGENTS.md for rules. Corrections replace old text instead
   of sitting beside it.
4. **Check the code rules** on the lines this session changed: address tags on every decompiled function and
   global, PC-only additions marked and opt-in, and no comment other than an address tag, a bare PS3 offset or a
   one-line `// PC: <reason>`.
5. **Run the checks:**
   - `tools/harness/gowc-harness build gow1 gow2 gamesel`, with no new compiler warnings;
   - `python -m unittest discover -s tools/harness/tests` when the harness changed;
   - `cargo test` and `cargo clippy --all-targets` in `launcher/` when the launcher changed;
   - the scenarios that cover the changed code, with `gowc-harness suite`, when a disc dump is configured.
   Stop every game instance you launched.
6. **Write `build/handoff.md`** (it is outside git): the date and last commit, what was done, each check's result as
   it is, what is uncommitted, the open questions and decisions that are mine, the in-game checks waiting for me and
   the next step.
7. **Commit only if I ask.** Otherwise propose a commit message and leave the tree as it is.

Report briefly, in Turkish: what was saved and updated, the checks' results, what is uncommitted, the in-game checks
waiting for me and the next step.
