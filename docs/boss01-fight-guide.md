# Boss1: source guide and bounded first-hit candidate

This guide concerns `boss.01` after Level6. The final section records one earned browser completion; the source analysis and bounded CPU candidates do not establish an end-to-end native input replay. Prepared coordinates below use the browser's reflected Z convention. Original recordings use the opposite Z sign.

## Original rules

The authored scene contains the boss `SWINIA0` (type6) and the falling anvil `KOWADLO` (type5). There are no pickups, required switches, or scripted exit zones. `prog_ini` starts scenery animations; `prog_run` is empty. Entry is `[186.796646,-350.089478,91.057526]`, yaw20752. The anvil's initialized first-path origin is approximately `[-55.466301,-43,-74.161598]`.

The retained executable evidence is from SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`. These are source-established rules, not strategy assumptions:

| Evidence | Behavior |
| --- | --- |
| `0041d470.c` | Normal difficulty requires3 accepted hits; easy2, hard4. Boss contact power is20 on Normal. The anvil's ordinary contact power is0. |
| `0041e400.c` | With the player alive and the anvil not already falling, query the floor with object mask0. Test playerY+16 inside the current anvil animation bounds positioned at that floor. This arms state0x40, wait150 and downward speed2. |
| `0041de70.c` | Decrement wait, then move downward and add0.25 to velocity each tick. A falling-anvil player hit can deal25, with a260-tick contact gate. Landing and boss contact have distinct bounce/fade/reset behavior. |
| `0041da80.c` | Test the boss's animated top against anvil bounds enlarged1.5. A hit selects `100t`, state0x41/slot3, and contact power0. The stun is the opening for a punch. |
| `0041e690.c` | Accept melee only in state0x41 and not already in slot4, within the source80-unit animated-bound test and facing gate (or the tighter12-unit test). Select `falldown`/slot4 and increment hits. The third Normal hit starts the death sequence. |
| `0041e570.c` | End either `100t` or `falldown` when `frame+1 >= motionCount-walkInterpolation`. Return to walking, cooldown512, restore20 contact power and clear the anvil-hit latch. |
| `0041e800.c` | Chase states2/4 time out after the configured500ticks. The boss then plays its idle recovery instead of chasing indefinitely. |

The model contains `100t`101frames, `falldown`105frames and `death`90frames. Configuration sets the walking interpolation to10frames. Thus the stun/hit recovery is an animation-bound window, not an arbitrary wall-clock wait. The implemented source death sequence celebrates at frame49 and requests the normal campaign advance near the end of `death`; no manual exit target is needed.

## Floor and ordinary-control guidance

`tools/plan_boss01_fight.mjs` uses real prepared collisions and posed proxies. Its50-unit grid has240 central samples in X[-400,350], Z[-400,300], all on material0 at Y−350.089478. This is a useful interior planning region, not a proof that every interpolated body sweep or every arena edge is safe. At X−600 the sampled terrain is already lower, so large outer detours should not be inferred from the central floor.

The intended ordinary-control sequence follows the confirmed mechanic:

1. Draw the chasing boss toward the hanging anvil.
2. Pass through the anvil footprint, then keep moving clear so the following boss crosses beneath the drop. Do not stand beneath it waiting for the150-tick delay to expire.
3. When the boss visibly switches to `100t`, face it, approach and punch. A hit changes it to `falldown`; further punches during that slot do not count.
4. Move clear before recovery restores contact damage. The next cycle requires a fresh anvil/boss alignment. There is no healing pickup in this arena.

The precise radial targets in the CPU controller are strategy choices, not native game rules. It samples actor pose/state in a separate simulation and supplies only forward/turn/punch inputs; it never writes live game state.

## Bounded CPU result and rejected extension

The first-hit controller initially approaches a point140units from the anvil on the boss's side, heads toward the anvil when the boss chases, and immediately continues toward an opposite-side point120units away once the anvil is armed. Steering uses turn deadband650, forward cone4096 and18-unit ordinary arrival radius. On a stun it targets the boss, begins punching within100 and stops approaching within55. These distances are external controller choices.

`boss01-fight-candidate-dodge150-cadence5-seed1-stop1.json` reaches one accepted hit after dispatch812 (player clock813), with100health and no damage. It triggered the anvil at416 and observed the source stun at584. The run begins at authored entry, settles the actual `enter` animation and includes initial enemy dispatch, collision, ordinary input/animation, scene programs and camera updates. A second bounded8-tick observation trial is retained separately. Both omit audio, real render visibility, process-history parity and browser key latency; fixed seeds are explicit.

The full repeated-cycle extension is **rejected**: `...dodge150-cadence5-seed1.json` gets one hit but later dies. The earlier wait-until50 policy (`...dodge50-cadence5-seed1.json`) dies with zero hits. Neither is a complete fight recipe. A new actual spawn/actor observation and ordinary-input validation must govern subsequent cycles.

## Existing native evidence has a different scope

`evidence/reference/boss1-lure-anvil.json` captures a natural anvil stun, one punch, recovery/contact and later player death in a native reference fixture. `tools/compare_native_bosses.mjs` compares119 observations from1732 through2186, with supplied/interpolated captured player/camera positions and the known punch window1812. It is strong component evidence for those phases, but does not replay the player's controls or prove an earned boss fight. The new CPU first-hit candidate and that historical native component comparison must not be merged into a full-fight claim.

## Earned first hit and revised second-cycle candidate

The actual earned Boss1 entry was observed at tick 138 in `boss01-course1-spawn-state.json`. A separate CPU reconstruction restored its detached actor, player, object, motion and zone observations; the full camera, particle/global RNG and pending queues remain approximate. The same pure external first-cycle controller reached one hit at player clock 805 with 100 health. The live trusted-key run then reached its first hit and paused at 823 with 100 health: `earned-boss01-course1-first-cycle.json` and `boss01-course1-first-hit-state.json`. This is an earned first hit, not a completed fight.

The original repeated-cycle extension failed because its approach crossed the anvil footprint while the boss was still walking far away. The drop occurred too early. The replacement external controller, `tools/observed_boss01_repeat_controller.mjs`, first retreats 300 units away from the boss relative to the anvil. It waits for the anvil to return (state 8), the boss to walk with cooldown zero, and a boss-to-anvil distance above 260. It then approaches around a 180-unit radial arc, switches toward the center when the boss chases, and immediately continues to the opposite side when the anvil arms. These are planning choices, not additional engine rules.

From the actual first-hit observation at 823, bounded CPU trials sampled every 5 and 8 ticks reach the second accepted hit at 2497 and 2517 respectively, both with 100 health and no damage. The evidence filenames are `boss01-fight-candidate-dodge150-cadence5-seed1-stop2-observed823-repeat-r180-retreat300.json` and the corresponding `cadence8-seed2` file. They use the same pure controller handed to the trusted-key runner. Its `update({tick,state,hits,actors})` method consumes detached actor fields including `slot`, `origin`, `wait` and `cooldown`, and returns logical ordinary keys. It does not import the engine, connect to a browser or change runtime state. Actual second/third hits must be observed separately; no three-hit success follows from these candidates.

The actual second cycle subsequently passed and paused at 2477 with 2/3 hits and 100 health (`earned-boss01-course1-hit2-cycle.json`, `boss01-course1-second-hit-state.json`). One bounded continuation from that actual observation, using the unchanged repeat controller with `targetHits:3`, triggers the anvil at 3806, stuns the boss at 3973 and reaches the third hit after dispatch 4176 (player clock 4177), still with 100 health and no damage. See `boss01-fight-candidate-dodge150-cadence5-seed1-stop3-observed2477-repeat-r180-retreat300.json`. This CPU trial stops at the accepted hit; death animation, campaign transition and durable save remain separate live observations.

## Observed browser completion

The third actual cycle passed at hit observation 4181 and paused at 4185, with 100 health retained across all three cycles. Ordinary Continue allowed the source death/celebration/exit sequence to reach the world map at 4654. The map selected the next authored scene `level.08` with eight stages unlocked, 246 coins and two lives, and the ordinary Slot7 save was written before the browser closed. Evidence is `earned-boss01-course1-hit3-cycle.json` plus the main `earned-boss01-course1.json` journal; the independent playthrough account is `docs/boss01-playthrough.md`.

This establishes one earned Boss1 completion in the browser on the recorded production build. It does not turn the historical native one-hit component comparison into a completed native fight, establish every difficulty, or prove frame-perfect native parity for the entire encounter. The failed earlier CPU extensions remain retained as failed strategies.
