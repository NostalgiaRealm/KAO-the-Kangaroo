# Material1 root-motion inertia

The browser controller now reproduces the separate material1 inertia vector at
`566c64/68/6c`, in addition to the source `ICE` animation condition. The shared
`src/game/player-ice.js` helper is used by ordinary, attached-vehicle, dead-body
and active-angel movement. The shipped material1 surfaces occur in bonus.08,
level.09 and level.11; material5 snowboard movement is a different path.

This source batch has bounded original-instruction, CPU integration and authored
surface browser checks. Production `Bq65D7IE` includes this inertia change and the
speed-power correction; the archived `7Ff1pqH5` build predates both.

## Original update

`46a7b0` applies cached directional movement, then calls `4644c0`, then the floor
and gravity method `45f4b0`. The inertia gate is the existing `565a6c` latch at the
start of `4644c0`, not the freshly queried floor and not the `ICE` input flag.
Ground contact does not gate the vector operation. The animation sampler separately
requires both `565a6c` and ground contact, as documented in
[native-player-surface-flags.md](native-player-surface-flags.md).

At `4644d3..464592`, when the latch is nonzero:

1. Compute `length = sqrt((y*y + z*z) + x*x)` in the original operation order.
2. If length is strictly positive, multiply every vector component by `1/length`.
3. Multiply every component by the stored float32 value
   `0.10000000149011612` at `4c756c`.
4. Add the resulting XYZ vector to the current player position.

This is normalization to a fixed0.1 displacement, not a0.1 damping coefficient
applied to the old vector's magnitude. With zero root motion, a nonzero horizontal
vector keeps drifting; its magnitude does not exponentially decay. The ordinary
root scale has no effect on this initial vector step.

The real `414910` root sampler then returns native-axis motion
`(-rawX, rawZ, -rawY)`. In the ordinary body branch, each component is scaled by
`rootScale * 0.25`. With quantized yaw table entries `s` and `c`, define
`dx = s*z + c*x` and `dz = c*z - s*x` in the original float-operation order.
At `4647e5..464824`, active inertia stores `vx -= dx` and `vz -= dz`.
The Y component is not replenished. The same horizontal subtraction and vertical
root addition are then applied to player position. Thus the vector stores the
new rotated horizontal root displacement as well as the normalized old direction.
When the latch is zero, this body branch zeros all three vector components at
`46482c..464838` instead.

All basic arithmetic follows measured gameplay FPCW007f, with float32 stores and
the original startup trig table initialized under027f. Grounded slope settling
still follows root movement; it is not part of the vector's compensation.

## Reset and branch boundaries

- The angel-active branch still executes the initial player-vector step. It then
  moves the separate angel and skips ordinary body-root compensation. With the
  latch off, that branch does not independently zero the retained vector.
- `45f4b0` clears the vector on its no-gravity early return, even though that
  return retains the inertia latch and material booleans.
- A floor miss clears the latch; the common floor tail clears the vector whenever
  the latch is zero (`460071..460087`). A successful query copies the *previous*
  material1 boolean into the latch. An airborne successful query can retain the
  vector; ground contact only controls the later `ICE` animation predicate.
- Complete `460600` player reset clears the vector and latch at
  `4607ce..4607e4` when the player is enabled and its model is loaded. Its disabled
  and unloaded early-return cases retain them. Real `46d2f0` archive load calls
  that reset, so native checkpoint load does not restore accumulated inertia.

The combined root/floor fixture enters material1 and later leaves it. Because root
movement precedes floor history, the first material1 query leaves the latch off;
the second query turns it on; the following root call begins accumulation. On
leaving material1, the next successful query still copies the old material1 flag,
then the following non-material1 query clears the vector after that tick's root
movement. Treating the current polygon as the root-step gate would shift these
boundaries.

## Evidence and integration

`tools/native/emulate_player_ice.py` executes complete `4644c0` and `414910` using
the original hero/angel metadata and root tables. Its56 cases cover the zero
vector, nonzero XYZ vectors, zero root scale, frame blending, all four local
phases, cardinal/quantized headings, grounded/airborne state and the angel branch.
Two256-tick sequences accumulate the source ice/run roots. Twenty-two additional
cases execute complete floor/reset/archive methods with only geometry, sea,
debug and observer leaves controlled. Eight paired root/floor calls preserve
their real order. This is bounded arithmetic and state evidence, not full native
level traversal or source collision validation.

`evidence/native/player-ice-emulated.json` records the original outputs and binary
hash. `tools/compare_player_ice.mjs` now executes the runtime helper through the
actual dead-body and angel callers; all624 root-sample/state comparisons are
exact, including accumulated positions. `tests/player-ice-evidence.test.js`
guards that evidence and the distinct reset and floor gates. Direct vector references are retained in
`evidence/native/player-ice-vector-refs.txt`.

`NativePlayer.iceInertia` stores native XYZ. The helper reflects prepared Z only
at the position boundary, applies the normalized displacement immediately before
each root branch, and compensates only the body root's rotated XZ. Active inertia
uses the existing PC24 `nativeDeathRootSample`; inactive movement retains its
previous arithmetic. `NativePlayerEffects.applySurface` clears the vector at
the source floor boundaries, including the no-gravity early return. Vehicle
floor exits also update this state when fatal detachment bypasses the ordinary
surface callback. Player reset clears the vector. A SceneEvents component replay
captures `playerIceInertia`; native-world and native player archives omit it.

`tests/player-ice.test.js` additionally checks96 actual ordinary/dead player root
boundaries and48 attached-vehicle root boundaries against the original output,
in both native and reflected-Z coordinates. It checks16 active-angel states,
all16 floor/latch/no-gravity cases, the eight-step paired root/floor sequence in
both coordinate conventions, fatal vehicle floor return, actual player reset
and native archive load, and real SceneEvents replay/native-world separation.
The controlled floor adapters deliberately isolate the root/floor boundary;
these are not claims of complete vehicle collision or level traversal parity.

The focused regression run also preserves the prior live forward/backward/strafe
and jump traces,32 dead-body root cases, and9,216 original vehicle kernel samples.
It passes59 tests in `evidence/native/player-ice-runtime-tests.txt`. The combined
ice/speed source suite passes1014 tests and builds successfully.

`tests/browser/player-ice.spec.js` passed on production `Bq65D7IE`. A synthetic
Normal current-save selects Level11 and changes only its spawn to adjacent
ordinary floor. Trusted ArrowUp enters authored material1 face owner3988; after
release, the observed86-tick interval advances8.6083984375 units beyond the original
root-only integral, or0.10009765625 per tick at this world coordinate. Trusted
ArrowLeft turns back onto ordinary floor, reaching stop at tick790 with100health
throughout, no pending systems and no browser/network errors. The root-only
comparison distinguishes the new vector from the pre-existing ICE animation's
movement. Evidence is `evidence/browser/player-ice-fixture.json` and its screenshot;
the reproducible CPU candidate is `tools/plan_player_ice_fixture.mjs`.
This is bounded browser integration, not earned Level11 entry, complete ice-course
traversal, a fresh native Wine comparison or physical-device validation.

## Render-schedule coverage

`tools/validate_timing.mjs` now adds a separate2,000-tick power/ice replay to its
existing scheduling fixture. It compares125Hz reference delivery with30,60,120,
144,240FPS and irregular intervals. The fixture uses the original hero motion
tables and actual material consumer, with explicitly controlled flat-floor
material phases. Its ice player's world clock starts at7 while its local phase
starts at0. Both entry and exit retain the original previous-material latch;
the resulting vector, pose, animation and event hashes match across all seven
schedules.

The same replay collects the authored Level18 type9 record through the real
pre-input pickup hook. Its timer is218 after collection on local wrap4 and217
before the next pickup pass on wrap8. It records296 powered-animation ticks and
212 later ordinary-run ticks, with no powered animation after expiry. An explicit
pause and a0.75-second frame gap occur while both the timer and inertia are
active. Neither advances their state; the oversized gap pauses the clock and
resuming does not catch up discarded wall time. The replay ends after2,000 actual
updates so discarded accumulator residue does not change its comparison scope.

The existing single timing test passes with these additional assertions; test
count is unchanged. Evidence is `evidence/native/render-schedule-comparison.json`
and `render-schedule-ice-speed-tests.txt`; the previous report is retained as
`render-schedule-pre-ice-speed.json`. This is deterministic CPU scheduling with
controlled floors, not another native replay, authored-course traversal, UI
focus test or physical display measurement.
