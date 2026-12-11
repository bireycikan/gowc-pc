# M2 Inherited bugs

**Status:** planned, next.

Goal: every bug the port had at v0.1.4 is either fixed or shown not to happen on this build.

## Decisions

- The bugs from v0.1.4 are fixed before any other improvement and before the launcher (user, 2026-12-11).
- They are too many for the TODO, so they are tracked here; the TODO keeps the in-game checks and hypotheses each
  step opens (user, 2026-12-11).
- A reported problem is first checked on this build. One that does not show is deleted from this plan; one that
  shows becomes a fix step with its in-game check.

## Steps

1. Code audits (no playing needed; each finding is fixed or becomes a TODO hypothesis with its evidence):
   - GOW2 code writes raw PS3 vtable addresses into objects (17 writes of `0x005113c8`, `0x005113a0`, `0x00511800`,
     `0x00511fc0`, `0x00511fd0`, for example in `@gow2 000463a4` and `@gow2 000479a0`). In the port these
     addresses are not the C++ tables. Show for each write that a C++ table replaces it before any virtual call,
     or point it at the C++ table.
   - Stub globals whose initial bytes hold PS3 addresses: 27 in GOW1, 50 in GOW2 (`python tools/gen_stubs.py`
     lists them). A pointer read from one of them leads nowhere in the port.
   - 56 globals in shared GOW1 files have no GOW2 counterpart (`python tools/gen_stubs.py`), so their GOW2
     storage starts zeroed instead of holding GOW2's bytes.
   - 48 GOW1 data addresses have conflicting GOW2 partners in the global map (`python tools/gow2_seed.py`).
   - The pair table is not reproducible: `python tools/gow2_seed.py` pairs `@gow2 0042de28` and its 10 copies with
     `@gow1 0039e5dc`, where the table it replaced had `@gow1 0039e5b4` (an identical function).
2. Reported problems to check on this build first:
   - Gameplay: hit and grapple detection; enemies spawning out of walls and falling.
   - Graphics: texture flicker; impact effects; the water snake trail at high frame rates; GOW1 shadows, far
     scenery and red orbs; low-detail Kratos in two GOW1 close-up menus in Pandora's Temple.
   - Audio: ambient sound bleeding into the Oracle cutscene; general audio problems.
   - Performance and display: 1–2 FPS in the settings menu; ultrawide; fullscreen on an 8K desktop stops at start.
   - Controllers: vibration; DualSense; wrong Xbox button names in the moves list.
   - Languages: language selection and translations.
