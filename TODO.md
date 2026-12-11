# TODO

## Open

- [ ] Look for more code that reaches from one stubbed global into the next, as GOW2's fade start did (the decompilation guide, Calling code nobody has decompiled yet): copies or clears longer than the first global, and pointers past its end. The compiler caught only the fade start's fixed-size copy.
- [ ] The static-initializer relinker (`python tools/gow2_ctors.py`) wants to unlink three GOW2 initializers whose `@gow2` tags are found nowhere else: 001411c4, 00115494, 0010bf6c. It did so already before this fork's changes. Find out why before running it with `--apply`.
- [ ] The 21 `fatal()` calls in decompiled code (`src/gow1/`, `src/gow2/`, `src/engine/`) carry no `// PC:` line. Read what the PS3 does at each (a read from address 0, a trap, an assert) and mark each as the PC difference it is; the sound looper check (`@gow1 003dab98`) reads address 0 there.
- [ ] Before the first release: the launcher's update check reads Supermedo's latest release, so a release of this fork would be offered Supermedo's builds over it. Point it and the README's Updates section at this repo's releases, and settle how the release zip the updater reads is made.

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
