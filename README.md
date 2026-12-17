# God of War Collection PC

A native Windows port of **God of War** and **God of War II**, the versions from the PS3 God of War Collection.

There's no emulator here. Both games were decompiled from the PS3 executables, one function at a time, into
plain C++, and they run on a new Direct3D 12 renderer. A small launcher sets things up, then you start in the same
game-select menu the PS3 version had.

You need your own copy of the game. Nothing from the disc is in this repo or in the release.

![Game-select menu](docs/screenshots/launcher.jpg)

| | |
|---|---|
| ![God of War, the ship](docs/screenshots/gow1_ship.jpg) | ![God of War, the cliffs](docs/screenshots/gow1_rain.jpg) |
| ![God of War II, Rhodes](docs/screenshots/gow2_rhodes.jpg) | ![God of War II, the Colossus](docs/screenshots/gow2_colossus.jpg) |

## What you need

- Windows 10 or 11, 64-bit
- A GPU with Direct3D 12
- A controller or a keyboard: Xbox / XInput pads, a DualShock 4 or DualSense (read directly, no Steam or
  DS4Windows needed), and DirectInput pads such as 8BitDo pads in D-input mode or a Switch Pro controller. A
  DirectInput pad with the wrong button layout can be fixed by putting a `gamecontrollerdb.txt` (the community SDL
  controller list) next to the exe
- **Your own God of War Collection, the US PS3 disc (BCUS98229)**, dumped from your console. Either:
  - a decrypted `.iso` of the disc (what the launcher takes), or
  - the folder with `PS3_GAME` in it (the same kind of dump RPCS3 uses; set up from the game-select menu, see
    [docs/GAME_COPY.md](docs/GAME_COPY.md)).

A folder dump made to a FAT32 drive splits the two big game archives into `.66600`, `.66601`... pieces. That's
fine, leave them as they are. Encrypted dumps won't work.

## Playing

Put the port's files in one folder: `gowc-launcher.exe`, `gamesel.exe`, `gow1.exe` and `gow2.exe` side by side
(see [Building](#building) to make them). Then:

1. Run `gowc-launcher.exe`.
2. On the **Game** page, press **Browse…** next to *Disc image* and pick your `.iso`. The launcher checks that it
   is God of War Collection (BCUS98229) and shows its cover art and version.
3. Press **PLAY** on the **Home** page. The game-select menu opens; pick God of War or God of War II.

While a game runs, the launcher says so and keeps **PLAY** off. It comes back to the front when the game ends,
and if the game ended with an error it says so on the page.

You can also skip the launcher and run `gamesel.exe` (or `gow1.exe` / `gow2.exe`) directly. If it doesn't find
your copy, it asks for it, and it takes a folder dump as well as an `.iso`.

## The launcher

The launcher has four pages:

- **Home**: the cover art from your disc, a summary of your settings and **PLAY**.
- **Game**: the disc image, and the folder your saves go in (**Browse…**, or **Default** for `userdata` next to
  the exes).
- **Display**: whether the game opens in a window or full screen without borders, and the window's size (1280×720
  up to 3840×2160). **Alt+Enter** switches between the two while the game runs.
- **System**: the PS3 system settings the games read: the system language (the games pick their text and voices
  from the languages on your disc) and the button that confirms in menus (Cross or Circle).

Every change is saved at once, into the same files the games read, next to the exes:

- `gowc.ini`: `disc=`, `userdata=`, `language=`, `enter_button=`
- `settings.ini`: `Fullscreen`, `WindowWidth`, `WindowHeight`

The launcher writes only the line you changed and leaves every other line alone, so the games' own settings and
your key bindings stay as they are.

## The files next to the exes

- `gowc.ini`: where your game copy is, the saves folder, the system language and enter button, and `updates=off`
  if you want no update check
- `settings.ini`: the PC settings (display, graphics, camera, controls), shared by both games
- `userdata/`: saves and trophies, unless you picked another folder in the launcher
- `gamesel.log`, `gow1.log`, `gow2.log`: one log per exe, written fresh each time it starts

## Controls

Controllers just work. Keyboard defaults:

| PS3 | Key |
|---|---|
| Left stick | W A S D |
| Cross | Space or K |
| Square | J |
| Triangle | I |
| Circle | L |
| L1 / R1 | Q / E |
| L2 / R2 | 1 / 3 |
| D-pad | Arrow keys |
| Start / Select | Enter / Backspace |

Press **F1** in game (or Triangle in the game-select menu) to remap anything. The button icons follow whatever you
used last, Xbox, PlayStation or keyboard, or you can pin one in the same screen. **Alt+Enter** or **F11** switches
fullscreen. **F3** shows or hides a frame rate counter.

## Settings

The launcher covers the window and the PS3 system settings. Everything else is in each game's own Options menu
(V-Sync, anti-aliasing, unlocked frame rate, resolution) and in the F1 screen (upscaler, sharpness, camera). It's
all saved to `settings.ini` if you'd rather edit by hand. For a render resolution between the menu's 720p / 1440p /
4K, put `RenderHeight=1080` (or any height) in `settings.ini`; `RenderHeight=0` goes back to the menu's choice.

AMD FSR and NVIDIA DLSS are supported when their DLLs are next to the exes; see
[third_party/README.md](third_party/README.md). Without them the upscaler option just isn't there.

## Updates

The game-select menu checks the releases page for a newer version when it starts. When there is one it shows
"Update to ..." at the bottom: press Select (View on an Xbox pad, Backspace on the keyboard) and it downloads,
checks and installs it, then starts again. Only the port's own files are replaced; your saves, settings and game
copy stay. To turn the check off, add the line `updates=off` to `gowc.ini`.

## Linux

The Windows exes run under Proton or Wine. See [docs/LINUX.md](docs/LINUX.md).

## How far it goes

Both games boot, play and save. GOW1 has been played from the start up to Pandora's Temple, and GOW2 through
Rhodes, the Colossus, the Pegasus flights and into the Island of Creation. Neither has been played start to finish
on this port yet, so expect bugs, especially later on.

Known issues:

- GOW1: some shadows are wrong, far-away scenery can look off, and the red orbs don't look quite like the PS3.
- A couple of GOW1 close-up menus in Pandora's Temple show Kratos with a low-detail model.

If something breaks, open an issue and attach the log of the exe that failed (`gamesel.log`, `gow1.log` or
`gow2.log`). A save from right before the problem helps a lot.

## Building

The games are C++ and build with [MSYS2](https://www.msys2.org/). In the **CLANG64** shell:

```sh
pacman -S mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-cmake mingw-w64-clang-x86_64-ninja mingw-w64-clang-x86_64-zlib
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build --target gow1 gow2 gamesel
```

The three exes end up in `build/`. A plain `cmake --build build` builds `gow1` only.

The launcher is Rust (`launcher/`, using [iced](https://iced.rs/)). It needs [Rust](https://rustup.rs/) with the
MSVC toolchain, which uses the Visual Studio C++ build tools to link. With `cargo` on the PATH when CMake
configures, this builds it and puts `gowc-launcher.exe` next to the other exes:

```sh
cmake --build build --target launcher
```

To check the launcher, in `launcher/`:

```sh
cargo test
cargo clippy --all-targets
```

The launcher reads and writes its files, and looks for `gamesel.exe`, in the folder it runs from, so try it from
the folder with the other exes.

FSR and DLSS are optional. Put the DLLs where [third_party/README.md](third_party/README.md) says and CMake copies
them next to the exes.

`src/gow1/gen` and `src/gow2/gen` are generated by the scripts in `tools/` from the decrypted executables. They're
checked in so you can build without those.

## Agent harness (development)

An opt-in control channel (`GOWC_HARNESS`) lets scripts and coding agents build the games, launch them off-screen,
pause and step them tick by tick, press pad buttons, take pictures, and read or change game state and memory. The
host side is in `tools/harness/` (Python 3.9+, standard library only): a JSON command line tool
(`tools/harness/gowc-harness`) and an MCP server (`tools/harness/gowc-harness-mcp`, set up in `.mcp.json`). It
builds and runs under `build/harness/` and never touches your installed copy, saves or Wine prefix. The launcher's
settings can be given to a test run with `launch --ini` (for example `--ini language=4`). Run
`tools/harness/gowc-harness doctor` (or `tools\harness\gowc-harness.cmd doctor` on Windows) first to check your
setup. See [docs/AGENT_HARNESS.md](docs/AGENT_HARNESS.md).

## How it's put together

- `launcher`: the Windows launcher (Rust): the disc image, the window and the PS3 system settings, then
  `gamesel.exe`
- `src/gamesel`: the game-select menu
- `src/engine`: code both games share (most of the engine is the same between GOW1 and GOW2)
- `src/gow1`, `src/gow2`: the per-game code
- `src/sdk`: PC versions of the PS3 libraries the games linked in (file system, pads, audio, SPU jobs, GCM)
- `src/platform`: the Windows side, D3D12 renderer, window, input, settings, the PC menus
- `tools`: the scripts used while decompiling (they need the decrypted ELFs, which aren't here) and the agent
  harness

Every decompiled function has a tag with its PS3 address, like `// @gow1 0016670c @gow2 001a2b10`, so you can
find the original. [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/DECOMP_GUIDE.md](docs/DECOMP_GUIDE.md)
have the details.

## Legal

This is a fan project. It isn't made by or connected to Sony, Santa Monica Studio or Bluepoint Games. God of War
is a trademark of Sony Interactive Entertainment. No game files, art, audio or video are included. You have to
own the game to play it.
