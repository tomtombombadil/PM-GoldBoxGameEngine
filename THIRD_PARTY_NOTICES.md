# Third-party notices

## The engine (the `cyd/` submodule)
- **CYD Gold Box Game Engine**, (c) 2026 tomtombombadil, MIT License -
  https://github.com/tomtombombadil/CYD-GoldBoxGameEngine. The games' logic
  (`cyd/src/engine`, `cyd/src/game`) is built into this port unchanged. Its
  own notices: `cyd/THIRD_PARTY_NOTICES.md`. Of the third-party code it
  includes, this port's binary contains:
  - **TJpgDec R0.03** (Tiny JPEG Decompressor), (C) ChaN 2021,
    http://elm-chan.org/fsw/tjpgd/ - "No restriction on use. You can use,
    modify and redistribute it for personal, non-profit or commercial
    products UNDER YOUR RESPONSIBILITY. Redistributions of source code must
    retain the above copyright notice."
  - **ymfm** (Yamaha FM sound cores), Copyright (c) 2021 Aaron Giles, BSD
    3-Clause License (its text: `licenses/LICENSE.ymfm.txt` in the
    package), https://github.com/aaronsgiles/ymfm - the AdLib chip the
    games' music is rendered with, on the device.
  - **QR Code generator library (C)**, Copyright (c) Project Nayuki, MIT
    License, https://www.nayuki.io/page/qr-code-generator-library.

## The front end's own copies (`src/third_party/`, the music packs - v0.46.0)
- **dr_mp3** v0.7.4 and **dr_wav** v0.14.6 (2026-10-31), David Reid,
  https://github.com/mackron/dr_libs - public domain or MIT No Attribution
  (their texts at each file's end); unchanged. MP3 and WAV decoding for
  the player's Gold Box Companion music.
- **stb_vorbis** v1.22 (nothings/stb, 2026-10-31's), Sean Barrett,
  https://github.com/nothings/stb - public domain or MIT (its text at the
  file's end); unchanged. OGG Vorbis decoding for the same.

## From Tom's own projects (MIT)
- **Pocket Curator** (tomtombombadil/PocketCurator): the one-file
  installer, the staged self-update (download, verify, READY flag, applied
  by the launch script) and the launch script's line-end self-heal follow
  its design; `port/GoldBox.Installer.sh` is adapted from its installer.

## Libraries (linked, not copied)
- **SDL2** - zlib license, https://www.libsdl.org. Linked dynamically: the
  handheld's own SDL2 is used.
- **libstdc++ / libgcc** (GCC Runtime Library Exception) - linked statically.

## Used on the handheld (not part of this repo or its package)
- **PortMaster** and its **gptokeyb** - the launch script uses them as every
  port does (https://portmaster.games).

## Used for reference only (nothing copied)
- PortMaster's packaging guide and example launch script
  (https://portmaster.games/packaging.html) - the launch script follows
  its required steps.

## Game data
None. The player supplies their own original game files in the port's
`games/` folder.
