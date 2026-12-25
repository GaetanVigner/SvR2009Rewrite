<!-- title_readme:icon begin 951c402d -->
<img src="docs/icon.png" alt="WWE SmackDown vs. Raw 2009 icon" width="128" height="128" align="right"/>

<!-- title_readme:icon end -->
<!-- title_readme:header begin 8055609c -->
# WWE SmackDown vs. Raw 2009 (Xbox 360) — native PC recompilation (static recomp) on Any360

**WWE SmackDown vs. Raw 2009 on PC, as native code.** This is an Xbox 360 recompilation: the game's PowerPC executable is statically recompiled (a recomp, not an emulator) into a native PC port, then moved step by step onto [Any360](https://github.com/GaetanVigner/Any360), native Xbox 360 system calls and a Vulkan renderer, for Windows desktops, Linux and the Steam Deck. Unlike an Xbox 360 decompilation, the original game code runs from the first day. It starts from a recompilation of the game's executable with ReXGlue v0.10.0, built directly on Any360 from its first day: the eighth title the toolkit runs, and the oldest XDK build among them (2.0.7645).

<!-- title_readme:header end -->
<!-- title_readme:badges begin b3026dd8 -->
[![Latest release](https://img.shields.io/github/v/release/GaetanVigner/SvR2009Rewrite?label=release)](https://github.com/GaetanVigner/SvR2009Rewrite/releases/latest) [![Any360](https://img.shields.io/badge/Any360-0.1.865-blue)](https://github.com/GaetanVigner/Any360) ![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey) [![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3765-wwe-smackdown-vs-raw-2009/)

<!-- title_readme:badges end -->
<!-- title_readme:screenshots begin 8895b9f4 -->
## Screenshots

<p align="center">
<img src="docs/screenshots/entrance.jpg" width="32%" alt="WWE SmackDown vs. Raw 2009 Xbox 360 recompiled PC screenshot – a wrestler's entrance on the stage"/>
<img src="docs/screenshots/faceoff.jpg" width="32%" alt="WWE SmackDown vs. Raw 2009 Xbox 360 recompiled PC screenshot – a match in the ring"/>
<img src="docs/screenshots/ropes.jpg" width="32%" alt="WWE SmackDown vs. Raw 2009 Xbox 360 recompiled PC screenshot – a hold against the ropes"/>
</p>

Drawn by Any360's Vulkan renderer from our own runs of the recompiled game.

<!-- title_readme:screenshots end -->
<!-- title_readme:play begin b8f266bd -->
## Play it

1. Download the latest release: [https://github.com/GaetanVigner/SvR2009Rewrite/releases/latest](https://github.com/GaetanVigner/SvR2009Rewrite/releases/latest) (Windows x64; no game data in it).
2. Dump your own copy of the game (see below) next to the executable, in `game\`.
3. Launch it through [Any360Launcher](https://github.com/GaetanVigner/Any360Launcher), which finds your games, sets the options (resolution scale, frame rate, anti-aliasing, controls) and starts the port; or run the executable directly.

**No game data and no game binaries are here.** You need your own copy of the game (the USA/Europe disc, title 54510826); the recompiled C++ is generated on your machine from your disc's `default.xex`.

<!-- title_readme:play end -->
<!-- title_readme:benchmark begin df69cc7f -->
## Benchmark

Frame rate uncapped, the same route every launch (boot, menus and a one-on-one match by input replay, 170 s a launch, match periods only); AMD Ryzen 7 7800X3D (game on 8 logical processors), NVIDIA GeForce RTX 5070 Ti, Windows 11. Each column is one Any360 version, newest on the right; older columns are kept as measured. The lows are the frame rates of the 90th and 99th percentile frame times: the stutter an average hides.

| | Any360 0.1.726 (2026-12-13) |
|---|---:|
| Average FPS | **428.2** |
| Median FPS | **456.9** |
| 10% low FPS | **328.3** |
| 1% low FPS | **255.2** |
| CPU (% of one core) | **257%** |
| GPU busy | **44%** |
| Private memory | **2.6 GB** |
| Render resolution | **2560x1440 (2x)** |
| Launches | **6 (5 reached the match)** |
| Raw runs | [logs](docs/perf/2026-12-13-any360-0.1.726/README.md) |

- Any360 0.1.726: first measured column; every system call on any360::sys, the GPU on any360::gfx

<!-- title_readme:benchmark end -->
<!-- title_readme:progress begin 0d460403 -->
## Progress

<!-- title_readme:progress end -->
<!-- progress:begin -->
[![WWE SmackDown vs. Raw 2009: rewrite progress](docs/progress/progress.svg)](docs/progress/PROGRESS.md)

| | Where it stands |
|---|---|
| **System calls** | 255 of 267 on `any360::sys`, 11 more in Any360 but not bound yet (ReXGlue answers them), 1 stubs |
| **Graphics** | `any360::gfx`, a Vulkan renderer handling 285 of 286 Xbox 360 GPU features |
| **Host** | ReXGlue's loader, threads and window; Any360's own host is not started |
| **Game code** | 0 of 23,408 functions rewritten in C++ (0%) |

Updated 2026-12-25, built and tested with Any360 0.1.1391 (20f18942). Every system call, module and rewritten function: [PROGRESS.md](docs/progress/PROGRESS.md). What is missing, step by step: [ROADMAP.md](docs/progress/ROADMAP.md). Function by function: [functions.csv](docs/progress/functions.csv).
<!-- progress:end -->

## What still runs on ReXGlue

- **11 video calls**. Any360 has them, but its binding does not route them to it yet: `VdEnableDisableClockGating`, `VdGetCurrentDisplayGamma`, `VdGetCurrentDisplayInformation`, `VdIsHSIOTrainingSucceeded`, `VdPersistDisplay`, `VdQueryVideoFlags`, `VdQueryVideoMode`, `VdRetrainEDRAM`, `VdRetrainEDRAMWorker`, `VdSetDisplayMode`, `XGetVideoMode`.
- **One Xbox Live call**, `NetDll_XNetGetConnectStatus`, answered by a stub.
- **The recompiled code's base**: its processor context and memory, startup, window, logging and settings.

Every other system call the game imports is bound to Any360. The on-screen button prompts are still the game's own Xbox 360 ones.

<!-- title_readme:stages begin 07c129f1 -->
The game's PowerPC executable is translated ahead of time into C++ ([ReXGlue](https://github.com/rexglue/rexglue-sdk)) and compiled for the PC, so the game's own code runs directly on the processor. Under it, something has to stand in for the console: its system calls, its GPU, the libraries the game was linked with. In a recompilation port that is an emulation layer. Here it is replaced piece by piece by native code, and the game's own functions are then rewritten in C++, each proven against the original, until the result is an ordinary portable program.

| Step | What runs under the game | State here |
|---|---|---|
| Recompiled | ReXGlue's runtime: emulated kernel, emulated GPU | `default.xex` fully translated (the branch targets the analyzer misses are declared in [config/overrides.toml](config/overrides.toml)) |
| System calls | `any360::sys`, native implementations of the Xbox 360 system calls | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics | `any360::gfx`, a Vulkan renderer fed by the game's own draw commands | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Library functions | `any360::xdk`, host versions of the XDK functions linked into the game | not started: the C runtime and XDK functions Any360 already has for the other titles are to be found in this executable and checked in game before they are bound |
| Game code | C++ rewritten function by function, checked against the recompiled original | not started (the count is in the table above) |

Every system call, module and function, and what is missing in order: [docs/progress/PROGRESS.md](docs/progress/PROGRESS.md), [docs/progress/ROADMAP.md](docs/progress/ROADMAP.md).

<!-- title_readme:stages end -->
<!-- title_readme:built-on begin 3637dbe9 -->
## Built on

- **[Any360](https://github.com/GaetanVigner/Any360)**, the runtime: a system layer, a Vulkan renderer and a library of native functions written once for every Xbox 360 game, with the tools that measure how much of a game runs on them. A game is a test bench for it, not its target: what one game needed is there for the next.
  - **`any360::sys`**: the console's system calls (files, threads, memory, profile and saves, audio with a native XMA decoder, input), each tested against the reference runtime.
  - **`any360::gfx`**: the Xbox 360 GPU's command stream drawn by a Vulkan renderer (resolution scale, host anti-aliasing, frame rates above the console's).
  - **`any360::xdk`**: the functions games link from the XDK, each with a reference model, unit tests and a benchmark, compared with the game's own code in game before it is bound.
- **[Any360Launcher](https://github.com/GaetanVigner/Any360Launcher)**, the launcher: one place to find, configure and start every Any360 game.

The other Xbox 360 games recompiled on Any360, each with the same report:

- [Crackdown](https://github.com/GaetanVigner/CrackdownRewrite)
- [The Simpsons Game](https://github.com/GaetanVigner/TheSimpsonsGameRewrite)
- [Test Drive Unlimited](https://github.com/GaetanVigner/TDURewrite)
- [Call of Duty: Black Ops](https://github.com/GaetanVigner/CoDBoRewrite)
- [Mirror's Edge](https://github.com/GaetanVigner/MirrorsEdgeRewrite)
- [WWE SmackDown vs. Raw 2009](https://github.com/GaetanVigner/SvR2009Rewrite) (this repository)
- [Split/Second](https://github.com/GaetanVigner/SplitSecondRewrite)
- [Far Cry 3](https://github.com/GaetanVigner/FarCry3Rewrite)
- [Forza Motorsport 2](https://github.com/GaetanVigner/Forza2Rewrite)
- [Fable II](https://github.com/GaetanVigner/Fable2Rewrite)
- [Grand Theft Auto IV](https://github.com/GaetanVigner/GTA4Rewrite)
- [Burnout Paradise](https://github.com/GaetanVigner/BurnoutParadiseRewrite)

How Any360 is designed and how far it is: [the project page](https://github.com/GaetanVigner/Any360), [its progress](https://github.com/GaetanVigner/Any360/blob/main/docs/progress.svg), [the rule native functions follow](https://github.com/GaetanVigner/Any360/blob/main/docs/NATIVE_FUNCTIONS.md).

<!-- title_readme:built-on end -->
<!-- title_readme:running begin 171032d8 -->
## Running it

Both bindings are on by default:

```
svr2009.exe
```

`--any360_gpu=false` draws the game through ReXGlue's GPU instead of `any360::gfx`; `--any360_sys_groups=none` puts the Xbox system calls back on ReXGlue's kernel.

`--any360_fps_overlay=true` draws Any360's frame counter over the top-left corner of the picture (frames per second, frame time and the slowest of the last half second, median and 10% / 1% lows of the last 512 frames, GPU time a frame): the same for every game on `any360::gfx`, off by default and free when off. The Any360Launcher's Video options switch it on. In game, Any360's keys: F2 shows or hides it, F5 saves a screenshot, F6 profiles every thread, F8 records a GPU capture (docs/GFX.md in Any360).

<!-- title_readme:running end -->
<!-- title_readme:building begin abba36a5 -->
## Building it yourself

Windows, Visual Studio 2022 with the C++ and Clang tools, an install of the ReXGlue SDK v0.10.0 (`-Sdk`, the folder with `bin\rexglue.exe`, `include\` and `lib\`), an [Any360](https://github.com/GaetanVigner/Any360) checkout (`-Any360`) and FFmpeg's headers for the XMA decoder (`-FFmpeg`).

1. Extract your disc into `game\` (for example with [extract-xiso](https://github.com/XboxDev/extract-xiso)), or make `game\` a junction to it, so that `game\default.xex` exists.
2. `powershell -File codegen.ps1 -Sdk <sdk>` generates the C++ into `generated\default\`.
3. `powershell -File build.ps1 -Sdk <sdk> -Any360 <any360> -FFmpeg <headers>` builds `out\build\svr2009.exe` (set `CMAKE_BUILD_PARALLEL_LEVEL` to 3 or so with 32 GB of RAM: the recompiled units are large).
4. Run `out\build\svr2009.exe`. It finds `game\` next to itself or in the repository; logs are written to `out\build\logs\`.

<!-- title_readme:building end -->
<!-- title_readme:fork begin da39a3ee -->
<!-- title_readme:fork end -->
<!-- title_readme:credits begin e04c0215 -->
## Credits

- WWE SmackDown vs. Raw 2009 by Yuke's, published by THQ (2008).
- [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), the recompiler and runtime (BSD 3-Clause).
- [Any360](https://github.com/GaetanVigner/Any360) for the system layer, the renderer and the native library functions.

<!-- title_readme:credits end -->
<!-- title_readme:legal begin 1f3d379c -->
## Legal and licence

An unofficial fan project, not affiliated with or endorsed by THQ, Yuke's or WWE. It is not a replacement for the game: you still need to own a copy, and nothing of the game is in this repository.

License: [GNU Affero General Public License v3.0](LICENSE) for this project's own code. Third-party components keep their own licences; the game's data and assets belong to their owners and are not included.

No game data, no game binaries and no keys are in this repository or its releases: you need your own copy of the game.

AI tools (Claude Code) are used for code analysis, development, testing and documentation of this rewrite; changes are directed and tested by the maintainer.

<!-- title_readme:legal end -->