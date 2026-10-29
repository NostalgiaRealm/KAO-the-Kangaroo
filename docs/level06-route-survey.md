# Level6: original route survey and CPU candidates

This is offline planning from the prepared original `level.06` scene and scripts. It does not establish earned entry, traversal, native runtime parity, or completion. The tools never connect to a browser, modify a running engine, or write saved games. Original source paths are `world/level.06/{prog_ini.def,prog_run.def,misc.def}`; prepared copies are under `public/assets/text/`.

## Confirmed authored sequence

The spawn is `[-2834.428,1896.938,788.405]`, yaw47472. The opening corridor runs east before turning south near X550. There is no manual switch prerequisite in the recovered scene program. Most progression is triggered by entering zones; optional `bonus.06` lies north of the opening gap and is not a prerequisite in these scripts.

1. The opening has thirteen falling stalactites. Zones start their motion after20 script frames, except stalactite8 after10 and the second member of pairs after35. Their nonlooping motion has11 frames; completion explodes the object. The first zone also shows/activates two fireflies for600 script frames. The firefly configuration has attack power0; damage must not be attributed to them merely because they become visible.
2. Entering `zone_krata` at X425..699, Z−404..−276 starts the20-frame grate motion, changes camera settings, attaches the camera path, enables camera Y inversion, and starts steam/foot effects.
3. Entering `zone_kula` at X325..778, Z−598..−470 destroys the support and starts `kula_1`; it starts `kula_3`320 script frames later. All three KULA proxy records carry damage100. The original481-frame model moves from approximately `[563.8,2314.6,-339.1]` to `[-14.9,1047.4,-2787.0]`. At animation frame300, the script destroys `e4/e5/e6` and disables emitters1/2; at frame360 it destroys `e1/e2/e3` and disables emitters3/4. These are timed electrical barriers, not manual punches required by the script.
4. The southbound passage has further gaps. Standing on moving `wypust` starts it after30 script frames; when finished, it becomes invisible and noncollidable. The camera detaches and returns to ordinary settings at Z−3850..−3722.
5. The final pool contains five recessed material6 surfaces and the lower material7 object `dziura`. Entering `zone_dziura` disables that lower object's collision. Four shark actors are periodically enabled for50 frames, with random selection and60-frame rearming. The static survey alone does not prove safe swimming or a crossing route.
6. `zone_the_end` spans X444..572, Y1826..2035, Z−7500..−7372. Its condition samples the hero origin plus64 in Y. Standing on the original `cube0` top at Y1825, around X500/Z−7450, therefore satisfies the vertical bounds. The script disables the zone immediately and queues `vNext("kry.21")` after five script frames. A real production transition and campaign commit still need observation.

One script frame is four8-ms ticks. The quoted timers are authored values, not real-browser completion times.

## Geometry and likely traversal constraints

`tools/plan_level06_geometry.mjs` writes `evidence/browser/level06-source-geometry.json`: source hash, zones, damaging proxy records, coin/floor probes,50-unit support grid,25-unit opening cross sections and exit probes. It includes moving geometry only at track0/frame0, and omits posed model-proxy collision. `tools/plot_level06_survey.py` produces the offline opening/course PNGs. The grid's highest support is capped at Y2100 and must not be read as a complete clearance or walkability map.

The first opening hole occupies roughly X−2498..−1920 and Z654..1003; a lower-Z route can avoid it. A second gap spans X−1683..−1257 and most of the corridor width, requiring a jump or another demonstrated traversal. The static rock near X−2635/Z500 blocks a naive southern detour, despite nearby support samples. The corridor contains solid obstacles and overhead stalactites, so floor samples alone do not imply capsule clearance.

The material inventory is3498 material0 triangles,12 material3,35 material6 and35 material7. There are no material1 or material5 triangles. The separately known material1 inertia-vector gap therefore does not directly affect this scene. The concrete risks here are jump clearance and timing, falling/rolling dynamic collision, barrier timing, and the final recessed water/hole geometry; this survey does not identify a new implementation defect.

## Opening simulation scope

`tools/plan_level06_opening.mjs` runs hypothetical ordinary-input candidates from the authored spawn. It includes current player phase, sliding/ledge, contacts, effects, enemy AI/combat, pickups, original SceneEvents programs, moving geometry, posed model-proxy collision and follow camera. It omits production entry/archive details, audio, camera-derived particle visibility, historical RNG and browser input latency. Its unsupported sound handlers are an explicit consequence of omitting the sound adapter, not evidence that production lacks them.

The first centerline candidate reaches the grate with20 health; it is rejected as a recommended route. Two earlier jump takeoffs cross the opening gap, while a later takeoff falls into it. The revised `avoid punch-jump -1850` candidate reaches the opened grate with100 health at tick3562, position `[548.916,1808,-339.051]`. The boulder remains at frame0 because the route stops before `zone_kula`. Evidence is `evidence/browser/level06-opening-candidates-avoid-punch-jump--1850.json`.

`tools/routes/level06-opening-candidate.json` records the ordinary input sequence, starting from a genuinely observed, settled spawn:

1. Walk through `[-2650,600]`, `[-2500,500]`, `[-2050,450]`; wait200 ticks for triggered stalactites to finish.
2. Walk through `[-2050,600]`, `[-1850,650]`; wait160 ticks to settle, then hold jump while walking to `[-1180,650]`.
3. Hold punch while walking to `[-800,750]`; then run through `[-650,800]`, `[-400,800]`, `[-200,750]`, `[0,700]`, `[220,570]`.
4. Hold jump through `[430,450]`, `[600,250]`, `[550,0]`, `[550,-350]`; release keys and wait100 ticks. Inspect/pause before the boulder trigger farther south.

The helper's target radius is18 units. The successful trial includes original script triggers, actor AI and animated proxy collision, but remains one hypothetical run with the exclusions above. These candidates are not an earned route, and their exact timing should not be treated as a production input sequence until observed with trusted controls.
