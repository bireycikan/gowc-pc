# TODO

## Open

- [ ] Before the first release: settle how the release zip is made. The launcher's update check takes the first `GOWC-PC*.zip` asset of this repo's latest GitHub release and checks it against the size and SHA-256 digest GitHub gives for it.
- [ ] Feature requests from before v0.1.4, for a later milestone: the EU disc BCES00791, Linux, texture replacement, cheats, auto QTE, mouse.
- [ ] Upscaling: AMD FSR and NVIDIA DLSS were removed (user, 2026-12-11) and may be added again in a later milestone.

## In-game checks

Run once all milestones are done (CLAUDE.md, critical rule 4).

- [ ] GOW1 and GOW2 — debug logs and test aids removed: at 60 FPS and with an unlocked frame rate, start a new game of each from `gamesel.exe` (GOW1 starts in the Aegean Sea, GOW2 in Rhodes), then load a save. Fight with combos, a grab and a QTE (button press and stick rotation), let a movie play (GOW2: the opening of Rhodes) and skip a movie seen before, reach a checkpoint and load it again, and in GOW2 fly a Pegasus section. Nothing crashes, enemies fight back, damage and QTEs work as before, and `gow1.log` and `gow2.log` hold none of the removed debug lines.
- [ ] GOW2 — objects that now point at C++ tables: in Rhodes, at 60 FPS and with an unlocked frame rate, fight until enemies (including archers) spawn, die and vanish, break crates and other breakable objects, then quit to the main menu and load the save again. Nothing crashes and enemies, arrows and objects behave as before.
- [ ] GOW1 and GOW2 — the last debug hooks removed, the part left after GOW2 passed at 60 FPS: in GOW2's Rhodes with an unlocked frame rate, fight enemies through a few combos and grabs while turning the camera so objects leave and enter the view, and walk past large scenery; in GOW1, at 60 FPS and with an unlocked frame rate, listen to music, effects and reverb through a level and a cutscene. Hit volumes catch and release as before, no object or piece of scenery pops out while it is still on screen, and the sound plays without crackles or dropouts.
- [ ] Launcher, GOW1 and GOW2 — the F1 controls screen: at 4K or the highest resolution the monitor has, with an unlocked frame rate, open the screen with F1 in each game (and from the game's Options menu) and with Triangle in the launcher, then move through it and change a binding and the button icons. The frame rate stays where it was before the screen opened, and every change shows at once.
- [ ] GOW1 and GOW2 — upscalers removed: with a `settings.ini` that still holds `Upscaler=FSR`, start each game from `gamesel.exe` and play the first area (GOW1: the ship, GOW2: Rhodes) at 60 FPS and with an unlocked frame rate, at each resolution step in the Options menu and with anti-aliasing on and off. The picture looks as it did with the upscaler off, nothing crashes, and the F1 screen lists the button icons and the bindings with no upscaler rows.
- [ ] GOW1 — shallow water surfaces: early in the game, in a stone room whose floor is covered by a shallow water surface (where v0.1.4 left a long trail of spikes behind Kratos), run and roll through the water at 60 FPS and then with an unlocked frame rate on a monitor above 60 Hz. Kratos leaves the same small ripples and waves at both, which settle soon after he stops, and the surface keeps reflecting smoothly while the camera moves.
- [ ] GOW2 — plankton: in an area with drifting plankton particles (most likely underwater or murky water; the area is not known yet), at 60 FPS and with an unlocked frame rate. The area loads without a crash and the plankton drifts around the camera.
- [ ] GOW1 and GOW2 — reported problems from v0.1.4, each at 60 FPS and with an unlocked frame rate; answer which still show: hits that do not land or grapples that do not catch; enemies spawning inside walls and falling; flickering textures; missing or wrong impact effects; GOW1 shadows, far scenery and red orbs looking wrong; Kratos at low detail in GOW1's close-up menus in Pandora's Temple; ambient sound playing over the Oracle cutscene (GOW1, Athens); an ultrawide monitor; fullscreen on an 8K desktop stopping at start; vibration; Xbox button names in the moves list.
- [ ] Launcher, GOW1 and GOW2 — no console window: start `gamesel.exe` from Explorer, then each game from it, at 60 FPS. No console window appears at any point, and `gamesel.log`, `gow1.log` and `gow2.log` hold their usual lines, each `[disc]` line once.
- [ ] Launcher, GOW1 and GOW2 — window title: start `gamesel.exe`, then each game from it, in a window (Alt+Enter). Each title bar reads "God of War Collection PC".
- [ ] GOW2 — HUD and footsteps: in Rhodes, take hits, use magic and build or drain rage at 60 FPS and with an unlocked frame rate. The health, magic, rage and orb meters hide when quiet and reappear on change, context prompts appear near interactive objects, and footsteps and step effects play normally when meters update.
- [ ] GOW2 — Save screen: open a save altar in Rhodes and save a slot at 60 FPS and with an unlocked frame rate. The save screen opens, saves cleanly and reloads without corrupting game state.
- [ ] GOW2 — Grapple points: reach a grapple point (such as the swing points in Rhodes) at 60 FPS and with an unlocked frame rate. The R1 prompt appears in range, Kratos latches on and swings reliably, and active and inactive grapple points switch cleanly.
- [ ] GOW2 — Earth rain and rock attack: trigger an earth rain or rock attack sequence at 60 FPS and with an unlocked frame rate. Falling rocks and earth effects spawn, animate and finish without crashes or visual glitches.
- [ ] GOW2 — Concussion: trigger a concussion camera shake (such as a heavy Colossus impact in Rhodes) at 60 FPS and with an unlocked frame rate. The shake starts, decays and settles cleanly.
- [ ] GOW1 and GOW2 — Model and asset loading: start a new game and load into the first playable area of each game at 60 FPS and with an unlocked frame rate. Characters, weapons and world models load cleanly with no missing placeholders or crashes on exit.
- [ ] GOW1 and GOW2 — Enemy combat moves and magic triggers: fight enemies in the opening ship battle (GOW1) and in Rhodes (GOW2), using combos and magic triggers at 60 FPS and with an unlocked frame rate. Enemy move selection behaves normally for the chosen difficulty, magic triggers activate and release cleanly, and GOW2 hits no missing link stub or crash.

## Hypotheses to confirm

- GOW1: impact effects, orbs and spray particles are drawn with the shared 4x4 texture instead of their own soft sprite, which gives the hard discs, octagon rings and white diamonds of upstream issues 29 and 41. Evidence: a draw log in the first ship fight (a new game, Mortal) has particle draws binding the texture at `29440000` (format 0x85, 4x4, remap aae4) while their vertices carry texture coordinates 0..0.5; every texture in that frame is format 0x85 with the default remap, so the format and remap translation are ruled out, and the renderer draws every triangle smooth, so the shade model is ruled out too. Not known yet: whether the PS3 binds that texture to the same draws. Next: `GOWC_CAPTURE` on that frame to tie each draw to what it puts on screen, then the code that picks its texture.

## User decisions

- [ ] DualSense vibration: it needs an output report Sony does not document, which CLAUDE.md does not allow; [M2](docs/plans/controls.md) supports the DualSense without it. Decide whether to make an exception. Open since 2026-12-11.
- [ ] The docs from v0.1.4 (README, architecture, decompilation guide, game copy, the surveys): rewrite them to the CLAUDE.md doc rules in one milestone, or only as their lines are touched (the default). Open since 2026-12-11.
- [ ] Automated tests for PC code with no PS3 counterpart (settings, the updater's version compare and download checks, finding the game copy); the project has none. Open since 2026-12-11.
- [ ] A C++ formatter and linter (clang-format, clang-tidy) and warnings as errors, as the counterpart of usagebar's `cargo clippy -- -D warnings`. Open since 2026-12-11.
- [ ] Licence: the repo has none, nor had the code at v0.1.4, so the code is not under an open licence. Decide before the first release whether to publish builds and under what terms. Open since 2026-12-11.

