# Changelog

Changes a player notices. The project continues from [Supermedo's v0.1.4](https://github.com/Supermedo/gowc-pc/releases/tag/v0.1.4). Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Fixed

- The launcher, GOW1 and GOW2 each keep their own log next to their exe (`gamesel.log`, `gow1.log`, `gow2.log`), so starting one no longer wipes the log of the one before.
- GOW2: screen fades take their size from the game's own data again, not partly from the fade before them.
- GOW1 and GOW2: startup no longer overflows the platform name string into the default empty asset slot.
- GOW2: HUD meter updates and context prompts no longer overwrite footstep and targeting state.
- GOW2: the save screen, earth rain, concussion and hammer states no longer write past their own storage into neighbouring globals.
