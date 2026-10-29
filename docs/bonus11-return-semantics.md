# Bonus11 entry, return and death semantics

This audit uses the shipped `world/bonus.11` and `world/level.11` scripts,
retained original EXE pseudocode and existing controller emulation. No native
runtime or live browser was used for the audit. It supplements the separate
native Level11 entry capture; it does not establish native Bonus11 traversal.

## Entry and return

Level11's `z_zone_bonus` rule disables its own zone immediately, schedules
`p_bonus.vOff(F):33`, and requests `vBonus("bonus.11"):5`. Script delays are
four simulation ticks per animation frame. `44cf00` admits the bonus request
only without a pending transition or an existing parent archive, requests the
leave animation and a125-tick transition. At state12 consumption, `44aad0`
snapshots main pickups/inventory and `41b4c0` stores the current parent world,
including departure pose/tick, scripts, objects, pickups and its previous
checkpoint. The archive is from departure, not from the moment the zone was
first crossed. The disabled entrance and any already-executed particle action
therefore belong to that archive.

Both Bonus11 exit zones disable themselves and request `vNext("bonus.05"):6`.
With a parent archive, `44cd20` selects state13 before examining or copying the
literal target string. This returns to Level11; it neither loads Bonus05 nor
commits or unlocks a main campaign stage. `41b7e0` restores the archived parent
clock/world and reinstates the parent's previous checkpoint archive. The
remaining bonus health and inventory carry back. One ordinary dispatcher step
runs at restored tickT with state13 still guarding requests; health is reapplied
after that step, the125-tick opening mask starts, and the next dispatch isT+1.
The first returned pose can consequently differ from the raw archived pose by
that one normal update. Full health is temporary during reset, not a reward.

No Current/named-save write occurs on bonus entry or return. The actual
Level11 completion later commits main and bonus collection together. Back To
Map discards the uncommitted stage result. Coin-awarded lives and spent lives
are ordinary carried inventory; they are not reset to the parent-entry amount.

## Death inside the bonus

`44aad0` state7 first tests the parent-archive pointer. If present it sets
`5581ec=1`, then snapshots bonus collections/inventory with the spent life.
With a reserve life it resets/reloads the bonus's own checkpoint (normally its
silent tick0 checkpoint), restores health100 and keeps earned coins while
spending one life. It does not return to Level11 on that death. The parent
archive and old parent checkpoint remain reserved for a later ordinary exit.

With zero reserve lives, state7 calls `4af7f0(0)` to delete Current and selects
state6/main menu. Infinite-lives mode follows its independent retry branch.
The zero-life path does not automatically return to the parent or rescue the
run. Arming a retry and then superseding it with another accepted transition
never executes state7 and therefore never sets the flag.

## Conditional parent pickup restoration: corrected source gap

State12 clears `5581ec=0`. State13 always restores inventory through `4b06b0`,
but passes `5581ec` as the fourth argument controlling pickup reapplication.
When zero, archived pickup bytes remain exactly as restored by `41b0f0`.
When one, the collected bitmap is reapplied: temporary types1/4/7/9/10 return
(health50, health25, freeze and the two speed effects), while collected
coins/lives/gloves/random/checkpoints remain consumed under the existing rules.
The flag affects pickup restoration, not carried health or inventory.

Previously `restoreLevelArchive` unconditionally reapplied the bitmap. This
incorrectly revived consumed parent healing/effect items even after a
death-free bonus visit. Source now marks the transient campaign flag from
`NativeLifecycle.onRetryCommit`, before inventory capture and the life test.
`returnFromBonus` passes it as `restoreCollectedState`;
`NativePickups.restoreParentArchive` conditionally reapplies after its deep
archive copy. A new bonus entry resets the flag. No persistence format changes.

`tools/native/emulate_bonus_return_pickups.py` executes unchanged original
`4b06b0` with flag0/1 across all11 pickup types, intercepting only logging.
`bonus-return-pickups-emulated.json` retains both results. The pre-fix comparison
records five wrong active flags on a death-free return and none with flag1.
The corrected helper matches all22 item outcomes. Focused tests cover archive
ownership, unchanged consumed healing/effects, carried inventory without save,
actual retry/life decrement, a canceled retry, and the zero-life game-over path.
The campaign/return batch passed23 tests; the adjacent lifecycle/transition
batch passed12. `src/main.js` syntax check passed. The correction was later
built into DAkDqJGT. Targeted browser integration results are recorded in
`validation.md`; the original source comparison did not use a live patch.

### Current earned Level11 scope

At the latest detached parent observation9169, the only temporary pickup types
are ID80/type1 at[7152.45,-307.75,-1139.62], ID108/type4 at
[15382.02,-23,-4416.07], ID110/type4 at[4982.02,-320,-2443.07], and ID112/type4
at[9709.02,-309,-2340.07]. All four are active and uncollected; all are distant
from the bonus-island entry approach. The actual approach trace retains
100health/562coins/1reserve life/0carried checkpoints and checkpoint2472.
The last recorded parent pose9358 is still `leave`; it is not a dump of the
later exact departure archive. This is sufficient to find no expected visible
pickup revival difference for this run, but not to assert exact archive bytes.
The active D7 runtime and its profile remain untouched. The correction is in
the separate DAkDqJGT build. The user subsequently stopped the earned run at
Level11 tick19492; it must remain paused with its live state intact.

## Snowboarding controls

Bonus11's13 proxies contain no rideable. Material5 selects unattached sliding
mode1 in `46a7b0`; the shared `4681e0` controller uses its fixed sliding profile
(minimum speed0.3, maximum3, maximum strafe1, acceleration0.02), rather than
Level10's attached snowboard mode2/profile. Grounded material5 begins mode1;
while sliding, material5 keeps it active. If no floor is found, the current
`snowbord` animation supplies material5, retaining airborne slide behavior.

The directional controls consume filtered forward/back/turn/strafe values.
The mode1 branch selects/advances `SnowbordAni` and does not invoke the attached
object fire/jump selector. The player also bypasses its ordinary animation
graph while sliding. Space is consequently not Level10's attached-board jump
command here. Leaving material5 selects the configured pain/fall/stop exit
state according to source mode and floor availability. These controller
expectations are source-backed; actual Bonus11 route and audiovisual equality
remain separate observations.
