# Turnaround movement order

`run180` and `stp180` have the original `Turn180Anims` flag `0x40`. Both shipped motions contain 11 frames. In `46aea8..46aed9`, the original dispatcher reads the **target** motion, requires more than one frame, and adds the integer increment `32768 / (frameCount * 4 - 4)` to the 16-bit yaw. For these motions the increment is 819.

This happens after cached control displacement, `4644c0` root displacement, the floor pass and body collision. It also follows the death-counter update, and precedes local-quarter input/animation selection and the final draw snapshot. A collision callback that changes yaw therefore supplies the base to which this increment is added. Starting a turnaround in the quarter-step graph does not rotate on that same update; a target that was already a turnaround does rotate before the graph can leave it.

The port previously added the increment before movement. The correction moves it to `NativePlayer.advanceTurnAround()` in that common late phase. Ordinary and dead-body paths call it after movement; the attached path supplies an `afterMovement` callback before vehicle input/animation/banking. Early detach returns use the same player-side fallback once. The helper adds the original frame-count guard. It introduces no new state or archive fields.

## Original execution and comparison

`tools/native/emulate_player_turnaround.py` executes 40 complete original `46a7b0` calls, with real `4644c0`/`414910` evaluation of the shipped root tables. Floor, collision, platform, ledge, audio and presentation leaves are controlled; the fixture records yaw and position at root, floor, collision and draw boundaries. It uses the measured `007f` gameplay precision after `027f` trig initialization. The binary hash is `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.

The cases cover both motions, non-wrap local phases 0–3, three headings, forward/strafe motion, cached steering, collision offsets/failure/yaw corrections, skipped body queries, source/target disagreement during blends, and a synthetic one-frame guard. The two turnaround motions have zero direct roots, while the blended run cases exercise nonzero authored roots. This is a bounded dispatcher test, not a complete native input/geometry or level replay.

`tools/compare_player_turnaround.mjs` runs the corresponding real `NativePlayer` updates in both coordinate conventions. All 80 rows are retained. Before the correction, 68 collision-yaw comparisons and four final-yaw comparisons failed; the largest position residual was `0.136989095165859`. After the correction every collision/final yaw and phase comparison is exact. The targeted cardinal position cases are also exact, without a relaxed tolerance.

The historical ordering report retains34 nonzero position residuals, with
maximum `1.1920928955078125e-7`. The later cached-control correction reduced
this to32. The two old blended-run rows were caused by using raw JavaScript
`0.92` instead of the native stored float32 `0.9200000166893005`; they were
not evidence of a remaining root-blend/store defect. The remaining32 rows
have zero authored roots and differ during the preceding cached directional
movement:16 cardinal-angle rows and16 non-cardinal rows. Historical reports
are preserved without rewriting their results.

## Narrow native-table follow-up

`004a56a0` initializes8192 float32 sine entries using the shipped coefficient
`0.0007669904152862728`, replaces the four cardinals with exact0/±1, and copies
the first2048 entries for quarter-offset cosine. The captured10240-float live
table has SHA256 `9b7e3d537cafbc7e5e13d1484e337bcd9395f797c9069363d311e854f1ba3703`.
The new `src/game/native-trig.js` matches every captured value, including all
65536 input angles' low-three-bit quantization and quarter-offset cosine.
It shares the convention already used by vehicle/death/ice controllers;
those consumers were not edited.

Ordinary `NativePlayer` now reads these coefficients for cached directional
movement and ordinary root rotation. No interpolation, PC24 arithmetic,
control sampling, phase, collision or archive behavior changed. All80 existing
Turn180 XYZ/yaw/phase comparisons are now exact. In particular, cardinal
cosine no longer introduces about `4.90e-17` sideways displacement, and the
yaw33051 rows use native sine `-0.026841528713703156` and cosine
`-0.9996396899223328`. These bounded single-update fixtures establish numerical
fidelity; they do not demonstrate a prior gameplay failure or a cumulative
drift bound. They also do not justify an additional root-blend rewrite.

Fresh reports `player-native-trig-before-fix.json` and
`player-native-trig-comparison.json` retain all80 rows before/after this change.
Five focused trig/Turn180 tests pass, plus five existing live-trace regressions
for forward/backward/strafe and tap/held jumps. The three horizontal traces
retain exact XZ agreement. No full suite ran for this source follow-up. Parent
validation then built `index-DjH1NqmF.js`, compared two scheduling fixtures at
60Hz/irregular cadence, and ran only the jump and turnaround Chromium cases.
Both pass in10.7s with100health and zero errors; the turnaround retains121
observations and18 exact yaw intervals for each motion. Named
`player-native-trig-*` browser reports and `DjH1NqmF-validation-index.json`
preserve this separate build scope.

The earlier ordering regression also checked the real quarter graph, death and attached paths, including entry into a turnaround and a target replaced later in the same update. Its18 source tests passed: turnaround, local player phase, and vehicle input boundary. They were not all repeated for the later trig-only change.

Production `index-DCRAtiXF.js` builds and passes one targeted Chromium test from
fresh Normal entry. Trusted ShiftLeft enters `stp180`, then ArrowUp/ShiftLeft
enters `run180`. Each motion has18 observed consecutive yaw intervals matching
819 angle units per logical tick. The106 recorded frames finish with100health,
no death and no browser/network errors; a150ms UI pause leaves the observed state
unchanged. This checks production binding/motion integration. The independent
original dispatcher fixture establishes the movement/collision ordering; the
browser frame samples do not expose every internal callback.

See `evidence/browser/player-turnaround-fixture.json`,
`player-turnaround-results.json` and `DCRAtiXF-validation-index.json`. Vehicle,
campaign, rendering and platform suites retain their earlier recorded build
scopes. The active earned Level08 run remains on frozen0uLME36y.

Evidence:

- `evidence/native/player-turnaround-emulated.json`: original outputs.
- `evidence/native/player-turnaround-before-fix.json` and `player-turnaround-tests-before-fix.txt`: preserved failing implementation comparison.
- `evidence/native/player-turnaround-comparison.json`: all 80 corrected comparison rows.
- `evidence/native/player-turnaround-focused-tests.txt`: 18 focused checks.
- `evidence/native/player-native-trig-tests.txt`: five native-table/Turn180 checks.
- `evidence/native/player-native-trig-live-traces.txt`: five existing live-trace checks.

```sh
re-python tools/native/emulate_player_turnaround.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node tools/compare_player_turnaround.mjs
node --test tests/player-turnaround.test.js tests/player-phase.test.js tests/vehicle-input-boundary.test.js
```
