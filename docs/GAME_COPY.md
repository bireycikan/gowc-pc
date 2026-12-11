# Your game copy

The port has no game files in it. It plays God of War Collection from your own PS3 copy, the US disc
(BCUS98229), and only ever reads it.

Either kind of copy works:

- **A folder copy**: the folder that has `PS3_GAME` in it (a disc dump, the way RPCS3 uses it).
- **A decrypted `.iso`** of the disc. Encrypted dumps don't work; decrypt them first.

## First start

Start `launcher.exe`. If it doesn't find your copy, it says so: press Change, and it asks (`gamesel.exe`,
`gow1.exe` and `gow2.exe` ask the same on their own):

- **Choose the game folder**: pick the folder that has `PS3_GAME` in it. Picking `PS3_GAME` itself, or the folder
  above your copies, works too.
- **Choose an .iso file**: pick the disc image.

Your choice is kept in `gowc.ini` next to the exe (`disc=<path>`). You can also write that line yourself. A path
relative to the exe's folder works too, for example `disc=GOWC` or `disc=GOWC.iso`.

A copy placed next to the exe (in the exe's folder or one folder below) is found without asking.

## Changing it later

Start `launcher.exe` and press Change: it shows the copy in use and whether it can be used, and asks for the new one
the way the first start does. Or write the new path in the `disc=` line of `gowc.ini`, or delete that line: at the next start the port looks for a copy
again as on the first start.

## Other versions

The port was made from the US disc. Other versions (for example the EU disc) can be picked. You'll be asked to
confirm first, and they may not work right.
