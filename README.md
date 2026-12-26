# GoldenEye 007 for 3DS

> **Version 1.0.** Plays on a New 2DS / New 3DS, with aiming on the touch screen, sound, quick saves and a choice of screen size.

The N64 game, recompiled to run directly on the New 3DS. It is not an emulator.

![cover](images/cover.png)

![screenshots](images/screenshots.png)

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 1.0 (.zip)](downloads/GoldenEye-3DS-v1.0.zip), also under [Releases](../../releases): `.cia` for FBI and `.3dsx` for the Homebrew Launcher.

**No ROM is included.** You need your own copy: GoldenEye 007 (USA), 12 MB, `.z64`, `.v64` or `.n64`; the `.z64` has sha1 `abe01e4aeb033b6c0836819f549c791b26cfde83`.

## Install

Your New 3DS, New 3DS XL or New 2DS XL needs custom firmware (Luma3DS).
1. Unzip the download and copy the `3ds` folder to the root of your SD card.
2. Put your ROM (any file name) in `/3ds/GoldenEye007/`.
3. Install `GoldenEye3DS.cia` with FBI, or start `GoldenEye3DS.3dsx` from the Homebrew Launcher.

## Controls

| 3DS | Game |
|---|---|
| Touch screen | Slide to aim (menus: slide to move the pointer, tap to choose) |
| Circle Pad | Move |
| C-Stick | Look |
| L, R or ZR | Fire |
| ZL | Aim |
| A or D-Pad up | Use, open doors |
| Y | Reload |
| X or D-Pad right | Next weapon |
| B or D-Pad left | Previous weapon |
| D-Pad down | Crouch, press again to stand |
| START | Watch / pause |

The red sight shows where you aim.

## Bottom screen

- **Save / Load:** quick saves in slots. A quick save from another version does not load.
- **Screen size:** *4:3* is the original shape, *Full* fills the whole top screen. The choice is remembered.
- **Options:** touch aim speed, look up/down direction, and the rest.

The game's own saves carry over between versions.

## Good to know

- An earlier test version was played on a real New 2DS. In an emulator, all 20 missions start and run; they have not all been played to the end.
- The tank, multiplayer and the ending are not tested.
- Sound needs `dspfirm.cdc` on the SD card, as for other homebrew.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version, `/3ds/GoldenEye007/log.txt` and a photo of the screen.

## Build it yourself

See [source/BUILD.txt](source/BUILD.txt). It needs your own ROM. Code made from the ROM is not in this repository.

## Files in the download

| File | Size | SHA-256 |
|---|---|---|
| `GoldenEye3DS.cia` | 3,448,256 bytes | `9c0e69b8ac7e1cbd1ad14bbf0d763ddc3599a170f95137897141997655765423` |
| `3ds/GoldenEye007/GoldenEye3DS.3dsx` | 5,755,676 bytes | `48c3e4b54d9c32a6483918f449a9e74d056c48375c78dadc8b5ac625aee5a981` |

## More 3DS ports

- [Beetle Adventure Racing! (N64)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds)
- [Ogre Battle 64: Person of Lordly Caliber (N64)](https://github.com/MercuryUwU/ogre-battle-64-3ds)
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- [Hybrid Heaven (N64)](https://github.com/MercuryUwU/hybrid-heaven-3ds)
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- [007 The World Is Not Enough (N64)](https://github.com/MercuryUwU/007-the-world-is-not-enough-3ds)
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- **GoldenEye 007 (N64)** ⬅ this repo
- [Harvest Moon 64 (N64)](https://github.com/MercuryUwU/harvest-moon-64-3ds)
- [40 Winks (N64)](https://github.com/MercuryUwU/40-winks-3ds)
- [AeroGauge (N64)](https://github.com/MercuryUwU/aerogauge-3ds)
- [The New Tetris (N64)](https://github.com/MercuryUwU/the-new-tetris-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- Original game: Rare, published by Nintendo
- [N64Recomp](https://github.com/N64Recomp/N64Recomp) (MIT) and [N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) (GPL-3.0) by Wiseguy and contributors
- [rt64-3ds](https://github.com/oneup03/rt64-3ds) by oneup03 (MIT), based on [RT64](https://github.com/rt64/rt64)
- Sound code from [mupen64plus-rsp-hle](https://github.com/mupen64plus/mupen64plus-rsp-hle) (GPL-2.0 or later); its source is in `source/patches/rt64-3ds/0005-*.patch`
- OpenDSP, [devkitPro](https://github.com/devkitPro), libctru and citro3d
- Icon and banner: the game's cover art and title logo, which belong to the game's owners

License: GPL-3.0 (see LICENSE). Other licenses are in [licenses](licenses).

GoldenEye 007, James Bond and 007 are trademarks of their owners. This is a free fan project, not made, approved or supported by the game's publishers. Please don't ask for ROMs or share them.
