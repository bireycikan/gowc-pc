---
name: session-handoff
description: Session-end wrap-up for the God of War Collection PC port; saves reverse-engineering findings and scratch work where they last, checks the session's work against the docs, runs the build and prepares the next steps and in-game checks for a new session.
disable-model-invocation: true
---

Run this at the end of a session, before I switch to a new one. The goal: a new session started with `/project-status` finds everything it needs in the repo, not in this conversation and not in a temporary folder.

1. **Collect what changed.** Review this conversation and the git state: uncommitted changes, and commits on the current branch that are not on `develop`. List the decisions taken in the conversation (including ones that changed or reversed a plan), new rules, deferred items and open questions. List every reverse-engineering finding as well: PS3 addresses, struct fields and their offsets, globals, what a function does, where GOW1 and GOW2 differ. Give each one its evidence (the address, the disassembly, the data value, the `gowc.log` line) and mark it confirmed or hypothesis.

2. **Save work that lives only in temporary places.** Scripts, notes and results from the scratchpad or another temp folder that are still needed go to `tools/` or the docs; one-off experiments are dropped. Decrypted ELFs, Ghidra exports and anything else made from the game stay in `work/`, out of git.

3. **Check the docs against it.** Follow the Docs rules in CLAUDE.md: each fact lives in exactly one place, and stale lines are updated or deleted instead of appended to.
   - Code: each confirmed finding is in the code (names, address tags, offset checks, a one-line _why_ where the code alone cannot say it); each deliberate PC difference has its `PC:` line.
   - Active plan in `docs/plans/`: Status line (last done step, next step), step text and acceptance criteria that changed, decisions.
   - `TODO.md`: delete what was done; add new open items, user decisions, unverified acceptance criteria, hypotheses with their evidence and the in-game checks waiting for me.
   - `ROADMAP.md`: milestone rows and their status.
   - `CHANGELOG.md` (`[Unreleased]`): changes a player would notice, with the game they affect.
   - `CLAUDE.md`: new or changed binding rules (folders, branches, critical rules, commands, gates).
   - `README.md` and the other docs: setup, playing, settings, building and how the port works; lines touched are brought to the CLAUDE.md doc rules.
   - Code written in the session follows the CLAUDE.md code rules; run its comment check and the file-name check from the Docs rules.

4. **Run the checks** from CLAUDE.md and report failures as they are; do not hide them. If code changed, build all three exes and name every warning the session's lines added. If decompiled code changed and `work/bin/` has no ELFs, say that the change was not checked against the disassembly. Add an in-game check to TODO.md for what the new build should show, in both games when shared code changed.

5. **Prepare the next session.** Make sure the active plan states the next step and what it depends on: in-game checks I have to run, user decisions, hypotheses still to confirm. Every open item goes to `TODO.md`, never to a plan.

6. **Report** briefly: what was updated, check results, uncommitted work, the in-game checks waiting for me and the exact next step for the new session. Propose commit messages following CLAUDE.md, but do not commit or push without my approval.
