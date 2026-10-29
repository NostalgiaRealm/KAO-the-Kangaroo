# Stored controls and the two boarding boundaries

The ordinary and attached controller now retain the three outputs of
`00465740`: turn at `005669f0`, forward displacement at `005661a4`, and
strafe displacement at `005661b4`. `0046a7b0` consumes these values at the
beginning of movement and recomputes them only after the local quarter input,
vehicle controls, and animation graph. They are not recalculated merely
because a new ride/profile was selected.

`0045f320` changes attachment, profile, velocity, position and yaw. It does
not replace those three controls or zero the separate gravity velocity at
`00565ac4`. For example, a forward `jmp2` sample can retain `2.3` after
boarding the Normal snowboard until the next local wrap changes it to
`1.15`. The former implementation immediately used the ride's new profile,
and its newly empty vehicle input object also lost retained turning/strafe.

There are two distinct acquisition points:

* `0045f4b0` acquires a floor owner after its underlying material query. The
  current `0046a7b0` then executes `00468e00` and `00469380` for that ride;
  the ordinary body spheres are skipped.
* The ordinary body callback selects an owner at `00565948`. The controller
  commits the body resolution and calls `0045f320` before its Turn180 and
  quarter tail. Vehicle movement has already passed, so this path must not
  repeat it. Boarding on a wrap nevertheless runs the ride's enter/control
  animation in the same update, before the final `00465740` store.

The former main-loop attachment happened after the complete player update.
It missed this same-wrap vehicle tail and delayed enter animation/control
selection by another four physics ticks.

## Runtime contract

`NativePlayer.cachedControls` is `{turn, forward, strafe}`.
`refreshControlCache()` is the digital filtered-mask implementation of
`00465740`; actual updates call it at the quarter tail. Explicitly seeded
component tests may call it to represent a previously completed native
quarter. Assigning input flags alone no longer changes an already stored
movement value.

The collision adapter passes `surface.floorVehicleCandidate` through
`context.beforeFloorTail`. The player commits attachment there, and applies
the post-attachment floor tail when the second query ran. The existing
`context.afterFloor` then handles water and vehicle movement. `TriangleWorld`
exposes the first floor's contact category and query point, then checks
current attachment before invoking ordinary body spheres. Its completed result separately supplies
`result.vehicleCandidate` for body acquisition. Main preserves the existing
last qualifying body-contact selection; it no longer attaches after
`player.update()`.

`NativeVehicles.advanceMovement()` and `advanceQuarter()` are the shared
phases used by both established rides and same-tick acquisition. Ordinary
floor effects run before acquisition and water effects remain before ride
movement. The existing Turn180 placement is retained.

Both `460600` and a `46d2f0` load of an enabled, loaded player clear the
control cache: the archive loader calls the reset routine. The cache is not
part of the native player/world archive. SceneEvents component replay alone
stores `playerControlCache`; normal reset clears it. This is separate from
the retained air-frame counter and the archived per-object vehicle state.
The subsequent floor follow-up also seeds nonzero controls through actual
`NativeLifecycle` initial/checkpoint retry and `restoreNativePlayerArchive`
bonus/player restoration tests; each clears the transient controls.

## Bounded independent evidence

`tools/native/emulate_vehicle_boarding_cache.py` executes the original EXE
(SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`),
using the measured `027f` trig-table initialization and `007f` gameplay FPU
control words. It runs complete `465740`, `45f320`, `46a7b0`, `4644c0`,
`414910`, `4681e0`, `467ce0`, `42bf60` and `468e00` routines. Input filtering,
floor/body selection, unrelated platform/ledge/audio/draw leaves and the
ordinary graph are controlled. The floor leaf calls the real attachment
routine at the original floor-call boundary; it does not claim to execute
the original geometric floor-admission predicate.

The final fixture contains 45 cases: attachment before dispatch, selected
floor attachment, or selected body attachment; five local phases; and three
forward/back/turn/strafe combinations. Each executes six updates. The
selected-owner fixture deliberately tests every phase independently; actual
floor/contact admission still requires native phase zero. Six additional
original reset/archive calls establish cache lifetime.

`tools/compare_vehicle_boarding_cache.mjs` compares actual NativePlayer and
NativeVehicles cache, phase, and source-derived animation results in both
coordinate conventions: **540 rows are exact**. The earlier 30-case
before-fix report retains **310 mismatching rows out of 360**. That report
reads the former controller's computed scalars because it had no stored
cache. This is bounded control/order validation, not full XYZ or geometry
parity. An earlier draft with an incorrectly typed `566bbc` seed is explicitly
preserved as `vehicle-boarding-cache-invalid-turn-seed.json` and excluded
from all comparisons; `566bbc` is an integer angle base, not float degrees.

Seven new focused tests additionally cover actual TriangleWorld floor
boarding, body attachment after collision resolution, no repeated movement,
both Z conventions, reset and SceneEvents component replay. A same-tick
floor-board/obstacle-death case also preserves attach/destroy notifications
once, without replaying them on later dead ticks. The affected
102-test run passed 101 cases and exposed one older mid-jump fixture that
seeded flags but omitted the preceding cached store. Its corrected ten-test
file passes separately. The final targeted boarding, vehicle-input and
Turn180 run passes18/18 (`vehicle-boarding-cache-final-tests.txt`). The Turn180 fixture was likewise updated to seed
the exact stored scalar values supplied to its native emulator; all 80
collision/final-yaw comparisons remain exact and the pre-existing maximum
ordinary-root XYZ residual remains `1.1920928955078125e-7`. No tolerance was
loosened and no native expected result was changed. Existing live forward,
backward, strafe and tap/held-jump recordings passed the affected run.

No full test suite, build, browser, Wine or earned-profile migration was
performed for this CPU source batch. The parent task owns production
validation and frozen runtime selection.

The later [floor admission follow-up](native-vehicle-floor-boarding.md)
executes the previously controlled floor boundary itself. It corrects
airborne/category admission, reused query Y and the post-attachment snap;
the540 cache/phase/animation rows retain their original bounded scope.
