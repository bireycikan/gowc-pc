# Launcher

**Status:** in progress, step 1 next.

Goal: a small launcher from which the user manages everything the port needs.

## Decisions

- The launcher comes before M3 and M4 (user, 2026-12-11).
- Everything is managed from it (user, 2026-12-11).
- It is a Windows desktop window used with the mouse and keyboard, built from the controls Windows documents; the
  games and the PS3 game-select menu stay controller-only (user, 2026-12-11).
- The first version holds the game copy, starting each game, the update check, folder shortcuts and the graphics
  settings (user, 2026-12-11).
- It is a fourth exe, `launcher.exe`, and becomes what the player starts. It starts `gow1.exe` or `gow2.exe` and
  closes; `gamesel.exe` stays as it is apart from losing the update check (2026-12-11).
- The game-select menu loses its "Game Copy" option; choosing a copy comes back in the launcher (user, 2026-12-11).
- Finding the game copy belongs to it: today an `.iso` is found only next to the exes or one folder below them, or
  when picked by hand (2026-12-11).

## Steps

1. The window: a `launcher` target in `src/launcher/` with the port's icon and title, built with the other exes.
   CLAUDE.md, the README and the architecture name the fourth exe.
2. Game copy: the path in use, what its check found (title ID and title, or why it cannot be used), and a Change
   button that picks a folder or an `.iso` and checks it the way the games do before keeping it in `gowc.ini`.
3. Play: one button per game, off while the copy cannot be used.
4. Updates: the check and the install move from the game-select menu to the launcher, which shows the version and
   "Update to ..." when there is one; the launcher is replaced like the other exes.
5. Folders: buttons that open the saves (`userdata/`), and the folder with the logs and `settings.ini`.
6. Graphics settings: the settings of the games' Options menus (resolution, V-Sync, anti-aliasing, unlocked frame
   rate), read from and written to `settings.ini` with the same names, ranges and defaults as the games.
