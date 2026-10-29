# Player-local animation phase

The hero's animation phase is independent of the world clock. The former
`player.tick & 3` gate happened to match the established phase in the recorded
movement traces, but did not implement an arbitrary-time reset or bonus return.

## Original execution

`tools/native/emulate_player_phase.py` executes original `00460600` reset,
`0046d2f0` archive load with its actual fixed-byte reader, `00443340` reset
dispatch, and the `00451bc8..00451c11` initial-level tail. Unrelated world reset
bodies are captured. It then executes the original counter wrap, graph gate,
draw snapshot, and counter increment instructions. The fixture contains26
reset/ordinary cases and312 timing steps, plus four complete `00464b90`
frame-advance cases. It does not execute complete player movement or loading.

- `00566b40`: live phase. Enabled, loaded-player reset sets it to0.
- `0046a929`: unsigned phase≥4 wraps to0 and sets the local batch flag.
- `0046aeef`: without that flag, skip fresh input and animation graph work.
- `004695f0`: copy the current phase to draw snapshot `00566028`.
- `0046b664`: increment the live phase after the snapshot.

The first four updates after reset draw phases0,1,2,3 without graph work. The
fifth wraps4→0 and runs the graph. Reset at world125 behaves exactly like reset
at0,126 or127. The original reset retains the old draw snapshot until a real
update replaces it. Its disabled-player and unloaded-model branches preserve
the live phase, as recorded by the fixture; the browser creates a controller
only for an instantiated, enabled hero.

`00464b90` advances its source/target frames whenever it is called, including
world tick0. A previous browser special case skipped those increments at0.
The explicit local phase now handles initialization, and that frame exception
has been removed. Original graph executions at world0/125/126/127 all advance
the controlled stop keys0/1 to1/2.

## Runtime ownership

`NativePlayer` exposes:

| Field/API | Meaning |
| --- | --- |
| `phase` | Live counter before the next update; during movement, the wrapped current phase |
| `quarterStep` | Whether the last/current update wrapped the counter; retained after the update for downstream consumers |
| `drawPhase` | Last presentation snapshot, separate from the incremented live counter |
| `capturePhase()` | Detached `{phase,drawPhase,quarterStep}` replay state |
| `restorePhase(state)` | Restore that state without changing world time |
| `reset(...)` | Restart live phase0 and clear the batch flag, retaining the previous draw snapshot |

`player.tick` remains world time. `player.update` increments it and `totalTicks`
once, after all movement and presentation hooks. Ordinary, dead and attached
vehicle branches use the same phase start/tail. Public `NativeVehicles.update`
delegates to that complete player path; its internal `{playerTick:true}` entry
does not own clock advancement. Inactive vehicle objects and the scripted
countdown retain their separate world-quarter gates.

The ordinary pose, active vehicle pose, idle props and eye interpolation read
`drawPhase`. Body/angel root movement reads the current live phase. Angel
activation/frame advancement and blink advancement use `quarterStep`.
Floor/fall checks and vehicle contact acquisition explicitly test live phase0,
so they also run on the first reset update. Camera input, world scripts and
particle-manager batches retain world-clock timing.

`SceneEvents` includes `playerPhase` only in component replay, via its existing
`player` reference. Native-world archives omit and ignore it. The actual player
archive invokes reset, restarting phase0; this must not be replaced with a
saved phase from checkpoint capture.

## Effects at the input boundary

On a real local wrap, the source order is attack producer `00465cb0`, pickup
pass `004678f0`, fresh input `0045d6f0`, input application, checkpoint admission,
then controls/animation. `player.update` accepts two optional adapter callbacks:

- `beforeInput(player,tick)`: after attack-window production, before sampling.
- `afterInput(player,tick)`: after sampling, before controls/graph.

Both callbacks receive the still-current world tick and live phase0. They run
on ordinary, dead, active-vehicle, and fatal-detach wraps. A newly collected
glove is therefore available to that same input sample. Checkpoint admission
occurs there, queues state4, and sets its cooldown immediately. The outer
controller captures the archive before simulation at the next later global
quarter, not at the end of the admission update. For example, local wrap129
admits a request that remains pending through131 and commits before132's
dispatch. See `checkpoint-dispatch-emulated.json` and
`checkpoint-dispatch.test.js` for eight original admission sequences and36
guard cases, plus `player-phase-consumers-emulated.json` for the input gates.

Ordinary retry has a separate presentation boundary: a nonzero restored T
renders without another player update, preserving all prior body/angel draw
fields. `retainRetryPresentation`, `captureDraw` and `restoreDraw` implement
that small latch; `SceneEvents.playerDraw` exists only in component replay.
The next actual player update releases it. See `native-checkpoint-retry.md`.

## Validation boundary

`tools/compare_player_phase.mjs` checks48 reset-phase steps against the native
fixture. Both graph and draw-phase mismatches are zero. New runtime tests cover
unsigned ordinary wrap, all four reset-time residues, real archive reset,
death/angel timing, live vehicles, replay/native-world separation, and callback
ordering. No tolerance was added to resolve a timing mismatch.

The older native XZ/jump recordings are retained unchanged. Their replay now
seeds the phase explicitly: jump comparison begins immediately before the
observed graph-wrap sample, and steady comparison begins immediately after its
first recorded update. Those traces did not record the phase global itself;
their established alignment is the same alignment used by the previous exact
replay. They establish the same bounded movement claim, not reset-phase proof.
All previously compared XZ samples remain exact; jump Y/frame tolerances and
expectations remain unchanged. The original phase execution is the independent
evidence for the new reset boundary.

This work does not claim complete native reset-field equality, complete native
world execution, or new GPU/native gameplay validation. Bonus-return dispatcher
and health carry evidence is documented in `native-bonus-return-dispatch.md`.
