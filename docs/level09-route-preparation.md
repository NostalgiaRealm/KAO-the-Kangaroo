# Level09 CPU route preparation

This is a **candidate only**, from the unmodified authored entry of Level09
on Normal. No Level09 browser/native traversal, saved progress, original
installation or earned profile was read or changed. Exactly one bounded
movement candidate was executed per explicitly supported build; it ends at the first coin, before the enemy
patrol and first TNT section described in `level09-route-survey.md`.

Current preparation supports archived `index-BJtlFwMf.js`, with the historical
Dj/Ch/Cw runs retained below. The original executable planning source was the
archive of `index-DjH1NqmF.js`, not the development checkout or the older
Level08 build. That run used
`.local/reference/validated-DjH1NqmF-site/assets` and the existing
`tools/run_frozen_planner.py` to copy and hash-verify every archived product
source. Its separate workspace does not change product files, saves or a browser.
The planner itself only writes new evidence reports and refuses to replace
existing ones. The generic frozen runner also creates a new local workspace
and provenance manifest.

## Source-supported initial approach

The authored prepared-world spawn is
`[-2299.58203125,-1217.308349609375,6760.4521484375]`, native yaw23862.
Prepared Z is the negative of native Z; the yaw is not reflected.

After the original initialization script,51 floor probes cover the290.083-unit
line to the first authored coin at XZ`[-2519.280029296875,6571.02978515625]`.
They include the center and30-unit margins on each side. All return material0,
normalY at least0.995814, with floors between−1219.122 and−1214.957 on static
owners55704/53216. No initial script hides these owners. This establishes
support for the short approach, not the safety of the next enemy or platform.

The one candidate runs the source enter animation and waits until grounded
`stop`, observed at tick121. It then steers toward that first coin using
ordinary forward/turn actions, five-tick observations,650-unit turn deadband,
4096-unit forward cone and12-unit arrival radius. No jump, attack, checkpoint
or special action is needed for this prefix. It releases all actions upon
arrival and advances32 neutral ticks to observe deceleration.

| Boundary | Tick | Prepared XYZ | Health / coins / fall counter |
|---|---:|---|---|
| Entry settled |121|−2299.582,−1217.308,6760.452|100 /0 /0|
| Within arrival radius |306|−2510.228,−1219.121,6577.108|100 /1 /0|
| Released and stopped |338|−2515.575,−1219.121,6572.999|100 /1 /0|

The nearest modeled enemy remained at least479.763 units away. `ESKIMOS0`
stayed in patrol state1 through the final sample. There were no transition
requests, unsupported script calls or pending enemy systems in this bounded
run. A future trusted run must still observe its actual enemy phase and stop
on damage, fall, retry or unexpected scene change; these modeled results do
not establish an earned or universally safe route.

## Model and continuation boundary

`tools/plan_level09_opening.mjs` adapts the Level08 CPU harness with the newer
Dj floor-callback order: surface effects run in `beforeFloorTail`, then the
player's floor tail runs, then body contacts resolve. It includes posed proxy
and moving collision, object bounds/zone callbacks, source event programs,
player phase/input history/cached controls, sliding/ledge, surface effects,
native fall counter, source camera, enemy floor/visibility/AI, combat and
pickup collection in its pre-input phase. No rideable is authored here; the
tool rejects an asset revision containing one rather than omitting boarding.
Sea is disabled, as authored; it does not borrow Level08's sea height.

The fixed planning seed1 and synthetic inventory0coins/3lives/0gloves/
0checkpoints are not earned values. Particle simulation treats all groups as
visible. Audio, device input timing, process-global history, complete initial
archive/reset behavior, viewport-based particle visibility and full
death/retry remain outside this model. Damage, a positive fall counter or a
scene transition aborts it. This short material0 approach does not validate
Level09's18 material1 triangles, later moving platforms, electricity, bombs,
bonus entrance or finish.

Future continuation cannot reconstruct Dj controls from the current held
keys or `sampledFlags`. `tools/plan_level09_state.mjs` captures and restores
the persistent `{turn,forward,strafe}` cache alongside local phase, direction
delays, input history, animation, root scale and surface/ice state. It rejects
an absent/nonfinite cache and a mismatched build. The actual read-only
snapshot must include `__kao.playerControls.cachedControls`, even when a
between-wrap snapshot has keys already released. No reset or cache refresh
may follow seeding. Five focused offline checks use the actual archived
`NativePlayer`, including one between-wrap tick whose cached forward value
is deliberately inconsistent with its sampled `BACK` flag: the cached value
is preserved and consumed. Returned data are detached copies.

That helper restores **player values only** in a new CPU object. It is not a
full scene continuation interface. Before a future actual snapshot can be
used, its object/proxy/moving states, script variables/queue, shared RNG,
enemies, camera, sliding/ledge and other active components must also be
restored from detached observations. The present CLI intentionally starts
only at the authored entry; it offers no snapshot injection option.

## Evidence and reproduction

- `evidence/browser/level09-opening-survey-DjH1NqmF.json`:51 support probes;
  no player ticks.
- `evidence/browser/level09-opening-candidate-DjH1NqmF.json`:the single338-tick
  model, exact input changes, samples and final detached player state.
- `evidence/browser/level09-planner-state-check-DjH1NqmF.json`:five focused
  state-contract checks.
- `evidence/browser/level09-opening-provenance-DjH1NqmF.json`:completed run
  manifest/report hashes and verification of175 copied product files per run.
  Tool source copies remain in each manifest's unique workspace. Opening
  report `sourceManifestSha256` is the invocation-time hash; the runner later
  adds completion fields, whose final hash is recorded in this sidecar.

Each report includes hashes of the loaded scene, model and definition files.
The frozen manifests preserve the exact executed tool hashes and archive
index. The five checks and three syntax checks are the only added validation;
no broad test suite, build, browser or Wine session was run.

The original invocations were:

```sh
python3 tools/run_frozen_planner.py --bundle index-DjH1NqmF.js tools/plan_level09_opening.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-DjH1NqmF-site/assets' survey
python3 tools/run_frozen_planner.py --bundle index-DjH1NqmF.js tools/plan_level09_state_check.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-DjH1NqmF-site/assets'
python3 tools/run_frozen_planner.py --bundle index-DjH1NqmF.js tools/plan_level09_opening.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-DjH1NqmF-site/assets' candidate
```

They now intentionally refuse to overwrite these reports. A future trial
requires a separately named evidence output and its own recorded scope.

## ChFM9HDm migration preparation

After the name-derived zone correction was independently built and archived,
the same short opening candidate was run once against frozenChFM9HDm. The
51 floor probes, target, movement samples, input changes, milestones and final
result exactly match the retainedDj candidate. Five focused player-state
checks also pass for the newly tagged snapshot contract. That revision accepted
only the explicitly supportedDj/Ch archives, and rejected snapshots
from a different active build or missing cached controls. No old report was
overwritten. The completed manifest/report hashes are in
`evidence/browser/level09-opening-provenance-ChFM9HDm.json`.

This is preparation for the next durable campaign boundary; earnedLevel08
still runs on0u. No Level09 browser entry or broader replay is claimed. Camera
and full world equality were not asserted by the selected observation
comparison. The new invocation changes the bundle and asset directory to
`index-ChFM9HDm.js` and `validated-ChFM9HDm-site/assets`, respectively.

## Cw89kEZO floor-query and camera-latch preparation

The whitelist now also accepts `index-Cw89kEZO.js`. The two Cw invocations
used the existing frozen runner, which copied and hash-verified all177 archived
product source files into separate workspaces. Neither invocation imports the
live development product source. All15 loaded asset hashes match the preceding
Ch candidate. The old Dj/Ch reports and their executed tool copies remain
unchanged; their snapshot contracts do not require fields absent from those
older players.

The Cw player-state contract additionally captures and restores the three
booleans `floorQueryFound`, `cameraKillLatched`, and `cameraKill2Latched`.
They are not inferred from `grounded`, retained `floorHeight`, or the current
zone. Cw snapshots missing any value, or carrying a nonboolean value, are
rejected. Nine focused offline checks passed against the archived real player:
the prior five cache/phase checks plus camera-policy roundtrip and query-free
tick retention, missing-value rejection for each field, malformed-value
rejection for each field, and restoration of false over existing true latches.
This is a detached player-state interface; it still does not restore the
camera controller or complete world context.

Exactly one authored-opening candidate was run for Cw. It used the same
51 support probes and ordinary input policy, reached the first coin at306,
and ended at338 at`[-2515.575439,-1219.121338,6572.998535]`, health100,
coins1, fall counter0. The raw floor query was true and both camera latches
were false at the endpoint. Target, support probes, result, milestones, input
changes, and all sampled pre-existing player/control observations exactly
match Ch after removing only the three newly recorded fields from the Cw
comparison. There were no unsupported scripts, pending enemy systems or
transition requests. This comparison does not assert complete camera/world
equality or a Level09 browser entry.

Audio remains intentionally absent from this planning model. It constructs
neither `NativeSoundEvents` nor `NativePlayerFallVoice`; the voice handle,
attempted latch, sound-pool state, audio RNG effects and audible output are
neither simulated nor restored. Capturing camera-policy latches does not
establish the fall-voice producer's behavior. A future actual-snapshot
continuation needing audio must restore that separate context explicitly.

The completed source manifests, report hashes, asset comparison and selected
observation comparison are recorded in
`evidence/browser/level09-opening-provenance-Cw89kEZO.json`. The new reports are
`level09-opening-candidate-Cw89kEZO.json` and
`level09-planner-state-check-Cw89kEZO.json` in the same directory, with separate
console logs. These were the only execution checks, alongside syntax checks
of the three edited tools; no build, broad test suite, browser, Wine session,
saved state or earned profile was used.

```sh
python3 tools/run_frozen_planner.py --bundle index-Cw89kEZO.js tools/plan_level09_state_check.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-Cw89kEZO-site/assets'
python3 tools/run_frozen_planner.py --bundle index-Cw89kEZO.js tools/plan_level09_opening.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-Cw89kEZO-site/assets' candidate
```

The reports refuse overwrite. This is candidate preparation for a later
durable campaign boundary, not an actual or earned Level09 entry.

## BJtlFwMf action-audio and push-tail preparation

The explicit whitelist also accepts `index-BJtlFwMf.js`. Its state contract
retains Cw's three required camera-policy booleans and the persistent control
cache. `LEVEL09_PLAYER_FIELDS` exports the same frozen field-name list for a
separate read-only observer; snapshot shape remains
`{bundle,fields,phase,sampledFlags,externalFlags}`. It still restores only a
new CPU player's values, not a complete world or live browser.

BJ adds `playerActionAudio` and moves final push commit into the player tail.
This planner constructs no sound owner, `NativePlayerFallVoice` or
`NativePlayerActionAudio`, and explicitly omits both voice/producer handles
from snapshot capture/restore. It therefore makes no claim about push/impact
sound timing, sound lifetime or output. The BJ contact probe follows the
floor/water/sliding callback, matching the new source integration; earlier
supported builds retain their prior adapter path. BJ's `contacts.afterMove`
only restores temporary flags, and its actual player owns the final commit.

The opening has no active push. The scene does contain authored pushables
`box020`/254010 and `box021`/254596; their static collision geometry remains
present, but this short model does not construct their push-translation
controller. A requested push acquisition now aborts the candidate rather than
silently continuing. The BJ report has no pending contact requests and no
active push owner. A future continuation that reaches a box must restore and
wire that separate controller and object state before it can claim coverage.

Exactly two execution checks ran against the frozen runner: nine focused
player-state checks and one authored-opening candidate. Both passed. Each
invocation copied and hash-verified all178 archived product source files;
the executed copies of the three owned tools were also checked against their
recorded hashes. All15 loaded asset hashes match Cw. The nine checks include
the persistent cache/local-phase behavior and camera-latch requirements;
the existing roundtrip check also confirms no audio producer is fabricated.

The candidate's target,51 support probes, authored initial observation,
milestones, input changes, sampled phase/input/XYZ observations, and complete
captured player state all match the previous Cw result exactly after excluding
only `finalPlayer.bundle`. It reaches the coin at306 and ends at338 at
`[-2515.575439453125,-1219.121337890625,6572.99853515625]`, yaw23078,
grounded `stop`, health100, coins1 and fall counter0. Final local phase is2,
draw phase1, cached controls all zero, raw floor query true and both camera
kill latches false. There are no unsupported scripts, pending enemy/contact
systems or scene requests in this prefix. Full camera/world equality was not
asserted, and this is not an actual or earned Level09 entry.

New evidence (prior reports and executed tool copies remain unchanged):

- `evidence/browser/level09-planner-state-check-BJtlFwMf.json` and `.log`;
- `evidence/browser/level09-opening-candidate-BJtlFwMf.json` and `.log`;
- `evidence/browser/level09-opening-provenance-BJtlFwMf.json`, containing
  completed manifest, tool/report/asset hashes and exact selected comparisons.

```sh
nice -n 10 python3 tools/run_frozen_planner.py --bundle index-BJtlFwMf.js tools/plan_level09_state_check.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-BJtlFwMf-site/assets'
nice -n 10 python3 tools/run_frozen_planner.py --bundle index-BJtlFwMf.js tools/plan_level09_opening.mjs '/home/rick/Documents/Rebuilds/KAO the Kangaroo/.local/reference/validated-BJtlFwMf-site/assets' candidate
```

The reports refuse overwrite. Only these focused checks and tool syntax
checks ran; no product change, build, broad test suite, browser, Wine or
earned-state write was performed.
