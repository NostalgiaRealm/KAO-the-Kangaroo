# Level11 remaining moving-stone edges

Static survey of immutable D7 scene and archived D7 collision/motion code.
No live access, control inputs or earned traversal. Generated details:
`evidence/native/level11-rest/water-edge-candidates.json`; reproduction:
`node tools/level11-rest-water-edges.mjs`.

Each point below is X,Z and records the original static survey. The18-unit
inset is a supported foot position, **not a safe movement-control target**.
An actual pal4 approach overran it during ordinary deceleration and fell;
see `evidence/browser/level11-pal4-edge-route-audit.json`. The current route
files stage nearer each center and release movement for32ticks before facing:
`level11-first-water-detached-candidates.json`,
`level11-second-water-braking-candidates.json`, and
`level11-upper-water-braking-candidates.json` under `tools/routes/`.
Their landings and timing must still be checked against each fresh actual
state. The table remains useful geometry evidence; its takeoff points must
not be sent as the old approach targets. Terminal route checks now reject
unsupported final pauses. Do not use the center-to-center route as continuous
controls.

| Chain / jump | Takeoff X,Z | Landing X,Z | Horizontal gap |
|---|---|---|---:|
| First bank→pal4 |8865.23,-2316.18|9040.30,-2308.32|175.25|
| pal4→pal5 |9139.80,-2315.59|9353.20,-2358.41|217.65|
| pal5→pal6 |9451.87,-2364.33|9655.13,-2349.67|203.79|
| pal6→pal7 |9748.67,-2325.14|9931.33,-2235.86|203.31|
| pal7→pal8 |10005.31,-2175.70|10126.69,-2023.31|194.82|
| pal8→island |10187.25,-1944.07|10253.74,-1853.31|112.51|
| Island→pal9 |10473.05,-1565.96|10595.10,-1422.64|188.25|
| pal9→pal10 |10668.80,-1357.77|10825.20,-1257.23|185.93|
| pal10→pal11 |10911.17,-1216.32|11100.59,-1154.76|199.17|
| pal11→pal12 |11194.21,-1131.22|11366.79,-1099.78|175.42|
| pal12→pal13 |11466.72,-1092.89|11636.28,-1099.11|169.67|
| pal13→bank |11740.75,-1100.83|11887.00,-1100.36|146.25|
| Upper bank→pal14 |12369.73,-3730.08|12520.98,-3730.18|151.25|
| pal14→pal15 |12626.48,-3730.21|12795.98,-3730.21|169.50|
| pal15→pal16 |12901.48,-3730.21|13084.98,-3730.21|183.50|
| pal16→pal17 |13190.48,-3730.21|13354.98,-3730.21|164.50|
| pal17→bank |13460.48,-3730.18|13605.73,-3730.09|145.25|

The first-chain pal4→pal5 jump is the longest remaining edge candidate.
The island connection between pal8's landing and pal9's takeoff is separate
ground movement with the authored penguin; the table does not verify it.

## Timing constraints

Tracks have160 frames, four ticks/frame, a640-tick period. Frame0 is highest;
frame80 is lowest; frames0–80 descend,80–160 rise. There is no high plateau.
Pal4–13 center tops range -358.505 to-495.505 (137 units). Pal14–17
range -116.505 to-286.505 (170 units). Edge support is about0.1–0.2 lower.

**Correction to the previous handoff:** `o_palEven.vPause(F):80` schedules
80 script frames, hence320 ticks, not80 ticks. Archived
`src/game/events.js:140` uses `due=tick+delay*4`. Adjacent even/odd stones
are nominally half a cycle apart once both are running. Actual captured
frame/playing/lastTick remains authoritative after suspension or restore.

Use `q=4*frame+(globalTick&3)` for a playing stone's current phase, then the
source motion update to advance it; do not substitute wall time or assume
the scene's initial tick survived bonus/checkpoint restoration. For adjacent
stones at nominal separation, destination phase at arrival is
`(q+320+flightTicks)%640`.

The following are geometric screens only: destination top no more than20
units above departure top. Flight times80/100/120 ticks are assumptions to
compare, **not measured jump durations or safe windows**.

| Assumed flight | Pal4–13 source phase q | Pal14–17 source phase q |
|---:|---|---|
|80|0–136 or424–639|0–133 or427–639|
|100|0–127 or413–639|0–123 or417–639|
|120|0–118 or402–639|0–114 or406–639|

The broad practical staging region is near the source's high point or its
late ascent; leaving near its lowest point toward the neighboring high stone
is the worst vertical case. Validate the actual flight with the detached
planner, including landing deceleration and the next platform's motion.

For exits onto static banks, use high source phases. Pal8 exits to Y≈-355.40,
pal13 to≈-357.86. Upper pal17 exits to Y≈-96.60, already about20.1 units
above its highest edge, and about190 units above its low edge. Its final
jump therefore needs a near-high takeoff and a specific detached check.
The upper entry bank is Y≈-96.20, about20.5 above pal14's highest edge.

Level11's authored `sea.enable=0`; this survey does not infer drowning from
the decorative water or sea height. Missed support and fall behavior still
require the actual player controller. No jump or water-chain completion is
claimed by these point queries.

## Center-target correction after the pal11 landing

The old leading-edge landing targets are retained as historical candidates, not recommended route bases. The actual pal10→pal11 run landed on owner341552 at tick29026, near [11125.85,-1141.69], then the controller attempted to return to the old radius10 target [11100.59,-1154.76] and walked off while braking. That observation establishes a route/controller failure; it does not establish a product physics defect.

Use the new `tools/routes/level11-first-water-center-candidates.json`, `level11-second-water-center-candidates.json`, and `level11-upper-water-center-candidates.json` as bases for fresh model candidates. They preserve the previous source-platform braking stages and use collision-bounds centers for all 42 moving-platform jump variants, radius16, `settleOnLanding:true`, and the exact `landingOwner`. The facing steps point toward those same centers. Static-bank arrival steps remain unchanged. Old phase-specific files remain retained evidence and must not be reused after retry or movement.

`tools/prepare_level11_center_routes.mjs` records the source asset hash and original route hashes. `evidence/native/level11-rest/center-route-correction.json` contains all centers and 462 static support samples (center plus32 points on a radius41 ring for each pal4–17). Each sample hits its own nearly horizontal collision top. Radius41 illustrates arrival16 plus25 of braking displacement; it is neither a swept collision proof nor a guaranteed braking bound. New detached model and actual correct-owner/grounded checks remain necessary. The updated controller's settle/owner semantics must be present before executing these candidates.

## Static-bank settlement candidates

`tools/routes/level11-bank-settlement-candidates.json` adds separate jump60/75
alternatives for pal8→69930, pal13→14552 and pal17→1490. Each uses facing
tolerance650,32 neutral ticks before jumping, radius16, settlement and exact
landing-owner checks through the final wait/Pause. Targets are30 units deeper
along the old jump ray. The pal8 target also moves35 units laterally toward
69930's interior: a strictly forward30-unit shift crosses the coplanar61484
seam even within radius16. The adjusted targets are [10243.2345,-1808.4253],
[11916.9998,-1100.2635], and [13635.7300,-3730.0710], respectively.

`tools/prepare_level11_bank_settlement.mjs` records771 static support samples
in `evidence/native/level11-rest/bank-settlement-support.json`: each center and
64 angular probes at radii8,16,28 and41. All hit the requested owner, material0,
normalY>.8 and a height within2 of the expected bank floor. These are point
support queries, not swept body clearance or a jump pass. Radius41 illustrates
arrival16 plus25 braking displacement, not a guaranteed stop bound. Preserve
fresh phase/model/actual verification. Use the upper-only companion
`tools/routes/level11-upper-bank-settlement-candidates.json` for pal17 so the
prior minimumY−305 guard is retained; the combined file uses−510 for the lower
banks. Historical route files were not modified.
