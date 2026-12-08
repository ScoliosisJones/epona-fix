# Epona Free Camera Fix

A small Dusklight native mod that works around [TwilitRealm/dusklight#2710](https://github.com/TwilitRealm/dusklight/issues/2710):
with **Free Camera** enabled, right-stick camera rotation was much faster while riding Epona, because the original
horseback camera and the Free Camera both applied the same stick input.

This mod hides the C-stick from the horseback camera while Free Camera is controlling the view, so only Free Camera
handles manual rotation. Automatic horseback camera follow is unchanged.

**This is a temporary workaround.** The proper fix belongs in `src/d/d_camera.cpp` in Dusklight itself.

## Known limitation

Free Camera only takes over after the stick has moved, so the first stick push after enabling Free Camera can still be
applied once by the horseback camera.

## Build

Requires a Dusklight source checkout. Point `DUSK_DIR` at it (defaults to `../dusklight`):

```bash
cmake -S . -B build -DDUSK_DIR=/path/to/dusklight
cmake --build build
```

This produces `build/mods/epona_fix.dusk`.

## Install

Copy `epona_fix.dusk` into the Dusklight user mods folder:

- Windows: `%APPDATA%\TwilitRealm\Dusklight\mods`
- Linux: `~/.local/share/TwilitRealm/Dusklight/mods`
- macOS: `~/Library/Application Support/TwilitRealm/Dusklight/mods`

Enable Free Camera in the game settings, then ride Epona and compare the right-stick speed on and off horseback.
