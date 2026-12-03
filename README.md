# WinterCore 0.1 — bootstrap and automated x86 build

Target: GTA San Andreas 1.0 US, SA-MP 0.3.7 R3, original RenderWare/D3D9.

## Important status

This package is a **development bootstrap**, not a playable winter mod yet. It creates a 32-bit ASI module, reads `WinterCore.ini`, and writes `WinterCore.log`. It does not currently render snow, change the timecycle, or create footprints/tracks. Do not mistake a successful compile for completed in-game features.

## Build without installing Visual Studio locally (recommended)

The repository includes a GitHub Actions workflow that builds on a hosted Windows runner:

1. Create a GitHub repository and upload the contents of this folder to its root.
2. Open the repository's **Actions** tab.
3. Select **Build WinterCore (Windows x86)**.
4. Click **Run workflow**.
5. When the run completes, open it and download the `WinterCore-test-package` artifact.
6. Extract the ZIP. It contains `WinterCore.asi`, `WinterCore.ini`, and `README.txt`.

The artifact is a 32-bit bootstrap package only. It is not yet a functional snow renderer.

## Local build (optional)

Requires CMake and a Windows C++ compiler with the x86 MSVC toolchain. VS Code alone is an editor and does not include that compiler.

Run `scripts\\build-x86.bat` from a Developer Command Prompt where CMake and MSVC are available. The output is `build\\Release\\WinterCore.asi`.

## Installation for bootstrap diagnostics only

1. Back up the GTA SA folder.
2. Copy `WinterCore.asi` beside `gta_sa.exe`.
3. Copy `WinterCore.ini` beside `WinterCore.asi`.
4. Launch GTA SA / SA-MP and then inspect `WinterCore.log` beside the ASI.
5. If the game crashes, remove `WinterCore.asi` and send the log.

## Current functionality

- x86 ASI/DLL project configuration.
- Deferred bootstrap from `DllMain`.
- INI parsing for planned snow, tracks, timecycle and performance settings.
- UTF-8 log output.
- Reference HLSL surface shader (not yet connected to the game renderer).

## Planned implementation

1. Validate D3D9 device discovery and lost/reset handling.
2. Implement Blue Winter timecycle and camera-relative snowfall.
3. Implement deformation/accumulation render targets and gradual refill.
4. Collect grounded ped contacts and vehicle wheel contacts.
5. Integrate surface coverage with RenderWare materials and conservative custom-model fallback.
6. Add F11 settings menu and test performance / SA-MP stability.

## Compatibility notes

Visual snow deformation is not a change to GTA's collision mesh. Arbitrary custom DFF materials cannot be guaranteed to expose consistent metadata; unknown materials need conservative handling to avoid snow on glass, neon, interiors, and transparent surfaces.
