# Hero phase consumers and global clocks

Confirmed from the unchanged original `kao.exe`, SHA-256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
This is a bounded instruction/consumer audit, not a full native gameplay or
pixel comparison. The independent reset and phase proof is retained in
`evidence/native/player-phase-emulated.json`.

## Three distinct conditions

`566b40` is the live hero phase. At `46a929`, values greater than3 wrap to0;
the wrap flag remains in EBP. `46aeef` branches on that flag, not on the global
tick and not on the resulting zero phase. `4695f0` copies the phase to the
draw snapshot `566028` before `46b664` increments the live phase.
Reset therefore produces four updates without the graph/input/pickup batch,
then a batch on update5. A reset at global125 batches at129, not128.

| Consumer | Source condition | Runtime contract |
| --- | --- | --- |
| Pickup collection and checkpoint admission | `46aeef` wrap branch; `4678f0`, `46b0a8` | `player.quarterStep` |
| Speed power counter, angel key advance, blink timer, movement mode emitters | Same wrap block, through `46b538` | `player.quarterStep` |
| Floor fall counter/support search and vehicle candidate | `45f4b0`, including `45f731`; direct `566b40 == 0` | `player.phase === 0`, including initial0 |
| Sphere vehicle-contact candidate | `469ed0`; direct `566b40 == 0` | `player.phase === 0` |
| Body/angel root displacement | `4644c0`, reads live `566b40 * .25` | `player.phase` during update |
| Body/angel, eyes and idle prop draw interpolation | `4695f0`, `46bfc0`, `46c3b0` | `player.drawPhase` after update |
| Camera key samples | `4264b0`, direct `557d3c & 3` | Global tick, unchanged |
| Water rings/bubbles; water-height cache age | `4689f0` global20/200; `45f4b0` global elapsed31 | Global tick, unchanged |
| Shared particle simulation/fast/render dispatch | `4485b0`, `477610`, `478f30`, `477270` | Global scheduler, unchanged |
| Stun45/46 and run-smoke51 producers | Tail of globally dispatched `477610`; run-smoke additionally `557d3c & 7` | Global tick, unchanged |
| Ordinary enemy/character animation and attachments | `40c800`, `40b420`, `43cb50` | Global actor clock, unchanged |
| Damage intervals, death counter and opacity age | `463690`, `46a7b0`, `4695f0` | Every logical tick/global timestamps, unchanged |
| HUD and particle normalized render sampling | Explicit port rendering adaptation | Existing four-global-tick phase, unchanged |

`NativePlayer` exposes `phase`, `quarterStep` and `drawPhase`; replay captures
all three explicitly. Native player archive/reset restarts the live phase and
does not reconstruct it from archived world time. DW2/journal functions also
read/write the saved presentation block; their separate recorded-state paths
are not made equivalent to the live global clock by this correction.

## Original pickup and checkpoint call order

The executed `46aeef..46b18f` region proves:

1. On a wrap, decrement the speed counter and advance/activate the angel.
2. Call glove launch `465cb0`, then pickup collection `4678f0`.
3. Sample input `45d6f0`, then apply it through `46ba60`.
4. Test checkpoint eligibility and queue global dispatch state4. The cooldown
   uses the world clock and becomes current tick+125.
5. Continue the remaining movement mode/ledge/animation graph work.

A non-wrap only reapplies cached controls and skips these pickup/checkpoint
checks. Newly collected gloves must be available to input selection on the
same wrap, while a launch already due on that wrap consumes its glove first.
The actual checkpoint archive is outside the player body. The further
dispatcher capture below corrects the earlier assumption that it followed
immediately after that player update: it waits for a later **global** quarter.

`NativePickups` integration:

```js
// Before incrementing the next-dispatch clock or updating the world:
if (pickups.checkpointDue(tick)) {
  // Clear global pending checkpoint state first, as44b388 does.
  sounds.pickupEvents(pickups.commitCheckpoint({tick, captureCheckpoint}));
}
pickups.beginTick({tick, held, sceneId, zones, transitioning});
player.update(input, {
  move,
  beforeInput: (p, tick) => {
    // Consume the due attack producer before pickup constructor/RNG work.
    consumeAttackEvents(p.events);
    pickups.collectQuarter({inVehicle: !!p.vehicle});
  },
  afterInput: p => pickups.admitCheckpoint({
    inVehicle: !!p.vehicle, groundNormalY: p.groundNormalY,
  }),
});
sounds.pickupEvents(pickups.finishTick());
```

The callbacks are called by the player only on a wrap, across ordinary, dead,
vehicle and fatal-detach paths. `collectQuarter` and `admitCheckpoint` also
validate `quarterStep`, so a caller cannot accidentally substitute global
time. An explicit `context.quarterStep` is supported for rule-only fixtures;
there is no fallback to `tick & 3`. `update(context)` combines the four pickup
methods for isolated callers, but does not automatically commit a pending
checkpoint. Production must use the callbacks for source ordering.
`finishTick` returns this dispatch's events. `beginTick` retains the queued
checkpoint; `commitCheckpoint` consumes it once and preserves its original
eligibility decision through intervening graph work.

## Deferred checkpoint state4

`46b176..46b189` sets state4 and the admission-time cooldown `T+125`.
`44b345` tests the **global** tick modulo4 before `44b381..44b393` consumes
state4, clears the global state and calls `41b9a0(1)`. This predispatch check
has already run for the admission tick, so even an admission at a global
quarter waits for the next one. Requests at124/125/126/127 all save at128;
requests at128/129/130/131 all save at132.

The complete `41b9a0` capture shows it first archives the due tick and current
world/hero state, then emits class15/parameter254, creates the graphic at the
current hero Y+120, probes reflection and decrements carried checkpoints.
The live cooldown remains the original admission tick+125 until archive load;
the native archive omits it and loading resets it. Camera and enemy
state must therefore include all completed intervening ticks. Saving at
admissionT after the player but before that tick's camera/AI is incorrect.
The public `checkpointDue(tick)` and `commitCheckpoint({tick,captureCheckpoint})`
methods enforce the later global-quarter boundary. The predispatch caller
must still hold the source pending state until commitment.

State4 suppresses the dispatcher death/fall transition through its nonzero
pending guard. It rejects `vBonus`, whose `44cf00` body requires state0 and no
parent archive. It does **not** reject `vNext`: `44cd20` only rejects existing
13/14/16, and replaces state4 with13 (return with parent archive),16 (boss05
outro), or14 (ordinary next level). `cancelCheckpoint()` clears the obsolete
request when it is superseded, without changing the already-assigned cooldown.
The pending checkpoint itself starts no leave animation or transition mask.

Checkpoint admission and archive lifetime are separate. `4485b0` tests the
nonzero pending request before its death/fall transition code; a queued
checkpoint therefore is not replaced by death dispatch. The later `41b9a0`
save has no health/grounded eligibility check. If the hero dies during the
intervening ticks, the archive still records the due-tick pose. The player
archive omits health, death counters and the live phase; subsequent native
retry resets those through `60600`.

The dispatcher request is not part of the checkpoint archive. `44b388`
clears it before invoking any archive routine. The archive stores the world
clock through `41b9a0`, while `46d2f0` stores the hero's pose, angles, glove
field and camera inversion; `60600` clears the admission cooldown on load.
The checkpoint graphic is archived before the new graphic is created, so a
retry can restore the previous graphic independently of the current respawn
anchor. A general replay of an in-flight application dispatcher would have
to preserve its pending request separately; the native-world archive API
does not claim that facility.

`tests/checkpoint-dispatch-edges.test.js` compares the production transition
guard with all36 captured original guard cases, then combines the actual
player, pickup, lifecycle and `SceneEvents` components. It covers accepted
`vNext` cancellation without spending a checkpoint or refunding its cooldown,
rejected `vBonus` retaining the request, death after admission, JSON archive
roundtrip, live-health reset and absence of a second/phantom checkpoint after
retry. These are CPU integration regressions, not an executed full native
world or production-browser death sequence.

## Freeze power lifetime

Original `40c800` stores whether `51f444` was nonzero, decrements it, and uses
the saved boolean `51f448` to freeze that enemy dispatch. This occurs after
pickups. An initial count1 therefore freezes one final dispatch despite the
stored counter becoming0; a newly collected count1000 freezes immediately
and leaves999 afterward. Selective suspension skips `40c800`, including the
counter decrement.

`pickups.stepEnemyFreeze()` returns the old count and decrements once. The
caller passes this returned count to `enemies.update` and calls the method
only when that update runs. Pickup begin/collect/finish methods do not advance
the freeze counter. This prevents both first/last tick loss and draining the
power during suspended AI.

## Reproduction and coverage

```sh
/home/rick/.local/bin/re-python tools/native/emulate_player_phase_consumers.py \
  '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/player-phase-consumers.test.js tests/pickups.test.js tests/pickup-particles.test.js
/home/rick/.local/bin/re-python tools/native/emulate_checkpoint_dispatch.py \
  '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/checkpoint-dispatch.test.js tests/checkpoint-dispatch-edges.test.js
```

`evidence/native/player-phase-consumers-emulated.json` contains36 original
consumer cases: five global-clock alignments, six incoming local phases,
and held/cooldown/boss/slope checkpoint boundaries. The same cases execute
the complete `4264b0` camera control body with key-query leaves and the
`45f731..45f9e3` local-zero floor branch with a no-water query. Five additional
cases execute complete `40c800` with zero actors to isolate its freeze
counter. x87 uses the confirmed runtime control word007f.

The native consumer fixture observes glove/pickup/input called leaves; it
does not rerun those complete subsystems or the full collision controller.
Focused tests compare the branches with the real `NativePlayer`,
`NativePickups`, `NativeCamera` and `NativeFallRecovery`, exercise repeated
resets at world0/125/126/127/128, prove same-wrap glove availability and
pre-graph checkpoint admission with deferred global-quarter capture, and test
the last freeze tick and selective suspension.

`evidence/native/checkpoint-dispatch-emulated.json` adds eight original
admission/commit sequences and36 `vBonus`/`vNext` guard cases. Its original
`41b9a0` executes fully; individual subsystem archive bodies and rendering
effects are captured at their call boundaries. Synthetic position markers
represent intervening completed physics, without claiming movement parity.
Ten focused tests compare the queued API, current due-tick pose/world clock,
archive/effect/inventory ordering and cancellation against these cases.
Four additional edge integration tests cover supersession and archive lifetime.
All69 focused pickup/phase/checkpoint tests pass. No GPU,
browser, Wine or earned-route validation was performed for this audit.
