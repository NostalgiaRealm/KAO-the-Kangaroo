# Level6 corridor: bounded CPU continuation

This is route planning in a separate CPU process. It is not an earned corridor traversal, native replay, production checkpoint restore, or live state injection. The input observation is `evidence/browser/level06-course1-grate-state.json`: an actual read-only grate pose at tick4203, `[550.9314,1808,-348.0955]`,100 health, opened grate and unstarted boulders. The planner does not connect to that browser or change saves.

`tools/plan_level06_corridor.mjs` reconstructs the observed player phase/physics, pickups, static object state, moving-object frames, proxy frames, zones and script variables in a new simulation. It includes current player, collision, enemy AI/combat, contacts, pickup, camera, original SceneEvents programs and particle scheduler. The observation does not contain pending script queues, enemy AI state, RNG, or full camera state. Those are reconstructed approximations; particle visibility is unrestricted and audio is omitted. Source hashes are recorded with each result. These exclusions matter when interpreting timing or enemy interactions.

## Tested candidate

`tools/routes/level06-corridor-candidate.json` contains the ordinary walk/jump/punch commands. All targets use an18-unit radius.

1. Walk `[550,-650]`, `[550,-950]`, `[490,-1200]`, `[410,-1340]`, `[350,-1405]`.
2. Hold jump while walking to `[196,-1614]`; continue normally through `[70,-1800]`, `[0,-2060]`, `[-90,-2225]`, `[-290,-2320]`, `[-340,-2535]`, `[-280,-2760]`, `[-270,-2840]`.
3. Hold jump to `[-150,-3070]`, then walk to `[-200,-3120]`.
4. Hold punch while walking through `[-355,-3410]`, `[-485,-3650]`, `[-510,-3820]`; release controls and wait60 ticks, then inspect/pause.

The first corridor gap rejects an early jump from `[410,-1340]`; the later takeoff near `[350,-1405]` clears it in the tested state. For the second gap, a direct jump to `[-200,-3120]` reaches the sloped far wall too low and too far left. The intermediate landing at `[-150,-3070]` clears that face. These are outcomes of the implemented collision/controller, not a proof of identical original runtime behavior.

The preferred `rightpunch` trial ends at tick7010, `[-506.8741,1753.6865,-3805.6272]`,100 health,231 coins and three lives, with no health changes. Trials updating the steering decision only every four or eight ticks also complete with100 health and no damage, ending at ticks7003/7063 and230 coins. Evidence files are `level06-corridor-candidates-rightpunch-0.json`, `...-cadence4.json` and `...-cadence8.json` under `evidence/browser/`. The two unsupported handlers are omitted positional sound calls on `x_e4` and `x_e1`; production supports those calls.

A follow-up adds the production `markHeroStand` call after player movement, which the preliminary planner omitted. `level06-corridor-candidates-rightpunch-0-stand-cadence4.json` reaches the same tick7003 pose and health. The original `wypust` standing trigger now runs: its track reaches47 and the source script hides/disables it after the player has left. This follow-up is the authoritative candidate for that moving-platform lifecycle; the earlier results remain unchanged historical trials.

The same route without final punches takes20 damage from `BALWAN1` near `[-397,-3478]`. A jump variant also takes20 damage, then collects the original health item to finish at100; it is not a damage-free alternative. Failed run/early-jump/direct-landing candidates are retained separately. The source boulder trigger, animation-frame300/360 barrier removal and camera-reset zone remain active; the planner does not bypass or disable them.

Actual ordinary-input traversal, state continuity, and any later campaign commit belong to the earned route journal. This candidate stops at the camera-reset area before the downstream bend and pool.

## Actual execution and continuous input correction

The first sequential-command browser attempt failed: after each target the external harness released keys, serialized evidence and waited for its next command. Together with stop/run animation transitions this moved the fourth arrival from the CPU candidate's approximately4823 to4925. KULA1 killed the player at4930 near`[412,1922,-1337]`. This is retained in`earned-level06-course1.json` and`level06-course1-corridor-death-state.json`; no game defect was inferred or patched.

After an ordinary retry from checkpoint1524 and an ordinary return to the grate, the external harness retained trusted keys continuously across coordinate targets. The actual18-target route passed at7543 near`[-507.985,1753.588,-3804.230]`,100health,231coins and two lives. Evidence:`earned-level06-course1-grate-to-camera-reset-continuous.json` and`level06-course1-camera-reset-state.json`. This validates that observed traversal, not every timing variation or later exit.

`tools/plan_level06_continuous.mjs` independently reconstructs the retry grate observation at4767 and samples steering on a repeating5/7/9/12-tick schedule, without releasing keys at waypoints. It passes all18targets at7527 with100health and no damage, ending`[-507.328,1753.692,-3806.883]`. Evidence:`level06-continuous-5-7-9-12-seed1-tick4767.json`. Its state/history limitations remain the same as the original CPU planner. No expanded cadence search was needed after actual success.
