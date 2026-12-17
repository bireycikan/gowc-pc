# God of War Collection PC on Linux

The release is a set of Windows exes. On Linux they run under Proton or Wine, as any Windows game does: unzip the
release, add `gamesel.exe` to Steam as a non-Steam game and pick a Proton version in its properties. Saves,
`gowc.ini` and `settings.ini` stay next to the exes, as on Windows.

> No PlayStation 3 disc files or extracted game data are included. You supply your own dump of the US disc
> (`BCUS98229`): a folder containing `PS3_GAME` or a decrypted `.iso`.

## Native Linux build (experimental)

`gow1` and `gow2` also build as native Linux programs (Vulkan through SDL3), without CMake:

```bash
python3 tools/linux/build_linux.py gow1 gow2     # build/linux/gow1, build/linux/gow2
python3 tools/linux/make_appimage.py             # optional: build/linux/GoWC-x86_64.AppImage
```

The native games find the game copy as the Windows ones do: `GOWC_DISC`, then `disc=` in `gowc.ini` next to the
binary (a Wine `Z:\...` path written under Proton works too). There is no picker dialog on Linux.

The launcher (`launcher/`) and the game-select menu (`gamesel`) are Windows only.

## Agent harness

The harness builds and runs the Windows exes under Proton on Linux: see [AGENT_HARNESS.md](AGENT_HARNESS.md).
