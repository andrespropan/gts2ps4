# GTS2 for PS4 — Port status

## Current status
This repository is the workspace for investigating and developing a native PS4 port of Grand Truck Simulator 2.

No playable PS4 build, EBOOT.BIN, SELF, GP4, or PKG is currently available.

## Verified groundwork
- The Android XAPK archive was validated and its contents were inventoried.
- A preliminary C++ vehicle-simulation core and host-side test were developed outside this repository.
- The current simulation core is not a port of the original Unity/IL2CPP game.

## Major work still required
- Obtain or recreate the required game logic and assets legally.
- Build a native PS4 application and rendering pipeline.
- Implement vehicle physics, input, audio, menus, and world loading.
- Build and test an Orbis executable, then package and validate a PKG.

## Important limitation
An Android APK/XAPK cannot be converted directly into a native PS4 PKG. A successful host-side C++ test does not establish PS4 compatibility or a playable game.
