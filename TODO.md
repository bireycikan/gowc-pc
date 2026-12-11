# TODO

## Open

- [ ] GOW1's Medusa head (`@gow1 000ec9e4`) and Thunderbolt (`@gow1 000fa594`) units are still compiled into GOW2 as shared files even though nothing in GOW2 calls them and their bogus `@gow2` tags were dropped (leaving a dead link stub in `src/gow2/gen/`). Drop them from the shared list once the GOW2 pairing tables are rebuilt cleanly.
- [ ] Running a full tag sync (`python tools/gow2_pair.py` then `python tools/gow2_tag.py`) without the hand-checked pair tables that stayed out of git wants to alter or drop 1039 existing `@gow2` tags across 197 files. Decide whether to rebuild or seed those tables from the current tags before running full syncs (use `--drop` for targeted removals until then).
- [ ] Before the first release: the launcher's update check reads Supermedo's latest release, so a release of this fork would be offered Supermedo's builds over it. Point it and the README's Updates section at this repo's releases, and settle how the release zip the updater reads is made.

## In-game checks

- [ ] GOW2 — HUD and footsteps: in Rhodes, take hits, use magic and build or drain rage at 60 FPS and with an unlocked frame rate. The health, magic, rage and orb meters hide when quiet and reappear on change, context prompts appear near interactive objects, and footsteps and step effects play normally when meters update.
- [ ] GOW2 — Save screen: open a save altar in Rhodes and save a slot at 60 FPS and with an unlocked frame rate. The save screen opens, saves cleanly and reloads without corrupting game state.
- [ ] GOW2 — Grapple points: reach a grapple point (such as the swing points in Rhodes) at 60 FPS and with an unlocked frame rate. The R1 prompt appears in range, Kratos latches on and swings reliably, and active and inactive grapple points switch cleanly.
- [ ] GOW2 — Earth rain and rock attack: trigger an earth rain or rock attack sequence at 60 FPS and with an unlocked frame rate. Falling rocks and earth effects spawn, animate and finish without crashes or visual glitches.
- [ ] GOW2 — Concussion: trigger a concussion camera shake (such as a heavy Colossus impact in Rhodes) at 60 FPS and with an unlocked frame rate. The shake starts, decays and settles cleanly.
- [ ] GOW1 and GOW2 — Model and asset loading: start a new game and load into the first playable area of each game at 60 FPS and with an unlocked frame rate. Characters, weapons and world models load cleanly with no missing placeholders or crashes on exit.

## User decisions

- [ ] The next milestone: the improvements you want in the port come before the launcher. Open since 2026-12-11.
- [ ] The docs inherited from Supermedo (README, architecture, decompilation guide, game copy, the surveys): rewrite them to the CLAUDE.md doc rules in one milestone, or only as their lines are touched (the default). Open since 2026-12-11.
- [ ] Automated tests for PC code with no PS3 counterpart (settings, the updater's version compare and download checks, finding the game copy); the project has none. Open since 2026-12-11.
- [ ] A C++ formatter and linter (clang-format, clang-tidy) and warnings as errors, as the counterpart of usagebar's `cargo clippy -- -D warnings`. Open since 2026-12-11.
- [ ] Licence: neither this repo nor Supermedo's has one, so the code is not under an open licence. Decide before the first release whether to publish builds and under what terms. Open since 2026-12-11.

## Hypotheses to confirm

None open.

## Supermedo's open issues (not a priority)

Reported on Supermedo/gowc-pc up to 2026-12-11; each still needs checking against this fork.

- Gameplay: hit and grapple detection (#35), enemies spawning out of walls and falling (#20).
- Graphics: texture flicker (#42), impact effects (#41), the water snake trail at high frame rates (#39); GOW1 shadows, far scenery and red orbs (README, known problems).
- Audio: ambient sound bleeding into the Oracle cutscene (#40), general audio problems (#26).
- Performance and display: 1–2 FPS in the settings menu (#28), ultrawide (#31), fullscreen on an 8K desktop stops at start (#36).
- Controllers: vibration (#25), DualSense (#22, #23), wrong Xbox button names in the moves list (#37).
- Languages: language selection and translations (#12, #14, #18).
- Other discs: the EU disc BCES00791 (#30, #32, #34).
- Other platforms and features: Linux (#7, #10), texture replacement (#19), cheats (#13), auto QTE (#11), mouse (#8).
