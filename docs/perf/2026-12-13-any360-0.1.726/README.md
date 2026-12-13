# SvR2009 benchmark on Any360 0.1.726 (5bddf466), 2026-12-13

The first column of the README's benchmark table.

- **Build**: `svr2009.exe` built against Any360 0.1.726 (5bddf466) through the machine's title-build lock, then
  checked fresh (`Assert-FreshBuild`: no compile step left).
- **Route**: `routes\match2.a360input`, an input replay from boot through the menus into a one-on-one match,
  170 s a launch, then the window is closed. The replay drifts on the save and menu screens in some launches
  (here run 4 stayed in the menus): only the periods in the match count (`--draws 800`; the menus draw 100-200).
- **Variant**: `--any360_gpu=true --any360_sys_groups=stateless,files,objects,threads,memory,xam,input,audio
  --any360_gpu_vblank_hz=1000 --any360_gpu_scale=2`, `ANY360_PRESENT_MODE=immediate`: every system call on
  `any360::sys`, the GPU on `any360::gfx`, frame rate uncapped, render targets at 2x (2560x1440).
- **Machine**: AMD Ryzen 7 7800X3D (the game on logical processors 0-7, mask 0xFF), NVIDIA GeForce RTX 5070 Ti.
  Launches minimized, 6 in a row, under the machine's lane-A lock (nothing else measured meanwhile).

| Figure (steady match periods, 5 launches) | Value |
|---|---:|
| Average FPS | 428.2 |
| Median FPS | 456.9 |
| 10% low FPS | 328.3 |
| 1% low FPS | 255.2 |
| CPU, % of one core | 257 |
| GPU busy | 44% |
| Private memory | 2.6 GB mean, 2.7 GB max |

`frame_lows.txt` is the full output of Any360's `tools/frame_lows.py runs.txt . --draws 800`; `run1.log` to
`run6.log` are the launches' logs as written, `runs.txt` the list it reads.
