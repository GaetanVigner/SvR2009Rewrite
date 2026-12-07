# WWE SmackDown vs. Raw 2009: roadmap

Generated on 2026-12-07 with [PROGRESS.md](PROGRESS.md). The rewrite is done when nothing of the Xbox 360 or of ReXGlue's runtime is left under the game: every system call on `any360::sys`, graphics on `any360::gfx`, Any360 as the host, and the game's code as portable C++. Steps are in working order; each lists what it still needs.

## 1. System calls on any360::sys

266 of 267 imports run on `any360::sys`; 1 do not yet.

| Group | Calls to switch | Of which Any360 already has | Missing in Any360 |
|---|---|---|---|
| xam | 1 | 0 | 1 |

<details><summary>xam: 1 calls</summary>

`CurlOpenTitleBackingFile` (stub)

</details>

## 2. Graphics on any360::gfx

The title draws through `any360::gfx`: by default (`--any360_gpu=false` for ReXGlue's GPU).

GPU features `any360::gfx` does not handle yet (0 of 285; none stops this title today, each is one a title may need):

| Family | Features |
|---|---|

## 3. Any360 as the host

Shared by every title (Any360's own roadmap); the title follows once they land.

| Any360 step | What | State |
|---|---|---|
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |

## 4. Library and middleware code

SDK code linked into the executable is not decompiled: Any360 provides the same service natively and the whole range goes.

| Library range | Functions | Instructions | Replaced | Verified in the sandbox | Left |
|---|---|---|---|---|---|
| XDK D3DX and XGraphics (shader compiler) | 404 | 54,178 | 0 | 0 | 404 |
| XDK audio (XAudio, XMA) | 479 | 33,544 | 0 | 0 | 479 |
| XDK D3D runtime | 558 | 30,435 | 0 | 0 | 558 |
| XAPI (Win32 layer over the kernel and XAM) | 356 | 22,416 | 0 | 0 | 356 |
| C runtime (CRT) | 371 | 20,324 | 0 | 0 | 371 |
| XDK Xbox Live and voice (XOnline, XHV) | 281 | 17,623 | 0 | 0 | 281 |

Third-party middleware the game links (physics, AI, scripting, video and the like) is neither the game's own code nor something Any360 provides. It is not rewritten function by function: it stays recompiled, or is replaced by the vendor's library for the target platform (or an open implementation) once the game's code around it is portable.

| Middleware | Functions | Instructions |
|---|---|---|
| FMOD Ex 4.12 (with Ogg Vorbis) | 1,867 | 170,876 |
| GameSpy SDK (GP, Sake, competition, transport) | 1,214 | 64,800 |
| libpng 1.2 and zlib 1.2.3 | 236 | 21,779 |
| Lua 5.1 (VM, parser, standard libraries) | 344 | 19,635 |
| Bink video | 110 | 14,383 |
| Lua 5.1 (API, auxiliary library, base library) | 99 | 3,013 |
| zlib 1.2.3 (inflate, for the title's file packs) | 1 | 1,544 |

## 5. Game code as portable C++

24,008 of 24,008 game functions are still recompiled PowerPC. The list, function by function, is [functions.csv](functions.csv) (state `recompiled` or `verified`). By module, largest first:

| Module | Functions left | Instructions left | Rewritten | Verified |
|---|---|---|---|---|
| code 823xxxxx | 4,737 | 254,618 | 0 | 0 |
| code 824xxxxx | 4,654 | 228,298 | 0 | 0 |
| code 822xxxxx | 4,301 | 219,997 | 0 | 0 |
| code 821xxxxx | 3,793 | 255,387 | 0 | 0 |
| code 825xxxxx | 3,139 | 154,555 | 0 | 0 |
| code 826xxxxx | 2,423 | 92,554 | 0 | 0 |
| code 827xxxxx | 488 | 20,847 | 0 | 0 |
| code 820xxxxx | 473 | 48,354 | 0 | 0 |

Order of work: symbol recovery and library recognition first (they shrink this list), then leaf functions (no calls: each is checked alone), then their callers, module by module; every rewrite is bound over the recompiled function and proven equal in the guest sandbox before it replaces it (Any360's `pipeline/any360.py <title> select | decompile | bind | verify`).
