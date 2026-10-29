# Level15 SKUTER observation and control support

Prepared 2026-10-26 from static inspection and small pure guard tests. No game,
Wine session, inspector, controller input or heavy simulation was run. No
earned Level15 entry or full course is claimed. The product remains the frozen
CcNev4b6 build.

## Existing controls do not yet establish course support

`interactive_playthrough.mjs` has a `board` command that holds forward and
jump until *any* vehicle is active or its default800tick limit expires. It
does not require the SKUTER owner, distinguish boarding from a later detach,
stop on nonfatal health loss, or retain the full vehicle motion/counter state.
Use a fresh actual-entry observation before considering a bounded boarding
attempt; its existence is not boarding verification.

The existing `slide` command feeds `ObservedSlideController` the public player
pose. Without an explicit `slidingMode`, that policy recognizes attachment
only when the player animation equals `snowbord`. SKUTER uses
`skuter.normal.gnd`, `skuter.normal.fly`, `skuter.speedup`,
`skuter.slowdown` and `skuter.enter`, so this path treats it as ordinary walking:
it uses actor yaw instead of observed movement heading and can hold forward
instead of its slide braking branch. Copying the old snowboard command is
therefore an unvalidated steering choice, not an existing SKUTER route driver.

The product itself has separate vehicle motion, animation, attachment,
surface/obstacle detachment, countdown, particles and replay snapshot fields.
Ordinary campaign replay deliberately rejects vehicle scenes because it does
not reconstruct those components. No missing product mechanic is inferred
from that tool restriction.

## Source-backed entry facts

The prepared scene spawns Kao at `[1275.1561,1329,-265.8196]`, yaw31985.
Its one rideable is SKUTER `maxobj`, source owner574334, at
`[1264,1329,-465]`, yaw32768. These positions are authored, not a checked walking
or boarding route. `createVehicleRuntime` loads `objects/skuter/control.def`;
`control2.def` is not the runtime-selected file.

Normal profile values include min/max speed.5/3, max strafe1, horizontal
scale1.2, forward scale1.5 and acceleration.02. They are kernel configuration,
not world-distance-per-second claims. Current vehicle controls are sampled
from admitted player flags on the quarter tick. ArrowUp/Down accelerate/brake;
left/right contribute turning and lateral movement; admitted jump or punch
can enter the vehicle's fire action when its animation row permits it. Do not
infer a standard on-foot jump from Space while attached.

The opening blocking zone is Z−959..−816. Later zones start the gate and
camera changes. The authored finish zone is
X12826.853..12910.147, Y983..1149, Z1017.852..1100.147; it requests next after
five script frames and disables itself. Its old script target string is not
proof of the campaign successor; actual world-map/save dispatch remains the
completion criterion. Sea is disabled. Moving boats and material/obstacle
failure still require actual inspection along the route.

## Separate guarded observation and short controls

`tools/campaign_level15_vehicle.mjs` and `tools/level15_vehicle_guard.mjs` now
provide this transport and its pure guard. Generic slide semantics and ordinary
replay admission are unchanged. The tool requires the actual owned run label,
an **explicit expected reused-profile label**, exact reviewed bundle/index/scene
hashes and a fresh paused scene handle. Both Node process arguments must match;
the genuine Level14 completion receipt is validated through
`readEarnedBoundary(...,15)`. Both Current and the named saved slot must still
match that earned boundary before and after a section. It never writes storage
or loads that receipt as a manufactured course state.

After actually earning Level15, wait for entry suspension to end, pause the
existing page and refresh its scene handle. An observation plan is a local JSON
file containing only `{"mode":"observe"}`. With the existing run/profile,
genuine Level14 receipt and that plan file:

```sh
node tools/capture_owned_scene_handle.mjs "$KAO_RUN_LABEL" level.15
node tools/campaign_level15_vehicle.mjs "$KAO_RUN_LABEL" "$KAO_PROFILE_LABEL" index-CcNev4b6.js "$KAO_LEVEL14_RECEIPT" "$KAO_OBSERVATION_PLAN" entry
```

The final argument is a unique tag. Evidence is written exclusively to
`evidence/browser/<run-label>-<tag>-level15-vehicle.json`; reusing a filename is
rejected. The helper selects the interactive harness by its script URL, then
checks its actual run/profile arguments and the exact `http://127.0.0.1:4179`
page origin. It rejects an active command, held keys or another owned driver.
It verifies all 184 current and archived product sources, the reviewed index,
served bundle and served scene. Paused public state must stay unchanged while
these identities are checked.

The detached observer captures existing fields without collision queries or
update methods:

- Player phase, source/target animations, admitted flags/control cache,
  position/yaw, airFrames, floor-query/material state and inventory/lifecycle.
- `scene.vehicles.snapshot()`: active source owner, per-record attached/dead
  flags, both animation machines, motion velocity/yaw/strafe/bank/pitch/roll,
  previous floor, slope rise, timer, countdown and detach reason.
- `vehicleEffectEmitters.capture()`, `characterParticles.capture()`, existing
  events/particle/audio snapshots, camera, pending sets and authored vehicle
  identity. These snapshots are evidence; capturing them does not itself
  supply a reviewed reconstruction or restore contract.
- Public scene/mode/map identity checks, save hashes, exact tool/build hashes,
  and identical paused before/after captures. A successful observation proves
  no observed gameplay or saved-byte change during those checks.

For input, review the actual observation and local route first. Reuse the same
CLI with a new plan and tag. Every `board` or `ride` plan must reference the
successful `observe` report in its `observation` field; the current tick,
player, vehicle and lifecycle must still exactly match that report. A fresh
observation is required after every section. These plans have no default route:

| Plan field | Required value and limit |
| --- | --- |
| `mode` | `board` or `ride` |
| `observation` | Saved observation report from this exact run/profile/build |
| `maxTicks`, `maxWallMs` | Explicit limits: 1–250 ticks and 1–10000 ms |
| `maxTravel` | Positive cumulative distance, at most 800 world units |
| `minimumY`, `maximumY` | Explicit vertical corridor containing the actual start |
| Board: `corridor` | Finite XZ `min`/`max` pairs containing the actual start |
| Board: `boardControls` | Explicit `forward` or `forward-jump` |
| Ride: `path` | 2–16 XZ points; starts within 20 units; total at most 600 units |
| Ride: `maxCrossTrack`, `lookahead` | Positive, at most 128 and 200 units respectively |
| Ride: `speed` | Explicit `brake`, `coast` or `accelerate` |

Boarding requires a fresh grounded unattached vehicle and stops only when both
the runtime and player identify source owner **574334**, SKUTER. The riding
policy requires that actual attachment, derives its initial heading from native
motion velocity and later heading from observed displacement, and passes an
explicit attached mode to the unchanged pure slide policy. It does not infer
attachment from animation names. The speed choice is explicit; no on-foot
forward behavior is inherited automatically.

Every input section requires default keyboard bindings and sends only ordinary
arrow/Space keys. Health or life changes, detach/destroy, fall/death, lifecycle
change, pending departure, unsupported systems, scene/mode change, observation
gap over 32 ticks, rewind or corridor departure stops the section. It releases
all controlled keys and pauses through the ordinary UI in a cleanup block,
then checks the stopped boundary and saved bytes again. Boarding success means
only the expected attachment; riding success means only that short path's
endpoint. Hitting a time or distance bound is a stopped attempt, not success.

The inner owned process keeps its bounded loop and cleanup if the outer
inspector caller loses its reply; UI clicks have short explicit timeouts. The
Node-only `__referenceVehicleAttempt` report can support recovery. Browser or
inspector failure can still prevent input cleanup and is recorded as a failed
attempt; the transport has not yet been exercised on an earned Level15 page.
Neither a full course nor replay is enabled: reports always retain
`campaignCompletionVerified:false` and `replaySupported:false`.

Five focused tests in `tests/level15-vehicle-guard.test.js` passed in 46 ms.
They cover exact-owner boarding, actual motion and speed controls, stop/release
guards, short path/time boundaries and nonmutating detached capture. Syntax
checks passed for the driver and guard. These are tool checks, not a boarding,
course, native-game comparison or save-completion result.

## Later attachment gap

Levels18/26/29 also require the character-particle attachment controller in a
replay context. Generic `observeCampaignContext` captures event particle groups
but omits the separate `scene.characterParticles.capture()` producer records.
Those records contain active/pending flags, live handles and posed descriptor;
they must be restored alongside the matching shared particle pools and called
after enemy updates. `character-particle-attachments.md` describes the native
order and archive-versus-replay distinction. The product already runs that
controller; a source/actual-entry comparison is needed before admitting these
scenes to ordinary prediction.
