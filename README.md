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

- Your own copy of the game with update **1.1.4**. The companion won't load on other versions
- One of these emulators:
  - **Eden Duo** 1.3.2 or newer
  - **Peanuts Native** 0.2.3 with build kit 1.3.0. The kit's authors mark 1.1.4 as experimental

## Install

Back up your save first. Then download the `.dsmod.zip` from the [Releases page](https://github.com/Dramastuntz/belmonts-curse-companion/releases). Don't rename or unzip it.

### Eden Duo

1. Update the game to 1.1.4.
2. Long-press the game, open **Add-ons** and tap **Install**.
3. Under **Content type**, choose **Dual screen mods**, tap **OK**, then select the zip.
4. Launch the game and load your save. The companion appears once gameplay starts.

### Peanuts Native

1. Go to **Settings > App > Build kits** and update to kit 1.3.0.
2. Rebuild the game with update 1.1.4.
3. Close the game, then go to **Companions > Import a file** and select the zip.
4. Launch the game and load your save.

The art may take a few seconds to appear the first time.

If you have the older 1.1.0 companion installed, this one uses the same title ID, so keep only one of them active.

## Known limits

- Confirmed running in Eden Duo and Peanuts Native on an AYN Thor. Other devices are untested.
- Pins and gear changes use the game's own functions and are saved with your game, so treat them as experimental.
- Relics that cap your usable health or mana may not be reflected in the numbers.

## Building

On an arm64 Linux machine with GCC 11, run `bash android/arm.sh`. It writes `a/0100BA4026E94000.so`. Packaging is described in `packages/BelmontsCurse/dualscreen/README.md`.

## Credits

- Based on the 1.1.0 companion in [igawa6/eden-duo-companions](https://github.com/igawa6/eden-duo-companions), contributor gymgooner123
- Ported to 1.1.4 and redesigned with help from Claude
- Castlevania: Belmont's Curse is by Konami. This is an unofficial fan project, not affiliated with or endorsed by Konami

No game files are included. License: GPL-3.0-or-later.
