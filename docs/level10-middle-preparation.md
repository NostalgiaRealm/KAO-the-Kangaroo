# Level10 middle-section preparation

This is static preparation using immutable `index-C4EJp4cE.js` source and
assets. The root-owned revised first narrow-crossing model subsequently
passed4065 at `[8570.218750,2032.255737,-16580.089844]`,100 health/20 coins,
grounded board/material3, with no fall, detach or unsupported system. That is
a synthetic source-model result, not earned Level10 play. Its velocity and
steering remain live at the endpoint; they must not be replaced by a nominal
heading or a stationary start.

The new static middle queries were prepared from proposed `[8600,-16600]`
before that crossing succeeded. They are not an exact replay from4065, and
their nominal start remains explicit in the immutable report. No player,
vehicle or running-script tick was executed by either new query tool.

## Bounded supported prefix

`tools/routes/level10-middle-approach-C4.json` contains six points, each with
radius50:

| X | Z | Source constraint |
|---:|---:|---|
|8820|−16720|Pass east of fixed tree348046 before going farther south.|
|9050|−16860|Pass east of tree353870 and west of rock380174.|
|9070|−17100|Finish passing the rock on its west side.|
|9400|−17400|Stay in the low track, west of large rock336858.|
|9560|−17750|Remain west of the tree pair343678/354078.|
|9630|−18100|End beyond that group, before the next large rock.|

Preserve the successful preceding model's held brake, four-tick observations,
velocity-heading steering with its external residual-turn prediction and650
deadband. No jump is proposed for these legs. The line is source-supported,
but steering feasibility and collision during actual movement remain untested.
Braking retains nonzero speed; this endpoint is not an unattended safe wait.

Across these first six static segments,321 initialized samples cover the
centre and ±60-unit lateral lines at no more than20-unit longitudinal spacing.
All find material3; floorY ranges2010.458..2049.421 and normalY is at least
0.986987. All source-style board sphere probes are clear (radius10 atfloor+20,
object mask21, board380858 ignored). Exact clipping of the centreline's XZ
projection against authored material3 triangles leaves no uncovered interval.
This supports a no-jump geometric corridor, not swept clearance or a guaranteed
tracking-error envelope. The new4065-to-first-target connection still needs the
root's bounded movement test.

## Withheld extension and next collectible

The initialized cross-sections extend throughZ−19800. The material3 track
remains continuous in the region; no missing support interval was found along
the queried nine-segment line. Nevertheless its last three proposed westward
legs are **withheld from the route**. They avoid collision geometrically but
climb the steep half-pipe wall, reaching normalY0.349422 and centrelineY2267.326
before descending. Across the full ±60 strip, height reaches2424.889. Static
support alone is insufficient reason to hand off that detour as safe controls.
The complete query remains retained; it is not a failed motion run, since no
motion was executed.

The next major obstacle is fixed rock `kmien1b7`/372650, initialized bounds
X9731.758..10249.330,Z−19075.063..−18526.107,Y1902.768..2741.534. Animated
tree339726 is west of it near `[9532.943,1928.515,-18963.133]`; its future pose
has not been advanced. The corridor around this pair needs separate geometry
and a fresh successful preceding movement state, rather than extension of the
withheld steep-wall line.

The next ten-coin item is index1 at
`[9891.379883,2156.409912,-19634.009766]`. Direct authored triangle-plane
evaluation at that XZ gives two distinct supports: ordinary low track109148
atY1764.890 and raised ramp `detach100`/310676 atY2106.410. The coin is50 units
above the ramp and391.520 above the low track. Thus merely reaching its XZ on
the low track does not establish collection. Cross-sections show the raised
ramp nearZ−19300..−19600 and lower track after it; jump admission, launch,
crest handling, collection and landing are all outside this preparation.
No blanket claim that the entire course needs no jumps follows from the first
flat prefix.

## Evidence and scope

- `tools/plan_level10_middle_geometry.mjs` →
  `evidence/browser/level10-middle-geometry-C4EJp4cE.json` and `.log`:
  33 initialized cross-sections plus obstacle bounds; one0.24-second query.
- `tools/plan_level10_middle_line.mjs` →
  `evidence/browser/level10-middle-line-C4EJp4cE.json` and `.log`:
  the nine-segment line,561 queries and exact projected coverage;
  one0.22-second query. Only segments0..5 are handed off.
- Executed copies/manifests:
  `frozen-planner-C4EJp4cE-plan_level10_middle_geometry-b50b38da.json` and
  `frozen-planner-C4EJp4cE-plan_level10_middle_line-26abaa20.json` under
  `evidence/browser`.
- Prior successful motion:
  `level10-authored-first-descent-first-gap-smooth-C4EJp4cE.json`; its separate
  earlier failed crossing remains preserved.

Queries include initialization and posed proxy collision at the initialized
frame, with original asset/source hashes. They do not advance future animated
poses, simulate control or pickups, alter a save, or run native/browser code.
The root opening planner and all product files remain unchanged by this work.

## Subsequent bounded movement and revised arrival gate

The first six-point motion candidate did not reach its third point9070/−17100.
It remained healthy and grounded through its first pass, but missed that
point by102.90 units at4253 and subsequently circled onto the wall until the
6269 budget. This retained failure is an external route/admission issue, not
an unsupported-floor or product-defect claim.

The revised root model preserved the steering target9070/−17100 and added
an independent arrival gate centred9170/−17110 with radius50. Its admission
at4245 matched the old trace's exact position, so the preceding steering was
unchanged. It then steered the longer arc9380/−17550,9560/−17750,9630/−18100.
The initialized gate-to-arc query has180 centre/±60 samples, no missing
material3 or board probe contacts, and no projected gap. Its centreline is
gentle (normalY≥0.986987), but part of the outer−60 sample line touches a
steeper face (normalY0.625569); the strip is a support/clearance observation,
not uniformly flat ground.

The revised movement passed4497 at
`[9642.2109375,2033.5233154296875,-18053.8203125]`,100 health/20 coins,
grounded board/material3, without detach, fall, pending request or unsupported
system. Evidence is `level10-authored-first-descent-middle-smooth-C4EJp4cE.json`;
the failed report and `level10-middle-first-miss-C4EJp4cE-manifest.json` remain
preserved. These are synthetic source-model observations, not earned play.
The next bounded rock/ramp preparation is in
`docs/level10-third-pickup-preparation.md`.
