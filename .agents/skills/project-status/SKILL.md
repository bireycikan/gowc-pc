---
name: project-status
description: Session-start review of God of War Collection PC; reports where the work stands, the state of the tree and the build, and what is open, without changing anything.
disable-model-invocation: true
---

# Project status

Run this at the start of a session. Change nothing: no edits, builds, launches or commits.

1. **Read the rules.** Read AGENTS.md in full and adopt it. Then read README.md, and from `docs/` the guides the
   current work touches (ARCHITECTURE, DECOMP_GUIDE, AGENT_HARNESS).
2. **Check git.** The current branch, uncommitted and untracked files, local commits not on `origin/main`, and
   `origin/main` commits not yet local (`git fetch` first). Nothing from the player's copy, their saves, the disc
   dump or `build/` may be tracked or staged.
3. **Check the machine.** Run `tools/harness/gowc-harness doctor` (`tools\harness\gowc-harness.cmd doctor` on
   Windows); it only reads. Report each `missing` or `warning` item, whether a disc dump is configured for the
   harness and whether the built exes are older than the sources. Check that `cargo` is on the PATH for the
   launcher.
4. **Read what the last session left.** `build/handoff.md` holds the last `/session-handoff` report: the work done,
   the check results, what was left open and the next step. Say whether it is older than the last commit. Read any
   failure log the harness left under `build/harness/logs/`.
5. **Review the code the next step touches**, and name what breaks AGENTS.md or the comment rule: a decompiled
   function or global without its address tag, a PC-only addition that is not marked or not opt-in, or a comment
   other than an address tag, a bare PS3 offset (`// 0x1c`) or a one-line `// PC: <reason>`.

Report briefly, in Turkish: the last work done and the next step; the state of git, the machine and the build; the
checks that failed or never ran; docs out of step with the code; rule breaks found; in-game checks waiting for me;
and the decisions that are mine to make.

Do not start the next step without my approval.
