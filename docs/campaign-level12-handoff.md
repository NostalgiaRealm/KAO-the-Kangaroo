# Level12: static route and ordinary-adapter handoff

Scope: authored prepared geometry, scripts and current source only. No Wine,
browser, live inspector or input was used. None of these route candidates is
an earned pass. The immutable D7 scene has SHA-256
`f10f757c5ed6d2a9dbd91edafd3abdadea33938b7127fd006b51faa98323a25f`.
Coordinates below are prepared XYZ (Y up). Original particle text reverses Z.

## Practical opening

Spawn is `[-16715.141,-342.385,414.078]`, yaw49152 (toward increasing X).
The first floor is `quadpatch12`, X−16840..−15439, Z256..512, Y−342.385.
Seven opening coins B43..B49 lie on Z416, X−16639..−16255.
The floor itself has material0 and no damage, but this is not a hazard-free
corridor: flame18 is around `[-16483,-85,325]`, flame16 around
`[-16054,-204,394]`; moving particles can extend beyond emitter bounds.

`tools/routes/campaign-level12-opening-candidates.json` supplies four short,
independent candidates: opening coin line; corridor east to X−15530; face and
jump north to `[-15510,180]`; approach the pushable only to `[-15330,128]`.
Each ends with release/pause and now explicitly requires a grounded arrival
and supported final state (`land:true` on every walk). They require fresh
captured state and a reviewed bounded prediction. The deck hop rises about106 units and crosses the edge
at Z256; its landing, headroom and jump duration are unverified. Its target
stays east of fixed `object58`, which occupies X−15720..−15589.

The next floor `quadpatch13` is X−15719..−14036, Z0..256, Y−236.013.
There is an early likely push/climb barrier:

| Object | Extent X / Z | Bottom / top Y |
|---|---|---|
| Movable `object580` | −15210..−15097 / 77..179 | −236.013 / −114.094 |
| Fixed `object58` | −15720..−15589 / 75..254 | −236.013 / 38.352 |
| Adjacent western deck `quadpatch101` | −16840..−15719 / 0..512 | upper surfaces80.544 and186.917 |

The movable box looks like a step for reaching the fixed block and upper
western deck. This is an inference from geometry, not a verified requirement.
The generic ordinary adapter deliberately stops when pushing is acquired.
It must not invent a box position or declare the full climb covered. An
alternate climb/ledge route has not been excluded.

The lower corridor continues east to checkpoint pickup B17 at
`[-14275,-204,128]` and ten-coin B16 at `[-14091,-204,61]`. A ten-coin B36 is
at `[-15673,-204,21]`. Patiom1 patrols the eastern half nearY−171. These are
optional inventory detours, not proof of an exit connection at the east edge.
Flames04/12/14 and17/19 lie along its south edge (Z244..365, Yabout−311).

## Broad route/topology guide

The ship has several floors occupying the same XZ. Use the side map together
with Y and current grounded object; do not steer to a top-down waypoint on
the wrong floor. The following is a likely traversal order from the authored
connections; exact jumps between phases remain to be verified.

1. Lowest corridor → lower deck / movable step → western front deck. On that
   front deck, the stair meshes `quadpatch03..05` rise eastward from roughly
   Y187 through400 and612 to719, between X−16560 and−15719. B37 ten-coin is
   `[-16342,465,51]`. Rekin2 patrols the lower front deck nearY256. The left
   conveyor branch goes toward the health pickup/disabled Normal bonus.
2. The central deck `quadpatch06`, X−15719..−14878, is aroundY493..612; its
   continuation `quadpatch071` drops towardY229..336. B2 checkpoint is
   `[-14643,371,65]`. Crossing east reaches `quadpatch08` atY229 and
   `quadpatch09` atY292..378, ending nearX−13477,Z384. Watch Patiom atY290
   and flame06 nearX−13693,Y554,Z378 (emitter extent, not its whole hazard).
3. The first two lifeboats bridge this edge and lift to the next deck.
   `szalupa_1` starts at `[-13291,325,384]`; `szalupa_2` at
   `[-12902,290,383]`. The second reachesY1058 (box-topY1095). Its upper
   landing is beside `zone_szlpa_2bck`, X−13256..−13128,Y1080..1381,Z230..620.
   From the upper right deckY1099, head west through the sloping
   `quadpatch100` towardX−15507,Y1265. Patiom patrols nearY1178.
4. Western upper structure / `podest_1` leads into the Y1580..1685 area.
   The lift is centeredX−15833,Z180; its center movesY1508↔1353 and
   box-topY1532↔1377. `zone_podest_4` nearX−15074,Y1663..1925 starts the
   three central swaying boats. Their tracks descend toward the east:
   boat3 X−15079..−14741,Y1572..1642; boat4 X−14452..−14114,Y1424..1494;
   boat5 X−13770..−13432,Y1345..1415. Transit order/gap timing is unverified.
5. At the far-right mast, the narrow route turns into negative Z.
   `zone_angle1` fixes view at180°, `zone_angle2` at270°. The lower promenade
   coins run nearX−12962,Z−983..−1545,Y1668..1712. Boat6 is centered
   `[-12984,1473,-1960]` and rises toY2000. The top route returns toward
   `podest_2` (X−12936,Z−382, centerY1636↔2119) and `podest_3`
   (X−13115,Z80, centerY1782↔1916). Rekin2 patrols the high negative-Z walk;
   two Tukans guard the mast/lifts. Active flame00/02 cross nearZ−1052/−1472.
6. The highest central catwalk returns west, aroundY1876..2207.
   B12..15/B35 coins nearX−14612..−14100,Z−98,Y1982 mark part of it.
   `zone_angle3` restores180° with closer camera; `zone_camera1` restores
   distance350/origin290. Tukans and flame09/13/15 occupy this upper area.
   **The exact connection from this roof to the far-west exit boats is not
   yet mapped as a continuous supported path.** Do not jump across the whole
   overview gap on this static guide alone.
7. Exit descent: `szalupa_end1` starts `[-17616,1184,146]`, descends toward
   `[-17713,492,146]`; `szalupa_end2` starts `[-17944,392,146]`, descends to
   `[-17968,-329,146]`. Standing on either starts it after5 script frames
   (20 game ticks). The final zone is X−18394..−18194,Y−382..−194,Z136..375;
   its hero-center probe is playerY+64. Crossing disables the zone and queues
   next after5 frames. Campaign resolution goes to **Boss02**, despite the
   literal old `vNext("grecja.34")` script name. Final enemy nearX−18082,Y−304,
   Z666 guards a separate part of the far-west ground.

## Trigger details that matter

Script delays are animation frames multiplied by4 at125Hz (32ms per frame),
not game ticks. Platform frameTick is also4. Do not convert every printed
frame count directly into a125Hz wait.

- `zone_szalupa_1` (X−13332..−13112,Y371..499,Z211..525) starts boat1
  after25 frames/100ticks, then rearms after300frames. Its path dips from
  Y325 to−260 and shifts west toX−13819. It is not a stationary stepping stone.
- `zone_szalupa_2` (X−13056..−12738,Y336..464,Z253..501) starts boat2 after
  40frames/160ticks and arms the frame0 pause bool after41frames. Full track
 160frames, center maximumY1058. Use the captured frame and script queue.
- The low reset zone nearX−14231,Y−230..149 resets/pauses boats1 and2.
  The upper reset zone nearX−13192,Y1080..1381 resets boat1, rearms boat2,
  and arranges boat2 to stop at frame0.
- `zone_podest_4` resumes boat3 and5 immediately, boat4 after120frames;
  it disables the podest2 trigger zone. Its later state must come from actual
  event capture, not the mere existence of the zone in the scene JSON.
- Podest1 resumes after25frames and pauses after85; leaving resumes it and
  pauses after60. Podest2 uses20/80; podest3 starts immediately and pauses
  after60. These are one-shot bool-guarded entry/exit cycles, not free oscillation.
- `zone_szalupa_20` nearZ−1651 resumes boat6 after30frames/120ticks and disables itself.
- `zone_blokada` X−15023..−14895,Y1176..1570,Z−252..513 disables itself,
  marks all barrel booleans true, and permanently prevents new barrel cycles.
  There are six authored rolling/bouncing barrel proxies, damage20, with
  difficulty-dependent presence. Before this trigger, roll cycles explode
  after140frames; bounce after200. Actual in-flight barrels may remain.
- Random flame groups use case selection and170frame off delays. Read captured
  particle/event state; a static emitter location is not a safe/unsafe timer.

No separate lever/button instruction is present in these scripts. The
required changes are zone occupancy, standing on support, and possible box
interaction; their reachability still needs ordinary play verification.

## Bonus, inventory and hazards

`zone_bonus` is X−17361.615..−17249.053,Y381.987..632.906,Z335.594..438.406.
It queues Bonus12 after5frames when enabled. `#if skill01` disables both zone
and bonus emitter for **Easy and Normal**. Hard/Nightmare retain the branch.
The nearby B42 health50 is `[-17091,395,387]`, with conveyor proxies centered
atX−16898,Y275 andX−17060,Y346.

Normal has two checkpoint pickups B17/B2 and **no fixed extra-life pickup**.
B82 at `[-12962,2221,-789]` is type8 random, not a guaranteed life. There are
three fixed ten-coin pickups listed above. Inventory requirements are110coins,
0lives,0gloves; these are progression metadata, not a statement that every
pickup is needed for geometric traversal.

All surveyed static collision materials are0; no ice/lava material is authored
here. Enabled sea isY−460. Hazards instead come from falls, enemy bodies /
projectiles, timed flame particles and the damage20 barrels.

## Files and unresolved validation

- `evidence/native/campaign-level12/ship-side.png`: X/Y multi-deck overview.
- `opening-top.png`: low floors; `upper-top.png`: high mast/catwalk layout.
- `authored-topology.json`: complete zones, motion keys/bounds, Normal special
  pickups and source-hashed emitter configuration.
- `support-probes.json`: static vertical intersections at Z128/384/416;
  these do not evaluate collision flags, dynamic actors, sphere clearance or
  whether a queried polygon is reachable from the current floor.
- `tools/campaign_level12_survey.py`: reproducible read-only generator.

Outstanding: first real generic snapshot/replay; flame/body clearance in the
opening; whether pushing is mandatory; exact climb and upper-roof exit
connector; all boat/lift boarding and landing timings; complete earned Level12.


## Opening endpoint support review

A narrow static query against the unchanged DAkDqJGT Level12 scene confirms:

| Section | Target X/Z | Floor Y | Original owner |
|---|---|---|---|
| entry-coins | −16255 /416 | −342.385223 |7178 `quadpatch12`|
| entry-east | −15530 /416 | −342.385162 |7178 `quadpatch12`|
| lower-deck-hop | −15510 /180 | −236.012939 |8392 `quadpatch13`|
| push-approach-only | −15330 /128 | −236.012924 |8392 `quadpatch13`|

These are source-floor queries at candidate endpoints, not a continuous
collision/carry or hazard proof. The opening remains four independently
reviewed sections. Do not chain the full list from authored state: capture the
actual paused endpoint after each accepted run and inspect flames/enemies,
current support and pending diagnostics before predicting the next section.
The push approach remains west of the authored box; acquisition still stops
the default generic model. The minimumY guard remains−430, above sea−460,
and damage stops both the model and live route contract.

After an ordinarily observed boat/lift boarding, the route tools can now
express a bounded neutral wait on that exact support owner. The opt-in
`wait.supportOwner` guard stops on support loss/change, including each modeled
tick between cadence observations, and retains final pause ownership. See
`level12-supported-wait-tool.md` for its limits and seven focused checks.
No Level12 boarding, native comparison or runtime route was performed to
prepare that tool support.
