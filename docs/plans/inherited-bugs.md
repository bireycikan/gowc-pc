# M3 Inherited bugs

**Status:** in progress: step 1. The debug hooks are gone from decompiled code; next is tracing the reported
problems in code.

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
   - Graphics: texture flicker; impact effects; the water snake trail at high frame rates; GOW1 shadows, far
     scenery and red orbs; low-detail Kratos in two GOW1 close-up menus in Pandora's Temple.
   - Audio: ambient sound bleeding into the Oracle cutscene; general audio problems.
   - Performance and display: 1–2 FPS in the settings menu; ultrawide; fullscreen on an 8K desktop stops at start.
   - Controllers: vibration; wrong Xbox button names in the moves list.
   - Languages: language selection and translations.
