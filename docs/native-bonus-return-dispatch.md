# Bonus return: restored-tick dispatch boundary

This note explains a bounded difference found in the earlier successful production
portal fixture. The frozen `index-B6YGyUWb.js` report establishes entry,
departure interpolation, archive contents, normal bonus exit, and safe return.
It does **not** establish the original first returned simulation state. At the
first observed returned frame the browser has clock126 and the reset entry
animation at frame0. The original runs one complete simulation dispatch at the
restored clock before rendering. That gap also existed in `index-Chvqe3gB.js`.
Current source now uses the shared dispatcher for this restored step, carries
bonus health afterward, and implements the independent player phase described
below. CPU integration tests and the new `index-CSdXgknD.js` production
browser fixture cover those changes; older reports retain their original scope.

## Original execution evidence

`tools/native/emulate_bonus_return.py` executes the supplied original EXE's
`0044aad0` transition controller, `0041b7e0` archive ownership/clock restoration,
and `004485b0` dispatcher. Its 23 cases are saved in
`evidence/native/bonus-return-dispatch-emulated.json`. The original
`0044cf00`/`0044cd20` request guards execute from the captured script callback,
and the original `004a5600` action query executes from a controlled probe in the
captured player callback. That probe establishes cache availability, **not** that
the real first returned player tick samples input; the separate phase evidence
below proves that it does not. The helper skips profiling arithmetic after `0044890f`, preserving
saved registers and the genuine function epilogue. Heavy subsystem bodies,
loading, and archive payloads other than the restored tick are captured or
injected explicitly. This is bounded dispatch/ownership evidence, not a full
original player/world replay or a live native return recording.

The ordinary sequence at restored tick T is:

1. `0044ad5f`: snapshot the bonus result through `004b0880(1,...)`.
2. `0044ad64..71`: obtain the parent name, load it, and restore its archive.
3. `0041b7e0`: restore `00557d3c=T`, reset the native timer to T, restore the
   subsystem archives, set `0052365c=T`, free/clear the parent archive pointer,
   reinstate the previous checkpoint archive, and set checkpoint-available1.
4. `0044ad8b`: carry the bonus inventory through `004b06b0`.
5. `0044ad90`: run `004485b0` **at T with transition state13 still set**.
6. `0044ad9a..c6`: clear transition state, reset the plain fade, restore the
   pre-load bonus health value, and open the125-tick Denis mask when enabled.
7. `0044b1ef`: refresh keyboard/joystick input through `0044e140`.
8. `0044b268`: render the parent at T. Only afterward, `0044b285` stores T+1.

At step5, the archive has set last-load time equal to T. The signed elapsed
time is0, so checkpoint suspension is false. Release-version, movie, and menu
variations do not change that result. Animated/moving objects, particles,
eligible scripts, player, camera, enemies and attachments therefore receive
their normal source dispatch. Scripts and the slow particle path run only if
`T & 3` is0. The player-enable and camera-enable globals still independently
gate their calls. The outer application pause flag does not suppress this
explicit step; it changes the later rendering branch, which retains T rather
than incrementing it. These synthetic paused/disabled cases establish control
flow and are not claims about an ordinary authored bonus route.

Pending state13 suppresses the normal death/fall retry branch in `004485b0`.
The fixture deliberately seeds both counters600 to verify that the transition
remains13 through the dispatch. Both original `vBonus` and `vNext` guards also
reject calls during this step, even though the parent archive pointer has
already been cleared. A browser implementation must discard these requests
while preserving any other script side effects; retaining them for the next
tick would change behavior.

Restoring a synthetic archive at T=0 causes a second startup `004485b0` call
after state13 is cleared and input refreshed, before the first render. This
is the outer controller's general tick-zero branch. The ordinary bonus entry
waits125 ticks before archiving its parent, so that synthetic special case is
not required to explain the shipped bonus return fixture.

The health mutation case deliberately starts with bonus health37, makes parent
loading reset it to100, and makes the controlled player callback set it to3.
The actual transition body leaves3 through fade reset, then writes37 before
mask opening and rendering. It captures that saved value before parent loading,
not after archive restoration; parent warmup damage cannot replace the carried
bonus health.

## Input boundary

`0045a440` at the start of the dispatcher is an idle/menu helper, not a device
poll. When the player's sampling phase is due, `0045d6f0` queries actions through `004a5600`, reading cached
keyboard bytes at `0055a6b4` and cached joystick axes. `0044e140` refreshes these
only after the explicit return dispatch in this outer call. The fixture gives
the cache a held Forward value and the later refresh a released value, and
vice versa; its controlled action probe observes the former value. The real
player's phase0 step does not call that action sampler. Camera code can still
read the cached input independently.

Asset loading is stubbed in this fixture, so this does not claim that arbitrary
device transitions during a real native loading interval are identical. No
input-cache clear was found in the examined direct loader/reset code. The
narrow deterministic browser contract is to retain the final consumed native
action packet when dispatching the bonus exit, before `input.clear()`, and use
its held actions for this single restored step. Do not consume newly arrived
DOM input during the async load or synthesize a Pause command. Browser edge
sets should be empty; native action queries here use held state.

## Independent player phase: a prerequisite for an exact return step

`tools/native/emulate_player_phase.py` adds26 cases and312 timing steps in
`evidence/native/player-phase-emulated.json`. It executes the entire original
`00460600`, the real `0046d2f0`/`00418140` archive-load path, the `00443340`
world-reset controller with other subsystem bodies captured, and the original
`00451bc8..00451c11` initial-load tail after its resource loading. That tail
executes both real player resets, including the reset inside `00443340`.
Initial loading is bounded to that tail; it does not load scene assets.

All enabled, loaded-player paths set `00566b40=0`, independently of restored
world tick0,125,126 or127. There is no writer that sets this counter to4 in
the direct-reference inventory `evidence/native/player-phase-refs.txt`; it
reaches4 through four increments at `0046b664`. The wrap at `0046a929` is an
unsigned comparison: counter>=4 becomes0 and enables the input/graph batch.
The branch at `0046aeef` skips that batch otherwise. `004695f0` copies the
current phase to the separate draw snapshot `00566028`, and only afterward
`0046b664` increments the live counter.

Starting from reset, the first five calls therefore behave as follows:

| Call after reset | Movement/draw phase | Input and graph batch | Live counter after call |
| --- | --- | --- | --- |
| 1 | 0 | no | 1 |
| 2 | 1 | no | 2 |
| 3 | 2 | no | 3 |
| 4 | 3 | no | 4 |
| 5 | 0 | yes | 1 |

The reset leaves both the previous sampled action flags `00566b44` and the
old draw snapshot untouched; the first real player update overwrites the draw
phase. Thus bonus return's explicit update is also what makes its first rendered
snapshot valid. Ordinary checkpoint restore and bonus archive restore share
the same player reset. Initial level loading resets twice and still ends at0.
If the player is disabled, reset only clears the fall counter; if its model is
unloaded, the phase is also left alone. Those branches execute in the fixture.

The earlier browser used `player.tick & 3` for graph/input scheduling and used
the post-update `player.tick` for visual interpolation. That is not equivalent
after resetting at an arbitrary world tick. A read-only CPU comparison,
`tools/compare_player_phase.mjs`, records48 steps at four restored clocks in
`evidence/native/player-phase-comparison.json` originally found16 graph-boundary
mismatches and36 draw-phase mismatches. After the explicit local-phase correction,
the same48 original steps have zero graph and draw-phase mismatches. These are exact phase mismatches, not numerical
tolerance. The comparison does not claim original movement/animation-body
parity. Existing aligned, seeded native movement recordings retain their
original scope; they do not cover this reset boundary.

`NativePlayer` now has explicit `phase`, `drawPhase`, and `quarterStep` fields,
with component replay capture and native-reset behavior covered by
`tests/player-phase.test.js`. See `native-player-phase.md` for API ownership and
seeded recording scope. Reset sets the live phase0. Each update wraps
>=4 to0 and sets a batch flag, uses that phase for movement, samples/advances
only when the flag is set, snapshots it for drawing, then increments once.
The world tick remains the source of global timers and does not substitute for
this player-local counter. Vehicle/death paths and any replay state must retain
that same phase ownership. Main-loop refactoring alone is insufficient.

## Main-loop integration contract

The main loop now extracts its logical dispatch into one callable body shared
by regular fixed-clock ticks and bonus return. Its new production validation
is separate from the earlier frozen portal reports. Avoid a second hand-maintained
list of world updates. The return call must:

- run after `restoreLevelArchive`, inventory carry, and collision restoration;
- use restored T and the saved action packet; allow the existing suspension
  predicate to evaluate delta0 rather than force it;
- retain a return-transition guard during both early and late request drains;
  suppress dispatch completion/recursion and discard newly rejected requests;
- run the same player/collision/combat/camera/enemy/script phases, with ordinary
  source enable flags;
- omit an extra audio-clock update: the source call is `4485b0` directly, not
  another `44bdd0` outer-frame audio update;
- clear the return guard and start the opening presentation at T only after
  physics; initialize HUD/pose from that resulting state;
- advance the next-tick clock to T+1 exactly once before normal RAF simulation
  resumes. The browser uses a next-dispatch counter, so do not run T again on
  its next fixed tick or advance the player twice.

The existing normalized particle render batch and presentation sampling should
retain their documented fixed-tick policy; the extracted body must not invoke
another full rendered frame during async loading. Native-world particle restore
already sets `lastSimulation=T-1`, so the added simulation call is eligible.
The main loop's `sceneTicks-1` callbacks need to keep their current semantic
meaning if clock advancement moves during extraction. A focused integration
test should assert callback tick T, one player update, a rejected scripted
request, first resulting pose/frame, and next ordinary update at T+1.

The subsequent `index-CSdXgknD.js` Chromium run passes three portal fixtures: healthy
return100, damage inside the bonus returning35, and parent damage carried into
and back out of the bonus at65. Original initialization commands move the spawn,
enable supporting geometry and, for the65-health case, delay the bonus zone until
after the original damage command. These are explicit fixtures, not earned
entrances. Return dispatch runs once at restored126 or462, ends at phase1/draw0
and next127 or463, and restores the carried health after parent warmup. See
`entry-portal-run.txt`, `entry-portal-results.json`, and the three `portal-transition`
JSON reports in `evidence/browser`. No new live Wine return was captured.

## Conditional parent pickup pass

The state13 inventory call always carries the four inventory fields, but its
fourth argument is `5581ec`, cleared at state12 and set when state7 is consumed
inside a bonus. Only that flag reapplies the parent collected bitmap. A
death-free return leaves the archived pickup active states intact. The separate
`bonus11-return-semantics.md` audit and `bonus-return-pickups-emulated.json`
cover this predicate and the source correction; earlier dispatcher fixtures
stubbed the inventory body and seeded the flag1.
