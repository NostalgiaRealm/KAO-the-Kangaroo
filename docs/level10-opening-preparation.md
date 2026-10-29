# Level10 authored opening preparation

This is a detached CPU model on archived `index-C4EJp4cE.js`, not earned
Level10 progress or a native comparison. This preparation began while the genuine campaign was in
Level09 on frozenBJ. Level09 has since completed onCRP; the separate earned
Level10 entry142 is now observed. No live player state, browser profile, save or
original installation was changed by these commands.

`tools/plan_level10_opening.mjs` uses the unmodified authored spawn, a fixed
planning seed1 and synthetic100health/3lives/0coins/1checkpoint. The frozen
runner verifies the C4 product source before copying it; each result identifies
that source manifest and hashes every loaded asset and the executed tool.
It includes scene initialization, posed proxy/static collision, original
floor/body boarding, vehicle motion/animation, player local phase and cached
controls, camera, pickups, surface effects and falling. There are no active
enemies in this stage. Audio, physical input delivery, viewport culling,
vehicle effect emitters, process-global RNG history and full death/retry or
presentation are excluded. Particle groups are treated visible. The adapter
does not claim a complete runtime-state replay.

Three separately retained bounded candidates ran:

| Candidate | Result |
|---|---|
| `boarding` | Entry completes at121. Up+Jump acquires the authored board during tick236; the post-dispatch observation is237. Release for32 ticks ends at269 with100health, no fall or detach. |
| `first-descent` | Same opening, then a geometric left-side route. Fatal sphere contact at504 hits authored static sign `zakaz_wjazdu0`, owner28872. Health becomes0. The failed route and its contact faces are retained. |
| `first-descent-right-corridor` | The sign's actual bounds and nearby tree origins guide one revised route. It reaches913 at `[7437.232,2760.477,−6687.338]`,100health, no fall/detach and0coins. It stops near the first ten-coin item; that item has not been collected. |

The descent controller observes every4 ticks, holds brake, and steers using
the current velocity heading rather than the lagging hero yaw. Arrival radius
is100, turn deadband650 native yaw units and the bounded descent budget1300
ticks. Normal braking still maintains nonzero speed; the candidate stops by
ending its isolated simulation, not by claiming neutral controls halt the
board. Its five revised targets are recorded in the result. These are planning
inputs, not demonstrated instructions for the future live run.

The exact reports/logs are
`evidence/browser/level10-authored-{boarding,first-descent,first-descent-right-corridor}-C4EJp4cE.{json,log}`.
The executed tool copies remain in each frozen-planner workspace and their
digests are in the corresponding manifests. No general test suite, browser
matrix, build or original-game session was repeated for this preparation.
The initialized finish queries are a separate scope in
`level10-finish-preparation.md`, which also records a static review finding no
concrete boarding-order defect within this adapter's declared exclusions.
`level10-opening-candidates-C4EJp4cE.png` plots the retained failed and revised
paths; drawing it did not rerun either simulation.

Before applying a route to earned play, observe its actual entry, phase,
vehicle/control state and source bundle. Preserve discrepancies; the
synthetic tick numbers and health/inventory must not be injected into it.

## First ten-coin pickup extension

One later source-only candidate, `first-descent-first-ten`, keeps the successful
right corridor, braking and four-tick observation cadence unchanged. Only the
last arrival radius changes from100 to20, with an explicit guard requiring the
actual ten-coin pickup. It extends the prior endpoint913 to929, collecting item3
and ending grounded on the authored board/material3 at
`[7480.3427734375,2787.953369140625,-6745.509765625]`,100health,10coins and no
fall/detach or unsupported systems. This remains synthetic C4 CPU preparation,
not earned Level10 play. The board is still moving when the isolated simulation
ends; neutral input is not a safe pause. No game build, broad tests or runtime
session accompanied this one bounded extension.

The report is `evidence/browser/level10-authored-first-descent-first-ten-C4EJp4cE.json`;
its matching log and frozen-planner manifest preserve the executed tool/source.

## Second pickup and first narrow-crossing approach

The next `first-descent-two-tens` candidate collects item0 (20total coins first
observed2249) but later fails at2380 against static obstacle `detach131100`,
owner308972/face3. Its final20-unit waypoint radius was never reached: the nearest
retained observation is26.166units away at2261. The controller therefore keeps
steering back toward an already collected item and eventually hits the obstacle.
The executed candidate remains failed, with the full trace and fatal detach.

Read-only `tools/analyze_level10_second_pickup.py` identifies an earlier grounded,
healthy2257 boundary with20coins and30.876units to the target. This analysis did
not repeat the simulation or reclassify the failed run as a complete success.
A35-unit route-controller radius is supported by that retained observation;
it changes no pickup radius, physics or original game rule.

One new continuation, `first-descent-first-gap-approach`, uses that35-unit admission
at item0 and adds six supported geometry waypoints. It reaches3473 at
`[7613.83642578125,2047.862548828125,-14207.169921875]`,20coins,100health, grounded
on the board/material3, with no fall, detach, pending or unsupported system.
The first two-pickup prefix reaches2257 exactly as predicted from the retained
trace. This ends before the first narrow crossing; it does not establish that
crossing, a complete course, a stationary board or earned Level10 progress.

The new reports/logs use `level10-authored-first-descent-two-tens-C4EJp4cE` and
`level10-authored-first-descent-first-gap-approach-C4EJp4cE`. Prefix analysis uses
`level10-second-pickup-prefix-C4EJp4cE`. Frozen-planner manifests retain the exact
executed tool and unchanged product snapshots. No game build or test suite ran.

## First narrow-track motion failure

One `first-descent-first-gap-crossing` motion candidate adds the separately
reviewed support line in `level10-first-gap-preparation.md`. Its retained
samples through3473 are exactly equal to the passing approach. The next three
waypoints pass3553/3617/3677, but the direction reversal after the rock starts
while the board still has westward velocity and steering inertia. The board
does not enter the50-unit arrival radius around `[7760,-15300]`: its nearest
retained observation is171.26units away. The first sampled loss of ground is3725;
the authored `detach8` obstacle/302356 fatally detaches it during3768, observed3769.
The failed candidate retains20coins and a native fall counter of0; the vehicle
obstacle is the recorded cause of death.

`tools/analyze_level10_first_gap_failure.py` reads this trace without replaying
it, verifies the unchanged3473 prefix, and records the40-tick observed delay
from right-turn input to nonnegative X velocity. This is a route-controller
failure, not evidence that original vehicle physics should change. Projected
support and sampled static clearance do not establish dynamic steering.

A separate smoothed candidate starts the eastward approach earlier and uses
the source steering decay to anticipate the residual turn when choosing keys.
It changes only the external planner. Its new line has less clearance from
rock379946; the old±60-unit sampled corridor does not transfer to it. Its motion
outcome is recorded separately below. No full suite, build, native session or
earned Level10 run accompanies these route candidates.

## Revised narrow-track continuation

The single `first-descent-first-gap-smooth` candidate passes all nine revised
waypoints and ends4065 at `[8570.21875,2032.255737,-16580.089844]`,100health,
20coins, grounded on the authored board/material3, with no fall, detach,
pending or unsupported system. It makes no jump. All retained samples from
the unchanged opening through3473 remain exactly equal to the prior approach.

The external key selector anticipates neutral steering with a first-order
heading lead derived from the source decay: strafe decays0.9 every4ticks and
turnScale is0.02 per tick. Its approximate remaining turn is therefore
`40 * 0.02 * strafe / horizontalSpeed` radians. This estimate selects ordinary
left/right/brake inputs; it never changes motion or player state. Both the
smoothed line and this input prediction changed together, so the run does not
isolate their individual contributions.

The nearest retained four-tick trajectory sample is59.256units in XZ from
rock379946's initialized bounding box, at3693. This is a sampled diagnostic,
not a continuous swept-clearance bound. The actual source collision checks
run every simulated tick and record no obstacle contact or damage. The board
is still moving at termination; this is not a stationary pause, complete
snowboard course, native comparison or earned Level10 result.

The report/log are `level10-authored-first-descent-first-gap-smooth-C4EJp4cE`;
the external route is `tools/routes/level10-first-gap-smooth-C4.json`. The
failed original candidate and its diagnosis remain separately retained.

## Middle fan: retained missed-waypoint candidate

`first-descent-middle-approach` preserves the exact successful prefix through
4065 and reaches its first two new targets at4121 and4181. It fails to enter
the50-unit radius around the third target `[9070,-17100]`. The first-pass
minimum is102.898units at4253, position `[9172.514,2028.453,-17108.881]`,
grounded at100health/20coins. Continuing to chase the missed point causes
circling onto the half-pipe wall; the candidate reaches its6269 time budget
without completing the route. Health remains100, native fall0 and no detach.
It is retained as a failed route, not a passing traversal or a physics defect.

`tools/analyze_level10_route_miss.py` reads the retained observations, verifies
the exact4065 prefix and identifies the first local distance minimum without
replaying the motion. The next external-route proposal uses that already
observed supported first pass and a longer following arc. The initialized
middle geometry remains useful, but its straight segments alone did not
establish that the moving board could meet each tight waypoint.

## Revised middle continuation

`first-descent-middle-smooth` passes at4497, position
`[9642.210938,2033.523315,-18053.820313]`, with100health/20coins, grounded
board/material3, no fall/detach and no pending or unsupported system. It retains
the previous steering target `[9070,-17100]` until reaching a separate50-unit
arrival gate centred on `[9170,-17110]`. The gate passes4245 at exactly the
previous failed candidate's healthy position; changing the steering target
earlier would not preserve that trajectory. All retained motion samples through
4245 match the failed run exactly. The subsequent longer arc reaches4357,
4417 and4497.

This separates external steering and route admission; it does not change a
game collision, pickup radius, movement rule or player state. A new external
receding-target guard also prevents a missed waypoint from consuming the whole
planning budget: after coming within180, moving60 farther away for more than24
ticks rejects the candidate. That guard does not trigger in this passing run.

The initialized gate-to-arc query is case0 in
`level10-rock-ramp-line-C4EJp4cE.json`. Its180 centre/±60 samples have material3
support and clear original board spheres. The centreline's minimum normalY
is0.986987; part of the outer strip reaches0.625569, so that strip is not
uniformly gentle. Static support and the actual motion result are separate
evidence. No full course, stationary stop, native or earned Level10 result is
claimed. The next large rock and raised third pickup remain ahead.

## Third-pickup first approach: bounded miss

The `first-descent-third-pickup` candidate preserves the successful4497 prefix,
passes the large rock/tree corridor and reaches its next three points at4569,
4637 and4733. It then misses `[9800,-19250]`: the first local distance minimum
is103.712units at4777, grounded at `[9711.756,1846.637,-19304.490]`. The external
receding-target guard stops at4817, on the raised ramp at
`[9858.197,1935.060,-19406.492]`, with100health/20coins and no fall/detach.
The third pickup is not collected; explicit collected indices remain0/3.

This rejected route does not continue circling for the7200-tick budget. Its
read-only miss analysis preserves the earlier healthy first pass and exact
4497 prefix. A separate arrival gate near that pass, followed by a direct
coin approach, is being assessed as a new external-route candidate. No source
physics, item location or pickup radius changes follow from this planning miss.

## Third pickup: revised arrival gate passes

`first-descent-third-pickup-gate` passes4853 at
`[9876.842773,2077.936523,-19603.876953]`,100health/30coins, grounded on the
board with material3, fall0 and no detach/pending/unsupported system. Collected
pickup indices are0/1/3. The external route retains steering toward9800,-19250
until admitting the observed gate9712,-19304 at4773, then aims directly toward
the original coin at9891.379883,-19634.009766. It uses ordinary board controls
and held braking; source physics and pickup bounds are unchanged.

Evidence is `level10-authored-first-descent-third-pickup-gate-C4EJp4cE.json`
and its log, with frozen planner manifest
`frozen-planner-C4EJp4cE-plan_level10_opening-afd22006.json` and route
`tools/routes/level10-third-pickup-gate-C4.json`. This is synthetic authored-spawn
planning on archivedC4, not an earned run, native comparison or full-course pass.
The ramp crest and following approximately400-unit downstep remain untraversed.
