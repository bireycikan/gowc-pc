---
name: release
description: Build, check and publish a release of God of War Collection PC on GitHub with tools/release.py. Use when the user asks for a release, a release build to try, a new version number, or to publish a version.
---

# Make a release

`tools/release.py` does the mechanical part: a clean Release build, the zip, the checks, a smoke test of the packaged
exes, and the GitHub release. You decide the version and the notes with the user, look at what the checks produce,
and publish only when the user says so.

## 0. Before you start

- `python tools/release.py --help`, and `<command> --help`, list what it does.
- It needs the CLANG64 toolchain (`gowc-harness doctor`), `cargo`, SDL2 built into `third_party/sdl2` (see
  `third_party/README.md`; the build stops without it, because the exes would not read DirectInput pads), the disc
  for the smoke test, and for publishing `gh` signed in to the repository.
- The FSR and DLSS DLLs are not in the package. Adding them is the user's call: AMD's licence must ship with FSR, and
  NVIDIA's licence must be read before DLSS goes out.

## 1. Pick the version

1. `python tools/release.py version` shows the version in `CMakeLists.txt`, `launcher/Cargo.toml` and
   `launcher/Cargo.lock`. They must agree.
2. Ask the user for the new number unless they gave it. Look at the GitHub releases (`gh release list`): a version
   that is already a tag cannot be published again.
3. `python tools/release.py bump X.Y.Z` sets all three. Commit it with the rest of the work.

## 2. Build and check

`python tools/release.py build` (about a minute and a half) does all of this into `build/release/`, and stops at the
first failure:

- a clean configure and build of `gow1`, `gow2`, `gamesel` and `launcher` in Release, in `build/release/cmake`;
  the harness build in `build/harness/cmake` is not touched;
- the folder `gowc-pc-<version>-windows-x64/` (the four exes and `LICENSE`) and its zip;
- a scan of the exes for paths of this machine (the repository, the user profile, cargo and rustup), and a check
  that every DLL they import is one Windows has;
- the smoke scenarios run against the packaged exes, through `GOWC_HARNESS_EXE_DIR`, with pictures in
  `build/release/smoke/`;
- `gowc-pc-<version>-windows-x64.json`: the version, commit, zip SHA-256 and whether the tree was clean.

It refuses a dirty working tree. `--allow-dirty` and `--no-smoke` give a trial build that `publish` will not take.

Then:

1. Look at the pictures in `build/release/smoke/`. A passing scenario can still show a wrong frame.
2. Tell the user where the folder and zip are, so they can play the build before it goes out. A release build is
   what players get, so this is worth asking for when the change since the last release touches the games.

## 3. Write the notes

Write them for players, in English, as a Markdown file outside the repository (the scratchpad). Use the last
release's notes as the model (`gh release view v<last> --json body`):

- what the port is and that it needs the player's own disc (BCUS98229);
- for a later release, what changed since the last one, in the player's terms (`git log v<last>..HEAD`);
- install steps, requirements, what is in the zip, and that FSR and DLSS are not included (unless they are);
- any known issues `README.md` lists ("How far it goes"), and how to report a bug with the logs;
- the zip's SHA-256 from the build output.

Show the notes to the user.

## 4. Publish (only with the user's go-ahead)

Publishing is public and cannot be taken back quietly. Ask the user before you push and before you publish, even if
they asked for a release earlier.

1. `git push origin main`. `publish` wants HEAD to be `origin/main`.
2. `python tools/release.py publish --notes <file>` (add `--prerelease` if the user wants that). It checks that the
   package was built from HEAD with a clean tree and a smoke test, that the zip has not changed, and that the tag is
   new. Then it tags `v<version>` at HEAD, uploads the zip and checks GitHub's SHA-256 against the build's.
3. Give the user the release URL it prints.

## The launcher's updater depends on the release

`gowc-launcher.exe` updates itself from GitHub's `releases/latest`: it takes the asset named
`gowc-pc-<version>-windows-x64.zip`, refuses it without GitHub's SHA-256 `digest`, and installs only plain files
from the zip's top level, never `gowc.ini` or `settings.ini`. A prerelease is not `latest`, so players are not
offered it. Keep the zip's name and flat layout, and never publish a release without its zip, or every launcher
reports that version as broken. After a change to the updater, run `tools/tests/test_launcher_update.py`
(README, Building).

## Changing the release script

`tools/release.py` has its tests in `tools/tests/`: `python -m unittest discover -s tools/tests`. Run them, and one
`python tools/release.py build --allow-dirty`, after a change to it.

## If something fails

- `CMake did not find SDL2`: build SDL2 as `third_party/README.md` says.
- `holds a local path`: something new embeds a path of this machine (a new `__FILE__`, a new Rust dependency
  path). Remap it in `CMakeLists.txt` (`-ffile-prefix-map`, the launcher's `--remap-path-prefix`) instead of
  dropping the check.
- `needs X.dll, which Windows does not have`: a new library was linked dynamically. Link it statically, or ship the DLL
  with its licence after asking the user.
- The smoke test fails: read `build/release/smoke/report.md` and the logs, and treat it like any game bug (the
  `debug-crash` and `verify-change` skills). Never publish over a failing smoke test.
