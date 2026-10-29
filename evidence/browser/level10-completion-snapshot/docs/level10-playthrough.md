# Level10 earned snowboard playthrough

Completed owned run: `earned-level10-course1-crp`, exact immutable
`index-CRP2wjzP.js`; harness closed, profile backed up, clean restart verified.
Current/Slot1 now commit Level10 with544coins/0reserve lives,1296bytes, SHA256
`27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`.
The run originally opened a copy of the verified Level09 profile through
ordinary Continue/Start; no storage or live state injection. Its starting
Current/Slot9 boundary was1292bytes, SHA256
`7344c8e2cca22a89bdb89261c000af364e0d861325dbd99529ed8b4aa01d33fc`;
Slot9 still preserves that boundary. The entries below retain chronological
progress and limitations as observed; see `level10-completion.md` for final status.

## Entry and first route failure

Entry142 was100health/444coins/3lives/1checkpoint, unattached. Ordinary Up+Space
boarded the original snowboard and paused289 with100health and no fall.
Read-only contexts capture player phase/control caches, complete vehicle
motion/animation/countdown, SceneEvents, RNG, camera, sliding and pickups.

The prior C4 authored preparation and current CRP share174product source files.
Only enemy logic and boss-HUD-related main/HUD/style files differ; the main
file diff contains HUD changes. This comparison supports reusing preparation,
not identical initial state or full runtime parity. A fresh exact-CRP model
from actual boarded289 passed the first ten-coin item at961/454coins.

Actual trusted steering collected the item at955, but the route's20-unit
arrival circle was never entered: nearest observed distance27.3256 at966.
The follower continued aiming backward, circled, and hit original static
obstacle `detach13110`/307292 at1269. It paused1295 withhealth0,454coins,
3lives and fatal vehicle detachment. This is a failed actual attempt, not a
successful full first-descent check. Different asynchronous inputs accumulated
before the missed arrival; no product physics defect is established.

`level10-first-ten-live-route-failure-analysis.json` retains the pickup, nearest
arrival and fatal contact. The external follower now uses40-unit arrival with
an explicit collected-inventory requirement, and stops when an approached
waypoint recedes by60units after24ticks (within180units). Pickup bounds,
collision and source movement remain unchanged.

## Natural retry

Ordinary Continue allowed death/respawn. Fresh idle136 has100health/454coins/
2lives/1checkpoint; pickup3 remains collected. This is observed browser retry
behavior, not a new native comparison. No life or checkpoint was restored by
the tool. Ordinary boarding on this retry paused279 airborne in `boardjmp`;
that exact different phase and position were captured, not replaced by the
first attempt's grounded boarding state.

One new bounded model using the shared external route controller passes the
revised first-pickup-site route947,100health/454coins/2lives/fall0. Its actual
trusted-input outcome is retained separately. The source-only C4 third-pickup
preparation remains historical and is not earned progress.

## Scope of helper changes

The owned inspector helper now checks the Node command-line run label when
capturing its page handle. A long-running Node debugger had optimized the
module label out of accessible scope (`Cannot access 'label' from debugger`);
the page remains the verified existing harness page. This changes no browser
state. The helper now retains diagnostic frame details on failure.

Only relevant boarding/route observations, changed-helper syntax, five retained
model decision comparisons, and bounded new route models were used. No full
suite, product build or native Wine replay was run. The entire course, later
ramps/landing and durable Level10 completion remain unverified.

## Revised first pickup-site route passed

Actual retry accepted the40-unit point at956 and paused964 at
[7492.644043,2800.958740,-6781.65625],100health/454coins/2lives, still attached
andfall0. The return value and observations record success; the first wrapper
process incorrectly returned status1 because it compared the old platformer
reason string. It now returns status from the explicit success field. This
reporting fix did not require replaying the successful section.

The next exact-CRP model from actual964 passes source item0 at2248 with464coins.
It retains the new receding guard and40-unit external arrival requirement.
The trusted route outcome remains separately observed.

## Second-pickup turn: actual rock collision retained

The next actual route hit posed rock `kmien3b0`/338970 at2027, before item0,
and paused2036 withhealth0/454coins/2lives. The source model had passed that
rock narrowly; sampled actual and modeled trajectories differ, so the passed
prediction is not an earned success or matched-input physics proof.

The prepared correction steers earlier/west through10900/-8600 and10780/-9350.
A retained old-healthy-context model passes2232/464coins. Read-only bounds
analysis measures minimum sampled horizontal distance72.96 to the fatal
rock's initialized box, versus box overlap in the old model and actual route.
This box margin does not certify all other obstacles or a future live run.
No original geometry or collision radius changed. The actual second death
and next normal respawn remain separately recorded.

## Corrected rock route and second pickup passed

Second normal respawn reached idle125 with454coins/1life and the first pickup
retained. Ordinary boarding paused260. A fresh captured-source prediction and
actual combined opening/wider-rock route passed: actual2270 is
[10503.479492,2474.097656,-9978.922852],100health/464coins/1life/fall0, attached.
The first and second ten-coin items are now actually collected. The original
rock and pickup bounds remain unchanged; sampled actual box margin is
recorded in `level10-second-pickup-rock-clearance-live.json`.

## Narrow-approach rock and third normal retry

The first-gap approach model passed but actual3220 hit rock `kmien1b4`/374930,
pausing3234 withhealth0/464coins/1life. At the same nearby Z, the retained model
was about8.6units farther left. This is another false-safe route prediction;
no exact-input product divergence is established. A first westward preparation
still overlapped the rock box and was not sent live. A more explicit corridor
through7500/-13000 and7500/-13400 passes its retained-context model with147.47
minimum sampled horizontal box clearance. External residual-turn estimation
reduces unnecessary steering on this approach; source vehicle physics is intact.

Third normal respawn reached idle132 with100health/464coins/0reserve lives,
retaining both pickup0 and3. Ordinary boarding paused271. A fresh-context
combined prefix/wider-rock/explicit-west-corridor route is recorded separately;
no old model state was inserted into this live retry.

## Third retry: narrow crossing, third pickup and ramp landing

The revised combined approach passed actual3508 with100health/464coins and
no fall or detachment. A new narrow-crossing model increased rock379946 box
clearance from56.92 to104.53units by moving one external point west. Actual
rock clearance was106.19units. Six route points passed; the follower then
missed a later50-unit waypoint and safely paused4089 on its receding guard.
No death or inventory loss occurred. Failed old-point and dense middle-line
continuations remain model-only. A west-corridor model passed; a farther-west
alternative hit boundary332596 and was rejected before live input.

The passing middle corridor reached actual4547,100health/464coins,grounded
and attached. Fresh third-pickup planning had70.24units sampled box clearance
to rock372650 and66.81 to tree339726. Actual4917 collected item1, bringing the
run to474coins (30collected on Level10),100health and0reserve lives. The next
short ramp model ended airborne and therefore did not establish a landing.
A longer continuation over original ramp310676 reached the lower track;
actual5127 is [10379.519531,1654.912598,-20475.882813],grounded/attached,
100health/474coins/fall0. No jump assist or source physics change was needed.

Evidence prefixes: `level10-retry3-narrow-west`, `level10-retry3-middle-west-corridor`,
`level10-retry3-third-pickup`, and `level10-retry3-ramp-lower-track`; corresponding
`earned-level10-course1-crp-*-vehicle-route.json` files retain actual inputs.
The generalized read-only clearance helper measures sampled posed proxy boxes;
it explicitly does not certify swept triangle clearance or animated history.
Current/Slot9 remain the durable Level09 save; all Level10 progress is live.

## Fourth pickup and middle descent

Lower bend5599 and return bend6276 passed live at100health/474coins.
Fourth pickup2 collected during the next actual route; the old arrival circle
was missed and the receding guard paused6798 airborne,100health/484coins.
This remains a guarded route stop, not a successful arrival-circle traversal.
The pickup itself is observed. The external controller now allows an explicit
`arrivalOnInventory` option on pickup targets, requiring a specified coin total.
Read-only replay of this retained run accepts collection6765; the unchanged
legacy option still reproduces its original guarded stop6792. No browser replay
or product change was needed for that focused check.

Second ramp landing passed6968, grounded/attached with100health/484coins.
Eastern bend7611 and the balanced northbound route8115 passed with the same
health/inventory. Several rejected northbound predictions are retained: direct
lines touched a tree, and an over-wide turn climbed across a rock box. The
selected route had sampled horizontal box margins68.38(tree355742) and
53.39(rock378350); actual passage is recorded separately. Middle descent9004
passed, still100health/484coins. Its revised first-rock approach increased
modeled rock378122 margin from34.25 to215.56units; nearby tree margin98.74.
No death, fall or detachment has occurred since third normal respawn.

The top-down plots show extracted snow triangles and proxy positions for route
preparation, not rendered visual parity or full collision certification. Fifth
pickup and the remainder of the course are the next live section.

## Fifth and sixth pickups

Fifth pickup4 passed actual9572 with494coins/100health. Third ramp continuation
paused9701 grounded/attached. The east rock line passed10569; its revised tree
approach increased modeled tree347214 box clearance from3.05 to55.68units,
with147.85units to nearby rock376982. An initial forest route model hit a bank
and was rejected without live input. Earlier turning passed its next model,
with140.55units to rock376754 and148.05/146.92 to the flanking trees.
Actual forest traversal and sixth pickup5 passed11335,504coins/100health,
fall0 and no detachment. Later route sections remain separate from this result.

## Seventh pickup and elevated curve

Seventh pickup6 passed actual12055,514coins/100health/fall0. Two walking/braking
continuations off that ramp missed the narrow elevated support in the detached
model and were not sent live. The shipped snowboard definition enables its
`boardjmp`/`jump` fire animation for original jump controls. The external
controller and detached input adapter now expose Space for requested route
points; neither original movement nor jump height changed. A fresh jump model
landed, and an observed-position arrival gate avoided circling its tight target.
Actual original Space jump reached grounded elevated landing12240,100health.

The fresh actual landing was farther east than the earlier model. A no-jump
continuation hit edge304246 in the detached world; an original second Space
jump passed the curve. Widening its tree exit increased modeled tree358238
box clearance to55.91units while retaining109.16 to rock376070. Actual elevated
exit12992 is grounded/attached,100health/514coins/fall0. These are browser course
results, not a new native matched-input or audiovisual comparison. No reserve
lives remain, and durable Current/Slot9 still contain the Level09 boundary.

## Eighth and ninth pickups

Lower western bend13900 passed at100health/514coins. Its widened tree341182
line had172.63units modeled box margin. Eighth pickup7 passed15079 with524coins,
100health/fall0. The revised approach moved away from rock374246 while retaining
58.12units to tree359278. Original Space action off this ramp passed the next
rock and bend; ninth pickup8 passed16393 with534coins/100health/fall0. Horizontal
AABB overlap during an airborne rock pass is recorded and is not claimed as
positive box clearance; the source collision simulation and actual outcome
are the bounded evidence. No death since the third normal respawn, and the
course has not yet reached its durable commit.

## All100 course coins collected

Tenth pickup9 passed actual17251 with544totalcoins/100health/fall0. The inventory
increase from the444coin Level09 boundary is exactly100, matching all ten
original ten-coin items. The revised bend increased tree351374 box clearance
from29.90 to149.33units and retained73.49 to rock338442. This is actual live
collection; it is not yet a durable stage record until the normal exit commits.

## Original exit, durable commit and clean restart

Final forest17805, finish bend18502, channel18824 and ramp18949 passed live,
100health/544coins/fall0. Original material0 surface8330 caused safe detach18954
(fatal:false); ordinary neutral continuation and walking completed `fallfrnt`
and entered the exit. `leave` was paused19450, then ordinary Continue finished
the transition to worldmap19526, Level11 selected/unlocked. Current/Slot1 are
identical1296bytes, SHA256
`27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`.
All100coins/10items/mask1023 are committed; saved vehicleTicks[1]=18697.
Prior Slot1 was exported before ordinary reuse; Slot9 remains unchanged.
Closed profile backup and a single clean-restart Continue/LoadSlot1 check pass,
with no browser/network errors. See `level10-completion.md` for evidence/limits.
