# Earned Level08 playthrough

Current status: **Level08 completed through ordinary controls on frozen
`index-0uLME36y.js`.** The original exit returned to the world map at30974,
selecting Level09 with nine unlocked stages,325coins,0gloves and1life.
Final gameplay health was20. Current and ordinary Slot8 saves match exactly;
a clean restart verified both Continue and named Slot8 on the same build.
The genuine profile is backed up. The optional bonus visit collected6/60coins;
remaining collectibles are not claimed complete. The failures, three ordinary
checkpoint retries, and actual damage are retained below.

## Genuine entry boundary

The previous Normal Boss1 completion was saved and clean-restart verified as
current/Slot7,1244bytes, SHA256
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
The existing `.local/reference/earned-level03/profile` was reopened on frozen
`index-0uLME36y.js`, served from
`.local/reference/validated-0uLME36y-site` at origin127.0.0.1:4179. The exact
current and Slot7 hashes and exact bundle were checked before gameplay.
Ordinary Continue showed eight unlocked stages, selected `level.08` (index7),
246coins and two lives. Ordinary Start entered the scene. No storage or live
checkpoint migration was performed.

The run is `earned-level08-course1`. The main observer is
`tools/interactive_playthrough.mjs`, stage8, with `KAO_PAUSE_ON_SPAWN=1`.
The initial paused observation was tick140 at
`[89.460449,-652.036194,-843.220642]`, yaw2400, stop4.75, grounded,
100health/246coins/2lives/1carried checkpoint. The build-specific same-origin
query avoided stale entry HTML; cache disabling and the exact bundle guard
were also retained.

## Actual timed opening

The continuous trusted-key driver used
`tools/routes/level08-opening-candidate.json`, `spawn-to-kra00`, with timed
72-tick jump holds, actual-grounded landing gates and explicit neutral waits.
Read-only detached position/phase/grounded state guided ordinary Playwright
keyboard input. No engine positions, clock, counters, animations, object state
or saved progress were written.

| Observed tick | Milestone | Health / coins |
| --- | --- | --- |
|298|Start platform departure edge near `[119.915,-652.036,-606.150]`|100 /246|
|439|Grounded on first TNT platform near `[99.751,-667.365,-320.427]`|100 /246|
|594|TNT departure edge near `[1.646,-667.365,-201.037]`|100 /246|
|706|Grounded on `kra_02` near `[-68.789,-681.002,38.965]`|100 /246|
|862|Grounded on `kra_00` near `[-102.257,-680.039,278.352]`|100 /247|
|996|Large platform center near `[-104.059,-699.881,434.339]`|100 /247|
|1054|First observed20health loss during final neutral wait|80 /247|
|1064|Input guard has released keys and paused through UI|80 /247|

The bridge crossing succeeded, but the complete candidate's final60-tick wait
was interrupted by its health guard. The report therefore correctly says
`health decreased`, rather than claiming that all commands completed. At the
pause Kao is grounded at `[-104.096977,-696.964905,442.593262]`, yaw48,
fallfrnt1.75, two lives and one carried checkpoint; no death/fall counter is
active. ESKIMOS2 is nearby, with recent attack1/blend state and contact cooldown24.
That state is consistent with enemy damage; the observer does not independently
record a definitive damage-source event.

The route trace contains217 observations and42 key actions, with maximum gap9
logical ticks. Preserve its actual later enemy timing separately from the
two earlier CPU candidates that ended with100health. Their reconstructed RNG
and initial process state were never guaranteed to match the browser.

## Evidence and continuation

- `evidence/browser/earned-level08-course1.json`: persistent UI observer,
  verified entry/map/bundle and errors. It is still being updated while the
  ordinary paused run remains open.
- `earned-level08-course1-spawn-to-kra00-continuous.json`: complete opening
  input schedule, observed milestones, guard result and paused state.
- `level08-course1-spawn-state.json`: actual entry state.
- `level08-course1-kra00-state.json`: full detached actor, moving-object,
  proxy, world, zone and script-variable observation at1064.
- `level08-course1-kra00-planning-state.json`: same paused clock,60queued
  script actions, script RNG, input history/direction counters, animation
  blend/multipliers and camera. This is planning evidence, not an injected
  runtime archive.
- `earned-level08-course1-kra00-paused.png`: actual paused view.

The next bounded route starts from the actual80-health state and nearby enemy
phase. A carried checkpoint may be placed through ordinary input once a safe
reachable position is established outside the current attack proximity.
Downstream geometry/script candidates are separate CPU work; none advances
the earned campaign. Keep this frozen build for the live run and change builds
only after a durable save boundary.

## Actual first western jump

After a brief owned-tab lifecycle freeze for an unrelated targeted integration
check, the same live tab thawed at the unchanged tick1064. The bounded
`kra00-to-kra05` section used continuous ordinary keys: punch while leaving
ESKIMOS2 toward `[-180,600]`, then a72-tick jump toward `[-200,825]` with an
actual grounded landing gate and24-tick neutral wait. It reached the first
target at1378, grounded landing at1499 and completed the neutral wait at1524.
UI pause settled at1528, `[-199.62555,-713.50763,813.53284]`, yaw832, stop5.75.
Health stayed80; coins247, lives2 and the carried checkpoint1 were unchanged.
No live checkpoint or engine state was transferred during the handoff.

The exact input/observation trace is
`earned-level08-course1-kra00-to-kra05-continuous.json`. Full actor/script
planning observations are `level08-course1-kra05-state.json` and
`level08-course1-kra05-planning-state.json`. The latter records the last damage
at1051 with hurt direction0; its contact safety windows have now expired.
These observations guide a separate candidate for the remaining floe and
rotating bridges, without advancing the actual paused run.

## Actual western bank checkpoint

The actual1528 state continued through `kra05-to-westbank` with ordinary timed
jumps and grounded gates. Grounded milestones were kra_13 at1717, rotating
bridge1 at1971, bridge2 at2240 and the static bank at2475. UI pause settled
at2480. The two bridge coins increased the count to249; health stayed80 and
lives stayed2. Trace: `earned-level08-course1-kra05-to-westbank-continuous.json`.

Ordinary Continue then Enter placed the carried checkpoint at2492. The run
paused at2511, `[-662.492065,-709.100830,2307.751221]`, yaw2400, stop7.5,
grounded with normalY0.994946. Carried checkpoints became0 and the lifecycle
reports checkpointTick2492. No manual archive or pose write occurred. The
complete actor/script observations are `level08-course1-westbank-state.json`
and `level08-course1-westbank-planning-state.json`; the main observer retains
trusted Continue/Enter actions. This protects the ordinary retry path while
the next authored ramp and region-trigger approach are planned.

## Actual ledge climb

The next trusted-input section walked to the bank edge and used an ordinary
72-tick jump, retaining forward toward the ledge after jump release. The
actual animation observations show `catch` at2661, `hang` at2667, `edgeup`
at2692 and `stop` at2763. No direct climb action or animation/state write was
used. The first upper step was grounded at2806; after an explicit neutral
wait, a second ordinary jump landed on the upper bank at2933. Pause settled
at2967, `[-699.794861,-393.851532,2710.537598]`, yaw65182, stop6.5. Health80,
coins249, lives2 and checkpoint2492 were retained.

Evidence: `earned-level08-course1-westbank-to-upperbank-continuous.json`,
`level08-course1-upperbank-state.json` and
`level08-course1-upperbank-planning-state.json`. The observed ledge sequence
is actual gameplay evidence for this one route/build, not a blanket claim
that every authored ledge has been traversed.

## Actual island ring and eastern shore

Before this section, the planner was isolated to the archived source matching
frozen0uLME36y. Its player.js SHA is
`6d21e189c39cc2b36ef3bb9a114eb4269f6a301551b0d6e69dfcf5af329ac003`;
the concurrently changing development source is not substituted for the live
build. The same candidate passed under that archived source before use.

`upperbank-to-eastshore` retained ordinary punches through the island ring,
then turned south around the authored rock face via `[350,2800]` and
`[500,2750]`. The actual route reached all15 movement targets with80health.
The downhill material0 slope briefly selected `snowbord`, then returned to
run on the lower shore. It ended paused at5464,
`[1047.507446,-670.804016,2506.251709]`, yaw36958, stop2.75, grounded. Coins249,
lives2 and checkpoint2492 remain unchanged. The elevated island coin trail
was not collected by this walking route.

Evidence: `earned-level08-course1-upperbank-to-eastshore-continuous.json`,
`level08-course1-eastshore-state.json` and
`level08-course1-eastshore-planning-state.json`. Actual subsequent floe and
main-region-trigger passage remain to be done.

## Actual main-region trigger

The `eastshore-to-maingate` section crossed four ordinary jump/landing gates
and then walked through the original narrow `zone_t02` strip. Pause settled
at6459 on kra_15, `[2074.166504,-700.019897,1474.302124]`, yaw49502, stop9.5,
grounded. Health stayed80, with249coins/two lives and checkpoint2492. The
CPU candidate's extra coin was not collected in the actual route; no extra
life is claimed.

The detached object records before/after show68→112 owners satisfying
`visible && !zoneHidden && !removed`, consistent with original regional
activation. This is the exact stated snapshot predicate, not a renderer draw
count. Evidence: `earned-level08-course1-eastshore-to-maingate-continuous.json`,
`level08-course1-maingate-state.json` and
`level08-course1-maingate-planning-state.json`. The main level remains open
and incomplete; the next eastern chain is planned from this actual state.

## Actual eastern chain to kra_27

Only the verified safe prefix of the eastern candidate was played; its later
CPU penguin hit remains a rejected planning result. The actual
`maingate-to-kra27` section reached all15 movement/wait commands without
further damage. The250th coin and extra life were observed by tick7008;
the next coin increased the total to251 by7263. Pause settled at7577,
`[3758.849854,-709.142944,1726.100098]`, yaw49502, stop8, grounded. Actual
health80/lives3/checkpoint2492 are retained.

Evidence: `earned-level08-course1-maingate-to-kra27-continuous.json`,
`level08-course1-kra27-state.json` and
`level08-course1-kra27-planning-state.json`. The next penguin approach is
planned from these actual actor and floe phases; no subsequent landing or
main-level completion is claimed.

## Actual PINGWIN2 encounter

The four-leg `kra27-to-kra26` section jumped from the edge, then handed off
to ordinary punch/movement while still airborne; no wait was inserted at
that boundary. The live trial reached the far side without damage and
collected one coin. PINGWIN2 is observed afterward in state255, alpha0 and
scale0. The ordinary combat outcome is retained alongside the rejected
earlier CPU landing that took damage.

Pause settled at8085, `[4226.711426,-711.402161,1937.672974]`, yaw54206,
fire1m10, grounded. Actual inventory is80health/252coins/3lives, with
checkpoint2492. Evidence: `earned-level08-course1-kra27-to-kra26-continuous.json`,
`level08-course1-kra26-state.json` and
`level08-course1-kra26-planning-state.json`.

For later low floes, the planning Y−780 cutoff remains a conservative
observer guard, not a recovered death predicate. Frozen source
`fall-recovery.js` distinguishes supported-floor water depth96 from
unsupported water depth32 and uses a separate fall counter. These authored
low platforms must be assessed using support and counter behavior.

## Actual low floes and eastern shore

`kra26-to-shore` passed all five ordinary movement legs and the final pause.
The first jump took274ticks to meet the grounded target after an observed
turn back, longer than the CPU candidate; subsequent planning therefore uses
the actual later phase rather than the predicted clock. Across206 sampled
observations, maximum gap was10ticks, minimumY−796.685486 and maximum
fallTicks0. This actual supported floe passes below the previous−780 planning
cutoff safely, so that cutoff was not a native death rule. The separate
lower-floe route retains the existing positive-fall-counter stop and a
labelled farther Y safety bound.

Ordinary punches cleared SNOWMAN0, observed afterward state255/alpha0. No
health loss occurred. Pause settled at9014,
`[4795.590332,-744.259949,2323.086670]`, yaw62510, fire1m3.25, grounded.
Health80/coins252/lives3/checkpoint2492 remain. Evidence:
`earned-level08-course1-kra26-to-shore-continuous.json`,
`level08-course1-easternshore-state.json` and
`level08-course1-easternshore-planning-state.json`.

## Actual mainland coin path

The bounded `easternshore-to-gap` prefix reached its12 movement targets with
ordinary punches near enemies and no further damage. Coins increased252→263.
SNOWMAN1 is observed state255/alpha0 after the encounter; ESKIMOS7 remains
alive behind the route. The excluded subsequent walking attempt in the CPU
planner fell from the gap, so no live walking command was issued there.

Actual pause: tick11730, `[6187.785156,-687.566528,4117.702148]`, yaw57759,
fire1m5.25, grounded;80health/263coins/3lives/checkpoint2492. Evidence:
`earned-level08-course1-easternshore-to-gap-continuous.json`,
`level08-course1-gap-state.json` and
`level08-course1-gap-planning-state.json`. The gap jump and pressure steps
remain ahead; the level is still incomplete.

## First gap failure and ordinary retry

The first `gap-to-step1-top` attempt crossed the first gap through a natural
ledge catch and climb, reaching its target at11973 (243ticks, compared with
240 in the CPU candidate). It walked to the second takeoff at12077,
`[6524.667480,-678.325562,4328.493652]`, yaw53839. The second jump reached
an apex nearY−521 but stalled nearX6714 before the step activation strip
(minX6724.514), then fell. The observer first sampled fallTicks4 at12192 and
paused at12202, `[6715.060547,-991.596924,4352.070801]`, fallTicks16,
80health/265coins/3lives. Maximum observation gap was7ticks, so this was not
a feedback-stall trajectory.

The failed trace is preserved separately as
`earned-level08-course1-gap-to-step1-top-failed-t12202.json`, plus
`level08-course1-step1-fall-state.json` and
`level08-course1-step1-fall-planning-state.json`. Position increments at the
same yaw differ from the candidate by17/16, consistent with the original
direction-delay counter's16/17 behavior. The route observer did not capture
that counter every tick; this attribution is source-consistent analysis,
not a directly observed counter value or proof of an engine defect. The
next route will use a later supported takeoff and a fresh first-island state.
The bounded analysis is retained in `level08-step1-takeoff-survey.json`;
static support reachesX6605 atZ4330/4340, leaving room for a later takeoff
near6575 once the actual first-island state is available.

Ordinary Continue and a no-key wait let the game perform its own abyss retry.
At the first retry pause, tick2503, the state was `enter`2.25,
100health/265coins/2lives with lastLoadTick2492 and suspension active.
Ordinary Continue plus200 neutral ticks settled at2715, stop25.25,
`[-662.457947,-709.097839,2307.605225]`; suspension ended, fall counter0.
The collected coins were retained and one life spent. No archive, position,
health, clock or storage was injected. Actual retry snapshots are
`level08-course1-retry1-state.json` and
`level08-course1-retry1-planning-state.json`.

The owned paused tab was lifecycle-frozen at2715 for a separate targeted
boarding check. This is a rendering suspension of the same live page, not
a gameplay migration. `earned-level08-course1-page-lifecycle.jsonl` retains
new handoff observations. The route driver now accepts an optional fourth
CLI report tag so repeated sections preserve original-attempt evidence;
its control logic is unchanged and the file passed a syntax check.

## Retry1 supported-route replay

The same page thawed at2715 after the GPU handoff. The existing western climb
passed again, pausing3179 with100health. On the island, an ordinary enemy hit
at3523 reduced health to80; the guard released input and paused3533 at
`[-622.590881,-383.132629,3001.240967]`, with265coins/2lives. The retained
`upperbank-to-eastshore-retry1-continuous.json` reports the health failure.
The supplementary observation is
`level08-course1-retry1-island-hit-planning-state.json`.

Continuation used the unchanged next supported ground target, original
waypoint2 `[-515,3180]`, with the remaining punch/steering route. This is a
normal control continuation after damage, not a damage-free replay or injected
checkpoint. It reached shoreline5901 with80health/265coins/2lives and fall0.
The new route descriptor is `tools/routes/level08-retry1-resume.json`; exact
keys and observations are in
`earned-level08-course1-island-hit-to-eastshore-retry1-continuous.json`.
Further repeated sections retain the unique `retry1` suffix. Their sequential
report stops on any route guard and is
`earned-level08-course1-retry1-resume-replay.json`.

The remaining demonstrated sections then passed through the original region
gate, eastern floes and mainland. The first gap again crossed successfully,
followed by24 neutral ticks. Actual pause12424 is
`[6405.676270,-677.252380,4273.738281]`, yaw54623, stop7.5, grounded,
80health/270coins/2lives, fall0 and checkpoint2492. These results do not
establish the second jump: it has deliberately not been replayed from the
earlier takeoff. The complete state and planning/input snapshots are
`level08-course1-retry1-first-island-state.json` and
`level08-course1-retry1-first-island-planning-state.json`. The latter captures
phase3/drawPhase2 and forward direction-delay4 at the paused boundary.
Per-section evidence, outcomes and observation gaps are indexed in
`earned-level08-course1-retry1-first-island-summary.json`.

## Corrected first pressure-step crossing

A single bounded frozen-source candidate used the fresh first-island12424
snapshot. It moved the supported takeoff from the earlier6530 target to6575
(radius8), jumped directly toward6860/4420 on the lowering step, then jumped
toward7070/4600 on the higher bank. The source candidate explicitly retained
forward direction-delay16 through the critical crossing. Actual traversal
used only ordinary keys and did not modify the controller or player state.

Actual takeoff target was reached12542 at
`[6567.935547,-677.776184,4327.389160]`; the step landing target passed12692.
The next jump naturally entered catch12759, hang12767 and edgeup12792,
returning to stop12863 and reaching the upper target12938. After the24-tick
neutral segment, UI pause settled12967 at
`[7062.018066,-475.521423,4593.883789]`, yaw55925, stop5.25, grounded.
Health stayed80, coins270, lives2 and checkpoint2492. All130 observations had
fallTicks0; maximum observation gap6ticks. This successful route adjustment
does not establish an engine defect in the earlier failed short takeoff.

Evidence: `earned-level08-course1-first-island-to-step1-top-retry1-continuous.json`,
`level08-course1-retry1-step1-top-state.json`,
`level08-course1-retry1-step1-top-planning-state.json` and
`earned-level08-course1-retry1-step1-top.png`. The next pillars and pressure
step2 remain unplayed.

## Actual pillars before step2

The same12967 page was lifecycle-frozen for two unrelated focused player
checks, then thawed at the unchanged state. Ordinary walk/jump controls
crossed the supported platform centers, avoiding their cut corners. The
first pillar landing target passed13296; the supported central edge passed
13389, and the next bank landing passed13504. After the explicit neutral
wait, UI pause settled13535 at `[7285.882813,-307.107941,5178.452637]`,
yaw61311, stop6.25, grounded. Health remained80, coins rose270→271, lives2,
fall0 and checkpoint2492 remained unchanged.

Evidence: `earned-level08-course1-step1-top-to-step2-bank-retry1-continuous.json`,
`level08-course1-retry1-step2-bank-state.json` and
`level08-course1-retry1-step2-bank-planning-state.json`. Pressure step2 and
the higher mainland remain ahead. The two Normal-visible checkpoint pickups
are behind this route, so no extra risky detour has been added.

## Actual second step and upper mainland

The next ordinary sequence walked to the supported central bank edge,
jumped onto step2, immediately jumped onward to its higher pillar, then
crossed to the mainland. No neutral wait was inserted on the sinking step.
The step target passed13795, the upper pillar14062 and the mainland14214.
After the explicit24-tick neutral segment, UI pause settled14245 at
`[6970.527344,-8.030101,6052.323242]`, yaw465, stop6.75, grounded.
Health stayed80; coins increased271→275, lives2 and checkpoint2492 remained,
and every recorded fall counter remained0.

Evidence: `earned-level08-course1-step2-bank-to-mainland-retry1-continuous.json`,
`level08-course1-retry1-upper-mainland-state.json` and
`level08-course1-retry1-upper-mainland-planning-state.json`. The mainland
enemies, falling-stalactite corridors and final exit remain unplayed.

## Actual first upper stalactite corridor

Four continuous punch/walk targets followed the authored ground path through
the first falling-stalactite trigger. No health loss or fall was recorded.
An immediate ordinary pause after the final target settled15113 at
`[6743.890137,-28,6805.813965]`, yaw2817, fire1m1.75, grounded,
80health/278coins/2lives, checkpoint2492. A broader CPU candidate had taken
ordinary penguin contact beyond this boundary; that unplayed extension was
excluded while the actual nearby actor phase was refreshed.

Evidence: `earned-level08-course1-upper-mainland-to-stal1-retry1-continuous.json`,
`level08-course1-retry1-stal1-state.json` and
`level08-course1-retry1-stal1-planning-state.json`. The second corridor and
final exit remain ahead.

## Actual second upper stalactite corridor

The next six continuous punch/walk legs crossed the second falling-obstacle
trigger without damage. The actual penguin encounter was also cleared before
contact, unlike the earlier broader CPU trial; that difference is retained
as observed timing, not a universal immunity claim. The final target passed
16179 and UI pause settled16194 at
`[6464.035645,-12.139475,7746.253906]`, yaw2033, fire1m6, grounded.
Health remained80, coins increased278→283, lives2 and checkpoint2492 remained,
and no fall counter was recorded. The later walking continuation that had
failed in CPU planning was not executed.

Evidence: `earned-level08-course1-stal1-to-gap-approach-retry1-continuous.json`,
`level08-course1-retry1-stal2-exit-state.json` and
`level08-course1-retry1-stal2-exit-planning-state.json`. The next gap and
later bonus/platform region still require actual traversal.

## Actual bonus-area bank and native-reference handoff

Ordinary walking reached the supported takeoff at16356, followed by a72-tick
jump hold toward6360/8235. The landing target passed16469; after the neutral
wait, UI pause settled16502 at `[6360.047852,-7.844353,8231.527344]`,
yaw2033, stop6, grounded,80health/284coins/2lives andfall0.
`earned-level08-course1-stal2-exit-to-bonus-bank-retry1-continuous.json` and
the `level08-course1-retry1-bonus-bank-{state,planning-state}.json` observations
retain this actual gap crossing.

The same page was then lifecycle-frozen while an independent32bpp native
Boss1 audiovisual attempt ran in the protected Wine clone. That attempt
stopped on ordinary damage and did not advance this earned campaign. After
clone/audio cleanup, the page thawed at exactly16502 with the same position,
health, inventory and checkpoint. The bonus portal and exploding-platform
branch have not yet been entered.

The landing-gated route observer now also retains the read-only
`directionDelay` counters and `rootScale` from its existing scene handle.
This adds evidence for future critical jumps; it does not change steering,
input deadlines, guards or game state. The driver passed its syntax check.
Older observations remain unchanged and do not gain retroactive counter data.

## Actual southern bank

The six-leg normal-course prefix crossed the supported bank without damage
and collected four coins. The last target passed17166; ordinary UI pause
settled17183 at `[5965.985840,92.833176,9018.164063]`, yaw19281, stop2.25,
grounded,80health/288coins/2lives, checkpoint2492 andfall0. The new read-only
fields retain forward direction-delay13 and rootScale0.1 at that pause.
The149 observations have a maximum9-tick gap; the actual paused screenshot
is `earned-level08-course1-retry1-southern-bank.png`.
The next enemy and timed podiums remain ahead. Neither rejected direct
portal leap was attempted in this earned run; the optional bonus remains
unverified.

Evidence: `earned-level08-course1-bonus-bank-to-southern-bank-retry1-continuous.json`
and `level08-course1-retry1-southern-bank-{state,planning-state}.json`.

## Actual optional bonus entry

The final bounded candidate used the supported north tip of the timed podium.
The earned attempt landed on it at17295, reached the aligned takeoff at17472,
and landed on the bonus pillar by17576. Read-only observations retain the
actual forward direction-delay16 throughout that final jump; no operand was
changed. The96 observations have a maximum9-tick gap and no health loss or
fall. The final target was reached during the original leave animation at17676.
The driver's ordinary pause settled17697, still in that animation, and an
ordinary Continue let the source transition finish.

The separate watcher observed bonus.08's first `ice` frame at121, exactly at
the authored position `[-505.359833,-788,-608.211304]`, yaw3040. Its ordinary
Pause settled125 at `[-505.482574,-788,-607.802368]`, ice1,80health/288coins/
2lives. The valid fresh handle verifies bonus.08/current scene/paused125 and
groundedtrue. The measured ice inertia is
`[-0.02873474732041359,0,-0.09578263759613037]`.

Evidence: `earned-level08-course1-southern-bank-to-bonus-portal-retry1-continuous.json`,
`earned-level08-course1-retry1-bonus08-firstice-entry-watch.json`,
`bonus08-earned-entry-{state,planning-state,inertia}.json`. A failed handle
refresh initially used a source-line breakpoint from an edited on-disk
harness; the subsequent stale-parent read is explicitly rejected in
`bonus08-earned-entry-stale-parent-handle-rejected.json`. The refreshed helper
uses the already verified owned page and revalidates the actual current scene;
it writes only Node harness handles, not game state. Only the valid bonus
snapshots feed the interior comparison.

## Actual bonus timer and parent return

The same21 ordinary command sequence was checked once against the actual125
entry. Its pose, phase, input state and separately measured ice inertia matched
the bounded source reconstruction. The earned route collected six coins,
retained80health/2lives and reached the original timer's departure. This is a
six-of60 bonus visit, not an all-coin completion. The route observer saw the
leave animation through7322 and scene disposal at7326. Its transition guard
then ended the generic route with exit1, as expected for a scene change.

The generic cleanup pause occurred while the scene was loading and did not
hold after parent load completed. A separate ordinary Pause was therefore
issued after observing the restored parent; no controls were held during
that interval. The actual settled parent observation is18948 at
`[5867.299805,150.299820,8512]`, yaw36529, stop3.25, grounded,
80health/294coins/2lives,fall0. The lifecycle records lastLoad17750 and the
existing checkpoint2492. No console/page errors were recorded.

A read-only campaign observation confirms active kindmain, bonusCoins6,
bonusItemCount60 and no remaining bonus archive. The committed map still
contains246coins and zero collected Level08 totals. Both current and Slot7
retain the exact Boss1 SHA256 `fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
Thus the bonus gains are staged in this alive run; Level08 completion and a
durable new save remain unverified.

Evidence: `earned-level08-course1-wide-ice-course-retry1-continuous.json`,
`bonus08-earned-return-campaign.json`, and
`level08-course1-retry1-bonus-return-{state,planning-state}.json`.

## Actual return to the main bank

The supported eastward drop from the portal pillar landed on the original
bank at19198. The following bank path and jump reached the main bank at19547;
ordinary pause settled19556 at `[6151.866699,96.765915,9014.197266]`,
yaw1569, stop2.25, grounded,80health/294coins/2lives andfall0.
Checkpoint2492 and bonus-return lastLoad17750 are unchanged. The later
exploratory east-edge walk had failed in CPU planning and was excluded from
this actual prefix.

Evidence: `earned-level08-course1-portal-return-to-mainbank-retry1-continuous.json`
and `level08-course1-retry1-mainbank-return-{state,planning-state}.json`.

## Actual first collapsing span

The central bank and first collapsing crossing passed with health unchanged.
The last target passed20393; ordinary pause settled20401 at
`[6893.878418,-62.785271,9480.921875]`, yaw51425, stop14.5, grounded,
80health/296coins/2lives andfall0. The actual forward counter is16,
rootScale0.1 and support owner128570. The next trigger starts east of this
solid pause boundary. The CPU extension that jumped too early across its
following hole was excluded; only the supported eight-leg prefix was played.

Evidence: `earned-level08-course1-mainbank-to-first-span-retry1-continuous.json`
and `level08-course1-retry1-first-span-{state,planning-state}.json`.

## Actual second collapsing span and last-region bank

The later supported takeoff reached20476 at
`[6966.279297,-57.696705,9496.960938]`, exactly matching the fresh bounded
candidate's sampled launch position. The jump landed beyond the removed
floor by20565. The following road edge and mainland jump also passed, followed
by a punch approach to the last-region bank. UI pause settled20905 at
`[7608.153809,-22.687872,9654.459961]`, yaw52993, fire1m12.5, grounded,
80health/298coins/2lives andfall0. This does not yet cover the penguin and
later final-region hazards.

Evidence: `earned-level08-course1-first-span-to-last-region-bank-retry1-continuous.json`
and `level08-course1-retry1-last-region-bank-{state,planning-state}.json`.

## Actual final-region ground route

Fourteen continuous punch/walk legs followed the supported coin spine without
damage or falling. The300th coin granted one life during this segment. The
last target passed24209, and UI pause settled24215 at
`[9632.081055,-78.109177,8928.207031]`, yaw45153, stop0, grounded,
80health/312coins/3lives. The next exploratory walking target had fallen in
the CPU model and was excluded; its gap still needs an actual jump.

Evidence: `earned-level08-course1-last-region-bank-to-north-gap-retry1-continuous.json`
and `level08-course1-retry1-north-gap-{state,planning-state}.json`.

## Actual north gap and hazard approach

The supported five-leg gap-and-ground prefix passed without damage. The final
target passed25304; ordinary pause settled25308 at
`[9866.357422,-75.769447,8219.653320]`, yaw32609, fire1m1.25, grounded,
80health/315coins/3lives andfall0. The forward counter is16 and rootScale1.
A later exploratory straight punch/walk had stalled nearZ8069 and taken
damage in the CPU model. That extension was excluded while its actual source
obstacle is inspected.

Evidence: `earned-level08-course1-north-gap-to-hazard-approach-retry1-continuous.json`
and `level08-course1-retry1-hazard-approach-{state,planning-state}.json`.

## Actual first spiked cradle

Source identifies the obstacle as61-frame looping `kolyska1`, damage20.
The separate run-only and punch-through CPU attempts collided and remained
rejected. The bounded jump candidate was played once from the actual25308
phase: approach25410, landing beyond the cradle25539, then two supported
ground legs. Ordinary pause settled25851 at
`[10153.502930,-77.411804,7552.631836]`, yaw41233, fire1m11, grounded,
80health/317coins/3lives andfall0. No damage or engine changes were required.
The later cradle encounters remain ahead and use a fresh observed phase.

Evidence: `earned-level08-course1-swing1-to-next-hazard-retry1-continuous.json`
and `level08-course1-retry1-swing2-approach-{state,planning-state}.json`.

## Actual second cradle contact

The next bounded candidate predicted one ordinary20-point contact before its
supported exit. The earned jump landed26057, then actual damage occurred at
26086. The unchanged damage guard stopped and UI pause settled26096 at
`[10553.507813,-71.983757,7376.848145]`, yaw45153, fallback1.25, grounded,
60health/318coins/3lives andfall0. The actual invulnerability deadline26334
and lastDamageTick26086 are retained for the next ordinary escape; no replay
or health restoration erases this hit. The exit itself is not yet observed.

Evidence: `earned-level08-course1-swing2-to-supported-exit-retry1-continuous.json`
and `level08-course1-retry1-swing2-hit-{state,planning-state}.json`.

## Actual cradle escape and temporary GPU handoff

The actual hit state resumed through four ordinary run legs, retaining its
captured recovery and invulnerability state. No further damage occurred.
The safe exit target passed26706; UI pause settled26712 at
`[11168.671875,-64.246918,7122.237793]`, yaw49073, stop13.25, grounded,
60health/322coins/3lives andfall0. Its checkpoint2492 and lastLoad17750 remain.
The same paused page was lifecycle-frozen for two separate targeted browser
checks; no in-memory checkpoint, profile or build migration was performed.
After those checks, lifecycle thaw restored the exact26712 observation with
the same pose, inventory and checkpoint, still paused through the UI.

Evidence: `earned-level08-course1-swing2-hit-to-final-approach-retry1-continuous.json`,
`level08-course1-retry1-final-approach-{state,planning-state}.json`, and the
owned-page lifecycle history.

## Failed final-approach jump and second ordinary retry

The final-approach prefix passed its first two ground targets at26864 and26901,
but the next jump fell. At26901 the player faced yaw43193, roughly59.52degrees
away from the destination. The ordinary driver pressed jump while turning
right and released forward for50 airborne ticks. The captured forward delay
fell16→3 before forward returned after the apex; later recovery to17 could
not restore the lost flight distance. The CPU candidate also jumped while
turning, but its sampled launch yaw44565 differed and it resumed forward
roughly10ticks earlier. Both routes were marginal. Maximum actual observation
gap was5ticks; this was not a feedback stall, and no physics defect is inferred.
The failed route is now rejected pending a supported prealigned takeoff.

The guard paused27059 at `[11598.073242,-977.625366,7179.139648]`,60health,
323coins,3lives andfall8. Ordinary Continue and a no-key wait allowed the
ordinary abyss retry: observed2499 enter1.25,100health,323coins,2lives. A further
ordinary settle paused2734 at the western checkpoint, with no input or state
injection and no errors. Pickup9 is still active/uncollected/visible at
`[2007.660034,-610,2679.389893]`; the carried count remains0. The ordinary
replay will inspect that route for a later checkpoint placement.

Evidence: `earned-level08-course1-final-approach-to-collapse1-retry1-continuous.json`,
`level08-course1-retry1-final-gap-fall-{state,planning-state}.json`,
`level08-final-gap-input-comparison.json`, and
`level08-course1-retry2-checkpoint-{state,planning-state}.json`.

## Second retry reaches the eastern shore

The ordinary checkpoint replay passed the upper-bank climb at3200 and the
island path at5674 without further damage. The actual paused eastern-shore
state is `[1045.023804,-670.723267,2510.565186]`, yaw37546, stop2, grounded,
100health/323coins/2lives, no carried checkpoint andfall0. The genuine western
checkpoint2492 remains the retry point. The active, uncollected pickup9 on the
nearby floe branch is being considered for ordinary collection and later
placement; collection has not yet been observed. The page remains on frozen
`index-0uLME36y.js`, with no checkpoint or build migration.

Evidence: `earned-level08-course1-westbank-to-upperbank-retry2-continuous.json`,
`earned-level08-course1-upperbank-to-eastshore-retry2-continuous.json`, and
`level08-course1-retry2-eastshore-{state,planning-state}.json`.

The earlier actual cradle-escape bank at26712 is a supported candidate for
later ordinary placement: its recorded normalY is0.9999623895 and static
ground owner170716. None of the captured scene zones has the native
checkpoint-prohibition bit0x80. This only establishes admission geometry;
the pickup must first be collected and the bank reached again through play.

The short ordinary detour prefix landed on the large floe at5813, crossed
its supported interior at5884 and paused5890 at
`[1256.944580,-718.899963,2204.699463]`, yaw39898, stop5, grounded.
Health100,323coins,2lives and the zero carried-checkpoint count are unchanged;
pickup9 has not yet been reached. The next small-floe approach is planned
from this observed phase. Evidence:
`earned-level08-course1-eastshore-to-cp9-bigfloe-retry2-continuous.json` and
`level08-course1-retry2-cp9-bigfloe-{state,planning-state}.json`.

The next leg used ordinary grounded turn keys before the supported run-up.
Facing completed5975, takeoff occurred6052, and the small-floe landing gate
passed6331. UI pause settled6337 at
`[1481.268799,-727.456299,2388.343750]`, yaw24218, stop7.75, grounded,
100health/323coins/2lives/0carriedCP andfall0. Its backward-facing landing is
retained; the next jump requires a fresh grounded alignment, not an immediate
airborne turn. Evidence:
`earned-level08-course1-cp9-bigfloe-to-smallfloe-retry2-continuous.json` and
`level08-course1-retry2-cp9-smallfloe-{state,planning-state}.json`.

The same bounded pattern crossed to the medium floe: face6497, supported
takeoff6530, grounded arrival6801, UI pause6807 at
`[1654.332642,-680.377808,2508.961914]`, yaw22650, stop7.25. Health100,
323coins,2lives andfall0 remain unchanged. The carried count is still0;
collection awaits the final pickup-floe approach. Evidence:
`earned-level08-course1-cp9-smallfloe-to-mediumfloe-retry2-continuous.json` and
`level08-course1-retry2-cp9-mediumfloe-{state,planning-state}.json`.

## Actual second checkpoint pickup

The final side-branch leg faced on support at6973, departed the medium floe
at7019 and landed on the pickup floe at7127. Ordinary movement through
pickup9 increased carried checkpoints0→1 by7190. UI pause settled7194 at
`[2005.663208,-674.495667,2678.456055]`, yaw51658, stop4, grounded,
100health/323coins/2lives andfall0. The read-only pickup record is now inactive
and collected. No checkpoint has been placed here; checkpoint2492 remains
the genuine retry archive while the carried item returns to the main route.

Evidence: `earned-level08-course1-cp9-mediumfloe-to-pickup-retry2-continuous.json`
and `level08-course1-retry2-cp9-collected-{state,planning-state}.json`.

The ordinary return crossed back to the medium floe and paused7587 at
`[1652.179199,-667.836182,2505.967285]`, yaw21866, stop6.25, grounded.
The carried checkpoint and100health/323coins/2lives are retained, withfall0.
The onward tiny-floe return is being planned from this actual state; a
separate too-short takeoff in the CPU candidate is excluded. Evidence:
`earned-level08-course1-cp9-pickup-to-medium-return-retry2-continuous.json` and
`level08-course1-retry2-cp9-return-medium-{state,planning-state}.json`.

The return then landed on the tiny floe8074, paused8080, and crossed the
large floe8232 before replaying the main-region chain. The rejoin paused9027
at `[2071.671631,-682.825745,1474.670410]`, still100health/323coins/2lives
and1carriedCP. The known eastern chain reached kra27 at10583. The next
penguin approach received one ordinary20-point contact at10932; the damage
guard paused10943 at `[3962.911377,-690.425598,1833.614868]`, fallback1.25,
grounded,80health andfall0. The carried checkpoint remains intact. Its
actual invulnerability deadline11180 and contact deadline11192 are retained
for the ordinary escape; the hit is not erased or retried for immunity.

Evidence: `earned-level08-course1-cp9-medium-to-small-return-retry2-continuous.json`,
`earned-level08-course1-cp9-return-to-maingate-retry2-continuous.json`,
`earned-level08-course1-maingate-to-kra27-retry2-continuous.json`,
`earned-level08-course1-kra27-to-kra26-retry2-continuous.json`, and
`level08-course1-retry2-penguin-hit-{state,planning-state}.json`.

Two remaining ordinary punch-and-walk legs escaped that actual hit state
without further damage. UI pause settled11492 at
`[4226.407227,-715.294373,1937.531860]`,80health/323coins/2lives/1carriedCP
andfall0. The known mainland approach can resume from this supported floe.
Evidence: `earned-level08-course1-penguin-hit-to-kra26-retry2-continuous.json`
and `level08-course1-retry2-kra26-{state,planning-state}.json`.

## Two mainland contacts on the second retry

The lower floes reached shore12125 with80health and the checkpoint carried.
The reused mainland punch route then received20damage at12384, paused12395.
Continuing only its remaining ordinary ground targets passed4915/2630 at12678
but received another20damage at12715. Both guards stopped; neither hit was
erased. The current paused12730 state is
`[4923.571777,-741.983154,2632.928711]`, yaw57146, fallback2, grounded,
40health/323coins/2lives/1carriedCP andfall0. ESKIMOS7 is still active nearby.
The next step is a bounded escape from this observed recovery state, whose
invulnerability/contact deadlines are12963/12975. The same UI-paused page
was lifecycle-frozen for a separate targeted browser check, retaining its
exact checkpoint and inventory.

Evidence: `earned-level08-course1-kra26-to-shore-retry2-continuous.json`,
`earned-level08-course1-easternshore-to-gap-retry2-continuous.json`,
`earned-level08-course1-mainland-hit-to-gap-retry2-continuous.json`, and
`level08-course1-retry2-mainland-hit{,2}-{state,planning-state}.json`.

## Actual checkpoint13516 and southern-bank death

The release-punch escape took one further20-point hit at12988, preserved at
13015 with20health. Its remaining supported ground legs then reached13502
without further damage. Static owner153150 had normalY0.9998987, with no
checkpoint-prohibited zone; ESKIMOS7 had returned to patrol485units away.
Ordinary Continue and Enter placed the carried checkpoint at13516. The
paused13527 state had20health,323coins,2lives and0carriedCP; placement did
not heal the player. The actual new archive replaces the older western one.

The mainland, both pressure steps, pillars and stalactite corridors replayed
without further damage, reaching the southern main-bank landing19778.
The old bonus-approach route continued west to5970/9020, which was no longer
needed after the earlier completed bonus visit. ESKIMOS1 took the remaining
20health at19878. The guard paused19903, falldie, deathTicks24,fall0. This
ordinary combat death and the unnecessary extra route leg are retained;
no engine defect or failed jump is inferred.

Ordinary Continue allowed the normal retry to rewind to checkpoint13516.
The first paused observation13531 was enter3.25,100health,323coins,1life,
with suspension active. An ordinary no-key settle reached13768 stop32.5
with suspension cleared. No saved state or live pose was injected.

Evidence includes `earned-level08-course1-eskimo-hit-to-clearer-bank-retry2-continuous.json`,
`earned-level08-course1-eskimo-third-hit-to-bank-retry2-continuous.json`,
`level08-course1-retry2-checkpoint13516-{state,planning-state}.json`,
`earned-level08-course1-bonus-bank-to-southern-bank-retry2-continuous.json`,
`level08-course1-retry2-southern-death-{state,planning-state}.json`,
`level08-retry3-natural-restore.json`, and
`level08-course1-retry3-checkpoint13516-{state,planning-state}.json`.

## Third retry reaches the main bank

The same demonstrated route passed the mainland, first pressure step16029,
second step/upper mainland17309, both stalactite corridors and the next gap.
The truncated southern route stops at its fifth, main-bank landing, excluding
the old bonus-only westward leg. Actual pause20070 is
`[6148.979492,96.765915,9023.789063]`, yaw1249, stop2, grounded,
100health/323coins/1life andfall0. Its checkpoint remains13516. The
first collapsing-span route starts from this observed bank; the optional
bonus visit is not repeated.

Evidence: the corresponding `*-retry3-continuous.json` route reports,
`earned-level08-course1-bonus-bank-to-mainbank-retry3-continuous.json`, and
`level08-course1-retry3-mainbank-{state,planning-state}.json`.

The first span20936, second span21427, final-region ground24668 and north
gap25765 all passed with100health. At the first spiked cradle's new phase,
the jump took one ordinary20-point contact at25942 after the72-tick Space
hold had already ended25939. The guard paused25948 at
`[9958.856445,35.044567,7924.682617]`, fallfrnt6.5, airborne,
80health/323coins/1life andfall0. Maximum observation gap was6ticks.
The actual hurt state is retained for a continuation toward the already
supported landing, without restarting the jump or erasing damage.

Evidence: corresponding `*-retry3-continuous.json` reports through
`earned-level08-course1-swing1-to-next-hazard-retry3-continuous.json` and
`level08-course1-retry3-swing1-hit-{state,planning-state}.json`.

That recovery landed and reached the second-cradle approach26345 with the
same80health. The next ordinary jump took20damage at26447, before its
planned hold ended; the guard released Space at26451. Paused26455 is
`[10260.374023,86.754333,7480.429199]`, fallfrnt5.25,60health/323coins/1life
andfall0. The observed support is the moving cradle itself, owner277730,
normalY0.7109. This actual recovery is used for the next continuation; no
new jump pulse or health restoration is applied.

Evidence: `earned-level08-course1-swing1-hit-to-next-approach-retry3-continuous.json`,
`earned-level08-course1-swing2-to-supported-exit-retry3-continuous.json`,
and `level08-course1-retry3-swing2-hit1-{state,planning-state}.json`.

The actual no-new-jump recovery cleared the second cradle26709 without
another hit. The normal ground exit then reached27086 at
`[11174.009766,-64.207512,7122.683105]`, yaw50001, stop14, grounded,
60health/323coins/1life andfall0. The new checkpoint remains13516. The
previously rejected final gap is approached again using a supported staging
point and grounded alignment; the short run-up will remain continuous with
the jump rather than be interrupted at its edge.

Evidence: `earned-level08-course1-swing2-hit1-to-supported-exit-retry3-continuous.json`,
`earned-level08-course1-swing2-hit-to-final-approach-retry3-continuous.json`,
and `level08-course1-retry3-final-approach-{state,planning-state}.json`.

The supported staging walk and grounded turn reached27229 at
`[11337.946289,-62.847824,7165.146484]`, yaw54705. A fresh frozen-source
model checked only the short run-up and jump from that actual snapshot.
The ordinary live controls then reached the supported takeoff27301 at
`[11388.333984,-62.370075,7189.718262]` and landed27414. Paused27420 is
`[11598.848633,-57.621799,7313.518066]`, yaw55489, stop6.5, grounded,
60health/323coins/1life andfall0. No live operands were changed and no pause
was inserted between run-up and jump. This resolves the rejected route's
turn-in-air admission without changing game physics; the earlier failure
remains retained. The next seal and collapsing ledge are still ahead.

Evidence: `earned-level08-course1-final-bank-to-aligned-stage-retry3-continuous.json`,
`earned-level08-course1-aligned-stage-to-seal-bank-retry3-continuous.json`,
`level08-course1-retry3-final-stage-{state,planning-state}.json`, and
`level08-course1-retry3-seal-bank-{state,planning-state}.json`.

The next two ordinary punch/walk legs defeated the seal without damage,
then running reached the static ledge approach28044 at
`[12099.537109,-53.352062,7589.442871]`, yaw56273, stop5.5, grounded on
owner134908. Health remains60, coins323, lives1, fall0. This pause is before
the collapsing platform trigger; no timed-platform extension has yet been
executed. Evidence: `earned-level08-course1-seal-bank-to-first-collapse-approach-retry3-continuous.json`
and `level08-course1-retry3-collapse1-bank-{state,planning-state}.json`.

The later supported takeoff passed in actual controls: run-up28146 at
`[12207.212891,-50.955345,7653.379395]`, landing28246, pause28250 at
`[12366.984375,-47.858868,7805.772949]`, grounded on static owner134908,
60health/323coins/1life andfall0. The bounded model crossed between static
triangles without standing on skarpa, and the actual final script queue has
no skarpa entry. This is ordinary reachable-gap evidence, not a validation
of the collapsing ledge's full lifecycle. Evidence:
`earned-level08-course1-first-collapse-bank-to-static-exit-retry3-continuous.json`
and `level08-course1-retry3-collapse1-exit-{state,planning-state}.json`.

The following supported punch/walk section reached its first two targets,
then took one ESKIMOS contact at28699. The normal damage guard paused28708
at `[12443.256836,-47.058502,8188.379883]`, yaw63329, fallfrnt3.5,
grounded on134908,40health/323coins/1life andfall0. The actual hurt deadline
28947 and enemy-contact deadline28959 are retained for a fresh continuation;
no health is restored. Evidence:
`earned-level08-course1-first-collapse-exit-to-second-bank-retry3-continuous.json`
and `level08-course1-retry3-second-bank-hit-{state,planning-state}.json`.

The remaining ordinary punch/walk leg reached28928 at
`[12469.877930,-46.839397,8332.935547]`, yaw64897, fire1m12.5,
grounded on134908, unchanged40health/323coins/1life andfall0. The enemy
remains behind and the hurt protection is nearly expired; this is a UI-paused
planning boundary, not an unattended safe spot. Evidence:
`earned-level08-course1-second-bank-hit-to-approach-retry3-continuous.json`
and `level08-course1-retry3-second-gap-bank-{state,planning-state}.json`.

The grounded turn and supported run-up took the predicted second contact at
28993. The guard paused29000 at
`[12493.959961,-45.857784,8359.440430]`, yaw57841, fallfrnt8.5,
grounded on134908,20health/323coins/1life andfall0. Hurt protection now ends
29241, contact protection29253. No jump had been requested in this prefix;
the next bounded continuation must use this actual hurt state rather than
assume a fresh jump can start. Evidence:
`earned-level08-course1-second-bank-to-supported-runup-retry3-continuous.json`
and `level08-course1-retry3-second-runup-hit-{state,planning-state}.json`.

The fresh ordinary running recovery, with no Space input, crossed the brief
intermediate support and reached29266 at
`[12638.959961,-42.760017,8568.458008]`, yaw59409, stop10, grounded on
static134908, unchanged20health/323coins/1life andfall0. The actual script
queue now contains `o_skarpa_2.vexplode` due29340, confirming its standing
trigger armed the delayed explosion. The explosion itself has not yet been
observed. This passage does not claim a jump was admitted while hurt.
Evidence: `earned-level08-course1-second-runup-hit-to-far-bank-retry3-continuous.json`
and `level08-course1-retry3-second-gap-exit-{state,planning-state}.json`.

The supported ground prefix then reached29770 at
`[12893.865234,-41.051815,9149.267578]`, yaw60977, fire1m7,
grounded on134908, unchanged20health/323coins/1life andfall0. The last seal
is still ahead, so its encounter is excluded from this prefix. The prior
skarpa_2 delayed queue entry has dispatched; the moving owner is now at
motion frame31 with its lowered matrix retained in the snapshot. No separate
visual explosion-parity assertion is made. Evidence:
`earned-level08-course1-second-gap-exit-to-last-seal-approach-retry3-continuous.json`
and `level08-course1-retry3-last-seal-approach-{state,planning-state}.json`.

## Original exit and durable save

The last four supported legs defeated the final seal without further damage,
collected two additional coins, and reached30832 near
`[12879.130859,-40.903461,10076.360352]` with20health/325coins/1life.
The original delayed exit then returned to the world map at30974. The route
runner stopped on the expected scene/mode boundary; separate observation
confirmed selected index8, `level.09`, nine unlocks and325/0/1 inventory.
No runtime checkpoint or pose was transferred.

Ordinary Menu → Save game → Slot8 created the named save. Both current and
Slot8 are1272bytes with SHA256
`9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f`.
Prior Slot7 remains unchanged at
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
The durable Level08 record has73main coins,1main glove,1main life and6bonus
coins. The profile was closed normally and copied to
`.local/reference/earned-level08-completed-profile`. A clean restart on
exact0u verified ordinary Continue and Load Slot8 against the same map and
save hash, with no page or request errors.

Evidence: `earned-level08-course1-last-seal-to-original-exit-retry3-continuous.json`,
`earned-level08-completion-summary.json`, `earned-level08-completion-storage.json`,
`earned-level08-completed-storage.json`, `earned-level08-{current,slot7,slot8}.sav`,
`earned-level08-reload.json` and its Continue/Slot8 screenshots. The final main
harness report `earned-level08-course1.json` contains the observed storage,
ordinary UI actions and zero recorded errors. Level09 migration is performed
only from this durable boundary, with exact current/Slot8 guards.

The subsequent durable migration to archived `index-BJtlFwMf.js` also passed
one ordinary Continue/Load Slot8 restart check without changing the save.
Its separate `earned-level08-BJtlFwMf-reload.json` preserves the0u proof.
Normal Level09 entry then reached paused138 with100health,325coins,1life and
the ordinary1carried checkpoint. Further course evidence is recorded in
`level09-playthrough.md`.
