# Level14 authored route preparation

Static preparation from the frozen Cc site, not an earned entry or traversal.
No browser, Wine, native save, player/AI simulation or live input was used.
The scene SHA256 is
`8c0a1ee1e2f376bed8d9a8efebbae835e2a536031627641a11c99ce84a0118b7`.
The survey reads the archived scene and verifies that hash against
`evidence/browser/CcNev4b6-validation-index.json`.

`tools/prepare_level14_static.py` produces the source-hashed survey
`evidence/native/level14-static-survey-20261026.json` and
`evidence/native/level14-authored-overview.png`. It performs only15 isolated
point queries against upward static source planes and draws an authored
geometry diagram. Execution took about0.2seconds; no grid search, swept body
probe or collision integration was run. The diagram is not a game screenshot.

Coordinates below are prepared XYZ, Y up. Raw particle text uses the opposite
Z sign, and the retained authored-camera record is explicitly native XYZ.
The scene has356 collision records,45 proxies,32 zones,108 pickups,6 pushable
boxes and3 moving objects. The initial camera follows the player; configured
distance150, origin220, target60. Fog spans1500..3000; sea is initially enabled
atY−100. Track14 and `bhall` are authored audio configuration, not a new
auditory comparison.

## First ordinary candidates

`tools/routes/level14-opening-static-candidates.json` contains three separate
sections. Each requires a fresh actual earned start and reviewed prediction
from the exact running build before input; each ends in a32-tick neutral wait
and pause. No section has passed a player model or live test.

| Section | Target [X,Z] | Static floor / owner | Remaining question |
|---|---|---|---|
|opening-stage|[2580,−3650]|Y−0.698;142878|Short walk from authored spawn[2563.369,−0.642,−3613.658]|
|opening-first-pier-jump|[2585,−3865]|Y42.547;95854 `detach520`|215-unit center displacement; narrow landing|
|opening-second-dock-jump|[2592,−4100]|Y−7.517;106744 `box11111`|235-unit center displacement; retain landing before turning|

The first small pier's authored top spans X2536.0..2634.8 and
Z−3918.5..−3815.2. The start bank ends nearZ−3686.8, and the next dock starts
atZ−4048.8. These are geometry extents, not proved continuous clearance or
guaranteed jump range. Both jump candidates use an unverified75-tick held
jump, radius12, face tolerance350 and at most650ticks. The minimumY−90 guard
must not be relaxed to hide a missed landing. All three sections passed only
route-schema parsing. The point queries establish endpoint geometry; they
exclude movers/proxies/pushables, later zone state and native rounding.

## Likely traversal order and unresolved connections

`tools/routes/level14-authored-route-anchors.json` is deliberately
non-executable (`executionReady:false`). Its nine phases are investigation
anchors, with some Y values taken from geometry or pickup height minus50.
Do not pass it to a movement driver. The following order is inferred from
the authored geometry and coin lines, not an observed original route.

1. From the second dock, follow the coin bend toward[2011,−4385], then the
   small pier[1780,−4420] and the patrol dock near[1491,−4420]. Its west edge
   leads to four separate pier centers[931,−4420], [717,−4424], [475,−4420]
   and[236,−4413]. Stage near each dock edge; do not attempt the entire
   center-to-center separation as one jump. The western dock then runs to
   [−330,−3865]. PATIOM1 and PATIOM0 patrol the two long docks.
2. A further pier chain runs near[−366,−3569], [−583,−3559], [−825,−3555]
   and the checkpoint island[−1058,−3544]. The nearer middle pier appears to
   connect to the main bank around[−600,−3300]; that jump remains unverified.
   Three boats centered aroundX−1000 atZ−3151,−2852,−2550 carry optional
   coins. Their tops are nearY−41.51. Do not assume the far-west checkpoint
   or boat detour is necessary to continue down the main bank.
3. The main bank bends toward the pressure plate near[7,83,−1769], then
   toward the narrow corridor atX−300,Z−1100. SZCZUR1 patrols the bend.
   A separate western island near[−1165,−1606] has REKIN23 and a health
   detour farther west. Pressure-plate support and the exact approach need
   actual observation; see the mechanism below.
4. The corridor enters the lower crate maze, X−192..1628,Z−969..71,
   floor nearY0 and box topsY225. A western branch past PATIOM2 reaches
   the gate around[−401,−19.5]. The complete cell path and necessary box
   actions are unresolved. The next raised corridor begins east around
   X1628,Z−820,Y148.5; a fixed step `box112` tops atY118 near[1563,−903].
   That step is a possible ascent aid, not a verified connection.
5. The coin-marked corridor runs east from[2017,−820] through[2626,−819],
   [3065,−820] and[3674,−819] atY148.5. Repeating barrels cross it. Its
   eastern bend enters a second crate maze, X3719..4759,Z−215..1735,
   floor aroundY150 and box topsY375. This maze has attack-breakable boxes
   but no additional authored pushables. Bonus14 and checkpointB78 are here.
6. Beyond the maze, the coin bend goes through[4744,1995] and[5312,2252]
   nearY148.5. REKIN20 patrols this area. A separate rising coin corridor
   starts around[5744,2197], continues through[5953,1575], then east through
   [6494,1566] to[6854,1566]. Its inferred floor rises from about50.5 to321.9.
   The connection across the first gap and the later descent to the lower
   final dock are unresolved. Two rolling barrels and their hatch cycle
   occupy this final corridor. B15 is an elevated random pickup near
   [6974,655,1567], not guaranteed health or a life.
7. The final lower dock is aroundX6649..7109,Z284..1053,Y−7.517. The exit
   bank lies farther west, with small authored piers near[6480,349] and
   [6068,255]. The east branch leads toward extra-lifeB13 at[7777,903].
   None of those jumps or descent edges has been checked. The exit target
   [6087,−544] has a static floor nearY−0.470 and lies inside the authored
   finish XZ bounds; only the actual original-exit transition earns completion.

## Plate, gate and scenery dependencies

All three moving tracks start paused in the frozen renderer. `podest1` is
owner343720; at frame0 its top spans approximatelyX−45.224..59.838,
Z−1811.075..−1727.298,Y83.000. Its world center is not its support center:
the local mesh is offset. Observe the actual support owner, not just proximity
to the track position[72.487,67.5,−1845.307].

Standing on `podest1` while bool`b_podest` is true resumes `podest1`, `ramie1`
and `krata1`, starts the platform sound and clears the bool. There is no
scripted rearm. All tracks have80frames at4ticks/frame and keys0/76.
The plate and arm descend47Y; the gate translates fromY181 to412. Its local
planeX−64 therefore lies at worldX−401, with Z−125..86 and an initial
vertical span0..362. Raising it changes that span to231..593. This is an
authored mechanism, not proof of live collision timing or body clearance.

The trigger sequence matters independently of the plate:

| Trigger | X / Z interval | Authored action |
|---|---|---|
|zone_z10|−573..−42 / −1140..−1083|Disable objects in`zone_trig1`|
|zone_z11|−573..−42 / −1073..−1016|Enable objects in`zone_trig1`|
|zone_sea_off|168..493 / −313..−256|Disable sea and`zone_trig0`; reverse/resume gate|
|zone_sea_on|168..493 / −246..−189|Enable sea and`zone_trig0`|
|zone_sea_off2|4437..4829 /1628..1685|Disable sea; enable`zone_trig2`|
|zone_sea_on2|4437..4829 /1693..1750|Enable sea; disable`zone_trig2`|
|zone_off|6564..6956 /957..1014|Disable all three object groups|

`zone_trig1` starts disabled in`prog_ini`; its large region covers much of the
central route. Static diagram visibility is not actual visibility/collision.
The source uses strict object-bounds overlap for these group changes; actors
also have their own zone-enable handling. `vSeaDisable` toggles the sea object;
the script name alone does not establish altered drowning or floor physics.
The inside tests use hero originY+64. Read the actual queue, group state,
plate/gate frame and support before traversing a dependent section.

## Boxes, hazards, pickups and finish

The six pushables occupy the lower maze only, each with bottomY0/topY225:

| Name | X extent | Z extent |
|---|---|---|
|box04|199..327|−57..69|
|box11|1109..1237|−57..68|
|box19|329..457|−188..−60|
|box45|69..197|−448..−320|
|box65|849..977|−578..−450|
|box76|459..587|−707..−582|

Fifteen static boxes carry source bit0x200, which the frozen object-state
activation code admits for an ordinary melee-hit activation. They include
lower-maze`box07/34/35/37/40/58/66/99/105/107` and upper-maze
`box340/3500/5801/400/990`. This establishes a source-supported breakable
class, not that a particular box is reachable or required. Do not infer that
the225-unit box height can be cleared by a standing jump. The ordinary route
adapter stops on acquired pushing; a box section needs its own observed state
and action plan.

Normal scripts enable repeating`beka1/3/5`; the other two are Hard/Nightmare
branches. Each has authored damage30. Its cycle enables collision, plays the
barrel/hatch, then after30script frames/120ticks disables collision, pauses
the hatch and requests explosion. `bExplodedOnce` rearms the cycle. Initial
booleans are delayed by5/0/15frames respectively. Actual phases depend on
the running event queue; these numbers are not a safe crossing schedule.
`beczkarol1/2` also have damage30 and repeat on animation completion; the
second starts100script frames/400ticks later. No new audio or combat parity
claim is made from these records.

Normal periodic sharks are REKIN_2 and REKIN_4. Their authored active window
is49script frames/196ticks, with bool recurrence after100frames/400ticks.
REKIN_2 starts with a50frame/200tick delay; REKIN_4 starts immediately.
These are script requests, not observed contact windows. REKIN_1/3/5 are
inactive on Normal. Ten authored records named`NONE*` are disabled Windows
records and must not be counted as live enemies.

Normal inventory opportunities are checkpointB106[−1059,95,−3544],
B14[797,95,−120] andB78[4049,198,1294]; health50B2[−1701,95,−1603];
lifeB13[7777,134,903]; and ten-coinB60[−307,50,2] andB51[1039,50,−513].
Availability by difficulty is authored; actual collection/reachability remains
unverified. Bonus14's zone X4657..4728,Y150..375,Z858..928 disables itself,
queues the bonus after5frames/20ticks, and schedules its particle command
after33frames/132ticks. There is no Normal-disabling branch in these scripts.

The finish zone is X6023..6151,Y−0.538..559.462,Z−608..−480. It disables
itself and queues`level.15` after5frames/20ticks. Reaching a route radius,
simulated target or static point is insufficient: require the actual transition,
world map, earned inventory and ordinary saved-slot receipt.

Preparation checks are limited to the source/archive hash,15 point queries,
visual inspection of the static overview and the three candidate schemas.
There is no native lease active. The separately prepared Level12 observer
remains ready once the real Level11 completion boundary is available.
