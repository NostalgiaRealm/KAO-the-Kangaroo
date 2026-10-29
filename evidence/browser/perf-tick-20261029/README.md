# Per-tick CPU cost: PD092–PD096 (2026-10-29)

**Environment.** Android Emulator AVD `Medium_Phone_API_36.1`, running Chrome 153 with CDP CPU throttling. level.01 is entered through New Game / Normal and measured standing for 6 s, then running for 6 s. The emulator has a desktop-class CPU and GPU, so this is not a physical phone.

**Probe.** `.local/android-perf/probe.mjs`, also archived in `evidence/browser/android-perf-20261028/`.

**Runs.** The previous build `index-Dj0k12ET.js` (port 4177, from `.local/pd092/dist-old`) and the new build (port 4176) were interleaved to spread host load evenly.
- `pd095-*`: new build `index-DQChRtAp.js` (PD092–PD095); host load average about 4.6.
- `pd096-*`: final build `index-CTFn3oTV.js` (PD092–PD096); host load average about 7.

| Throttle | Build | Standing fps | Running fps | Ticks/s (standing / running) | rAF work p50 |
|---|---|---|---|---|---|
| 1× | Dj0k12ET | 60 | 60 | 125 / 125 | 5.9 ms |
| 1× | CTFn3oTV | 60 | 60 | 125 / 125 | 4.5–4.9 ms |
| 4× | Dj0k12ET | 12.4–15.7 | 10.6–14.3 | 116–126 / 106–124 | 45–68 ms |
| 4× | DQChRtAp | 29.0–31.5 | 24.3–26.5 | 125 / 126 | 18–24 ms |
| 4× | CTFn3oTV | 30.3–34.2 | 23.4–27.3 | 125.6 / 125–126 | 17–19 ms |
| 6× | Dj0k12ET | 7.6–8.5 | 7.4–7.9 | 78–87 / 76–81 | 104–109 ms |
| 6× | DQChRtAp | 11.8–13.7 | 9.6–10.6 | 117–125 / 98–106 | 56–83 ms |
| 6× | CTFn3oTV | 14.0–14.8 | 10.8–12.0 | 123–124 / 109–114 | 44–65 ms |

At 6× the single auto-pause in most runs, on both builds, is a level-load hitch while settling.

**Profile** (`sm4-default`, 1×, sampling profiler, `index-DQChRtAp.js`). Simulation ticks dropped from 2.72 s to 1.67 s of a roughly 12.4 s profile, and the main thread is idle 51 % of the time (was 44 %). See `sm3-tick-children.txt` and `sm4-tick-children.txt`.

**Equivalence.**
- **Unit tests.** Each change has an equivalence test against the immediate computation (`proxy-world-pose` PD092, `animation-deferred-pose`, `tick-cost-caches`).
- **Browser traces** (`trace-*.json`, `trace.spec.js`). These are idle level.01 traces, sampled with their tick number in headless Chromium. At every common tick, player position and yaw, all actors (position, state, flags, frame), the camera and the vehicle are identical between the previous and the new builds.
- **What differs.** Only the player's random idle animation and the draw-call count differ, and they differ in the same way between two runs of the previous build: the idle choice is seeded from the clock.
