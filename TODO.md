# TODO

## Open

- [ ] M0: the first run ([plan](docs/plans/m0-setup.md)).
- [ ] GOW2's screen fade start (the `@lib gow2 0036ade0` memcpy in it) copies 0x54 bytes into the fade's four colour keys, which the tools gave only 0x40 bytes: the 0x14 bytes after them are overwritten. Hypothesis: on the PS3 the 0x54 bytes are one record (keys, then the fade's state) and the port declares only its first part. Evidence: the build's `-Wfortify-source` warning; the keys' storage in the GOW2 stubs.
- [ ] The sound looper check (`@gow1 003dab98 @gow2 00444e68`) returns no value when the block is an `SBlk` block. Read the disassembly for what the PS3 returns there. Evidence: the build's `-Wreturn-type` warning.
- [ ] 23 more warnings in the inherited code: 12 `offsetof` on non-standard-layout types, 6 enum conversions, 3 string-plus-int, 2 unused lambda captures, and a precedence warning in GOW2's tree draw (`@gow2 0028b4e0`). Part of the linter decision below.
- [ ] Before the first release: the launcher's update check reads Supermedo's latest release, so a release of this fork would be offered Supermedo's builds over it. Point it and the README's Updates section at this repo's releases, and settle how the release zip the updater reads is made.

## Checks for the user

- [ ] M0 first run: start `build/gamesel.exe`. The launcher should find the copy in `game-iso/` without asking and show the game-select menu with its music. Pick God of War, start a new game and play until Kratos fights on the ship; then quit, start God of War II and play until the first fight in Rhodes. Do both games reach gameplay with picture, sound and controls working? If the launcher says the files are encrypted, the `.iso` is not a decrypted copy.

## User decisions

- [ ] The docs inherited from Supermedo (README, architecture, decompilation guide, game copy, the surveys): rewrite them to the CLAUDE.md doc rules in one milestone, or only as their lines are touched (the default). Open since 2026-12-11.
- [ ] Automated tests for PC code with no PS3 counterpart (settings, the updater's version compare and download checks, finding the game copy); the project has none. Open since 2026-12-11.
- [ ] A C++ formatter and linter (clang-format, clang-tidy) and warnings as errors, as the counterpart of usagebar's `cargo clippy -- -D warnings`. Open since 2026-12-11.
- [ ] Decrypted ELFs in `work/bin/`, made from your own copy: the decompilation tools need them, and without them changed decompiled code cannot be checked against the PS3 code. Open since 2026-12-11.
- [ ] Licence: neither this repo nor Supermedo's has one, so the code is not under an open licence. Decide before the first release whether to publish builds and under what terms. Open since 2026-12-11.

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
