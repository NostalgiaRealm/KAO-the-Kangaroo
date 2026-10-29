# Derived zone camera and fall-voice consumers

This follows `native-vehicle-nojump.md`. That earlier vehicle correction did
not add kill-zone behavior. The subsequent bounded audit now supports the
camera/floor/latch correction described below. The prefix names do not by
themselves mean an immediate health deduction.

The65-scene inventory in `evidence/native/vehicle-nojump-emulated.json`
contains the following other special zones (prepared XYZ):

| Scene/name | Derived type | Minimum | Maximum |
|---|---:|---|---|
|level.06/zone_kill2|0x240|−910,1452,−7739|757,1684,−6069|
|level.28/zone_kill00|0x40|−4946,−1816,−2852|4092,−420,3861|

`0046d050`, called by camera update `00426eb0`, is the confirmed consumer:

- After handling disabled hero, active death angel, underwater target height
  and the existing0x578e10 latch, it scans type0x40 zones **only when the
  latest floor query did not find a floor** (`566c7c==0`). An inclusive XYZ
  `004a61d0` test at the player base sets0x578e10=1 and returns false. That
  latch makes later calls return false until player reset `00460600` clears
  it. The false result prevents the normal follow-endpoint search.
- If0x578e14 is still0, type0x200 zones use the inclusive **XZ-only**
  `004a6260` test, regardless of floor or Y. A hit sets0x578e14=1 and returns
  false for that call. Later calls skip this second scan, so it must not be
  described as the same permanent camera latch. `00460600` clears this
  latch too. `0046a7b0` also reads it in the fall-animation voice block.
- Neither loop tests the zone enabled byte. In overlapping `zone_kill2`,
  the earlier0x40 branch can win when its no-floor and XYZ conditions hold.
  These source branches are now implemented in `nativePlayerCameraTarget`
  and called by `NativeCamera.update` before endpoint search. The independent
  abyss/sea freeze and separately corrected hole-height clamp remain.

`0046a7b0` also scans type0x80 at checkpoint admission using inclusive XYZ
`004a61d0` on the base position, without an enabled test. The port already
has that gate in `canPlaceCheckpoint`, and main supplies normalized
`SceneEvents.zones`. There are **zero** authored `zone_nochkpnt` prefixes in
this corpus. The new loader normalization makes a correctly named future
record reach that existing handler; it does not establish runtime coverage
of an unshipped zone.

There are54 `zone_hole` prefixes in19 scenes. Their original camera clamp
uses0x100 and XZ-only membership; that separate correction and evidence are
owned by the parent task. Full zone behavior must not be inferred merely
from successful name/type normalization.

## Original endpoint fixture

`tools/native/emulate_camera_kill_zones.py` and
`evidence/native/camera-kill-zones-emulated.json` record56 complete
`0046d050` calls, four short latch sequences, five complete floor-producer
calls, six complete direct/archive reset cases,13 fall-voice prefix cases,
and nine original outer-dispatch steps. The original EXE SHA is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`;
the FPU control word is the observed0x007f. The capture log and report retain
the exact tool/source hashes and bounded invariant results.

The endpoint routine and both point predicates execute unchanged. Floor
cases execute all of `0045f4b0` with controlled `00444d60` geometry and sea
query leaves. Reset cases execute all of `00460600`; archive cases call
real `0046d2f0`/`00418140`, which invokes that reset. Only unrelated reset
observer leaves are intercepted. Fall-voice cases execute the real
`0046a7b0` prefix up to `004671c0`, plus actual emitter metadata routines
`0049e620`/`0049ea50`/`0049e950`. Journal-write leaves are captured; physical
sound mixing and playback are outside this fixture.

The original `004485b0` traces run that same player prefix followed by real
`00426eb0`/`0046d050`. Other subsystems, camera candidate generation and
final composition are controlled. Thus they establish the caller order
and whether the candidate search runs, not the complete player graph,
collision, camera projection, visible pixels or audible sound.

## Floor and animation distinctions

`566c7c` is the latest **floor-query success**. `00444d60` returns0 when its
selected polygon pointer is absent and1 when a polygon was selected; it
also overwrites the query point's Y with that floor. `0045f4b0` stores that
return directly. It is not `566198` (within-ten-units contact) or the input
air counter. The bounded floor at Y−1900 with playerY0 yields
`floorFound=1,grounded=0`. A miss yields `floorFound=0`. NoGravity exits
before the query/store and preserves either previous floorFound value.

After both kill-zone scans, `0046d050` also returns false when no floor was
found and **either source or target animation** equals configured FallAni.
The shipped FallAni is `fly`; it is not the DeathAni `falldie`. This can
freeze the camera endpoint even when the abyss/sea counter is0. Otherwise
the final return is `fallTicks==0`.

Disabled hero returns a zero target/origin and false before other branches.
An active angel returns its position plus the source camera-height offsets
and true, bypassing both kill latches and zone/fall checks. The ordinary
underwater branch raises target/origin from `waterHeight−HeadY` when that
is above the hero; membership still tests the original hero base point.
All56 endpoint cases leave health unchanged.

## Fall-voice timing

`00461220` loads `engine_fall`, the prepared
`waves.win/engine/fall.wav` (mono22050Hz source,43520 samples,
1.9736961451247166s, not looping). This is an asset rate, not a requested
device-output cap. The live producer is separate from animation sound.def.

At the beginning of each player update, before movement and the later
quarter graph, the sound block runs only with health>0 and kill2 latch0:

- It tests **target** animation only against FallAni. Source-only `fly`
  does not start the cue, unlike the camera source-or-target gate.
- If the emitter counter `578dbc` is0, the one-attempt latch `578dc0` is0,
  and `004a09f0` says the player is not below the active sea, it creates a
  positional emitter at the current base point, near512/far1024. Creation
  receives the counter pointer and sets the attempt latch even when sound
  is disabled and no emitter is created.
- An already-active fall emitter receives a position update each player
  tick. That branch does not repeat the sea test. If playback has completed
  (counter0) while the target remains FallAni, attempt1 prevents restarting.
- Leaving the target animation stops an active emitter and clears the
  attempt latch. Health≤0 or kill2 latch1 bypasses the entire block,
  including stop/update; neither condition is an immediate stop request.

Original `004485b0` calls player before camera. The controlled kill2 entry
trace starts a fall cue at tick1000, then sets kill2 in the camera. At1001
and1002 camera candidate search resumes (floor found, no other freeze),
while the existing voice receives no update or stop. The kill-only trace
keeps the endpoint frozen and continues moving the voice every tick.
Quarter-graph transitions were omitted from these dispatch fixtures; the
source order establishes that a new late target is seen by the camera that
tick and by this voice prefix on the following player update.

## Lifetime and implemented wiring

With hero enabled and model loaded, both direct `00460600` reset and real
archive load clear kill, kill2, floorFound and the voice-attempt latch.
They **retain the emitter counter and handle**; world/audio cleanup owns
emitter destruction. Disabled-hero reset only clears the fall counter;
model-not-loaded reset leaves these fields alone. These latches are not
serialized in the26-byte native player archive. A component replay may
preserve them, while native checkpoint/bonus reset must take the reset path.

The implementation keeps the original ownership boundaries:

1. Keep explicit player-owned `floorQueryFound`, `cameraKillLatched`,
   `cameraKill2Latched` and fall-voice attempt/handle state. Refresh
   floorQueryFound at the actual floor-return boundary, retaining it when the
   floor method is skipped or exits for NoGravity. Current `floorHeight`
   and `grounded` alone cannot represent all these cases. `TriangleWorld`
   sends the explicit query result through its floor callback and return;
   `NativeVehicles` sends the same result on its own floor path. The field
   describes the first floor query even when boarding changes the tail Y.
   An isolated adapter can supply an explicit finite/null floorHeight;
   absent floor metadata does not infer a fresh query from retained state.
2. Have the follow-camera policy evaluate the original early returns and
   latch ordering before endpoint search, then retain existing smoothing.
   Use the same prepared-coordinate conventions as the existing zone
   helper; the camera kill2 predicate is XZ-only, kill is XYZ.
3. Call an optional fall-voice producer at the player prefix with the existing
   managed sound API. Read emitter liveness from that API, not a timer
   guessed from cue creation; the existing sound allocator owns delayed
   admission/completion. Do not stop a voice merely when kill2 becomes1.
4. Clear the transient latches through the real player reset used by
   lifecycle/checkpoint/bonus restore, and include them only in component
   replay. `SceneEvents` includes `playerCameraPolicy` and the optional
   `playerFallVoice` only in replay. A native-world restore by itself retains
   them until the separate player-reset phase. Both the real checkpoint
   lifecycle and bonus player archive invoke that reset. Keep source
   ordering: voice before current-tick camera latching.

The port constructs `NativePlayer` only for an enabled, loaded hero. The
disabled/model-unloaded native reset rows document bypass behavior; they
are not represented as new browser loading paths. The target helper still
tests disabled-hero and angel branches directly. No zone branch changes
health, supplies a death animation, or guesses a retry deadline.

## Focused implementation checks

`tools/compare_camera_kill_zones.mjs` compares all56 original complete target
endpoint cases in both native and reflected Z conventions: **112/112 exact**
for target/origin, admission, both latches, retained floor result and health.
`evidence/native/camera-kill-zones-comparison.json` records the actual values
and current source hashes. This is not a full camera trajectory comparison.

The focused command was:

```sh
node --test tests/camera-kill-zones.test.js tests/camera-hole-zones.test.js tests/camera.test.js tests/vehicle-floor-admission.test.js
```

All25 checks passed, including seven new checks for original endpoints and
latch sequences, real camera endpoint freeze with continuing smoothing and
angel bypass, actual `TriangleWorld` deep-floor/miss/NoGravity behavior,
attached-vehicle result propagation, prefix order, component replay and
real native player-archive/checkpoint-lifecycle resets. The log is
`evidence/native/camera-kill-zones-focused-tests.txt`. The initial two test
expectation failures are preserved separately: reflected signed zero and
the camera's existing ten-unit endpoint approach, both corrected without
changing runtime to fit those assertions.

The original fixture still bounds floor geometry, movement tails, physical
sound playback and rendering as described above. The optional voice module
has its own focused sound tests maintained by the integrating task. No GPU,
browser, Wine session, source save or earned profile was used for this patch;
production build and affected runtime validation are separate work.

## Production integration, Cw89kEZO

The subsequent183-module build integrates the camera policy, retained floor
query result and separate falling voice. Its selected Level2 spawn-only
Chromium fixture uses ordinary forward/release controls. At observed530 the
player is `fly` with no floor, both kill latches clear and health100; the
falling cue reaches a real48000Hz WebAudio source with positive gains. Twelve
ticks later the camera endpoint is identical while its target falls234units.
This validates the ordinary no-floor/fall branch and production audio wiring;
it does not exercise an authored kill or kill2 zone in the browser. Their
branch/latch claims remain bounded by the112 native comparisons and focused
source checks above. `native-player-fall-voice.md` documents the successful
case and preserved route/test failures. No broad suite or Wine was repeated.
