# Castlevania: Belmont's Curse companion for Peanuts Native

A second-screen companion for **Castlevania: Belmont's Curse** on dual-screen Android handhelds such as the AYN Thor.

![Map page](screenshots/map.png)
![Equipment page](screenshots/equipment.png)

*Preview images use sample stats.*

## What it shows

- **Map:** the game's own map art, with unexplored areas hidden, your position, landmarks and current objective
- **Vitals:** live health and mana, healing flasks, level, XP and rooms explored. The panel glows red at 25% health or less
- **Equipment:** your arcana, weapon and relics, plus attack and defense
- **Touch controls (experimental):** change gear, and place or remove map pins

## Requirements

- Peanuts Native or Eden Duo
- Your own copy of the game with update **1.1.4**. Other versions will not load it
- Build kit 1.3.0 (Settings > App > Build kits). Its authors mark 1.1.4 as experimental (Peanut Native)

## Install

1. Back up your save.
2. Download the `.dsmod.zip` from the **Releases** page. Don't rename or unzip it.
3. Update the build kit and rebuild the game with update 1.1.4.
4. Close the game, then go to Companions > Import a file and pick the zip.

## Known limits

- Confirmed running on an AYN Thor. Other devices are untested.
- Pins and gear changes use the game's own functions and are saved with your game, so treat them as experimental.
- Relics that cap your usable health or mana may not be reflected in the numbers.

## Building

On an arm64 Linux machine with GCC 11, run `bash android/arm.sh`. It writes `a/0100BA4026E94000.so`. Packaging is described in `packages/BelmontsCurse/dualscreen/README.md`.

## Credits

- Based on the 1.1.0 companion in [igawa6/eden-duo-companions](https://github.com/igawa6/eden-duo-companions), contributor gymgooner123
- Ported to 1.1.4 and redesigned with help from Claude
- Castlevania: Belmont's Curse is by Konami. This is an unofficial fan project, not affiliated with or endorsed by Konami

No game files are included. License: GPL-3.0-or-later.
