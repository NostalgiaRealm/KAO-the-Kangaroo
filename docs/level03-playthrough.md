# Level 3 continuation and glider reference

The browser route continues from genuinely earned Level 2 completion, with 93 coins and 3 lives. The initial production snapshot was `index-CjZJtEMz.js`, copied independently into `.local/reference/visual-site`; `evidence/browser/earned-level03-build.json` records its digest. Initial migration copied the exact three storage records in `earned-level02-completed-storage.json`. Later attempts reopen the same profile or use ordinary Back to map and Start Level 3. No gameplay state, coordinates, health or unlocks are written by the driver.

## Released controls after boarding

The original 32-bit reference was launched in its isolated 640 × 480 Wine desktop with the exact earned native-format save. Jump and forward were held until read-only memory showed an attachment, then every control was released. Native boarding was observed at tick 3141 and fatal contact at tick 3324. Health changed from 100 to 0 and native vehicle death mode became 2.

The fatal native position was `(23860.625, 122.20150756835938, 12908.43359375)`; browser coordinates reflect Z. Querying the original collision data at the native fatal sphere finds source owner 221986, face 32—the same polygon recorded by the browser fixture at tick 598. This corroborates the longer smoke test's death. Asynchronous input release and sampling differ, so the observation is not an exact synchronized tick replay.

Evidence:

- `evidence/reference/level03-earned-save-fixture.json`
- `evidence/reference/level03-glider-release-32bit.json` and `.png` (158 observations)
- `evidence/reference/level03-glider-death-comparison.json`
- `evidence/reference/level03-glider-cleanup.json`

The owned Wine prefix was stopped, its prior save restored, and launcher BPP 32 retained. All 21 original preservation hashes passed afterward. The first native startup exited during menu skipping; no gameplay result is attributed to that launch.

## Route progress

`earned-level03.json` records the initial migration and idle entry. `earned-level03-flight.json` retains early flight attempts. The driver selected a too-tight first turn twice, then reached the next bend and struck another source obstacle. The latter attempt also exposed a driver-only duplicate Pause request; the process closed after its locator timed out. Input/state evidence remains retained. The driver now avoids the duplicate request and reads mode after UI actions.

`earned-level03-course2.json` continues the same earned profile. Ordinary map retries have reached the final glider loop. Later failures are retained with original owner/face contacts, including 327126 faces 2/8, 350762 face 14, 369466 face 6, 382168 faces 26/27, and 397154 face 3. Native `0x46a7b0` lowers the glider height offset while Back is held; the current route uses this ordinary brake control through the low ceiling. Course work is ongoing; Level 3 completion is not yet established. `tools/routes/level03-course.json` contains read-only geometry-guided keyboard targets. Unvisited sections are provisional. Course maps are inspection aids, not evidence of gameplay completion.

The steering cadence audit is `evidence/browser/level03-driver-cadence.json`. Its initial held-control subset has a 43 ms median, 53 ms 95th percentile, and 73 ms 99th percentile. One 350 ms interval spans 50 held-turn ticks. Larger wall gaps in the raw observations span released-control pause boundaries. This is feedback-guided gameplay, not deterministic per-tick input replay.

## Final-loop route planning

The next attempt died against owner 397154 face 2 at `(752.324,265.647,251.952)`. Offline inspection showed that reducing height along the same XZ line simply moves contact to face 1. The original geometry provides an inner corridor northwest through approximately `(900,-350)`, `(650,-100)`, `(150,200)` and `(-350,350)`. A 50-unit static grid with a 35-unit required sphere-center clearance found a path with a minimum 96.98-unit center clearance at a fixed 150-unit height offset. The glider collision radius is 10. This is planning evidence, not a successful gameplay result; steering curvature, dynamic objects and vertical acceleration are not represented.

`tools/plan_level03_glider.mjs` retains shifted prior-trajectory experiments in `evidence/browser/level03-final-loop-planning.json`. `tools/plan_level03_corridor.mjs` retains the original-triangle grid paths in `evidence/browser/level03-final-loop-corridors.json`. The revised trusted-input route turns northwest earlier instead of repeatedly descending into the same lower rock face.

## Successful flight and ordinary landing checkpoint

`earned-level03-course3.json` reopens the same earned profile after a second harness-only async-loading race. Start-level UI commands now wait for the loading overlay and entry animation to finish before accepting movement. The revised inner-corridor route cleared the final bend. Original safe surface owner 510976 (material 0, owner flags 86127) detached the glider without damage at tick 9150. Ordinary Enter placed a checkpoint after landing; the player is paused on foot with 80 health, 93 total coins, 3 lives and no remaining carried checkpoint. This establishes the flight and landing, not Level 3 completion.

## Script blocker at the switch puzzle

The continuing earned run crossed all five stepping-stone gaps, defeated the flea and pig through ordinary punch input, and reached the switch courtyard with 80 health, 97 total coins, one glove and three lives. Both required pressure plates were entered through actual jumps onto their mesh centers: plate 2 at approximately `(-997,-7820)` and plate 3 at `(-1542,-7816)`. Their pivots are offset from their walkable surface centers. The player rose to Y89 on plate 2, confirming the stand predicate and moving-surface carry.

The central gate nevertheless remained closed. The CjZJtEMz event handler implemented boolean `bValue` and `vSet` but omitted the authored `vXor` actions that toggle `b_p2` and `b_p3`. Its argument parser also recognized T/F but treated TRUE/FALSE as reference objects, which the current `Boolean(argument)` conversion mishandles. `evidence/browser/level03-switch-blocker.json` contains the exact command sequence, platform samples, paused blocked state, source-module hash and a separate isolated source demonstration. The screenshot `level03-switch-blocker.png` shows the closed gate. The earlier screenshot tag containing “solved” was only a prospective capture label; no successful switch result is claimed.

The blocked runtime was preserved and then closed normally. No gate, variable or player state was forced. After the source correction, replay must begin from the genuinely earned Level2 campaign record, since this attempt's uncommitted checkpoint is not a portable native campaign save. `tools/routes/level03-observed-to-blocker.json` preserves the actual commands to guide that replay.

## Corrected-build replay

`earned-level03-course4-build.json` records independent production snapshot `index-PUEsgBzI.js` (SHA-256 `f0bc1499e4c02c35a3b5dab5d2006d439c610fb1cc7c214e9e236e0ab8c77902`). It includes the native-verified boolean script correction. `earned-level03-course4.json` reopens the genuinely earned campaign profile and enters Level 3 through ordinary Continue and map selection. No uncommitted checkpoint or switch state was migrated. The replay is ongoing; passing isolated script tests does not establish successful course progression.

The corrected replay passed the authored switch sequence and both gates through ordinary input. At tick 19309 on its first successful central jump, the button carried Kao down to Y28.246 (its authored 24-unit depression). Two outbound/approach route mistakes crossed the island gap without an early enough jump; original static collision queries document that gap in `level03-central-button-gap.json`. Both deaths used normal abyss retry, restoring checkpoint tick 10392/load 10393 and preserving collected coins. Neither is treated as a product defect.

After correcting both jumps, the same earned run reached the western course at tick 19116, position `(-2031.5707,-176.0142,-8249.9590)`, with 100 health, 108 total coins and 2 lives. The lower tick follows checkpoint rewind. `earned-level03-course4-gate-passed-west-course.png` and the dense course4 trace establish that the original boolean blocker is resolved through actual play. Rolling logs, conveyors and the exit remain unverified at this point.

## Western hazards and next build

The PUEsgBzI run ended through normal game over after repeated route failures at the electrical barriers and first rolling log. Walking into the first barrier caused 20 damage and knockback, then the log caught Kao. A shorter forward jump cleared both electrical beams, but released-control waypoint gaps later let the log catch up. The longer diagonal jump changed timing enough to hit the beam again. These retained failures are route observations, not established product defects. `level03-first-log-hazards.json` links the source emitter definitions and trace. The carried checkpoint hidden in `x_box1212` was obtained by ordinary punch and placed before the logs.

The original earned Level 2 Slot 2 was then loaded through the ordinary game-over Back and main-menu Load interface. The map again showed 93 coins, 3 lives and exactly 3 unlocked stages (`earned-level03-gameover-reload.json`). The old trace was closed normally. `earned-level03-course5-build.json` records a fresh independent `index-Bf7Azv-y.js` snapshot with the original camera script handlers; course5 reopens the same earned profile. Level 3 completion remains unverified. Offline route tools (`plan_level03_log_paths.mjs`, `plan_level03_conveyors.mjs`) exclude live input, dynamic hazards and actual timing; their predictions do not count as course completion.

## Bf7Azv-y live progress beyond the puzzle

The full flight, crate pickup, stone route, switch puzzle and both rolling-log corridors passed on Bf7Azv-y. The successful log route uses the shorter first jump over the electrical barrier, followed by one continuous jump-cycle command through the remaining curve. At tick 23368, Kao reached `(-5676.3589,60.7349,-7293.3965)` with 65 health,102 coins,4 lives and 2 carried checkpoints. The additional checkpoint came from the authored random item near `(-3199,-110,-7700)`, and reaching exactly 100 coins awarded a life. No unsupported camera commands were reported in this build; native visual parity of the camera framing has not been established.

An ordinary checkpoint was placed after the logs. The first conveyor attempt walked too near its sloped belt rim and began falling before jump was sampled. The retained trace records the subsequent lava death and normal checkpoint retry. Sampling every authored conveyor frame identified inward flat takeoff points (`level03-conveyor-edge-frames.json`). An additional carried checkpoint was placed before the belts at approximately `(-6992.63,64.999,-7887.31)`, tick 24956. All five revised jumps then passed with 100 health,116 coins and 3 lives at tick 26537. Screenshots `earned-level03-course5-conveyor-1.png` through `-conveyor-5.png` record those current captures; the full trace retains the earlier failed attempt separately.

The unvisited final coarse route subsequently fell into an authored rectangular pit near `(-10194,-8220)`. `level03-final-ground-grid.json/.png` documents the source floor, and `level03-final-jump-planning.json` tests an explicit takeoff near `(-10060,-8220)` across the gap. The explicit jump subsequently passed in the live run, followed by the moving-beam corridor. At tick 29020 the player reached the final pendulums with 80 health and 121 coins. Repeated jumping then caused three 30-damage blade contacts and ordinary death; the trace retains all attempts. No product defect is inferred from these contacts. The next normal retry restored the genuine checkpoint and health, preserved the 121 coins, and consumed one life (2 to 1). Offline original-triangle planning in `level03-pendulum-planning.json` identifies an outer left route with no blade contacts at eight sampled animation phases; live completion, exit, and save/reload remain unverified.


## Normal completion and persistence

The final retry used the original upper path's outside edge. After one jump onto the Y300 plateau, walking around the left of all three pendulums preserved 80 health. Two requested waypoints lay beyond the walkable edge; the live wall-constrained positions were retained and inspected rather than overwritten. The player then entered the original exit zone and transitioned to the map at tick 30962. Level 4 was selected, exactly four main stages were unlocked, and the campaign held 121 coins, no gloves and one life. This represents 28 of Level 3's 70 coins, not a collectible-complete run.

`evidence/browser/earned-level03-completion-summary.json` records the exact Bf7Azv-y bundle and outcome. `earned-level03-course5.json` contains 6,603 observations, 1,332 input actions and 327 UI/route commands, with zero JavaScript, HTTP or UI command errors. The journal includes three normal checkpoint rewinds: the conveyor lava death, final-pit fall and pendulum death. Earlier failed builds and attempts remain separate evidence. The final-scene unsupported-command list was empty; the current harness does not retrospectively prove that every earlier scene had an empty list.

The normal map menu saved Slot 3, then the browser closed. `tools/verify_earned_level03.mjs` reopened the actual earned profile and verified both Continue and ordinary Load Slot 3 against the same Level 4 map, without writing storage or synthesizing saves. Both passed with zero JavaScript or HTTP errors. Native-format current save SHA-256 is `8153d21ab609e9c799805207517d29c72c1c51980020535531feba7ddeccf96d`; its Level 3 record contains 28 collected coins. Exact earned storage is retained in `earned-level03-completed-storage.json`, and reopen results in `earned-level03-reload.json` with Continue/named-slot screenshots. This validates normal progression through the first three main stages, with pauses and route learning; it does not establish the remaining campaign, bonuses or full native visual parity.

After this browser run, `python3 tools/reference_runtime.py verify` again reported all 21 recorded original source files unchanged. No Wine launch was needed for the final route.
