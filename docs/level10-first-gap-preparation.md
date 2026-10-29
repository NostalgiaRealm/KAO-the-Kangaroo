# Level10 first narrow-track preparation

This is immutable `index-C4EJp4cE.js` source-model preparation. It is not an
earned Level10 visit, a native run, or a completed snowboard-course claim.
The prior successful synthetic opening ends at3473, position
`[7613.836426,2047.862549,-14207.169922]`, grounded on the authored board,
100 health/20 coins/fall0. The board remains moving under Normal braking.
No state was transferred into a live run.

The authored cross-section report initially called this a gap approach, but
its low material3 ribbon continues through the narrow section. A separate
higher bank appears aroundX9250/Z−16100; treating that bank as the next target
would create an unnecessary cross-gap jump. The proposed route instead follows
owners120956 and119608. It does not need a jump to bridge a missing ground
interval along its geometric centreline. Vehicle contact, steering feasibility
and crest behaviour still require the single bounded motion model.

## Proposed controls and line

`tools/routes/level10-first-gap-C4.json` contains these exact waypoints, each
with radius50. Preserve the prior opening's four-tick observations,
velocity-heading steering,650-unit deadband and held brake; request no jump.
Preserve damage, native fall-counter, detach and unsupported-system guards.

| X | Z | Purpose |
|---:|---:|---|
|7620|−14600|Continue near the existing valley centre.|
|7585|−14900|Set the western approach before the rock.|
|7610|−15160|Stay west of rock379946.|
|7760|−15300|Turn east after passing its southern extent.|
|7940|−15500|Follow the curving narrow ribbon.|
|8200|−15800|Remain on the same low support.|
|8380|−16100|Enter the approximately300-unit-wide section.|
|8440|−16300|Continue on119608, ignoring the separate higher bank.|
|8520|−16500|Follow the widening exit.|
|8600|−16600|End this bounded continuation on the same ribbon.|

The sampled narrowest authored cross-section is300.93 units wide atZ−16200.
The earlier100-unit waypoint radius would permit greater corner cutting;
radius50 limits admission uncertainty but is still a route-controller setting,
not an altered collision or pickup radius. It is not a guaranteed tracking
error bound. Normal braking does not stop the snowboard, so completing the
isolated model must not be described as a stationary safe wait.

The fixed rock `kmien1b5`/379946 spansX7749.077..7917.060 and
Z−15172.495..−15015.437 in its initialized pose. The western approach avoids
it; early diagonal steering toward the section midpoint is not the proposed
line. Nearby trees343054 and353662 are also fixed in the initialized report.
No future moving-proxy pose has been assumed.

## Bounded geometry check

`tools/plan_level10_first_gap_line.mjs` runs only scene initialization and
archived geometry queries. It never constructs or advances a player, board,
physics tick or running script. The frozen runner preserves its executed copy
and source manifest. The one run completed in0.21 seconds.

For each of the ten line segments, clipping its XZ projection against every
authored material3 triangle with upward normalY≥0.25 finds continuous interval
coverage, with no uncovered interval. This exact projected coverage is separate
from the sampled height/obstacle checks and does not itself prove a continuous
three-dimensional surface.

The initialized world then supplies456 floor/obstacle queries, at no more than
20-unit longitudinal spacing on the centreline and ±60-unit lateral lines.
All find material3 on owners120956/119608, with floorY2007.091..2051.750 and
minimum normalY0.978351. All source-style board sphere probes are clear:
radius10 at floorY+20, object mask21, ignoring the board owner380858. The floor
mask is24. These results include initialized posed proxy collision but do not
prove swept clearance, steering response or dynamic traversal. No simulation
or parameter sweep accompanied them.

## Retained evidence

- Prior endpoint: `level10-authored-first-descent-first-gap-approach-C4EJp4cE.json`
  and `level10-first-gap-approach-C4EJp4cE-manifest.json`.
- Parent cross-section query: `level10-first-gap-geometry-C4EJp4cE.json`, generated
  by `tools/plan_level10_gap_geometry.mjs`; its executed source provenance is
  `frozen-planner-C4EJp4cE-plan_level10_gap_geometry-bc90bb43.json`.
- New line query: `level10-first-gap-line-C4EJp4cE.json` and matching `.log`;
  executed source provenance is
  `frozen-planner-C4EJp4cE-plan_level10_first_gap_line-bb7066d4.json`.
- Proposed points/constraints: `tools/routes/level10-first-gap-C4.json`.

All reports are under `evidence/browser`. They retain original asset hashes,
tool hashes and exact source bundle. The root-owned opening planner was not
modified. This document ends before any new crossing-model outcome.

## Subsequent root-owned movement results

The first movement extension using the initial waypoint line failed at3768,
post-dispatch3769. It passed its first three new waypoints but missed the next
`[7760,-15300]` target while residual westward steering remained; it left the
west edge and hit static `detach8`/302356. The failed report is
`level10-authored-first-descent-first-gap-crossing-C4EJp4cE.json`. Static
centreline support did not establish that the controller would track it.

The root then retained that failure and tried one smoothed external line with
residual-turn prediction, leaving source physics unchanged. This separate
model passed4065 at `[8570.218750,2032.255737,-16580.089844]`,100 health/20 coins,
grounded board/material3, with no fall, detach, pending or unsupported system.
Its exact3473 opening prefix remained unchanged. The minimum sampled
centre-to-rock-AABB XZ distance was59.256, not a continuously swept clearance
guarantee. Report `level10-authored-first-descent-first-gap-smooth-C4EJp4cE.json`
contains the revised controls and executed provenance; it does not replace the
original route JSON or its static evidence. This is still a synthetic source
model, not earned Level10 progress.
