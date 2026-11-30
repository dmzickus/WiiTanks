# WiiTanks

A top-down tank game in C++ with [raylib](https://www.raylib.com/), inspired by *Tanks!* from Wii Play.

**Status:** early prototype from spring 2026. Built with my roommates Gabe ([@gabehusol](https://github.com/gabehusol)) and Max.

## What's in it
- A player tank with separately drawn body and turret. WASD drives, the mouse aims.
- Projectiles fired with left click, managed by a projectile handler.
- A tile map with four block types: air, solid, breakable and pit.
- A crosshair cursor.

## Layout
| File | Purpose |
|---|---|
| `main.cpp` | Window setup and the game loop |
| `playerTank.*` | Movement, turret rotation, drawing |
| `projectiles.*`, `projectile_handler.*` | Projectile objects and their lifetime |
| `map.*`, `barrier.*` | Tile map and block types |
| `crossair.*`, `aim_angle.h` | Aiming |

## Build
Windows with Visual Studio 2022: open `WiiTanks.sln`. raylib 5.5 is restored through NuGet (`packages.config`). Build and run the x64 configuration.
