# Boss2 earned-fight preparation

Status: static preparation, a read-only observation helper and one successful
seeded CPU fight prototype, 2026-10-25. No
live page, Wine process, earned profile, product source or runtime build was
changed. This is not a completed fight or a validated navigation route.

## Evidence and entry

The native phase/geometry evidence is described in
[`native-boss2-validation.md`](native-boss2-validation.md), with original x86
outputs in `evidence/native/boss2-emulated.json`. The helper is
`tools/observe_boss02.mjs`; its exact melee predicate agrees with all 87 retained
native melee cases. `tests/boss02-observation.test.js` has three focused tests
covering those cases, phase boundaries, detached output and completion scope.

Shipped `public/assets/scenes/boss.02.json` places the browser-coordinate spawn
at `[7500.6572265625,338.51068115234375,749.70166015625]`, yaw33713. Boss center is
`[7562.4707,305,551.7427]`; initial horizontal separation is approximately207.
Only BOSS20 is enabled for Windows. The other three actor placements have `$DC`
suffixes and are excluded. There are no pickups or bonus scenes. The initializer
starts24 ice-object tracks at staggered phases; the run script is empty. Sea is
at y0. These facts do not prove that any arbitrary point near the boss is safe
floor: test candidate paths against actual collision and moving objects first.

The campaign index is12, reached after Level12 (index11); the subsequent stage
is Level14 (index13). Keep the exact entry save and its source-build hash before
the first attempt. Do not transplant a Level11 planner snapshot into this scene.

## Native conditions to observe

| Phase | Native/port condition | Consequence |
| --- | --- | --- |
| Patrol/chase | state1/2, usually slot0/1 | Not vulnerable. Chase initiation also depends on arena range, clear visibility and no player contact cooldown. |
| Attack1 | state4, slot6, motion `attack1`,35frames | Entry needs horizontal distance<150, height difference<128, boss-facing angle>310 or<50, contact timer clear, actor cooldown0 and nonzero attack power. It still executes chase/contact logic; do not assume a fixed harmless pose. |
| Missed result | state32, slot2, `attack2b`,100frames | Chosen at attack1 completion only if player contact timer is clear. Power becomes0, collision height130. Vulnerable while frame<62 and winLock=false. |
| Successful result | state32, slot3, `attack2a`,25frames | Chosen if player contact timer is still active; not vulnerable, retains attack power and height80. |
| Accepted hit | state32, slot4, `fallback`,170frames | Hit count increments and winLock=true. No second hit in this recovery. At frame169 return to walk with cooldown300, normal attack power and height80. |
| Dying | state72, slot7, `death`,90frames | Triggered when hits equals required count. Power0. Celebrate at frame>=49; at frame>=88 set state8 and dispatch `vNext(' ')`. |

The ordinary cooldown counter decreases by2 per active simulation step. The
model frame advances on the four-tick schedule. Do not interpret cooldown300
as300 animation frames or drive phases using wall-clock sleeps. The isolated
native sequences return a missed result to walk at step396 and a successful
result at step96; those are cadence evidence, not whole-arena route predictions.

Easy/Normal/Hard require2/3/4 accepted hits. Incoming power is20/20/25. Contacts
set the shared player cooldown to260ticks. The result checks that cooldown,
not health loss: immunity can decline damage while contact still counts, and
`charact/capatack` still sounds. Use the explicit result phase, not sound or an
unchanged health value, to decide whether to attack.

Within the vulnerable phase, native `41c1b0`/`40cca0` uses the current motion's
real frame bounds. It tests two player samples at y+64 and y+100 with reach80,
then requires relative angle strictly between-260 and-110 degrees or a second
close-range reach12 test. A radius80 check between character centers is wrong.
`boss02MeleeNow` reports this exact *present-tick* predicate and its components.
It does not predict where either actor or their bounds will be when input
eventually produces an attack.

Use punch for the initial candidate. Shipped `denis.win/anim3.def` emits its
attack at source animation `fire1m` frame1, whereas tail uses `fire2m` frame10.
Both ultimately reach the same boss melee handler. Input and graph advancement
occur after the attack-window producer at the local quarter wrap, so a press is
not an immediate hit; source/target animation, blend and attack availability
must be observed. Glove targeting requires destroyable=true; Boss2 is false.

## Candidate full-cycle controller

This is a bounded strategy to validate after the earned entry, not an earned
autonomous runner. Navigation targets must come from a collision-checked
central-arena route and be confirmed with ordinary movement first.

1. Capture a detached entry observation, floor/support and complete pending
   sets. Acquire a verified retreat anchor on the central floor. Approach the
   boss's front to trigger attack1; avoid physical contact on the approach.
2. On explicit attack1, including state4 with pendingMotion.slot6 before the
   displayed slot changes, retreat along the verified corridor. The prototype
   below uses Turn Around plus forward movement. Ordinary backward walking and
   slow manual turning both failed the initial bounded attempt. Keep observing
   the contact timer and changing frame bounds. No universal safe distance is
   claimed.
3. On slot2/state32, close the checked gap, turn to face and punch early enough
   for the source-frame event before boss frame62. Check `meleeNow` throughout.
   Late arrival or slot3 means abandon this opportunity and return to safety.
4. Stop input immediately after exactly one newly accepted hit and capture the
   state. If nonfinal, allow slot4 recovery; retain the anchor and start the
   next lure only after walk/cooldown readiness. Repeat for the observed
   requiredHits, not a hard-coded three.
5. On the final hit release combat/movement keys. Observe dying, celebration,
   exit dispatch and the subsequent campaign transition separately. A hit
   count, `yupie` animation, state8 or `bosses.exited` alone is insufficient to
   claim durable completion.

For the first bounded attempt, stop/pause on unexpected damage, any death/fall,
unknown phase, nonempty pending subsystem set, lost support/corridor, scene
change, tick rewind, or an observation gap>32ticks. A tighter polling bound is
appropriate near frame62. Do not hold keys across an unexpected transition.
The old Boss1 repeat driver supplies the read-only-state/ordinary-key pattern,
but its first-inspector-target selection and old text selectors should not be
copied: explicitly identify the owned page and current pause/resume controls.

Required final proof: actual world-map transition through the game's exit
request, active campaign cleared, completed Boss2 record with successor
unlocked, updated Current save exported and parsed, and matching inventory.
Boss2 has zero required items, so this proof cannot be replaced by a collectible
threshold check. Record screenshots and input trace alongside the save hash.

## Helper integration

`observeBoss02({tick,scene,mode,player,enemies,bosses,pending,coordinateZ})` only
reads explicitly supplied handles. It copies the player/actor fields, frame
bounds, counters and phase. It never attaches to a page, steps a simulation,
writes state or sends keys. For the browser build coordinateZ is-1; use the
scene's own value. The output always leaves
`campaignCompletionVerified:false`; a separate campaign/save verifier owns
that decision. Include floor/support, full lifecycle/pending sets and exact
build identity alongside this helper's output in an eventual runner.

The focused checks validate observation semantics only. The chase visibility
and movement leaves in the retained native fixture are isolated; neither they
nor the helper establish a safe full fight, actual browser timing or native
whole-scene parity.

## Hypothetical frozen-D7 prototype

`tools/boss02_hypothetical_frozen.mjs` copies the exact archived
`index-D7-wt8RR.js` product sources into a uniquely named workspace, checks
their hashes, and copies the study/observer/controller tools. It never attaches
to a browser, opens Wine, reads an earned snapshot, or writes a campaign save.
The simulation uses authored spawn, explicit RNG seed1, Normal difficulty,
zero inventory and full health. These intentionally artificial conditions are
recorded in its scope. Source/tool hashes are in each manifest and every loaded
asset hash is in its result.

The static-only run is at
`.local/reference/hypothetical-boss02-static-floor-58a5d4a7-98c3-41f4-a42e-87c1f4f47665/`.
It found1369 flat-deck samples in a25unit grid from x7125..8025,z125..1025,
all y approximately228 and material0, owned by33884/35582/36948. The overlapping
`detach0` object31852 bounds are not the walking floor. The prototype checks
the current center and four30unit offset probes against those deck owners;
this is a conservative local footprint check, not a swept-path proof.

The successful one-seed full-cycle result and its manifest are at
`.local/reference/hypothetical-boss02-approach142-2b044a20-e320-4f19-bdca-abf5aa29f212/`.
An exact preserved copy is under
[`evidence/browser/hypothetical-boss02-d7-seed1`](../evidence/browser/hypothetical-boss02-d7-seed1/),
including `result.json`, `manifest.json`, the three tool versions actually run
and `preservation.json` SHA-256 hashes. Absolute paths in the original manifest
are retained to distinguish original execution from preservation.
It reaches accepted hits at ticks669,1985,3149 and the exit request at3501,
with health100, zero fall counter and no reported pending subsystem. The
death actor is state8, slot7, frame88; the player is in `yupie`. No campaign
dispatcher/save completion is simulated, so `campaignCompletionVerified`
remains false. The trace retains observations, decisions and phase changes.

`tools/observed_boss02_candidate.mjs` is a pure ordinary-key policy. It targets
142unit approach distance; attack entry latches a point310units from the boss
along the away vector. When the turn exceeds135degrees and the player is in
`run`/`stop`, it requests `turnAround` (default keyboard ShiftLeft). The shipped
11frame `run180`/`stp180` completes the turn in40ticks, much faster than manual
turning. It then runs away, quick-turns back on the missed result, approaches
until the exact melee query accepts, and requests punch before boss frame55.
The successful hypothetical trace uses only forward, turnLeft, turnRight,
turnAround and punch. It observes every4ticks. Candidate distances/frame55
margin are empirical choices from this model, not recovered native rules.

Earlier bounded attempts are retained separately: backward retreat took
damage at577 during attack1 frame31, manual turning at565/frame28; approach100
completed one hit but later took contact damage at1773 before the next attack.
The latter motivates stopping at142. Only the described seed1 full fight has
succeeded; no seed sweep, native full-fight run or live browser run occurred.

Focused checks: `node --test tests/boss02-observation.test.js
tests/boss02-candidate.test.js` checks all87 native melee cases, queued attack
classification, detached output, quick-turn trigger release and fail-closed
candidate guards. A syntax check also covers the new tools. The hypothetical
result predates the final missing-observation guard, which does not affect its
complete observations; its manifest retains the exact version actually run.

The current prototype deliberately treats particle groups as visible and omits
physical sound, historical process globals, lifecycle retries, UI masks and
browser input latency. It uses the D7 player/collision/AI/camera and moving
object code, but does not prove whole-scene parity. A later actual-entry
adapter must restore all those required runtime components before treating a
prediction as applicable to earned play. The earned runner should pause at
each new hit before continuing and independently verify the final map/save.

Reproduce from the project root, during a CPU-safe pause in live testing:

```sh
node tools/boss02_hypothetical_frozen.mjs arena static-floor
node tools/boss02_hypothetical_frozen.mjs fight approach142 1 4500
node --test tests/boss02-observation.test.js tests/boss02-candidate.test.js
```

The wrapper emits the unique new workspace, manifest and result paths, and
refuses unsupported source identity or altered archived source hashes. The
default fight limit is only500ticks; the explicit4500 above allows the full
candidate cycle. `prepare` instead of `fight` copies/verifies source without
running simulation. Current tool revisions are recorded anew on each run;
the preserved `tools/` directory records the exact successful version, while
the current policy additionally rejects incomplete observations. No command
here reads or migrates the user's campaign profile.
