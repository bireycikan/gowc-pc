# Architecture

A source port by decompilation: every function of the PS3 executables `GOW1.self` and `GOW2.self` (Bluepoint's
2009 remaster, BCUS98229) is rewritten by hand as readable C++ and built as a normal Windows x64 program. No
emulator, no JIT, no machine-translated code in the shipped program.

## Inputs

- `work/bin/GOW1.elf`, `work/bin/GOW2.elf`: the decrypted PPU executables, made from the user's own copy. GOW1 has
  12,884 functions, GOW2 12,997 (`python tools/progress.py`), with no symbols.
- Game data stays in the user's copy (`PS3_GAME/USRDIR/...psarc`); the port reads it in place and never writes to it.

## Code organisation

| Folder | What goes there |
| --- | --- |
| `src/shared/` | decompiled code moved out of GOW1 for both games, compiled once per game. |
| `src/gow1/`, `src/gow2/` | per-game code. GOW1 files whose code GOW2 has unchanged are compiled into gow2 as well ([decompilation guide](DECOMP_GUIDE.md), Code both games share). |
| `src/sdk/` | PC versions of the PS3 libraries the games link statically, one folder per library (libc and the PS3-layout STL, file system and FIOS, codecs, GCM, SPURS, sysutil, sync): re-implemented, not decompiled. |
| `src/platform/` | the Windows side: window, D3D12 renderer, input (XInput, and the DualSense through the HID API), the PC menus, settings, the game copy, timers. With `src/sdk/` it replaces the 149 system imports (cellGcm, cellAudio, cellPad, sys_fs, ...). |
| `src/gowc/` | core types (`be<T>`, `bep<T>`), the memory arena, asserts. |
| `src/gamesel/` | the game-select menu. |
| `src/launcher/` | the launcher: a Windows dialog that manages the port. |

Every decompiled function carries its PS3 address in a tag, so progress can be measured and the original code found:

```cpp
// @gow1 0034eddc @gow2 0039c5ec
void listener_base_destruct(void* self) { ... }
```

`python tools/progress.py` counts the tags against each game's function list.

## Memory model

PS3 code uses 32-bit pointers and big-endian data, and the games load asset files whose pointer fields are fixed
up in place. To read the original assets unchanged and keep struct layouts identical:

- **Arena below 4 GB.** All game memory (the game's own heaps, loaded files) comes from one region reserved at a
  fixed low address. The exe is linked at a low base too, so any address the game stores in a 32-bit field is a
  real native address when zero-extended.
- **`be<T>`** wraps a big-endian scalar field (implicit conversion both ways).
- **`bep<T>`** is a big-endian 32-bit pointer field; it behaves like `T*`.
- Structs that come from files (or are shared with SPU or GPU data) use `be` / `bep`, with checks on size and field
  offsets taken from the PS3 code. Runtime-only structs use plain native types.

## SPU and GPU

- The SPU programs embedded in each executable are decompiled to C++ and run as ordinary CPU tasks, or replaced
  by the library they implement (Edge zlib becomes zlib).
- The renderer issues RSX work through GCM command buffers. The D3D12 backend reads those commands, translates the
  RSX vertex and fragment programs to HLSL at run time and compiles them on worker threads.

## Verification

- Reading aid: the annotated disassembler (`python tools/ppudis.py`).
- Whole program: play both games and compare against the PS3 behaviour (CLAUDE.md, critical rule 4).
- Driving a game without playing it, to see a change in code checks. Copy `userdata/` aside first; the run writes
  over the exe's log. Screenshots land in the working directory.
  - `GOWC_PADFILE=<file>`: read every 50 ms; its steps start at the current frame, `<frame>[+<count>]:<inputs>`
    joined by `;`, inputs being PS3 button names (`cross`, `square`, `r1`, `start`, `up`, ...) or `lx=`, `ly=`,
    `rx=`, `ry=` stick values. Steps run only when the text changes, so end each one with a changing `#<n>`.
    `GOWC_SCRIPT_ONLY=1` ignores the real pad.
  - `GOWC_SHOT_FILE=<file>`: while the file exists, a screenshot every 100 ms.
  - `GOWC_DRAWLOG_FILE=<file>`: writing a number k logs every draw of the frame k frames later (textures, blend,
    attributes, constants) into the exe's log, with a screenshot of that frame.
  - `GOWC_CAPTURE=0:<first>:<last>:<step>`: in the draw log's frame, saves the render target after those draws.
  - `GOWC_PCMENU_AT=<frame>` opens the F1 panel at that frame; `GOWC_FRAMETIME=<file>` writes each frame's length
    and the overlay's share of it.

## Releases and updates

- `GOWC_RELEASE` builds the four exes without debug information and packs them with CPack into
  `GOWC-PC-<version>.zip`, all in one `GOWC-PC-<version>` folder: the exes, `README.md`, `CHANGELOG.md`, `LICENSE` when there is one, and the
  licences of the toolchain libraries linked into the exes in `licenses/`. Nothing from the game copy goes in.
- The exes need only DLLs Windows 10 and 11 ship with; zlib and the C++ runtime are linked in.
- The launcher's update check reads this repo's latest GitHub release, which never is a pre-release or a draft. It
  takes the release's first `GOWC-PC*.zip`, drops the first folder of each path in it, checks its size and the SHA-256 digest GitHub gives for it, refuses a zip
  without `launcher.exe`, and puts each file in place next to the exes, keeping the old one as `.old` until the next
  start. Development builds skip the check unless `GOWC_UPDATE_URL` names a release description to read instead.
