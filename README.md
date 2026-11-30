# LibreSprite (aldan9610 fork)

[![Linux packages](https://github.com/aldan9610/LibreSprite/actions/workflows/ubuntu2204.yml/badge.svg)](https://github.com/aldan9610/LibreSprite/actions/workflows/ubuntu2204.yml) [![RPM + AppImage](https://github.com/aldan9610/LibreSprite/actions/workflows/linux-packages.yml/badge.svg)](https://github.com/aldan9610/LibreSprite/actions/workflows/linux-packages.yml) [![Windows x64](https://github.com/aldan9610/LibreSprite/actions/workflows/windows.yml/badge.svg?branch=master)](https://github.com/aldan9610/LibreSprite/actions/workflows/windows.yml) [![MacOS](https://github.com/aldan9610/LibreSprite/actions/workflows/cmakeMacOs.yml/badge.svg)](https://github.com/aldan9610/LibreSprite/actions/workflows/cmakeMacOs.yml)

LibreSprite is a free and open source program for creating and animating your
sprites and pixel art. This repository is an enhanced fork of
[LibreSprite/LibreSprite](https://github.com/LibreSprite/LibreSprite) — itself
a fork of the last GPL-2.0 version of Aseprite — with additional features and
first-class release packaging.

## What this fork adds

All additions are implemented from scratch for this fork (clean-room, based on
publicly observable behavior only — no proprietary Aseprite code is used or
referenced).

| Feature | Type | Description |
|---------|------|-------------|
| **Palette Ramp** | Editor | Select two or more palette entries in the color bar, right-click → *Create Ramp*: the whole selected range is filled with a linear interpolation between the first and last selected colors. Full undo/redo support. |
| **`Palette.ramp(i1, i2)`** | Scripting API | Same ramp algorithm exposed to JavaScript scripts: `sprite.palette.ramp(2, 9)` fills entries 2–9 with the interpolated gradient. |
| **Midnight skin** | UI | A deeper-black variant of the default *Neutral Dark* skin, generated with `scripts/make_midnight_skin.py`. Available in *Edit → Preferences → Theme*. |
| **RPM package** | Packaging | Every tagged release ships a `.rpm` built from the same Ubuntu 22.04 artifact (via `alien`). |
| **AppImage** | Packaging | Every tagged release ships a portable `LibreSprite-<tag>-linux-x86_64.AppImage` (bundles its own libraries, runs on any glibc ≥ 2.35 distro). |
| **Ubuntu 22.04 `.deb`** | Packaging | `libresprite-<version>-ubuntu22.04-amd64.deb` targeting jammy (glibc 2.35), with proper desktop integration (menu entry + icon). |

### Roadmap (larger features under design)

These are known feature gaps versus modern Aseprite. Because Aseprite's
current code is proprietary, they must be designed and implemented from
scratch by observing behavior only, which takes time:

* Tilemaps / tilesets engine
* Slices (export regions)
* Skew / perspective transformation of selections
* Reference layers

## Download

Grab the [latest release](https://github.com/aldan9610/LibreSprite/releases/latest):

| Platform | Artifact |
|----------|----------|
| Ubuntu 22.04+ / Debian 12+ | `libresprite-*-ubuntu22.04-amd64.deb` |
| Fedora / openSUSE / RHEL | `libresprite-*.rpm` |
| Any Linux (portable) | `LibreSprite-*-linux-x86_64.AppImage` |
| Windows 10/11 x64 | `libresprite-*-windows-x86_64.zip` / `-installer.exe` |
| macOS | `libresprite-*-macos-*.dmg` |

## Building from source

See [INSTALL.md](INSTALL.md) for the complete guide. Quick Linux version:

```bash
git clone --recursive https://github.com/aldan9610/LibreSprite
cd LibreSprite
mkdir build && cd build
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..
ninja libresprite
```

The binary and its `data/` folder end up in `build/bin/`.

### Regenerating the Midnight skin

The Midnight skin is derived from the default skin:

```bash
pip3 install pillow
python3 scripts/make_midnight_skin.py
```

## History and licensing

LibreSprite originated as a fork of [Aseprite](https://www.aseprite.org),
developed by [David Capello](https://github.com/dacap). Aseprite was
distributed under the GNU GPL version 2 until August 26th, 2016, when it moved
to a proprietary license. LibreSprite was created from the
[last GPL commit](https://github.com/aseprite/aseprite/commit/03be4aa23db465219962f4c62410f628e7392545).

This fork is distributed under the [GNU GPL version 2](LICENSE.txt). All
fork-specific features were written from scratch by observing the behavior of
existing software only; no proprietary Aseprite source code was consulted,
copied, or referenced.

## Credits

An enormous thank-you to the original Aseprite developers and the LibreSprite
community — see [CONTRIBUTORS.md](CONTRIBUTORS.md).
