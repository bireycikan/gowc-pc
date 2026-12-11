# Changelog

Changes a player notices since v0.1.4. Format: [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Added

- The launcher, GOW1 and GOW2 read a DualSense directly over USB or Bluetooth, without DS4Windows, and show the game's PlayStation icons while it is used.

### Changed

- The launcher looks for updates on this project's own releases.
- The launcher, GOW1 and GOW2 windows are titled "God of War Collection PC".
- The launcher, GOW1 and GOW2 no longer open a console window; what they printed there goes to their log.
- GOW1 and GOW2: F1 opens a small panel whose one choice, Quit, closes the game; the Options menus and the launcher no longer have a Controls entry.

### Removed

- The launcher no longer has a "Game Copy" option; another copy is picked by changing the `disc=` line in `gowc.ini`.
- The launcher, GOW1 and GOW2 are played with a controller only: keyboard play and button remapping are gone, and the keyboard keeps F1, F11 and Alt+Enter.
- The launcher, GOW1 and GOW2 no longer offer AMD FSR or NVIDIA DLSS upscaling; the F1 screen drops its upscaler and sharpness rows.

### Fixed

- GOW1: with an unlocked frame rate, shallow water surfaces no longer throw up a long trail of spikes behind Kratos.
- The launcher, GOW1 and GOW2 keep their frame rate while the F1 controls screen is open, where it could fall to 1–2 FPS at high resolutions.
- GOW2: areas with drifting plankton find their particle system by name again, where the game could crash or leave the plankton out.
- The launcher, GOW1 and GOW2 each keep their own log next to their exe (`gamesel.log`, `gow1.log`, `gow2.log`), so starting one no longer wipes the log of the one before.
- GOW2: screen fades take their size from the game's own data again, not partly from the fade before them.
- GOW1 and GOW2: startup no longer overflows the platform name string into the default empty asset slot.
- GOW2: HUD meter updates and context prompts no longer overwrite footstep and targeting state.
- GOW2: the save screen, earth rain, concussion and hammer states no longer write past their own storage into neighbouring globals.
