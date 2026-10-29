# Initial level entry and first render

Original ordinary entry state1 and bonus entry state12 both run one complete
world dispatch at tick0 before their first render. They also create a silent,
loadable start checkpoint after `prog_ini`. This checkpoint is distinct from
the reset template used to reconstruct the level before running that script.

## Original execution and scope

`tools/native/emulate_level_entry.py` records14 traces in
`evidence/native/level-entry-dispatch-emulated.json`, using the original EXE
SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`
and runtime FPCW007f. It executes `0044aad0`, `0044a7f0`, `00443340`,
`00448490`, `00460600`, `0041b9a0`, `0046d2f0`, the fixed-byte archive writer
`00418140`, `0046d8b0`, and `004485b0`. The heavy resource loader is replaced
with a call to the real world reset; unrelated device, inventory and archive
subsystems are captured leaves. The initialization-script callback writes a
distinct marker, so archive order can be checked independently of scene data.

The controlled hero callback executes the original draw snapshot `004695f0`
and phase increment from `0046b664`, and reads the refreshed action cache.
Full movement, authored scripts, resource loading, camera and particle kernels
are outside this fixture. The original dispatcher calls those enabled world
subsystems; they are recorded rather than substituted with claimed gameplay.

The source order for ordinary entry is:

1. Load/reset the level, including player reset and `prog_ini`.
2. Clear native application pause and the pending entry state.
3. Save `0041b9a0(0)` at tick0. Every captured archive subsystem sees the
   post-script marker. The actual player archive and header total63 bytes in
   this reduced fixture; this is not the size of a complete world archive.
4. Carry inventory, then call `0046d8b0`: `nextCheckpointTick = tick + 125`.
5. Open the125-tick mask, when enabled, then refresh input.
6. Execute `004485b0` at0: quarter world/particle/script passes, enabled hero,
   camera, unsuspended enemies and attachments, and the quarter tail.
7. Render0, then advance the next world tick to1.

Bonus entry state12 follows the same archive/cooldown/open/bootstrap sequence.
It first saves the parent archive, then restores the carried bonus-entry health
after the fresh archive and before opening/dispatch. The fixture carries73HP,
while the fresh reset/archive boundary observes100HP. Health is not in the
player archive payload. State13 returning to a parent is a separate path and
must not replace its existing checkpoint with a fresh initial archive.

Both an unpaused tick0 outer call and its paused branch dispatch once before
render and finish at clock1. Ordinary state1 explicitly clears an earlier
native pause. A controlled pause introduced during input refresh reaches the
paused branch and still bootstraps once. Disabled-player/camera cases preserve
their respective source gates; an enabled hero draws phase0 and ends at live
phase1. These cases do not require continuous simulation during asynchronous
browser loading or while the user has explicitly paused.

## Silent start checkpoint and cooldown

`0041b9a0(0)` sets checkpoint-available `00523660=1` and clears the graphic
flag. It does not emit the placement effect or decrement carried checkpoints.
This means death before any placed marker ordinarily loads a real tick0
archive through `0041bc60`, including `suspension.loaded(0)`. It is not the
no-checkpoint fallback branch. The fallback remains a valid source branch and
has separate bounded tests.

`NativeLifecycle.captureInitial()` remains the pre-`prog_ini` reset template.
`captureInitialArchive()` creates the normal `pickups.checkpoint` record after
the script, with `automatic:true` diagnostic metadata, and clears the graphic
after capture. It creates no effect, event, item decrement, or cooldown change.
The existing parent archive already preserves this checkpoint shape. At retry,
the engine resets from the template, reruns the initial script, then restores
the post-script checkpoint and resets the player again. The current retry
path consequently uses the proper tick0 checkpoint suspension.

Entry code sets the125-tick cooldown separately, matching `0046d8b0`. The
placement predicate rejects ticks0 through124 even if other conditions hold.
Actual admission additionally requires a local hero wrap, so predicate
eligibility at125 is not a claim that an ordinary new player places a marker
on that tick. Player reset on checkpoint load clears the cooldown; retry must
not reapply the fresh-entry125-tick delay.

## Initial portal and loading integration

The fixture calls the real `vBonus`/`vNext` handlers from the initial script
dispatch. With pending0, ordinary entry accepts them and records the close
after the preceding open. In a bonus, the preserved parent archive rejects
nested `vBonus`; `vNext` arms return13. All accepted requests retain their125
delay. There must be no artificial pending-load guard around the initial
dispatch, and no unconditional mask-open after it that would erase a valid
scripted close.

The minimal browser integration is one construction-time shared dispatch after
all awaited scene initialization, automatic archive, inventory carry and mask
open, before making gameplay visible. Supply current physically held inputs
with empty edge sets, preincrement the outer next-tick counter consistently
with the existing shared dispatcher, and do not add a second audio-mix step.
The first presented world is tick0 with the next dispatch at1. Preserve the
user's paused/loading state; this one initialization dispatch is not elapsed
loading-time catch-up. Bonus return keeps its separately verified guarded
restore dispatch and does not use this fresh-entry sequence.

Six tests in `tests/level-entry-dispatch.test.js` check original order/gates,
source portal requests, real silent checkpoint capture, post-script retry
restoration/suspension, and cooldown boundaries. Together with the existing
retry/lifecycle/world tests,24 focused tests pass. Production `index-CSdXgknD.js`
then passes the paused-loading entry check, automatic tick0 retry, nonzero placed
checkpoint retry and three bonus-entry/return fixtures. The paused scene remains
at next tick1, phase1/draw0, particle tick0 with an automatic tick0 archive and
an unspent flag. The damaged-parent fixture carries65 health through initial
bonus dispatch. These are bounded browser integrations, not a complete native
level-load comparison or full campaign run.
