# Iter Vehemens ad Necem (IVAN)

IVAN is a graphical roguelike with permanent death, where every body part and
every material matters. Limbs can be severed, iron rusts, spilled liquids
soak whatever they land on, and light comes in many colors. The name is Latin
for "Violent Road to Death", which describes a typical game quite well.

![The starting village, New Attnam: the player and a puppy stand outside a mansion](docs/screenshot.png)

This repository continues IVAN 0.50, the last version in the
[original SourceForge project](https://sourceforge.net/projects/ivan/). Changes
so far include:

- wilderness areas you can enter anywhere on the world map, with their own
  terrain, wildlife and weather
- SDL 2 and SDL 3 support, next to SDL 1.2 and DOS
- widescreen (16:9) display
- a CMake build and automatic builds for Linux, macOS, Windows and DOS
- fixes for crashes, memory use and 64-bit saves

## Download

Get the newest build for your system from the
[latest release](https://github.com/szymor/ivan/releases/latest), unpack it, and
run the game from the unpacked folder:

| System | Run | Notes |
| --- | --- | --- |
| Linux (x86_64) | `./ivan` | |
| macOS 11 or newer | `./ivan` | Unsigned: allow it in System Settings > Privacy & Security on first launch |
| Windows (x86_64) | `ivan.exe` | |
| DOS | `IVAN.EXE` | Needs a VESA 2.0 compatible video card |

Each new build replaces the previous release. A new build may not load saves
from an older one, so keep your current copy until you finish your game.

## Build from source

You need CMake 3.20 or newer, a C++17 compiler and the SDL 3 development files.

```bash
git clone https://github.com/szymor/ivan.git
cd ivan
cmake --preset local
cmake --build --preset local
cmake --install build-local
./.local/bin/ivan
```

See [INSTALL](INSTALL) for SDL 1.2 and SDL 2, DOS, other build options and a
development build that runs without installing.

## How to play

You are sent from the village of New Attnam to deliver a letter to the distant
city of Attnam. Getting there alive is up to you.

| Key | Action |
| --- | --- |
| Arrow keys, Home, End, Page Up, Page Down | Move and attack, including diagonally |
| `>` | Go down, or enter an area from the world map |
| `<` | Go up |
| `,` | Pick up |
| `i` / `E` | Inventory / equipment |
| `C` | Chat |
| `S` | Save the game |
| `?` | List all commands |

Your save is deleted when you die. The [FAQ](FAQ.md) explains why, along with
attributes, gods, scoring and the wilderness.

## Contributing

Report bugs and suggest features in the
[issue tracker](https://github.com/szymor/ivan/issues). For a bug, describe what
happened and, if you can, how to reproduce it.

Pull requests are welcome. The C++ indentation style is defined in
[.customs.emacs](.customs.emacs). Contributors are credited in
[AUTHORS](AUTHORS).

## License

IVAN is free software under the GNU General Public License, version 2 or (at
your option) any later version. See [LICENSING](LICENSING) and
[COPYING](COPYING).

Copyright © 2001–2004 Timo Kiviluoto. [AUTHORS](AUTHORS) lists everyone who has
worked on the game.
