# Super Meat Boy Ultrawide

**True 21:9 for Super Meat Boy on PC (Steam).** More scenery on the left and right, same height, no stretching, no cropping.

[![Latest release](https://img.shields.io/github/v/release/anthogoz/super-meat-boy-ultrawide?label=download&color=c0392b)](https://github.com/anthogoz/super-meat-boy-ultrawide/releases/latest)
![Game version](https://img.shields.io/badge/game-Steam%201.2.5-1b2838)
![Resolutions](https://img.shields.io/badge/resolutions-2560x1080%20%7C%203440x1440-2ea043)

![Level 1-1 in 3440x1440 with the mod](docs/images/hero.jpg)

## Before and after

The game lists ultrawide resolutions in its menu, but the levels are black when you pick one. This mod fixes that.

![The original game in 16:9, the original game in 21:9 with a black level, and the game with the mod in 21:9](docs/images/comparison.jpg)

## Features

- **Wider view, not a zoom.** You keep the full height of the picture and gain about a third more width.
- **Ground extended to the screen edges.** Many levels were drawn for 16:9 and stop short of an ultrawide screen. The mod can carry the ground on to the edges, and the installer asks you whether you want it.
- **Interface kept in proportion.** Pause bars, level names and loading screens reach the screen edges, and text is never stretched.
- **Same gameplay.** Only the display changes. Physics, controls and timers stay the same.
- **Safe to try.** Nothing is written to `SuperMeatBoy.exe`, the level files or your saves. Removing two files brings the original game back.

Menus, the map and the cutscenes are 16:9 drawings, so they stay in 16:9 with black side bars.

## Transparency

This mod is vibecoded. I said what I wanted and looked at the results on my screen, but Claude (an AI) wrote the code and ran most of the tests. If you'd rather not run AI-written code, that's fair. All the source is here if you want to read it or [build it yourself](#build-it-yourself), and [what was and wasn't tested](#compatibility-and-limits) is listed below.

## Install

1. Download **`SMB-Ultrawide.zip`** from the [latest release](https://github.com/anthogoz/super-meat-boy-ultrawide/releases/latest).
2. In Steam, right-click the game, then **Manage > Browse local files**. Extract the zip there, so that the `SMB-Ultrawide` folder sits next to `SuperMeatBoy.exe`.
3. Close the game and double-click **`Install.bat`** in that folder. Answer the question about the levels.
4. Start the game, open **HELP & OPTIONS > SETTINGS > VIDEO** and choose **3440x1440** or **2560x1080**.

The installer checks the version of the game, keeps a copy of the exe in `SMB-Ultrawide\backup`, and stops without changing anything if the version is not the right one or if another mod already uses `dinput8.dll`.

> [!NOTE]
> The files are not signed, so Windows or your antivirus may show a warning. The complete source code is in this repository, and you can [build the DLL yourself](#build-it-yourself).

## Choose how the levels look

![Levels 1-3 and 5-6 with the ground as it was made, and with the ground extended to the edges](docs/images/level-option.jpg)

The installer asks this question. To change your mind, run `Install.bat` again, or edit `smbwide.ini` in the game folder and restart the game:

| Setting | Effect |
| --- | --- |
| `ExtendTerrain=1` | Extends the ground to the screen edges (recommended) |
| `ExtendTerrain=0` | Keeps the levels exactly as they were made |
| `LevelBars=1` | Puts black bars past the edge of the levels, and turns `ExtendTerrain` off |

The extension is drawn outside the playable area. It does not touch the level files or the collisions. [LEVELS.txt](mod/LEVELS.txt) lists the 143 levels that it affects.

## Screenshots

All taken at 3440x1440 with the mod.

| | |
| --- | --- |
| ![Level 1-18](docs/images/forest.jpg) | ![Level 2-10](docs/images/hospital.jpg) |
| ![Level 3-20](docs/images/salt-factory.jpg) | ![Level 4-7](docs/images/hell.jpg) |
| ![Level 5-13](docs/images/rapture.jpg) | ![Level 1-18, dark world](docs/images/forest-dark.jpg) |
| ![Level 5-6, dark world](docs/images/rapture-dark.jpg) | ![Pause menu](docs/images/pause.jpg) |

## Uninstall

1. In the game, go back to a 16:9 resolution first, for example 1920x1080.
2. Close the game and double-click **`Uninstall.bat`**.

If you uninstalled first and the levels are black, run `Install.bat` again, choose a 16:9 resolution in the game, then uninstall.

## Compatibility and limits

- Works only with the Windows Steam version **1.2.5** (SHA-256 of the exe starts with `E5C6CCF8`). With any other exe, the installer refuses and the mod turns itself off.
- In 16:9, 16:10 and 4:3, the mod changes nothing.
- You see a little further to the sides, so a few saws or traps show up slightly earlier than in 16:9.
- In 88 levels, the ground already ends inside the original 16:9 picture. The mod leaves those as they are.
- The lava in 4-6 and 4-7, among others, still stops before the screen edge.

**What was tested**

- The start view of 322 levels in 21:9: no black screen, no broken picture.
- About five seconds of play in six levels, with the same key presses with and without the mod: player position and timer identical, bit for bit.
- Five screens in 16:9: identical to the original game.
- Four levels timed at 3440x1440: extending the ground costs at most 0.4 ms per frame on the test PC.

**What was not tested**

- Full playthroughs, warp zones, the level editor, gamepads and the "Teh Internets" levels.
- Wider formats such as 32:9.

Found a problem? [Open an issue](https://github.com/anthogoz/super-meat-boy-ultrawide/issues) with the level name, your resolution and a screenshot.

## How it works

The mod is a small `dinput8.dll` placed next to the game. Windows loads it instead of its own copy, and it passes every DirectInput call on to the real one. At startup it checks that the code in memory is exactly the version it knows, then:

- replaces the fixed 16:9 ratio with the ratio of your screen in the camera and visibility code;
- widens the full-width interface strips and adds side bars to the screens that only exist in 16:9;
- redraws the outermost ground tiles past the edge of the level, clipped to the empty area, and keeps the game's lighting off them.

Everything happens in memory while the game runs. If a single check fails, nothing is patched.

## Build it yourself

You need the Visual Studio 2019 Build Tools with the C++ x86 compiler. Run [`src/build.bat`](src/build.bat): the DLL is written to `src/out`. Builds are reproducible, so the same compiler version gives the same file as the release.

| Path | Content |
| --- | --- |
| [`src/smbwide.c`](src/smbwide.c) | The mod |
| [`src/proxy.c`](src/proxy.c) | The `dinput8.dll` stand-in |
| [`mod/`](mod) | Installer, settings and text files shipped in the zip |

## License

The code of the mod is released under the [MIT license](LICENSE): you can reuse and change it, as long as you keep the copyright notice. The license does not cover the game or the artwork visible in the screenshots.

## Legal

Unofficial fan project, not affiliated with or endorsed by Team Meat. Super Meat Boy and the pictures shown in the screenshots belong to their owners. No game file is included: you need your own copy of the game.
