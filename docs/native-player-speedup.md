# Speed power-up animation and timing

The source controller now consumes the original speed-pickup duration and selects
the authored `speedup` animation. Previously it collected and stored the duration,
but never decremented it or used it in animation selection. The correction uses
the original animation roots rather than a new movement multiplier.

## Original behavior

Types9 and10 add218 and375 quarter-step ticks respectively. These are the loader's
truncated seconds ×125 ×0.25 values. `46a7b0` decrements a positive counter only
when the independent player phase wraps, before attack consumers, pickup
collection and input sampling. A pickup collected on the expiry wrap replenishes
the counter before that same wrap's animation graph selection. Ordinary intervening
physics ticks retain the counter. Pause suspends simulation and this timer.

`464b90` uses `RunAni=run` (15 frames) and `SpeedUpAni=speedup` (14 frames), whose
alias is `run`. When an ordinary graph rule selects run with positive duration,
the target becomes speedup and its start frame is truncated from
`14 × runTargetFrame /15`. The rule's blend, movement multipliers and root scale
are preserved. On an unblended source-cycle wrap with a run-alias target and
positive duration, the native helper selects speedup with a two-frame blend,
including a self-blend when already running the powered cycle. That priority
temporarily gates ordinary stop/jump transitions.

Expiry does not interrupt a cycle. Its next eligible wrap returns to the run
alias through the original seven-frame floor-change blend. Death, hurt, lava,
portal and vehicle overrides retain their separate priority. Alias matching also
excludes a rule that would select the current source motion again; omitting that
guard changes a powered boundary case.

The shipped run root advances approximately6.662614 units per animation frame;
speedup advances approximately11.444035. Actual displacement still follows the
normal quarter sampling, blends, collision and authored root scale.

## Evidence and implementation

`tools/native/emulate_player_speedup.py` executes the complete original `464b90`
with shipped motion counts/aliases and controlled graph rules. Its timer fixture
executes the quarter block of `46a7b0` with observed leaf consumers. The resulting
`evidence/native/player-speedup-emulated.json` contains181 animation updates and
36 timer cases. `tools/compare_player_speedup.mjs` compares the actual
`NativePlayer`; all217 outputs match exactly. Controlled rules isolate branch
behavior; this is not a complete native level or audiovisual comparison.

The preserved pre-fix result has84 mismatches among the initial200 comparisons.
Eight additional alias/wrap scenarios exposed one remaining mismatch in the
expanded217-comparison corpus; the source-alias self-selection guard corrects it.
Both failed baselines remain beside the passing comparison.

`src/game/player.js` implements timer order, graph substitution and cycle-wrap
priority. `tests/player-speedup.test.js` covers the native corpus, actual type9/10
pickup collection on the expiry wrap, measured movement and eventual return to
run, and reset/archive boundaries. `SceneEvents` component replay retains
`playerPowerups.speedupFrames`; native world archives omit it and player reset
clears it, matching checkpoint semantics.

The combined ice/speed source suite passes1014 tests and production build
`index-Bq65D7IE.js` includes both changes. Its browser integration test passes on
Level18: a synthetic Normal save selects that map, and only the spawn is moved
onto original type9 pickup78. Trusted forward movement travels186.6082 units in
66 ticks while powered and105.5939 in66 ticks after expiry (ratio1.7672).
The paused pose and clock remain unchanged over250ms. The route ends at tick1125
with100health, no death, no browser/network errors, and483 recorded frames.
`evidence/browser/player-speedup-fixture.json` preserves the observations and
source hash. No item, script, root table, timer or live state is modified. This
fixture verifies local integration, not earned Level18 progression.

The first Level1 fixture moved spawn directly into a
section disabled by the unchanged initialization script, bypassing its enabling
trigger. That invalid fixture failed through falling/game-over and is retained
under `evidence/browser/player-speedup-initial-attempt/`; it does not establish a
power-up defect or an earned-route result.

The combined timing replay now explicitly checks real timer-before-pickup/input
ordering, powered motion and expiry under30/60/120/144/240FPS and irregular
schedules against125Hz delivery. All seven2,000-tick state/event hashes match.
Both explicit pause and an oversized frame gap preserve the active timer and
discard paused wall time. The same fixture covers material1 inertia; its exact
scope and retained reports are described in
[native-player-ice.md](native-player-ice.md#render-schedule-coverage).
