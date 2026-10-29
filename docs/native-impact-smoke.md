# Expanding impact smoke class 46

The seven authored records occur in bonus.14, bonus.21 and bonus.25. `src/game/impact-smoke.js` implements constructor `0048f060`, initializer `0048ecf0` and update `0048ee60`; the shared billboard renderer uses original `particle/smoke.bmp` with additive blending.

All particles are allocated immediately. Initial positions use the original count as the radial phase before the constructor resets progress to zero. A random angle is chosen only once per particle. Each update draws the previous position, then calculates the next rising ring position, increases radial progress by 30 and removes the group when it reaches parameter 3. The shipped count/radius/duration/start-radius values are 20/200/400/64. Color is white regardless of the authored color field, matching the initializer.

The original-instruction harness `tools/native/emulate_impact_smoke.py` captures allocation and rendering/removal boundaries while executing the original arithmetic, RNG and CRT under `0x007f`. Three cases, including the shipped parameters, match all sampled fields and RNG state exactly through removal (`evidence/native/impact-smoke-emulated.json`). Scene placement, camera-visible appearance and native audiovisual comparisons remain outstanding.
