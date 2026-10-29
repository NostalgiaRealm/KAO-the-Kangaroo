# Level11 original exit and earned boundary protocol

Prepared tooling only. No final approach model, actual exit, Save1, restart or
Level12 entry was performed while preparing this protocol. Keep these separate
from the campaign's eventual completion evidence.

The earlier user stop at course2 pal8 (tick23783, health100, coins589, lives0)
is historical. The user subsequently resumed full-campaign verification, and
that uncommitted browser state was lost during the environment restart. It
must not be injected as a save. The current authorized owner is
`earned-level11-course3-latest` on immutable `index-CcNev4b6.js`, continuing
ordinarily from the genuine Level10 boundary. This protocol applies when that
actual run reaches its final ramp; it does not claim the exit already occurred.

The latest product build is `index-Ct-EOBnV.js`. Keep the earned Cc runtime until
the real Level11 map/named-save boundary, then use Ct for the clean restart and
Level12 continuation as described in `level11-restart-20261026.md`.

## Source and exact expected request

`decoded/world/level.11/prog_run.def` begins with
`z_zone_finish.bInside(c_Denis) -> z_zone_finish.vEnable(F), vNext("statek.24"):5`.
The prepared scene's `zone_finish` has min
`[17104,-82.0114974975586,-3600]` and max
`[17232,607.988525390625,-3472]`. The predicate in
`src/scene-events.js`, backed by native `0043e3b0`, tests hero origin plus64
on Y. Thus the final static floor near−84 does **not** require jumping solely
to enter the volume. The request name is literally `statek.24`; changing it to
`level.12` would lose the original authored evidence. Campaign completion maps
this ordinary `next` to the next unlocked selection, Level12/index11.

The player leave request remains in `playing` for125 simulation ticks before
completion (`queueNativeSceneTransition`, `src/game/scene-transition.js`). A
generic waypoint driver that pauses on arrival can interrupt that leave.

## Bounded attempt admission

From a fresh supported actual pause on the final ramp, preferably near
`[17000,-3780]`, use `tools/routes/level11-original-finish.json`. It walks into
`[17168,-3536]` and allows32 neutral ticks for the authored delayed request.
This is an untested candidate, not a passed route. Do not use the older
`late-finish-volume` walk/hop candidates as automatic exit admissions.

Example with the present owner/build; update the observation names and exact
bundle if the actual owned runtime changes:

```sh
python3 tools/run_earned_level11_section.py earned-level11-course3-latest final-ramp tools/routes/level11-original-finish.json original-finish final-exit-unfinished --bundle index-CcNev4b6.js --model-cadences 5,10 --expect-original-exit
```

`--reuse-before` is optional only for a still-identical actual paused capture.
The wrapper verifies it against the live pause. Each requested cadence must
independently satisfy `tools/level11_exit_admission.py`: unchanged captured
pause, matching route/context/immutable-scene hashes, exact authored rule and
volume, initially enabled then disabled finish zone, sole
`{kind:"next",target:"statek.24"}` request, no unsupported context, no death,
damage or fall, bounded final-ramp origin, and endpoint hero+64 inside finish.
The original planner stop remains `scene transition request`, with
`result.ok=false`. Only a separate `expectedExitAdmission` permits the attempt.
It never certifies a traversal or completion.
The live driver also requires the retained wrapper receipt and revalidates its
source-bound model files before attaching to the owned browser. A bare driver
opt-in cannot bypass those checks.

The opt-in driver reads `playerLeave.transition` and the actual hero point.
On the exact request, it releases all ordinary keys, does **not** pause the
leave animation, and observes at most15 seconds for the actual world map.
It requires a captured request before map arrival, Level12 selected at index11,
and that entry unlocked. It preserves `report.success=false`; a separate
`exitObservation.mapObserved` records the actual boundary observation. The
normal driver path retains its existing pause/route-success behavior.

The live route evidence is
`evidence/browser/OWNER-original-finish-BEFORE-continuous.json`; the wrapper's
`OWNER-BEFORE-original-finish-step.json` links its models and that actual trace.
A nonzero result, different request, stale handle, timeout, damage/fall or
paused leave must be inspected. No automatic retry, forced map, unlock, pose,
checkpoint, storage modification, or model-success substitution is allowed.
If a request arrives without a captured transition sample, retain that gap;
do not infer it retrospectively from a map alone.

## Actual map, ordinary Save1, export

1. Inspect the retained driver trace and owned campaign errors/network errors.
   Observe the actual world map independently:

   ```sh
   node tools/observe_owned_campaign.mjs earned-level11-course3-latest level11-exit-map
   ```

   Require `mode=worldmap`, `map.selected=11`, `map.sceneId=level.12`,
   `map.unlocked[11]=true`, and the actual inventory. This read does not click
   Start or change the selection. Preserve the actual final statistics rather
   than predicting the remaining coin/health counts.

2. Save via the existing ordinary menu on that map:

   ```sh
   python3 tools/drive_playthrough.py earned-level11-course3-latest tools/routes/level11-completion-save1.json named-save1
   node tools/observe_owned_campaign.mjs earned-level11-course3-latest level11-named-save1-map
   ```

   The UI sequence is `Menu` → `SAVE GAME` → `Slot 1: KAO1.SAV`.
   Slot1 already exists in this earned course. If the visible slot differs,
   inspect it rather than assuming an empty slot. Saving returns to the map.
   Confirm map/inventory unchanged and current/Slot1 byte hashes equal.

3. Export through the existing read-only receipt tool with a fresh completion
   label, slot1 and completed stage11:

   ```sh
   node tools/capture_owned_completion.mjs earned-level11-course3-latest earned-level11-course3-cc 1 11
   ```

   The proposed completion label must still be unused when this command runs.
   This requires actual worldmap and equal current/Slot1 bytes, parses the
   native save, checks unlocked selection and inventory consistency, and writes
   the summary, storage and both `.sav` artifacts. It does not perform Save1.
   Retain the actual transition route and UI command history alongside it;
   map/save consistency alone does not prove the original exit. An optional
   supplemental trace index may hash these stable artifacts using the schema
   in `tools/completion_contract.mjs`; do not hash an ongoing report that will
   subsequently change.

4. At this genuine durable boundary, cleanly close the current harness and
   preserve its earned profile. Stop the old4179 server and serve
   `.local/reference/validated-Ct-EOBnV-site` at the same origin. Only then
   reopen that exact profile (never concurrently) on Ct for ordinary Continue
   and named Load:

   ```sh
   node tools/verify_earned_completion.mjs earned-level11-course3-cc 1 index-Ct-EOBnV.js http://127.0.0.1:4179/ .local/reference/earned-level11-course3-latest/profile
   ```

   This is the current course3 profile path; verify it against the actual
   owner/harness if ownership changes because sessions can reuse profiles. The
   existing verification helper now recognizes original uppercase `LOAD GAME`
   and records the current `#save-slots` controls. This restart has not been run
   by the preparation task. The verifier closes its profile before the
   proposed `earned-level12-cte` harness reopens it using stage12 and this
   actual completion summary. See the restart document for exact commands.
   Level12 native profile preparation may consume only the resulting actual
   Level11 completion receipt.

## Historical focused checks performed

Five Python admission checks (synthetic report fixtures plus the shipped scene)
and three pure observation checks pass. They distinguish request/volume/state
failure, provenance changes, and map arrival without preceding request. Syntax
checks and the existing three cadence-admission checks pass for the changed
tools. These are tool checks, not a final traversal,
browser verification, native comparison, or completion claim.
