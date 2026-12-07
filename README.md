# ONE360 — Xbox 360 Dashboard Concept

**Target:** Xbox 360 RGH/JTAG  
**SDK:** [xenosworks/xsdk](https://github.com/xenosworks/xsdk)  
**Milestone in this archive:** 001 — native XEX boot/display foundation  
**Target output:** `one360.xex`  
**Initial display mode:** 720p (1280×720)

ONE360 is an original dashboard-style homebrew project inspired by the visual language in the supplied Xbox One Metro screenshot. It is not an official Microsoft dashboard and is not affiliated with Microsoft.

## Visual direction

- Near-black background.
- Metro-inspired square and rectangular tiles.
- Green accent tiles with white pictograms and labels.
- Large game-cover tiles in the left content group.
- A white focus border around the selected tile.
- Two main groups: **Pins** and **System**.
- Controller-first navigation; no mouse or keyboard assumed on-console.

The screenshot is the design reference. The supplied `Metrodash-1.0.zip` was inspected as a technical reference: it contains a prebuilt `Metrodash.xex`, optional plugin XEX files, fonts, sounds and a title-name list, but not the dashboard source tree needed to transform that application into ONE360. Therefore this project does **not** rename or redistribute those binaries.

## What is included now

Milestone 001 is a clean xsdk-native project foundation:
- CMake project named `one360`.
- Native entry point using xsdk's documented GPU/display/present APIs.
- 720p display initialization and a dark Metro-style background clear.
- Back button exit path and runtime logging.
- GitHub Actions workflow to build against the public xsdk repository.
- A layout reference SVG and milestone roadmap.

**Important:** this is not yet a complete dashboard. The interactive tile renderer, artwork loader, settings pages, game library scanning and launch flow are later milestones. No ready-made `.xex` is included because it must be compiled with the xsdk toolchain.

## Build in GitHub Codespaces

Open the repository in a Linux Codespace terminal, then run:

```bash
sudo apt update
sudo apt install -y build-essential bison flex texinfo libgmp-dev libmpfr-dev libmpc-dev curl xz-utils patch python3 cmake ninja-build git

git clone https://github.com/xenosworks/xsdk.git ~/xsdk
cd ~/xsdk
PREFIX="$HOME/xsdk-gcc" WORK="$HOME/xsdk-gcc-work" JOBS="$(nproc)" tools/toolchain/build.sh
make -j"$(nproc)"

cd /workspaces/ONE360-Xbox360
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$HOME/xsdk/cmake/xsdk.cmake" \
  -DXSDK_TOOLCHAIN="$HOME/xsdk-gcc" \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

Expected output: `build/one360.xex`.

The xsdk toolchain build is substantial and can take time and disk space. The xsdk getting-started guide currently specifies Linux/WSL, CMake 3.25+, Python 3.11+, and a Linux build environment. A phone-only Codespace may have resource limits.

## Test

1. Confirm your RGH/JTAG console is configured to launch unsigned homebrew XEX titles.
2. Copy `build/one360.xex` to a folder on the console using your usual trusted local transfer method.
3. Launch it from your existing homebrew dashboard.
4. If it exits or fails, retrieve `one360.log` from beside the XEX and share the log text.

Do not replace your current dashboard or boot configuration for this first test. Run ONE360 as a normal homebrew title first.

## Roadmap

- **001 — Boot foundation:** 720p present loop, logging, safe exit. (This archive)
- **002 — Metro tile renderer:** scalable tile grid, focus outline, labels and icons.
- **003 — Controller navigation:** D-pad/stick movement, A select, B back, bumpers for groups.
- **004 — Pins and game library:** cover placeholders, title metadata and local artwork.
- **005 — System pages:** storage, network, display and about screens (read-only first).
- **006 — Launch integration:** launch selected homebrew/game XEX with safe return behavior.
- **007 — Polish:** sound cues, transitions, caching, performance and hardware testing.

## Source and licensing notes

ONE360 files in this archive are original project scaffolding. xsdk is a separate dependency under its own license; clone it from its official repository and follow its license and third-party notices. The supplied MetroDash archive has its own licenses and third-party components; its compiled XEX files are not included here.
