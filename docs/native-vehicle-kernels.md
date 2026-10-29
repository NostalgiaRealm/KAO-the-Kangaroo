# Original vehicle arithmetic fixtures

`tools/native/emulate_vehicle_motion.py` executes the original disc EXE's trig-table initializer `004a56a0`, attached-mode control function `004681e0`, and displacement function `00468e00` in Unicorn. The original x87 instructions, `atan`, `sqrt` and `__ftol` run unchanged. Only the two animation helper calls `00467ce0` and `0042c3f0` return through harness hooks. No Wine process is started and no original file is changed.

The harness supplies the original six vehicles' numeric `control.def` profiles for Easy, Normal and Hard.126 one-step cases cover neutral, accelerator/brake, turn/strafe, opposing inputs, speed normalization, low velocity, air rise and several headings.18 longer cases each execute512 movements with controls updated after every fourth displacement, totaling9216 observations. Their yaw steps and air-rise values are deterministic external inputs; floor queries, collision and animations are deliberately outside these kernels.

The canonical harness uses the measured live0x007f gameplay control word. It initializes the original sine table under0x027f first: the resulting10240 floats match the native process table byte-for-byte. See `docs/native-floating-point.md` for hardware-breakpoint and table evidence. Earlier0x027f-only fixtures are retained as sensitivity artifacts; their exact matches do not establish24-bit gameplay parity.

The corrected comparison matches all126 one-step cases and all9216 cumulative samples exactly: position, velocity, strafe, bank, yaw, roll and retained pitch have zero numerical residual. The shared ice/slope controller also matches155 control/movement fixtures and216 discrete mode-selection fixtures exactly. Corrections reproduce each24-bit arithmetic boundary, including rare JavaScript53→24 double-rounding midpoints for native double constants through compensated operations. These are isolated original-instruction fixtures, not full course parity; the regression tests retain zero tolerances.

Reproduce from the supplied original:

```sh
re-python tools/native/emulate_vehicle_motion.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node tools/compare_vehicle_motion.mjs
node --test tests/vehicle-native.test.js
```

`evidence/native/vehicle-motion-emulated.json` records executable hash, fixture inputs and original-instruction outputs. `vehicle-motion-comparison.json` records the port's measured residuals; it is regenerated separately and does not silently label discrepancies a pass. The regression tests require0 numerical residual in both single-step and cumulative fixtures, including integer-angle and strafe/bank checks.

## Floor banking

`tools/native/emulate_vehicle_banking.py` separately executes `00469c50`, including the original x87 slope, atan and integer conversion. No helper hooks are reached. The same measured startup/gameplay precision split applies. The 2,592 shipped-setting cases cover all six definitions and three difficulties, twelve floor normals, twelve headings, wrapped pitches and starts near the target pitch. Difficulty does not itself change the banking coefficient. Eighteen sequences add 4,608 consecutive updates with explicit changing normals and headings. All these shipped cases currently match the port exactly.

The harness also retains 61 explicitly synthetic boundary cases: zero and positive banking, plus a missing attachment. Shipped coefficients are negative (`-1`, `-0.1`, `-0.3`). Zero or missing attachments reset the player's pitch without overwriting the object's pitch. One synthetic positive coefficient exposed a one-angle-unit PC24 rounding difference: `aligator-1-synthetic-0.1-2` yields native11110 versus the earlier browser11109. Executing the original at0x027f also gives11109. The corrected helper preserves every source basic-operation precision boundary; all2,652 comparable cases and4,608 cumulative samples now match exactly. The missing-object case is checked independently because the browser's scene adapter never calls an unattached motion object. No shipped route defect was established by the unused positive coefficient.

```sh
re-python tools/native/emulate_vehicle_banking.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node tools/compare_vehicle_banking.mjs
node --test tests/vehicle-banking-native.test.js
```

The fixtures and report are `evidence/native/vehicle-banking-emulated.json` and `vehicle-banking-comparison.json`. These isolate numeric banking; they do not validate integrated floor selection, collision, vehicle routes or progression.

## Filtered controls and airborne sampling

The attached controller consumes the output of `45d6f0`, not the held keyboard actions. `467ce0` and `4681e0` read the effective jump/punch/tail globals, while steering reads the filtered directional globals. The runtime previously invoked the correct player sampler but then read raw actions again for the vehicle, bypassing jump admission/timeout, available attacks and eligible Look suppression. `NativeVehicles` now uses `player.sampledFlags` after `sampleQuarterInput`. The public `vehicles.update(input)` continues to delegate to the real player update. An internal `playerTick:true` call without the normal callback explicitly invokes that same sampler with no external pickup/checkpoint hooks; it has no raw-input fallback.

The three source consumers also share `566c74`, the airborne **input-sample** counter. `468e00` runs before input and uses its previous value to apply retained upward-slope carry. At the local quarter wrap, `45d6f0` updates the counter; `467ce0` then refreshes slope carry only when the new value is zero, and both animation helpers choose ground versus flight at `< 4`. The former vehicle-local counter advanced every falling physics tick and reset only within one floor unit. That could select flight too early and disagree with the actual contact threshold of ten units. The redundant counter is removed. Attachment, vehicle snapshots and vehicle resets do not overwrite `player.airFrames`; its existing source-backed player reset retains it, and component replay stores it in `playerInput`.

`tools/native/emulate_vehicle_input_boundary.py` executes complete original `467ce0`, `4681e0`, `42c3f0`/`42bf60`, and `468e00` using the shipped snowboard animation tables. It does not stub either animation helper. The 47 cases cover airborne counts 0/1/3/4/8, each fire source, forward/backward controls, missing/prior floor state, upward/downward floor changes and initialization. Original outputs are in `evidence/native/vehicle-input-boundary-emulated.json`. Input globals are controlled already-filtered values; the preceding sampler has the independent 331-step evidence in `native-player-jump-input.md`.

`tests/vehicle-input-boundary.test.js` compares those original control/animation/movement boundaries and additionally runs actual `NativePlayer`/`NativeVehicles` with original roots in both coordinate conventions. It checks rejected airborne presses, held-jump timeout, accepted jump/fire, unavailable attacks, eligible Look and opposite filtering, old/new counter ordering, floor+5 contact, non-wrap retention and reset/replay ownership. The affected four-file batch passes 32 tests, including the unchanged 126 single-step and 9,216 cumulative vehicle kernel comparisons. Report: `evidence/native/vehicle-input-boundary-tests.txt`. This is bounded component evidence; production vehicle routes remain a separate validation.

```sh
re-python tools/native/emulate_vehicle_input_boundary.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/vehicle-input-boundary.test.js tests/vehicles.test.js tests/player-jump-input.test.js tests/vehicle-native.test.js
```

The integrated `0uLME36y` build passes all six targeted Chromium boarding/riding
fixtures in `tests/browser/vehicles.spec.js`, with zero browser/network errors.
The checks cover each supplied vehicle type, original effect allocation, three
expected obstacle deaths and three surviving riders. They remain controlled-save
integration checks, not complete vehicle courses or fresh earned progression.
No unrelated browser or full source suite was repeated for this correction.
