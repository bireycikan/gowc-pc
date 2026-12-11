# TODO

## Open

- [ ] 30 warnings in the inherited code: 12 `offsetof` on non-standard-layout types, 6 enum conversions, 5 globals set but never read, 3 string-plus-int, 2 unused lambda captures, an unknown pragma and a precedence warning in GOW2's tree draw (`@gow2 0028b4e0`). Part of the linter decision below.
- [ ] Look for more code that reaches from one stubbed global into the next, as GOW2's fade start did (the decompilation guide, Calling code nobody has decompiled yet): copies or clears longer than the first global, and pointers past its end. The compiler caught only the fade start's fixed-size copy.
- [ ] The static-initializer relinker (`python tools/gow2_ctors.py`) wants to unlink three GOW2 initializers whose `@gow2` tags are found nowhere else: 001411c4, 00115494, 0010bf6c. It did so already before this fork's changes. Find out why before running it with `--apply`.
- [ ] Before the first release: the launcher's update check reads Supermedo's latest release, so a release of this fork would be offered Supermedo's builds over it. Point it and the README's Updates section at this repo's releases, and settle how the release zip the updater reads is made.

## User decisions

- [ ] The next milestone: the improvements you want in the port come before the launcher. Open since 2026-12-11.
- [ ] The docs inherited from Supermedo (README, architecture, decompilation guide, game copy, the surveys): rewrite them to the CLAUDE.md doc rules in one milestone, or only as their lines are touched (the default). Open since 2026-12-11.
- [ ] Automated tests for PC code with no PS3 counterpart (settings, the updater's version compare and download checks, finding the game copy); the project has none. Open since 2026-12-11.
- [ ] A C++ formatter and linter (clang-format, clang-tidy) and warnings as errors, as the counterpart of usagebar's `cargo clippy -- -D warnings`. Open since 2026-12-11.
- [ ] Decrypted ELFs in `work/bin/`, made from your own copy: the decompilation tools need them, and without them changed decompiled code cannot be checked against the PS3 code. Open since 2026-12-11.
- [ ] Licence: neither this repo nor Supermedo's has one, so the code is not under an open licence. Decide before the first release whether to publish builds and under what terms. Open since 2026-12-11.

## Hypotheses to confirm

- [ ] GOW2's fade record (`@gow2 00267c0c` copies it): 0x54 bytes, the four colour keys at 0x7f0be0 (0x40), the three lengths at 0x7f0c20 (0x0c) and the four border insets at 0x7f0c2c (s16, 1/16 pixel; the fade layer's scale comes from them). Read from the port's own fade start and fade update, as GOW1's fade start (`@gow1 00171c1c`) lays it out; not read against the disassembly.
- [ ] The sound looper check (`@gow1 003dab98 @gow2 00444e68`) returns, for an `SBlk` block, the sound's looping flag (`flags & 1`), as the block looper check after it (`@gow1 003dad78`) does. The port had no return there; nothing calls the function in either game. Read the disassembly once `work/bin/` has the ELFs.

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
