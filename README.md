# Static Crosshair (ASI)

Simple `.asi` plugin that keeps the weapon crosshair static in **GTA San Andreas 1.0 US** especially for **SA-MP 0.3DL** to play on servers that restrict the use of MoonLoader and SAMPFUNCS.

Ported from `StaticCrosshair.lua` 1.0.0 by **Musaigen**. Patches `gta_sa.exe` directly without modifying `samp.dll`.

## Requirements
- GTA San Andreas **1.0 US** (`gta_sa.exe`)
- An **ASI Loader**

## Installation
1. Download `StaticCrosshair.asi` and `StaticCrosshair.ini` from the **Releases** page on the right.
2. Copy the files into your GTA San Andreas root directory (next to `gta_sa.exe`) or make a new folder inside Modloader `(D:\San Andreas Multiplayer\modloader\_ASIs\Static Crosshair\(here)`.

## Configuration

```ini
[settings]
use_same_radius_for_all_weapons=0
```

- `0` (default): Keeps each weapon's individual crosshair size static.
- `1`: Uses the same static crosshair radius for all weapons.

## Building from Source
Compile `StaticCrosshair.cpp` as a 32-bit Windows DLL (renamed to `.asi`) using MinGW-w64 (32-bit GCC) or MSVC (x86).

## Credits
- **Musaigen** — Original `StaticCrosshair.lua` (1.0.0)
