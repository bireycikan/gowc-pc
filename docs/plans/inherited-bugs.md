# M3 Inherited bugs

**Status:** in progress: step 1. Done: the debug hooks, the F1 screen frame rate, GOW1 water surfaces. Next: the
graphics problems, starting with the particle texture hypothesis in the TODO, then the moves list button names.

Goal: every bug the port had at v0.1.4 is traced in code and fixed where the port differs from the PS3 code.

## Decisions

- The bugs from v0.1.4 are fixed before [M2](controls.md) and the launcher: this milestone is finished and closed
  before M2 starts (user, 2026-12-11).
- They are too many for the TODO, so they are tracked here; the TODO keeps the in-game checks and hypotheses each
  step opens (user, 2026-12-11).
- Each reported problem is traced in code, not by playing: the code behind it is read against the PS3
  disassembly (decompiled code) or the official docs (PC code), and what differs is fixed. Its in-game check waits
  in the TODO until all milestones are done (user, 2026-12-11).

## Steps

1. Reported problems, each traced in code:
   - Gameplay: hit and grapple detection; enemies spawning out of walls and falling.
   - Graphics, all GOW1:
     - Impact effects: hard white discs on hits (upstream issue 41: the Minotaur hallway behind the stone gate,
       Pandora's Temple entrance).
     - Red, green and blue orbs drawn as hard-edged nested octagons instead of a soft glow (upstream issue 29).
     - Texture flicker, seen only frame by frame (upstream issue 42: the desert arena with the Horn of Boreas).
     - Shadows, far scenery; low-detail Kratos in two close-up menus in Pandora's Temple.
   - To see a graphics problem, drive the game as the [architecture](../ARCHITECTURE.md) (Verification) says. A new
     GOW1 game reaches the first fight on the ship about 90 s after start (the intro movie cannot be skipped the
     first time); white diamond-shaped particles show there in the sea spray and around hits.
   - Audio: ambient sound bleeding into the Oracle cutscene; general audio problems.
   - Performance and display: ultrawide; fullscreen on an 8K desktop stops at start.
   - Controllers: vibration; wrong Xbox button names in the moves list.
   - Languages: language selection and translations.
