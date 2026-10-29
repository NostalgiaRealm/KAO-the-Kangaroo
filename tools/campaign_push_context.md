# Ordinary planner: push-state preparation

Status: passive/moved pushable geometry is modeled by the shared campaign
adapter. Active pushing remains refused by default; `KAO_EXPERIMENTAL_PUSH=1`
explicitly enables the experimental source mechanics. No product, existing Level11 tool, live page or Wine state
was changed. These are CPU component checks, not a solved Level12 puzzle.

## Fixed passive geometry omission

The initial generic adapter passed only `SceneEvents.transforms` to
`TriangleWorld.setMotionTransforms`. Pushable parts use their sourceOffset as
motionId, so without a push record their dynamic triangles were disabled.
The intended contact pending guard could therefore fail to see the box.

The adapter now constructs the production `NativePushables`, restores its
observed geometry, merges its records with moving tracks using the same
previousMatrix-copy boundary as `OriginalScene.updateCollisionWorld`, and
uses translated pushable bounds for object interactions and positional cues.
Default mode does not pass that controller to `NativePlayerContacts` or
`NativePlayer`. Real face contact therefore records `push acquisition adapter`
and stops. The explicit experimental mode binds the same restored controller
to both source contacts and player, with the source action-audio probe gate
running without an audio backend.

The one warmup collision refresh after restoration uses
`advancePrevious:false`. Consuming previousMatrix during warmup and then again
at the first modeled tick would erase a valid one-tick carry displacement.
Each actual modeled tick uses the production copy-then-advance behavior.

## Captured component contract

`pushContext` is required, even with no pushables, and contains:

- All authored push record IDs, numeric offset, appliedOffset, bounds,
  matrix and previousMatrix.
- Active id/origin/direction/baseOffset/progress, with non-null active state
  admitted only by explicit experimental opt-in.
- All1024 `world.polyhedra.scratch` classification bytes.

`NativePushables.capture()` alone is insufficient for this component replay:
its archive restore recomputes geometry and copies current to previous. It
omits a pending sub0.0001 translation below regeneration threshold, the
previous transform, and native near-plane classification scratch. Those are
needed to continue a paused update rather than load a gameplay archive.

The new helper restores numeric matrices directly without invoking a live
engine. This is ordinary JSON numeric snapshot fidelity; it is not a new
bit-exact float serialization format. The observers only copy state.
`pushStarted` and `pushBlocked` are also captured player fields for a future
active adapter. Geometry and scratch validation rejects missing record IDs,
wrong vector/matrix sizes and incomplete scratch arrays.

## Active-push integration requirements and evidence

Reviewed source: `src/scene.js`263–272,322–348;
`src/game/player-contacts.js` constructor/beforeMove/process/afterMove;
`src/game/player.js`265,341–347,432,578–598; and
`src/game/player-action-audio.js`.

1. Restore the rich geometry contract and bind the same controller to both
   scene and contacts (contacts assigns player.pushables). Verify observed
   active ID exists and collision-enabled owner flags agree. Preserve
   player.pushStarted/pushBlocked and held/cached FORW state.
2. Supply `NativePlayerActionAudio` with an explicitly scoped logical sound
   owner. This class also owns the `pushProcessed` gate: its geometric probe
   must occur exactly once. Restoring an arbitrary default active sound
   handle would make sound lifetime/cues falsely look reproduced. Capture
   the observed push handle and logical active owner state or explicitly
   exclude audio while reproducing the geometric gate without claiming full
   action-audio replay. Do not silently invent a live physical voice.
3. Use production order: beginTick resets pushProcessed; floor/water/sliding
   run; contacts.beforeMove projects a test-only translation, rolls it back,
   and temporarily sets owner runtime bit8 when clear; body callbacks acquire
   an eligible facing/interior face; contacts.afterMove restores exactly the
   prior bit; player.actionAudio.probePush supplies only a missing probe;
   quarter input may release FORW and the graph may enter/exit push or pain;
   player.leave.afterMovement precedes `commitPush`; only then does committed
   translation advance. Never add a second outer `push.advance` call.
4. Reproduce object blocking with `world.pushableBlocked` (native polyhedron
   mesh crossing), not an AABB shortcut. It excludes model proxies, uses
   source owner ordering/runtime masks and persistent near-plane bytes.
5. Before lifting refusal, compare uninterrupted production components with
   a captured/restored split run for: acquisition, first blend ticks, continuing
   push, normal release, blocked rollback, backward projection, activated
   owner release, pain release and moving-platform carry. Include both a
   synthetic obstructed box and the actual Level12 source mesh/nearby floor.
   Verify player poses, offset/appliedOffset, previous matrices, scratch,
   runtime flags and probe/commit call order. Then one bounded real snapshot
   and ordinary input comparison is still needed; no puzzle completion claim
   follows from those component tests alone.

Native evidence already available: `docs/native-pushing.md` and
`evidence/native/push-overlap-emulated.json` cover223 mesh overlap cases and
8 translated shipped-mesh cases; existing action-audio tests cover probe/cue
boundaries. They do not by themselves validate this new planner integration.

## Focused checks run

`node tools/campaign_push_context_check.mjs` checks rich snapshot round-trip,
subthreshold pending translation, missing-state refusal, non-consuming warmup,
previous-transform copying, enabled box triangles, translated floor support,
and preserved first-acquisition refusal. It uses immutable D7 Level12 data
and controlled CPU objects. The first run used an incorrect test accessor
`floor.objectId`; correcting it to the production return field `floor.object`
made the check pass, without changing product/helper behavior.

## Experimental active mechanics checks

`campaign_push_mechanics.mjs` binds the actual `NativePushables` into
`NativePlayerContacts` and installs `NativePlayerActionAudio` without a sound
backend. This retains its once-per-update geometric probe gate; emitted
audio, handle lifetime and sound continuity are expressly outside this check.
The generic planner selects this adapter only with explicit experimental
opt-in; default refusal remains. Read-only capture now honors the same
`KAO_EXPERIMENTAL_PUSH=1` option when reporting admission. It records
`captureOptions.experimentalPush` separately from observed game state and also
retains `defaultAdmission` in opt-in captures, so the unchanged default refusal
is visible. Planning still recomputes admission from the actual captured fields;
the capture's admission label is not a capability token.

`node tools/campaign_push_split_check.mjs` places a controlled player beside
the actual Level12 box and uses the source player update and body collision
callbacks. It acquires and pushes the original box, snapshots during pushing,
then compares all captured player/push/object components after each of193
subsequent updates against an uninterrupted run. The fixture also verifies
normal FORW release, pain release, activated-owner release, backwards-progress
refusal, collision with actual neighboring ship geometry and12 repeated
blocked rollback updates. A pre-existing runtime suppression bit survives
probe cleanup. A separate controlled placement on top of the box retains
the first -12-unit support carry across restoration.

The report `evidence/native/campaign-level12/push-split-check.json` includes
current recursively imported source hashes and immutable D7 asset hashes.
This is current-source CPU evidence, not a statement that current sources
equal D7, not native runtime evidence, and not an earned Level12 traversal.

The shared `campaign_engine.mjs` now implements the combined ordering and
snapshot restoration. The bounded combined check is documented in
`campaign_ordinary.md`; its nine checks passed using verified archived D7
product source, with153 successive full component comparisons. The source
owner is validated after world/player restoration; an owner activated after
the prior player tick is retained for the source beforeMove release path.

Remaining before runtime validation: capture a real ordinarily paused
Level12 context and compare one bounded ordinary input continuation when
requested. No such live comparison was performed. Active pushing therefore
remains explicitly experimental. Physical audio/voice lifetime and dynamic
viewport visibility are excluded. Default first-acquisition refusal and all
vehicle/boss/character attachment restrictions remain.

## Review before the next archive

The existing adapter already captures/restores the fields needed for the
bounded source mechanics: active origin/direction/baseOffset/progress;
offset/appliedOffset/bounds/current and previous matrices;1024 persistent
classification bytes; object runtime flags; player pushStarted/pushBlocked,
sampled FORW, cached controls and phase. Contacts' suppressed-owner bit is
restored within each synchronous movement call, before an ordinary UI pause
can be observed, so it is not a persistent between-tick field to invent.
The silent action-audio owner's pushProcessed gate resets in source beginTick;
there is no missing across-tick geometry latch behind its excluded sound handle.

Do not replace this with a second push simulator. For the first actual Level12
contact on the next admitted build, make a fresh paused observation with explicit
opt-in, run a bounded frozen prediction, then have the owner apply only ordinary
input. Compare pose/phase, active owner/progress, both offsets, previous matrix,
runtime flags and scratch after the same ticks. Use an observation before first
contact and another during active push; then release FORW normally. Preserve
the previous D7 combined check as D7 evidence, not proof for the next build.
Blocking, pain, owner activation and support carry already have controlled
component fixtures; repeat only cases affected by actual observed differences
or the new collision cutoff. Audio continuity and live visibility remain outside
the detached prediction. None of these steps is recorded as already executed.
