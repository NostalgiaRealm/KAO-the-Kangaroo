# Level10 authored opening preparation

This is a detached CPU model on archived `index-C4EJp4cE.js`, not earned
Level10 progress or a native comparison. The genuine campaign remains in
Level09 on its frozen BJ build. No live player state, browser profile, save or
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
