# M2 Controls and window

**Status:** in progress: step 1, keyboard out of play. Done: no console window.

Goal: the games and the launcher are played with a controller only, a DualSense works without any extra program,
the keyboard keeps only management keys, and no console window opens.

## Decisions

- This milestone comes before [M3](inherited-bugs.md), which is paused (user, 2026-12-11).
- No keyboard in play: the games and the launcher menu read controllers only. The keyboard keeps management keys:
  F11 (and Alt+Enter) for fullscreen and F1 for the management panel (user, 2026-12-11).
- The F1 panel offers only "Quit", which closes the game completely (user, 2026-12-11).
- The F1 screen's settings leave the interface: button remapping and the button icon choice go away (user,
  2026-12-11).
- Xbox controllers keep working through XInput with Xbox button icons; a DualSense shows the game's own PlayStation
  icons (user, 2026-12-11).
- DualSense vibration is left out: it needs an output report Sony does not document (CLAUDE.md, following the
  docs). It stays open in the TODO (user, 2026-12-11).
- The DualSense is read through the Windows HID API (`hid.dll`, SetupAPI): part of Windows and documented by
  Microsoft, so no new dependency. Its buttons, sticks, triggers and d-pad come from the controller's own HID report
  descriptor, over USB and Bluetooth (2026-12-11).

## Steps

1. Keyboard out of play.
   - Remove the keyboard bindings, keyboard device tracking and the keyboard icon set from input and from the
     icon sheet; button remapping goes too, so each PS3 button has one fixed controller input.
   - The launcher menu reads the controller only; its management actions (game copy: Square, update: Select)
     already have controller buttons.
   - `settings.ini` no longer reads or writes the `Bind.*` and icon entries.
   - In-game check: in both games and the launcher, keys other than F1, F11 and Alt+Enter do nothing; Xbox icons
     show with an Xbox pad.
2. F1 management panel.
   - F1 opens a panel with one item, "Quit"; choosing it ends the process as closing the window does today.
     F1 again closes the panel.
   - In-game check: at 60 FPS and with an unlocked frame rate, in fullscreen, F1 then Quit closes each game at
     once, in the menu and in play; F11 still switches fullscreen.
3. DualSense.
   - Read the Microsoft docs for HID clients first: finding devices (SetupAPI or the configuration manager),
     reading input reports, parsing them with the `HidP_*` functions, and arrival and removal notifications.
   - Map the HID usages to the PS3 pad; a pad plugged in or out while playing is picked up.
   - The controller used last drives the game's pad; the icons follow it (PlayStation for a DualSense, Xbox for
     an XInput pad).
   - In-game check, with DS4Windows closed: a DualSense over USB and over Bluetooth plays both games and the
     launcher, every button, stick, trigger and the d-pad do what the PS3 pad does, and the game shows PlayStation
     icons; at 60 FPS and with an unlocked frame rate.
4. Docs: the README's Controls, Settings and What you need sections, the CHANGELOG, and the input lines of the
   [architecture](../ARCHITECTURE.md).
