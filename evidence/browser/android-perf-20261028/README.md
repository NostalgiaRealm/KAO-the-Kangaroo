# Android Chrome performance probe — 2026-10-28

Build: `dist/assets/index-BZk-Kuht.js` (source-mapped twin built to `.local/android-perf/dist-sm`, identical apart from the sourceMappingURL line).

Device: Android Emulator AVD `Medium_Phone_API_36.1` (x86_64, KVM, `-gpu host`), Chrome 153.0.8010.36, 1080×2400, DPR 2.625, viewport 411×834.
GPU: ANGLE → Android Emulator OpenGL ES translator → host AMD RX 6700 XT. CPU: host cores via KVM.
**Not a phone**: CPU and GPU are desktop-class. GPU fill-rate limits of a real phone are not reproduced; CPU is approximated with CDP `Emulation.setCPUThrottlingRate`.

Route: fresh localStorage → intro films skipped → intro scene → menu → NEW GAME / NORMAL → level.01; 6 s idle, then 6 s holding ArrowUp.
`workP50/P90` = time spent inside each rAF callback (the game's `frame()`), measured by an init-script wrapper.

| Run | Throttle | Render size | level idle fps | level running fps | rAF work p50 | Notes |
|---|---|---|---|---|---|---|
| t1-auto | 1× | 1080×2190 | 60 | 59.8 | 9.6–10 ms | holds 60 fps |
| thr2-b | 2× | 1080×2190 | 27.3 | 19.8 | 30–32 ms | 125 ticks/s maintained |
| thr3 / thr4 / thr6 | 3–6× | 1080×2190 | — | — | — | auto-paused: "Paused after a rendering interruption" |
| thr4-b | 4× | 1080×2190 | spiral | spiral | — | frames 133→233→433→633 ms after each resume, then pause |
| t1-640 | 1× | 1×1 | — | — | — | WebGL context lost at level start (emulator GPU process crashed); buffer sized 1×1 |
| sm-default | 1× + sampling profiler | 1080×2190 | — | — | — | profiler overhead → ~20 fps; used only for attribution |

Profile attribution (sm-default, main thread ~99 % busy under the profiler): simulation ticks 44 %
(`updateCollisionWorld` 25 %: `updateDynamicPart` 15.6 %, per-tick full-scene `updateMatrixWorld(true)` 5.7 %,
`poseNativeProxyWorld` 5.7 %; `scene-events update` 9.7 %), three.js render 23 % (`setProgram`/`getProgram`/`getParameters` 12.7 %), GC 7.7 %.

## After PD087–PD091

Same emulator, route and probe. The device is detected as touch, so the PD090 budget gives a 674×1367 render size.

| Build | Throttle | level idle fps | level running fps | ticks/s (idle / running) | rAF work p50 | auto-pauses |
|---|---|---|---|---|---|---|
| `index-BZk-Kuht.js` (before) | 1× | 60 | 59.8 | 125 / 125 | 9.6–10 ms | 0 |
| | 2× | 27.3 | 19.8 | 126 / 126 | 30–32 ms | 0 |
| | 4× | spiral | spiral | — | — | 4–5 |
| `index-DFwmErUH.js` (PD087, PD088 reuse only, PD089, PD090, PD091) — `new-thr*` | 1× | 60 | 59.8 | 125 / 125 | 7.6–7.7 ms | 0 |
| | 4× | 7.3 | 6.8 | 75 / 70 | 104–123 ms | 0 |
| `index-CdTKjQdz.js` (+ deferred proxy rebuilds) — `new2-thr*` | 1× | 60 | 60 | 125 / 125 | 5.6 ms | 0 |
| | 2× | 59.2 | 54.3 | 125 / 126 | 11–12 ms | 0 |
| | 4× | 17.0 | 12.0 | 126 / 117 | 35–58 ms | 0 |
| | 6× | 8.2 | 7.5 | 83 / 77 | 108–110 ms | 1 (while settling) |

Profiler attribution on `index-CdTKjQdz.js` (`sm3-default`, sampling profiler, 1×): the main thread is idle 43.6 % of the time.
Simulation ticks take 22.0 % (was 44 %), `updateCollisionWorld` 8.0 % (was 25 %), three.js render 12.0 % and `setProgram` 3.4 % (was 12.7 %).

**PD089 diagnosis** (`diag.mjs`, diagnostic build exposing the renderer, not shipped): 13,500 `needsUpdate` bumps in 60 frames.
Three.js's double-sided transparent two-pass on the 72 suppressed control meshes (draw count 0) caused 8,520 of them, `model-draw.js:69` view recompiles 4,740.
**PD088 diagnosis** (`diag3.mjs`, `diag4.mjs`): 109 proxy colliders, 5,674 triangles rebuilt every tick; positions are identical between ticks only about 10 % of the time.
**PD091** (`restore.mjs`): `WEBGL_lose_context` loss pauses the game, keeps its 674×1367 size, and restores to a lit, textured frame after Continue (`pd091-after-restore.png`).

**Final build `index-Dj0k12ET.js`** (adds the "Graphics restored" toast clear and exact Auto aspect; no performance change intended), 4× throttling, three runs (`final-thr4`, `final-thr4b`, `final-thr4c`):
idle 10.2 / 9.9 / 14.4 fps, running 9.3 / 9.8 / 13.4 fps, 95–120 ticks/s, 0–1 auto-pauses (the single one while settling after level load).
The host's load average was 12–15 during these runs (desktop in use), so throttled results vary by about ±30 % between runs; compare the ranges rather than single figures.
