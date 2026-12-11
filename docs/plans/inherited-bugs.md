# M3 Inherited bugs

**Status:** in progress: step 1, on the local branch `fix/inherited-bugs`. The debug logs and test aids are gone;
next are the three hooks below.

Goal: every bug the port had at v0.1.4 is either fixed or shown not to happen on this build.

## Decisions

- The bugs from v0.1.4 are fixed before [M2](controls.md) and the launcher: this milestone is finished and closed
  before M2 starts (user, 2026-12-11).
- They are too many for the TODO, so they are tracked here; the TODO keeps the in-game checks and hypotheses each
  step opens (user, 2026-12-11).
- Every debug hook in decompiled code is removed. A hook that picks between two versions of the code keeps the
  default one when it is a marked PC difference (frame rate, input, display), otherwise the one the disassembly
  shows (user, 2026-12-11).
- A reported problem is first checked on this build. One that does not show is deleted from this plan; one that
  shows becomes a fix step with its in-game check.

## Steps

1. Debug hooks in decompiled code: three hooks that pick between two versions of the code are left.
   - GOW2 hit volume blend: the default is the marked frame-rate difference; it stays and the hook goes.
   - GOW2 view culling (four uses): the default is the PS3 view test; it stays, each use read against the
     disassembly.
   - Audio denormals: the default flushes them, marked "as on the SPU"; that claim is a hypothesis in the TODO and
     decides which version stays.
2. Reported problems, each first checked on this build (in-game checks in the TODO):
   - Gameplay: hit and grapple detection; enemies spawning out of walls and falling.
   - Graphics: texture flicker; impact effects; the water snake trail at high frame rates; GOW1 shadows, far
     scenery and red orbs; low-detail Kratos in two GOW1 close-up menus in Pandora's Temple.
   - Audio: ambient sound bleeding into the Oracle cutscene; general audio problems.
   - Performance and display: 1–2 FPS in the settings menu; ultrawide; fullscreen on an 8K desktop stops at start.
   - Controllers: vibration; wrong Xbox button names in the moves list.
   - Languages: language selection and translations.
