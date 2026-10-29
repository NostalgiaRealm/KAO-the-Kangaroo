# Floor vehicle admission and the attachment tail

This follow-up closes the controlled floor-admission boundary in the stored
control/boarding fixture. It does not reinterpret the mixed CKzThVmZ browser
result or the earned route. Root preserved that source/runtime snapshot and
its five passing vehicle entries plus the Level27 failure before these edits.

## Original order

The full `0045f4b0` routine first chooses ordinary or already-attached gravity
and decrements velocity. Attachment later in this call does not change that
choice. The first `00444d60` query uses mask9 and an upper limit50 above the
pre-gravity position. Its output point.Y becomes the selected floor height.
The first material, normal and `00566b64` floor height are retained.

At `0045f9e3`, playerY above firstFloorY+10 clears the owner/category globals.
The admission branch at `0045fb6e` then requires local phase0, no existing
ride, a nonzero category1 owner, owner flag0x2000 and no0x80000000 flag.
`00444d60` uses category0 for static/pushable objects and category1 for
moving/proxy objects. A floor anywhere below the player is insufficient.

The second mask16 query receives the same point, so its initial Y is the
first floor height. A successful query changes that point again, including
when its material rejects boarding. Materials2/3 admit `0045f320`, which
copies the ride's position and yaw while retaining ordinary gravity velocity.

The final `0045ff48..00460065` tail applies to that copied pose. If its Y is
at most the second query height+1, Y snaps and velocity becomes zero.
Otherwise the old gravity displacement is added, with Y clamped at the
second height. The latter clamp does not itself zero gravity velocity.
Only afterward does the dispatcher run water and vehicle movement.

For example, first floor100, underlying floor99 and ride position100 produce
Y99 after attachment. A ride positioned110 instead yields107 from velocity−3.
First floor100 and second floor140 snap to140. PlayerY110.001 above first
floor100 performs no second query and does not board. Rejected material0
at second floor99 still changes the tail height to99.

## Runtime boundary

`TriangleWorld.floorAt` now retains the native selected-owner category.
Production `NativeProxyCollision.part.kind` is `proxy`, and
`OriginalScene.updateCollisionWorld` preserves it through `updateDynamicPart`.
An affected test loads the shipped snowboard collider and verifies its real
selected floor has category1.

`floorVehicleCandidate` requires the grounded category1 owner, queries from
firstFloorY, and records `floorAdmissionQueried`/`floorTailHeight` on the
surface record. `beforeFloorTail` commits attachment and the new
`applyPlayerFloorBoarding` helper applies that tail. `afterFloor` retains
water, sliding/vehicle displacement and the later body gating. Main's
wrapper passes those phases in order; body-contact candidate priority is
unchanged. Input contact classification uses the first floor, while its
ground-event tail uses the copied pose and reused query height. The later
ordinary fallback snap must not overwrite this resolved height.

## Bounded evidence and checks

`tools/native/emulate_vehicle_floor_admission.py` executes complete
`45f4b0`, `444d60` and `45f320` from the preserved original executable under
the measured007f gameplay FPU state (trig initialization027f). Only
`444e90` polygon/owner selection and unrelated sea/damage/activation/audio
leaves are controlled. The original query itself clears outputs, computes
the ceiling and writes point.Y. This is not a full-scene geometry, damage
or route replay.

The63 cases cover the contact-height boundary, phase/category/owner flags,
query miss and ceiling, all six tested second-floor materials, differing
ride heights and gravity velocities. Ordinary gravity0.2 differs from the
explicit ride profile0.75, proving that admission retains the earlier
ordinary gravity decrement. The initial draft that controlled the entire
query remains in `vehicle-floor-admission-controlled-query-draft.json`;
the stronger complete-query fixture produces identical results.

`tools/compare_vehicle_floor_admission.mjs` executes the actual runtime
admission/tail helpers, TriangleWorld phase hooks, NativePlayer floor-input
latches and NativeVehicles attachment. All126 comparisons are exact across
both Z conventions. On a first-query miss, the native retained floor-height
global is excluded explicitly: the collision API represents absence using
−Infinity, so both report fields are null rather than fabricating a value.
The original raw results remain untouched.

Three focused floor tests also exercise the full NativePlayer update with
real two-owner TriangleWorld geometry in both Z conventions. They verify
attachment, no attachment while airborne, mismatched first/second heights,
material rejection, retained first material, ordinary admission gravity and
displacement after the resolved tail. The earlier540 stored-control rows
still pass, as do real lifecycle/checkpoint and player-archive cache-clear
assertions.

The affected validation consists of17 boarding/acquisition/archive/lifecycle
tests (including the three floor tests) and34 floor/input/water/reflection
consumer tests:51 distinct relevant tests passed. The latter log is
`evidence/native/vehicle-floor-consumers-tests.txt`; the final three floor
tests are in `vehicle-floor-admission-tests.txt`. Main syntax checks pass.
No full suite, build, browser, Wine or GPU run was performed in this batch.
