# Shared ordinary campaign component planner

These new `campaign_*` tools leave the proven Level11 tools unchanged. One
shared engine in `campaign_engine.mjs` serves `campaign_plan_ordinary.mjs`
and the focused CPU integration check; it generalizes their wiring; no new
copy is required per ordinary scene. The reviewed source versions are `index-D7-wt8RR.js` and
`index-DAkDqJGT.js`. Each has a pinned validation-index and runtime-bundle hash.
Expanding this list requires reviewing product changes and the player contract.

## Commands

From the repository root:

```sh
node tools/campaign_preflight.mjs level.12 index-D7-wt8RR.js
```

This is static and safe while another task owns the live browser. For Level12
it reports enabled sea at-460, fixed camera, one distant pushable allowed,
and no static capability blocker. It does not claim a captured or traversed
level. Level15 is refused as a vehicle scene, Level18 as an unsupported
`swietlik` attachment scene.

Only the live browser owner should run the following after ordinary UI pause:

```sh
node tools/capture_owned_scene_handle.mjs earned-RUN-LABEL level.12
node tools/campaign_capture.mjs earned-RUN-LABEL level.12 entry index-D7-wt8RR.js
```

Capture requires the existing owned4179 page and9229 Node inspector. It does
not launch a browser, send game controls, write game state, or edit storage.
It verifies the run label, alive paused scene, loaded script identity, and
served bundle/scene bytes against the immutable local snapshot. The pause
must remain identical before/after. It writes one new `evidence/browser/
campaign-earned-RUN-LABEL-entry.json` with exclusive creation.

The generic snapshot includes the old player/cache/phase/SceneEvents/enemy/
pickup/sliding/camera contract plus water, player emitter handles, ledge,
idle fields, camera runtime/look/relative-control fields, actual props/sea,
exact pushable geometry/previous transforms and polyhedron scratch,
and explicit active-mode admission flags. It captures an unsupported context
for diagnosis but reports why prediction is refused. It does not fabricate
missing state from an old three-file capture.

Then run one candidate section, still without touching the live browser:

```sh
node tools/campaign_run_frozen.mjs index-D7-wt8RR.js \
  evidence/browser/campaign-earned-RUN-LABEL-entry.json \
  tools/routes/CHOSEN-ROUTE.json SECTION
```

The wrapper verifies the retained validation index, copies all archived
product source to a unique planner workspace, freezes tool bytes, and writes
provenance before invoking the one shared planner. The planner rechecks its
workspace/source hashes plus immutable bundle/scene hashes. The route scene,
snapshot scene, player build, phase tick, and before/after pause must agree.
It supports captured Normal difficulty only.

The resulting `campaign-plan-*` report is a hypothetical CPU continuation,
not permission to claim an earned pass. Live controls are deliberately not
part of these tools. The owner can decide to send the existing ordinary
control route only after reviewing the successful prediction and its limits.

## Boundaries

- Ordinary scenes use authored and captured sea configuration, water/emitter
  latches, actual camera configuration, and the correct player/pickup
  camera-follow setting. Initial water sound-loop ownership is refused because
  physical voice history is outside the captured contract.
- Distant or previously moved pushables retain their observed collision geometry
  and bounds (see `campaign_push_context.md`). By default, active pushing is
  refused at admission and a new acquisition stops the prediction. Explicit
  `KAO_EXPERIMENTAL_PUSH=1` opts into source push mechanics; no real paused
  browser snapshot/input comparison has validated this mode yet.
- Vehicle-bearing scenes, bosses, `swietlik` attachment contexts, active glove
  flight, pending checkpoint commits, and death/fall contexts are refused.
- Unknown captured particle-pool owners fail before replay. Unsupported event
  or enemy behavior encountered during replay stops it. Damage, falling, and
  scene-transition requests also stop it rather than inventing continuation.
- Physical audio, process-global histories not in the component snapshot,
  later viewport-derived visibility changes, complete death/retry/bonus
  archives, and actual input-delivery timing remain outside this model.
- No product code or existing Level11 tool was changed. Validation so far is
  syntax checking plus focused static/admission cases using the immutable
  Level12/15/18 assets. A real generic snapshot and bounded replay still need
  verification by the browser owner once the campaign reaches an eligible
  pause. No live capture was performed while developing these tools.

## Focused adapter audit (Level12 handoff)

The checked D7 dispatcher order is particle simulation → stun/glove batch →
SceneEvents/scripts → collision refresh → combat/pickup begin → player
floor/surface/water/sliding/contact callbacks → player graph/bone tail →
recent-object damage → combat/pickup finish → camera → enemies → particle
render batch. The generic adapter retains this order for admitted ordinary
contexts. Water and effect emitters are attached to `NativePlayer`; its
existing callbacks run them, so there is no extra outer tick that would
update them twice.

Important correction to the initial review: **D7 SceneEvents already captures
and restores hero blink state** (`src/scene-events.js:244,288` in the archived
D7 source). Both the Level11 and generic adapters bind
`scene.playerBonePresentation` before calling `events.restore`. Retained
Level11 snapshots at ticks7992,8583,8828,8934,9169 contain `events.playerBones`.
Those snapshots were not missing blink, and no historical failure should be
attributed to that alleged gap. The new explicit `bonePresentation` field is
a validated duplicate (required equal to `events.playerBones`), not a repair
of the existing nested restore path. This audit initially overlooked that
path and the correction was sent to the coordinating agents.

Actual new admission/restore coverage:

- `attackAvailability`, `attackExplodeRange`, `cameraYawOverride` are required
  player fields; without them a midair attack or pending camera yaw could be
  reset to constructor defaults. Mutable attack radius is used by Level20.
- Read-only lifecycle capture records `lastLoadTick`. The adapter refuses
  elapsed0..186 after checkpoint/bonus load, including the first0..3 ticks
  before suspension begins; otherwise a candidate could cross into the
  native suspension window while this tool advances all ordinary systems.
  It does not yet model the suspension window. Fresh scene creation uses the
  native negative sentinel and is admitted.
- Initial and per-step pending checks cover contact, unsupported script,
  enemy, object state, electricity, particle visibility and vehicle-snowboard
  particle diagnostics. Captured public pending systems and unsupported
  events are required and must be empty.
- Shared camera runtime, ledge, water and movement/lava emitter state are
  preserved. Authored sea and mutable scene props are restored rather than
  substituted with Level11 constants.

Remaining differences are explicit. There is no physical audio replay,
player fall/action audio owner, dynamic viewport visibility recalculation,
retry/bonus archive controller or vehicle/boss controller. The opt-in push
controller uses the source probe/commit path without an audio backend.
`NativeCharacterParticleAttachments` supports swietlik only; those scenes are
refused, so omitting that owner cannot silently drop an admitted Level12
attachment. `NativeProjectiles` handles boss5 cork events only; bosses are
refused and any captured external pool owner not registered locally fails
before replay. Ordinary enemy particles continue through SceneEvents.
The timing of actual browser input and frame batching is not reproduced by a
CPU route prediction. A successful CPU candidate remains a hypothesis.

Checks after this audit are limited to tool syntax, all four Level12 route
sections parsing, and focused admission cases for normal entry, distant/active
push, load-window boundaries, required fields, duplicate blink mismatch and
unsupported diagnostics. No generic live snapshot or full replay was run.


## Experimental pushing integration

Use the existing frozen wrapper with an explicit option:

```sh
KAO_EXPERIMENTAL_PUSH=1 node tools/campaign_capture.mjs \
  earned-RUN-LABEL level.12 push-entry index-D7-wt8RR.js
KAO_EXPERIMENTAL_PUSH=1 node tools/campaign_run_frozen.mjs index-D7-wt8RR.js \
  evidence/browser/campaign-earned-RUN-LABEL-push-entry.json \
  tools/routes/CHOSEN-ROUTE.json SECTION
```

Capture records its option and both selected/default admission when opted in;
its observed component fields are unchanged. The planner independently applies
its explicit option and recomputes guards. Use the actual admitted bundle name
for both operations; the D7 names above illustrate the argument structure.

The manifest and result both record `experimentalPush`; changing the option
between freezing and execution is rejected. Both reviewed bundles are accepted. Frozen D7 predictions retain old motion
arithmetic; DAkDqJGT predictions use its corrected native arithmetic. The
combined push check below remains explicitly D7 evidence.

`campaign_engine.mjs` now provides the single construction/restoration/tick
path for both route prediction and combined CPU tests. It binds the source
push controller and silent `NativePlayerActionAudio` probe gate only in opt-in
mode, validates restored owner identity/flags and player push latches, and
retains geometric carry/scratch state. A once-per-update floor probe precedes
body contacts; source player controls/graph and leave hook precede its own
commit. There is no extra planner commit. Final reports include push state.
The SceneEvents leave component is now bound to the actual player leave
controller before restoration. Script transition requests stop before another
player update. Damage compares consecutive simulated health values, so a
heal followed by a hit still stops even above the starting health.

Focused check: `node tools/campaign_push_combined_check.mjs`. It freezes and
verifies all D7 product sources plus the current planner tools into a new
workspace, then constructs controlled Level12 CPU fixtures on original
geometry. It never opens or connects to a browser. The latest passing report
is `evidence/native/campaign-level12/push-combined-359ca02b-aa0a-4306-b3d9-3dd3c978d092.json`:
153 consecutive complete component snapshots agree after an active-push
split, with scripts, enemies, camera, pickups, particles and player effects
participating. Nine checks also cover default refusal/acquisition stop,
owner/direction rejection, ordinary release, one probe then one commit,
and a controlled80→100→90 damage guard sequence.

The remaining boundary is real runtime validation: no actual earned Level12
snapshot or browser input comparison was performed. Synthetic placement,
component equivalence and a successful CPU candidate do not constitute an
earned traversal or native parity claim. Physical audio and later viewport
visibility remain outside the model. Vehicle/boss/swietlik/glove-flight,
load-suspension and unsupported-system refusals remain in force.


## DAkDqJGT source admission and next earned boundary

The two archives each contain183 product source files. Exactly five differ:
`src/object-motion.js` changes translation arithmetic; `src/game/campaign.js`,
`src/game/lifecycle.js`, `src/game/pickups.js` and `src/main.js` add conditional
parent-pickup restoration after a committed bonus retry. Player fields,
ordinary dispatcher order and ordinary component snapshot shape are unchanged.
The generic engine stops before retry/scene transitions, so it does not claim
to simulate the new bonus-return lifecycle. It imports the selected archive's
motion sampler through its frozen product components.

The generic contract now owns its player field/capture/restore functions.
Previously its import of `plan_level09_state.mjs` rejected DAkDqJGT at module
load. The historical Level09/11 tools remain unchanged. Generic restoration
still requires matching bundle identity, persistent control cache, local phase,
input history, and camera latches; nested values are detached copies.

`campaign_run_frozen.mjs` checks the pinned index/runtime hashes, verifies all
183 archived product sources and freezes them into a fresh workspace. It never
imports current checkout product code for a prediction. `--verify-only` creates
and records that frozen source workspace without simulation. Static scene
admission also checks the selected runtime and scene against its reviewed index.

Focused check (no browser or route simulation):

```sh
node tools/campaign_source_check.mjs
node tools/campaign_preflight.mjs level.12 index-DAkDqJGT.js
```

Passing admission evidence:
`evidence/browser/campaign-source-admission-777fb24e-017e-4933-a1b2-4edbcf78ba06.json`.
It checks both complete source inventories, frozen generic engine imports,
detached cache/phase round-trip, wrong-build/missing-camera rejection and one
translation sample that distinguishes D7 from DAkDqJGT. Both samplers produced
their own exact archived result. This is source admission, not runtime parity.

Stage12 startup is already supported by `interactive_playthrough.mjs` and
`earned_boundary.mjs`. It requires a real completion receipt and existing
profile; it checks Current and the receipt's named slot against native save
hash/length/inventory, then checks the actual Continue map against the receipt.
There is no storage-injection branch for stage12. The old profile must be closed
and the owner must serve the immutable DAkDqJGT site at the same4179 origin.
After the real Level11 receipt exists (use its actual filename), the owner can
launch with:

```sh
KAO_EARNED_STAGE=12 \
KAO_EARNED_BOUNDARY="$EARNED_LEVEL11_COMPLETION_SUMMARY" \
KAO_EXPECT_BUNDLE=index-DAkDqJGT.js KAO_PAUSE_ON_SPAWN=1 \
KAO_PREVIOUS_RUN=earned-level11-course2-latest \
node --inspect=127.0.0.1:9229 tools/interactive_playthrough.mjs \
 'http://127.0.0.1:4179/?referenceBuild=index-DAkDqJGT.js' \
 earned-level12-dak earned-level11-course2-latest
```

`EARNED_LEVEL11_COMPLETION_SUMMARY` must point to the real
`evidence/browser/earned-…-completion-summary.json` created at the completed
world-map/named-save boundary. It is deliberately not synthesized here.
Use an unused new run label. The last argument is the existing profile label,
not a save export to import. Startup selects Level12 through ordinary Continue
and Start, then pauses after entry. This command has **not been executed**.
Only after that actual pause may the owner capture with DAkDqJGT and plan a
bounded Level12 candidate using the new source selection.


## Final support and route-minimum guards

The generic planner now requires actual `grounded === true` at every successful
ordinary endpoint, including all-walk sections without an explicit `land` flag.
It uses the shared `routeCompletionFailure` guard after a successful controller
decision; final pose, scene, health, fall counter and configured minima are
checked again before `result.ok` can be true. The report records whether that
final check ran and its failure reason. Mid-route airtime remains valid.

After every CPU step the same guard runs with only the support requirement
removed. Thus a minimumY/minimumHealth breach between controller observations
is retained as a failure even if later ticks would recover. Existing per-tick
engine damage/fall/pending-system checks remain unchanged. No live support
state is inferred from a nonpositive fall counter.

All four Level12 opening route sections explicitly mark their walk targets
`land:true`, so the shared live controller requires support too. Five focused
pure-guard assertions passed (mid-route airtime, final support loss, per-step
minimumY/health and supported completion), plus all four route contract parses.
This does not validate a Level12 traversal.
