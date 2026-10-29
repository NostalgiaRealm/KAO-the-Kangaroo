# Level10 source survey

This is authored-source preparation only: no simulation, floor query, test,
browser, Wine, save or earned-route change. The hashed inventory is
`evidence/native/level10-source-survey.json`, using the frozen DjH1NqmF assets
and product source alongside existing original pseudocode. Coordinates below
are prepared X,Y,−nativeZ; native yaw values retain their original sign.

Level10 is campaign index9, the snowboard stage between Level09 and Level11.
The authored entry is `[5629.324,2872.911,−4044.082]`, yaw38469. Its only
rideable is `maxobj`/`DECHA`, sourceOffset380858, at
`[5729,2872.912,−4230]`, yaw37684,210.952 units away in XZ. This proximity is
not proof of a safe boarding line. The existing floor/body admission rules
apply; see `native-vehicle-floor-boarding.md`.

The finish zone is X14962..15436,Y285..556,Z16469..16667. Its sole running
script schedules `vNext("Wawoz.23")` after5 script frames and disables that
zone. This resolves to Level11. There is no bonus entrance or scripted
coin-count condition on the exit. The initialization script disables
`CollideFO` for `face1` and `face2` and starts20 tree animations. There are no
moving-track objects and no enabled enemies; four `none` records are disabled
by their native flags.

## Riding and hazards

The authored DECHA profile is:

| Setting | Easy | Normal | Hard |
|---|---:|---:|---:|
| min/max speed operands |0.5 /3.0|1.5 /3.5|3.1 /4.1|
| acceleration |0.02|0.025|0.03|
| cached turn multiplier |1.2|1.25|1.35|
| gravity |0.12|0.12|0.12|

All profiles use maxstrafe1, hspeed/vspeed1, forward multiplier0.5, backward
and direct strafe multipliers0. The recovered kernel also maintains lateral
momentum and bank from Left/Right or Z/X, so zero direct strafe does not mean
those keys have no effect. Up accelerates and Down brakes; releasing keys
does not stop a board with a nonzero minimum speed. These are internal
operands, not a claimed measured course speed. Movement uses its stored
vector and cached controls; source animation/input updates use the player's
local quarter phase.

Filtered Jump, Punch or Tail can trigger the board's `jump`/hero `boardjmp`
action in the configured normal-ground, speedup and slowdown rows. Native
jump admission/timeout still precedes it. Enter cannot place a checkpoint
while attached. The ground/fly selection uses the sampled `airFrames<4`
boundary, not an arbitrary number of airborne physics ticks.

DECHA uses sphere collision, radius10, centered20 units above the player,
with source mask21. An obstacle intersection destroys the ride and deducts100
health (`469380`); it is not a recoverable bump. The authored course contains
4608 material3 triangles and2019 material0 triangles,217 proxies (158 trees,
58 rocks, one board), and no moving track parts. Material2/3 maintains riding;
other contacted materials select safe leave only with owner flag0x4000,
otherwise fatal detach. Counts and bounding boxes do not establish obstacle
clearance or traversability.

The source loader gives `zone_nojump00` type0x20 despite its on-disk type0.
It covers X14162..16612,Y−2077..1692,Z13097..17414, surrounding the finish
approach. Original `467ce0` and `4681e0` suppress vehicle fire there using an
inclusive player-base point test (`4a61d0`), even if the zone's script-enabled
byte is false. Frozen Dj's runtime lacks this normalization/admission check.
The later source correction and bounded original-code evidence are recorded
separately in `native-vehicle-nojump.md`; they do not alter the frozen survey
or establish an observed Level10 route failure.

## Camera, effects and pickups

Follow camera is enabled, distance130/origin150/target70/angle0, with fog
1700..3500 and music track10. The70-byte authored camera snapshot is retained
in the evidence in native coordinates and must be converted once. There are
no camera paths or running camera commands. Home retains its usual source
reset behavior; a controller should observe the resulting camera/yaw rather
than assume an image-space heading.

Three active snow emitters, the finish teleport, footprints and cold breath
are authored. Two wind emitters are inactive, and the wind-on/off named zones
have no commands in either script. Their names alone do not justify a wind
hazard or control instruction. Dynamic riding effects use snowboard class35.

All ten pickups are type6 (ten coins), visible on every difficulty, total100.
There are no health, life, glove or checkpoint items. The table preserves
disk indices; it is **not** a verified traversal order or a safe waypoint list.

| Index | Prepared XYZ |
|---:|---|
|0|10506.38,2524.55,−9978.01|
|1|9891.38,2156.41,−19634.01|
|2|16034.38,1883.20,−18244.01|
|3|7490.23,2846.87,−6762.44|
|4|19793.62,1472.31,−11467.13|
|5|22181.62,1192.99,−7057.13|
|6|23749.62,1241.96,−4753.13|
|7|22661.62,479.13,4350.88|
|8|21637.62,509.17,8542.88|
|9|19349.62,200.89,10782.88|

## Future controller observations

Before steering, observe actual pose/native yaw, health/lives, attachment ID,
vehicle death/detach reason and scene/tick continuity. After boarding retain
motion velocity, strafe/bank, pitch/roll, slopeRise and previousFloor/hadFloor;
the visual heading alone is insufficient to reconstruct momentum. Preserve
both object/hero animation slots, frames, locks and prior speed/brake flags,
plus player phase, sampled flags, `cachedControls`, direction delays and
airFrames. Observe floor material/owner/normal, fall counter and no-jump-zone
membership at the actual action position. Releasing controls is not a pause.

The ride timer starts at attachment and advances during active riding; this
stage has a native saved vehicle-time slot, but no scripted countdown or
count-results commands. Observe the timer separately from the world clock.
Pickups and their collected bits must come from the actual run; the map's100
coin total is not an exit gate. An initial boarding fixture is not a complete
course, final-zone suppression or finish-progression validation.

## Current geometry map

`tools/prepare_level10_course_geometry.py` now reads the immutable C4EJp4cE
scene and writes `evidence/browser/level10-course-geometry-C4EJp4cE-v2.json`
and its PNG. This is source-only planning: no physics, floor queries, scripts,
proxy animation, saves or controls are executed. The ten numbered markers
retain their disk indices, not a prescribed traversal order. Tree and rock
markers are object origins, not bounds or obstacle-clearance tests.

The4608 material3 triangles form28 components by exact shared XYZ edges.
Separately rounding vertex coordinates to0.01 units yields24 components;
that inferred adjacency does not establish traversable seams. The largest
exact component has3781 triangles, spanning most of the course. Its topology
includes narrow geometry near the two apparent breaks in the overhead view;
neither the map nor component membership proves that a board can cross them.
The authored finish is `zone_the_end`, beyond the material3 track endpoint.
Floor admission and the safe-leave flag must be checked along that approach.

The initial run's wrong `zone_finish` lookup failed before creating artifacts;
its log is retained. The first rendered map omitted proxy markers because it
looked for English model names. Its evidence and executed source are retained;
v2 uses the actual `DRZEWO4`, `KMIEN1B` and `KMIEN3B` IDs (158 trees,58 rocks).
Both maps were inspected. Only this map-generation command was repeated for
that correction; no gameplay tests or build were rerun.
