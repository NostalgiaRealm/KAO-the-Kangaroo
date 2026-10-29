# Level10 large-rock and raised-coin approach

The new route is conditional source preparation on immutable C4 source and
assets. It starts at the root-owned **synthetic** middle-model endpoint4497,
`[9642.2109375,2033.5233154296875,-18053.8203125]`, with100 health/20 coins and
a grounded material3 snowboard. This is not an earned Level10 observation.
The preceding model's complete velocity, steering and player state must carry
forward; the geometry query only borrows its position.

`tools/routes/level10-third-pickup-C4.json` contains six points, each radius35:

| X | Z | Purpose |
|---:|---:|---|
|9650|−18400|Enter the west low-track corridor.|
|9650|−18700|Pass west of fixed large rock372650.|
|9660|−19150|Clear the rock's southern end before turning east.|
|9800|−19250|Approach the base of raised ramp310676.|
|9891|−19400|Continue up the ramp toward the coin.|
|9891.379883|−19634.009766|Coin index1; arrival also requires total30 coins.|

Retain the preceding external controller, brake, four-tick observations and
source-derived residual-turn prediction. The proposed input has no Space.
Waypoint radius is an admission condition, not a bound on tracking error.
Braking retains motion, so the route endpoint is not a neutral parking place.

## Initialized clearance

`tools/plan_level10_third_pickup_geometry.mjs` performs initialization and
posed collision queries only. Its single successful run took0.22 seconds;
there are no player, vehicle or running-script updates. All276 samples on
centre and ±40-unit lateral lines, at no more than20-unit longitudinal
spacing, find material3 and clear the board's radius10 sphere at floor+20
(object mask21, owner380858 ignored). Floor queries use mask24. Exact clipping
of the centreline's XZ projection against authored material3 triangles leaves
no uncovered interval. This is not swept collision validation.

Before the ramp, floor normalY is at least0.974233. Minimum sampled distance
to an initialized proxy's XZ AABB is65.657 on the centreline and25.710 across
the lateral strip. The closest object is animated tree339726, queried only at
frame0. Fixed rock372650 occupies X9731.758..10249.330 and
Z−19075.063..−18526.107. Tree339726 occupies X9474.704..9589.223 and
Z−19018.636..−18918.794 at initialization, creating the bounded narrow west
passage. Actual source-model event/render/collision updates advance all20
playing trees; this static query does not reproduce their eventual poses.

The earlier westward line throughX9340/9360 was withheld because it climbed
the steep track wall (normalY down to0.349422). An east bypass nearX10300 is
also substantially steeper than this low west corridor. A first initialized
west-line query turned east atZ−19050: real probes were clear, but its diagonal
passed only44.734 units from the large rock's AABB. The revision delays that
turn toZ−19150; the diagonal's minimum centre distance is102.776. Both reports
remain retained. Neither line has been motion-tested by this geometry work.

## Ramp height and jump scope

Coin index1 is `[9891.379883,2156.409912,-19634.009766]`. At that XZ the raised
ramp310676 has floorY2106.410, exactly50 units below the item; underlying
track109148 is atY1764.890,391.520 below the item. Reaching its XZ on the low
track therefore does not establish collection.

The approach passes continuously over low-track owners114080,112752 and
111306 onto ramp310676. In the sampled centre profile, the low floor is
Y1834.581 at `[9810.111,-19266.667]`; the next sample has ramp floorY1840.054
at `[9820.222,-19283.333]`. There is no projected unsupported gap. The ramp's
normalY is about0.798648, with travel slope about0.740Y per unitXZ on the
entry diagonal and0.707 on the final almost-south leg. These are appreciable
inclines, distinct from the gentle bypass. Static geometry gives no reason
to require a manual jump before this pickup, but it cannot establish vehicle
floor retention, automatic launch, speed, pickup timing or subsequent landing.
The route ends at the coin and contains no unverified post-crest extension.
The root-owned bounded movement candidate must settle those questions.

## Coins, saved time and eligibility

The immutable scene contains **ten** type6 pickups, each worth10 coins and
visible on every difficulty: total100, matching the configured requirement.
Four items in an early geometry subset were not the full authored inventory.
See `docs/level10-route-survey.md` for all ten original positions.

Existing native evidence distinguishes normal completion, EXTRA eligibility
and the separate ride-time record. `evidence/native/pseudocode/004b18e0.c`
and `evidence/native/progression-reference.json` show the EXTRA predicate:
Normal/Hard, no cheats, all30 regular levels unlocked, and each level's
main+bonus coin count meeting its configured requirement. It does not read a
vehicle timer. `docs/original-behavior.md` and `docs/campaign-integration.md`
record that the five saved ride-time slots retain the **greatest** tick count
for campaign indexes2,9,14,21,26; `src/game/campaign.js` and
`src/game/native-save.js` implement that separately. It is not a fastest-time
or missing-coin substitute. Level10's shipped exit script has no coin gate or
countdown/results commands. This review used existing source/native notes;
no new original-code probe or campaign completion was performed.

## Provenance

- Revised query/report/log:
  `tools/plan_level10_third_pickup_geometry.mjs`,
  `evidence/browser/level10-third-pickup-geometry-C4EJp4cE.json` and `.log`.
- Executed source/tool manifest:
  `evidence/browser/frozen-planner-C4EJp4cE-plan_level10_third_pickup_geometry-c31c986b.json`.
- Retained first query:
  `evidence/browser/level10-rock-ramp-line-C4EJp4cE.json`, `.log`, and
  `frozen-planner-C4EJp4cE-plan_level10_rock_ramp_line-bbc91956.json`.
  Its first case checks the separate middle arrival-gate connection; its
  second case is the earlier tighter rock corner.
- Two initial isolated query-adapter failures are retained separately:
  `level10-rock-ramp-line-C4EJp4cE-adapter-failed.log` and
  `level10-rock-ramp-line-C4EJp4cE-schema-failed.log`, with executed manifests
  `658bdd56` and `3fcb7648`. They were object lookup/scene field mistakes,
  corrected before the successful report; neither is a gameplay failure.
- Successful preceding movement:
  `evidence/browser/level10-authored-first-descent-middle-smooth-C4EJp4cE.json`.

Only syntax and route/provenance parsing were checked for the new files.
Product code, the root motion planner, native installations, browser state
and saves were unchanged by this work.
