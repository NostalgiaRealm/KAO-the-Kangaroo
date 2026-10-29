# Bonus11 detached route preparation

The actual latest-build entry is paused at tick613, position[-4807.604004,10173,566.716370], health100,562coins and1reserve life. `bonus11-course2-latest-entry-{state,planning-state,context}.json` records synchronized read-only observations on `index-D7-wt8RR.js`. The live browser is owned by the main campaign task; these planning tools never connect to it or modify game state.

`tools/capture_bonus11_context.mjs` is the read-only companion to the existing state/planning capture. It uses the existing parent `earned-level11-course2-latest` scene handle, requires alive paused `bonus.11` on D7, and rejects a tick/scene change during capture. Its output carries the exact persistent player cache, phase, sampled/external flags, SceneEvents component state and pickup/combat runtime counters. The detached planner additionally restores observed sliding, enemies, pickups and camera.

`tools/plan_bonus11_continuation.mjs` reuses the Level11 detached adapter with the Bonus11 scene and the same pure `ObservedSlideController` used by the ordinary trusted-key harness. It must run through `tools/run_frozen_planner.py --bundle index-D7-wt8RR.js`; that runner hashes and copies the archived product source. The asset root must be the immutable `validated-D7-wt8RR-site/assets`. Current player/source modules are not substituted. Every report preserves its input and source manifest hashes. This is a bounded CPU hypothesis, not earned traversal or native raster validation.

`tools/plan_bonus11_route.mjs` constructs51XZ points: actual observed spawn,49points of the authored disabled `ENEMY1` path, then the center of `zone_the_end`. The route's source and observation are recorded. `ENEMY1` is guidance only; it is not assumed to guarantee traversal. The end zone issues the original delayed `vNext("bonus.05")`; the planner stops at an actual request and does not emulate parent return or grant progression.

## Initial route checks

All tests below start from the same actual paused613, use five-tick observations, ordinary keys and the exact D7 source. The corridor limit remains240 throughout.

| Lookahead / prediction | Opening result through segment8 | Maximum cross-track |
| --- | --- | --- |
|300 /0|Rejected at1548/segment5, health100/no fall|243.08|
|400 /0|Pass1853, health100/no fall,564coins|234.35|
|500 /0|Pass1818, health100/no fall,562coins|208.47|
|500 /5|Pass1818, health100/no fall,562coins|201.79|
|600 /5|Pass1813, health100/no fall,562coins|212.24|
|600 /10|Pass1813, health100/no fall,562coins|206.97|

The first full-course400/0 attempt was rejected at2583/segment12, grounded with health100/no fall and565coins. No whole-course pass is established by these opening checks. Reports are retained as `bonus11-continuation-course2-latest-entry-*-D7-wt8RR.json`. `tools/routes/bonus11-entry-steering-candidates.json` section `look500-predict5` provides the better-margin opening candidate; it ends on segment8 and requests an ordinary pause. Resumption needs a fresh actual capture and the current segment index, not a fabricated player state or replay from the old spawn.

Remaining limitations: actual input cadence differs from the modeled five-tick cadence; physical audio/voice state, full process-global history and changing viewport particle visibility are not recreated. A corridor limit is a controller safety boundary, not an asserted source-game wall. Source requests, unsupported callbacks, damage or a fall stop planning; they never silently invoke a transition or restore a life.

The original candidate input files used mixed-case `Continue`; these were corrected to the current UI label `CONTINUE` before live use. Prior planning inputs are retained verbatim under `evidence/browser/bonus11-input-<sha256>.json`, matching each earlier report's route hash. This UI-only correction does not alter modeled keys or geometry. Future reports embed the complete route/config as well as hashing it.

## Actual opening and second prefix

The ordinary live500/5 opening passed and paused at1831, position[-4350.705078,7123.213379,-1094.437866], yaw46593,health100,562coins,1life and no fall/errors. The driver reached index8 at1827; release and ordinary pause added four actual ticks. The fresh `bonus11-course2-latest-opening-{state,planning-state,context}.json` triple replaces the hypothetical opening endpoint for every later model.

From this actual state, lookaheads500–800 cut the next reversal too early and hit the unchanged240corridor limit near index12. Lookaheads200–350 pass that turn and proceed until index25/26. The next selected prefix is `tools/routes/bonus11-middle-to20.json`, section `middle-to20`: startIndex8, stopAtIndex20, lookahead200,prediction0, same240limit. It passes the exact-D7 detached model from1831 to4616, position[-765.203308,2421.316650,1228.100464], health100,no fall,566coins and maximum cross-track151.87. Report `bonus11-continuation-course2-latest-opening-middle-to20-D7-wt8RR.json` establishes only this bounded source prediction; its actual run is observed separately.

## Explicit blink and transient-state validation

A review initially suspected that the detached adapter omitted the blink clock. Inspection of the exact D7 source disproved that suspicion: `SceneEvents.capture()` includes `playerBones` (line244), and `restore()` restores `scene.playerBonePresentation` (line288). The adapter creates that owner before restoring events. All retained entry/opening/apron contexts contain the nested actual clock. Historical Bonus11 predictions therefore did restore blink; they are not invalidated by this review.

The Bonus11 observer additionally captures the clock at top level and the planner explicitly validates/restores it, making the requirement visible. Later contexts also include the three attack/camera transient fields and `lifecycle.lastLoadTick`; the planner restores the fields and rejects the active checkpoint/bonus suspension interval0..186. These checks describe source-model admission; they do not alter game behavior. Same-tick supplemental context can use a new suffix and the planner's final context-observation argument while retaining original state/planning files.

## Earned middle and supported apron arc

Actual middle pause4614 was[-736.141724,2419.661377,1213.112793],100health,566coins and1life. The next normal prefix reached actual apron pause5638 at[2410.207031,155.614365,−90.656219], with the same inventory and no fall/errors. Each has a synchronized state/planning/context triple. The same-tick `apron-bones-context` additionally retains the actual blink clock and is required by the corrected planner.

The ordinary authored centerline repeatedly caused the old controller to drift to its corridor limit on the flat apron after the steep descent. `bonus11-turn26-support.json`, generated through the frozen D7 collision implementation with actual paused object state, reports483point queries around that turn (320supported). It establishes a broad supported apron around the candidate arc, not a swept-player guarantee. Complete player movement models then check the actual arc.

The confirmed guide replaces original point26 with[1000,−2200] and inserts[1400,−2700] before original point27. The route rejoins the unchanged authored course; subsequent indices shift by one. This changes external aiming points only, retains the240cross-track guard, and does not change collision, physics, player state or the source path. The earlier arc candidates and their failures remain in the evidence directory.

With restored actual5638 blink/player/scene context, the corrected52point guide passes from index24 to33 with lookahead350,prediction0 at both observation cadences:

- Five ticks: end8718 at[4072.743896,−3063.845947,−4398.182129], maximum cross-track123.69.
- Eight ticks: end8702 at[4072.437988,−3063.012451,−4398.250488], maximum cross-track117.17.

Both retain100health, no fall,1life and567coins, with no unsupported script or pending enemy callback. Reports are `bonus11-continuation-course2-latest-apron-outer1400-gap5-D7-wt8RR.json` and `...gap8...`. The matching ordinary command is `tools/routes/bonus11-turn26-confirmed.json`, section `arc-to33`. Actual traversal still requires observation; the endpoint is not a fabricated live state.

## Full remaining-course prediction

The confirmed arc passed ordinarily and paused8760 at[4100.282227,−3070.089844,−4397.306641],100health,567coins and1life, at new index33. `bonus11-course2-latest-lower-{state,planning-state,context}.json` carries the fresh synchronized capture, including explicit bone/transient/suspension admission fields.

From that actual state, the unchanged remainder of the authored guide passes to the original finish volume with lookahead350,prediction0:

- Five-tick observations: tick14930 at[−2627.473389,−9546,4899.690430], maximum cross-track139.81.
- Eight-tick observations: tick14944 at[−2629.485107,−9546,4896.476074], maximum cross-track156.05.

Both retain100health/no falls and end with573coins. No unsupported/pending callback occurs. Reports are `bonus11-continuation-course2-latest-lower-finish-look350-predict0-D7-wt8RR.json` and `...lower-finish-D7-wt8RR.json`. The ordinary command is `tools/routes/bonus11-finish-confirmed.json`, section `finish`, with150000ms wall bound and no pause at the finish volume. The model stops on entering that volume; the delayed original exit, actual parent restore and later durable commit must be observed separately.

## Cc course3 preparation, 2026-10-26

The preceding actual traversals belong to historical D7 course2. They are route
guidance only for `earned-level11-course3-latest` on `index-CcNev4b6.js`.
The archived Bonus11 scene bytes match between D7 and Cc, SHA256
`81f823019df573ed965255fcd97dd40ba6407aabd7f132838b4e37400bca3b8b`;
the product source still differs and must come from the Cc frozen runner.
No old live or detached state is a new earned save.

The capture, continuation, route-generation and support-survey tools now admit
Cc explicitly. The continuation adapter names proxy meshes, validates the
captured proxy-sound bounds cache and binds the player's leave state, matching
the latest SceneEvents contract without creating physical sound voices. The
damage stop compares consecutive simulated health values, so a pickup followed
by a hit cannot hide damage above the entry health. Nondefault cadence outputs
now end in `-cadence8.json` (or the requested cadence), avoiding accidental
reuse or overwrite of the five-tick report. Syntax checks passed; latest actual
Bonus11 captures and route predictions are still required before traversal.

Use a new read-only Bonus11 scene handle and synchronized state, planning and
context triple after normal entry has settled beyond the transition/suspension
window. Set `KAO_EXPECT_BUNDLE=index-CcNev4b6.js` for context capture. The
current run prefix is `bonus11-course3-latest-<tag>`.

| Before tag | Existing route / section | Boundary |
| --- | --- | --- |
| entry | `bonus11-entry-steering-candidates.json` / `look500-predict5` | original guide index8 |
| opening | `bonus11-middle-to20.json` / `middle-to20` | index20 |
| middle | `bonus11-apron-approach.json` / `apron-approach` | index24 |
| apron | `bonus11-turn26-confirmed.json` / `arc-to33` | revised guide index33 |
| lower | `bonus11-finish-confirmed.json` / `finish` | authored finish box, then actual normal return |

Each row uses a fresh actual pause. Preserve each existing route's historical
metadata; latest source identity comes from the frozen runner and fresh context,
not from rewriting a historical claim. Example prediction, followed by the same
invocation with cadence8 as the sensitivity check:

```sh
KAO_LEVEL11_RUN_LABEL=earned-level11-course3-latest \
 python3 tools/run_frozen_planner.py --bundle index-CcNev4b6.js \
 tools/plan_bonus11_continuation.mjs \
 '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-CcNev4b6-site/assets' \
 entry tools/routes/bonus11-entry-steering-candidates.json look500-predict5 5
```

The root runtime owner alone sends the admitted ordinary commands with
`python3 tools/drive_playthrough.py LABEL ROUTE SECTION`. This driver uses the
existing trusted-key slide controller; no model endpoint is injected. The
selected opening row contains only the slide command, so it needs an explicit
ordinary `CONTINUE` first. The remaining listed rows already include that UI
command. Capture
the next actual pause before modelling the next row. After the final ordinary
slide, observe the delayed return with
`node tools/settle_owned_transition.mjs LABEL level.11 bonus-return` and capture
fresh parent context. The current build's conditional parent-pickup restoration
requires a new actual return receipt. No bonus result commits Level11 progression.
