## Boss4 button, shield and electric attack (bounded clone fixture)

`evidence/reference/boss4-observations.json` summarizes962 idle and450 button observations from the original EXE, with native memory read-only. A temporary Normal campaign fixture selects index23; it is not played campaign progression. The640×480 window remained contained. After capture the owned Wine server was closed, the clone current save restored to its original hash, and all21 protected source digests verified unchanged.

The idle trace shows charge rising to2700, then mode1 ray creation. First observed ray ages1–7 at ticks2539,2543,2548,2552,2556,2560,2564 pair exactly with health19,18,17,16,15,14,13. A separate contact kills the player at2568. The ray later clears and natural retry resets tick0 with charge162. Initialization sets160; two entry updates account for this observed offset.

The button trace uses only arrows to approach nativeXZ(-20.42245,53.9951). First observed tick987 enters state0x22 with charge957.75659, drainStep1.74782598 and both button/zone latches cleared. First1445 charge reaches0 with239 vulnerable ticks; first1687 the boss recovers to state2/charge164. The player stayed on the button; no successful punch was attempted.

`00477270` performs one electricity update when its accumulated elapsed count reaches4, then masks the remainder with3. It does not replay extra batches. At the reference30FPS cap this produces occasional5-tick group-age intervals; `0047dcc0` still drains exactly1 health per observed group-age increment. The browser's every-four-logical-ticks schedule intentionally removes that render-batch dependency. Snapshot fields are not atomic as a group, and event times mean first observed rather than exact trigger ticks.

`boss4-initial-250.png` captures the original initial arena between ticks251 and293 with health100. It is useful for camera/composition review but does not assert exact scene-pose or pixel equality. Full boss4 combat/victory remains untested.

# Native runtime observations

Recorded 2026-10-22 from the exact original-disc executable under the verified Wine/D7VK environment described in [reference-environment.md](reference-environment.md). All gameplay occurred in `.local/reference/prefix`; original sources and saves remained untouched. Paths below are relative to `evidence/reference/` unless otherwise stated.

## Method and scope

`tools/measure_reference_input.py` sends a bounded XTest key hold and samples original process memory read-only. It retains the last observed state of each native simulation tick. `tools/measure_reference_respawn.py` records pause → map → level re-entry and retains intra-tick field changes during loading. Neither tool writes memory, pauses the process, installs hooks, or patches code. They verify the PID belongs to this workspace's cloned executable before input.

Input delivery is asynchronous, and individual fields are not read atomically as a group. Use actual animation transitions and the native tick counter when aligning traces. Initial jump/movement tests had an untraced game but a shared Wine server still under filesystem tracing; camera/pickup/look/re-entry tests were fully untraced. The original timer API's protected import remains unresolved (`timer-runtime-resolution.json`), but its native counter and conversion routines independently establish the cadence.

Linear fits over five two-second recordings give 124.99385–125.01249 native ticks/second. Animation frames usually advance every four native ticks. No browser-to-native wall-clock equivalence or full campaign validation is claimed by this report.

## Startup and menus

| State | Observation | Evidence |
|---|---|---|
| Startup | Titus static logo, X-Ray AVI, Tate AVI, original 3D intro, main menu | `iso-startup-01.png` through `iso-startup-08.png`; native `0x44c1e0` |
| Fresh menu | New Game initially selected; Continue and Load Game dark; Up cannot select Continue | `fresh-after-escape.png`, `fresh-menu-up.png` |
| Difficulty | Easy / Normal / Hard; Normal default | `new-game-menu.png` |
| New Normal game | Starts level 1 directly; health100, lives3, gloves1, coins0, carried checkpoints1 | `new-game-normal.png`, `new-game-state.json` |
| Pause | Continue / Back to Map / Options / Main Menu | `first-level-pause.png` |
| Map | 31 region records (30 regular stages plus EXTRA); first available, remaining grey in fresh game | `first-worldmap.png`, native map region table |
| Map Escape | Continue / Load Game (disabled) / Save Game / Options / Main Menu; selection skips disabled Load Game | `map-escape.png` |
| Options | Customize / Restore Keys / Music Volume / Sound Volume / Brightness / Menu | `menu-options-actual.png` |
| Bindings | 14 actions including two attacks, Throw Glove, Drop Checkpoint, Look and Close Camera | `menu-bindings.png` |

The repeat-launch test still played the AVIs and intro. Escape during the 3D intro reaches the menu. Exact AVI skip behavior and audiovisual timing remain open. `intro-audio.wav` is a non-silent PipeWire monitor capture; it is not an audiovisual synchronization measurement.

The default bindings are Up/Down movement, Left/Right turning, Left Shift turn180, Enter drop checkpoint, Numpad0 Look, Left Control first attack, Left Alt second attack, Right Shift throw glove, Z/X step left/right, Space jump, Home Close Camera.

## Movement evidence

Coordinates here use native x,y,z, with y vertical. The browser scene conversion is x,y,−z.

| Capture | Bounded measured result |
|---|---|
| `jump-tap-4.json` | Native idle baseline y77.5133133; 4-tick key hold; maximum y115.8561249 (rise38.3428116); jump animation begins tick9768, apex9780, ground by9804 |
| `jump-held-50.json` | 50-tick hold; maximum y234.4882660 (rise156.9749527), apex12052; baseline same as tap |
| `forward-100.json` | Settled run horizontal speed approximately208.2048 native units/sec; movement comes from animation root motion, not a guessed extra velocity |
| `backward-60.json` | Settled backward sample approximately89.387987 native units/sec; animation10 |
| `turn-right-50.json` | Fixed position; steady196 yaw units/tick; several residual turn increments after key release |
| `strafe-left-60-steady.json` | Valid settled idle start; target animation12; blend completes near+32; root motion varies by source frame |

`strafe-left-60.json` is an earlier unsuitable comparison: it started during level spawn animation recovery and must not be treated as steady strafe evidence. `native-measurements.json` indexes the initial measurement series. The binary/controller work compares the jump trajectories separately; see its dedicated parity results for the resulting numerical error rather than inferring parity from this table.

## Camera evidence

Settled level-1 spawn, also initialized before the first simulation tick on world-map re-entry:

- Player: `(-3024.3666992,77.5133133,-6370.2309570)`, yaw33051.
- Final camera: `(-3029.7531738,327.5129395,-6565.1508789)`.
- Camera angles (unsigned16): pitch59782, yaw65229, roll0.
- Target: `(-3024.3666992,87.5133133,-6370.2309570)`.
- Configured follow1, distance180, target offset10, origin height250.

`camera-spawn.json` / `.png` establish the settled pose. `spawn-first-ticks.json` retains raw re-entry samples; `spawn-camera-initial.json` extracts stable rows for ticks0–39. Camera position and angles remain identical at ticks0,1,4,8 and through250. This is a map re-entry, not a fresh New Game initialization test. Player animation0 starts frame0, frame1 at tick4 and frame2 at tick8; it reaches idle2 by tick125. `forward-camera-100.json` records camera following during movement.

Home is **held Close Camera**, not a tap-to-center action. `close-camera-home.json` records interpolation toward a closer, lower view during a100-tick hold and return after release. In that case baseline camera y343.841705 moved to220.814941 by held tick100; player y93.842056 stayed fixed. Configuration values remained distance180/origin250 while the actual camera changed.

Numpad0 is **held first-person Look**. In `look-kp0.json`, the camera interpolates to exactly `(player.x,player.y+80,player.z)` with pitch0. Holding it alone leaves player position/yaw unchanged; releasing returns to follow view. `look-kp0-right.json` shows Right then turns both player yaw and viewing yaw at128 angle units/tick after entry, while position remains fixed. `look-kp0-up.json` shows Up changes pitch at128 angle units/tick with no translation or player yaw change. Arrow response begins after the transition/entry state permits it; these traces do not establish one universal fixed delay.

Vertical Look controls are inverted: Numpad0+Up decreases pitch and visually looks down toward the ground, clamping at unsigned57344 (signed−8192, −45°). Numpad0+Down increases pitch and visually looks up toward the sky, clamping at8192 (+45°). `look-up-limit.json` / `.png` and `look-down-limit.json` / `.png` show the per-tick values and visible results. The player body disappears in first person; the normal HUD remains visible.

Native camera routine `0x4262b0` uses half the usual pitch angle argument, `atan2(cameraY-targetY,2*horizontalDistance)`. Camera position evidence must not be rendered with an ordinary look-at transform without accounting for this source behavior. Camera collision across other terrain remains open.

## Coin and checkpoint

`coin-pickup-strafe-40.json` records coins0→1 at native tick31220, player `(-3047.2541504,93.8420563,-5787.0400391)`. The first coin's decoded position differs by29.73584 in x,49.99794 in y and8.18018 in z. This agrees with the source's ordinary ±30 x/z pickup box and100-unit vertical reach. Health100, lives3, gloves1 and carried checkpoints1 stayed unchanged. `coin-pickup-hud.png` shows the updated counter.

`checkpoint-drop-12.json` records Enter at tick34942, then carried checkpoints1→0 and active checkpoint0→1 at34948. The placed checkpoint position is `(-3048.2929688,213.8420563,-5787.0117188)`, exactly player y+120. Coin count remains1. `checkpoint-drop-hud.png` shows the flag and zero carried count.

Returning to map and re-entering level1 reset the level's collected coin count to0 and carried checkpoints to1; the player restarted at spawn and placed checkpoint active returned0 (`spawn-first-ticks.json`). This is map re-entry behavior and does not establish death/respawn rules.

Health items at full health, 50-coin life awards, damage/death/checkpoint restoration, bosses and campaign completion remain untested in native runtime. Static findings about these systems belong in source-analysis reports with that scope made explicit.

## Bounded desktop, saves and enemy records

After the user closed the earlier full-screen reference, later explicit authorization allowed further comparison in a bounded Wine desktop. `bounded-window-containment.json` records the actual 640×480 desktop at (400,100) within the 2560×1440 host desktop. Wine resized the requested1280×960 desktop to the game's640×480 mode; the game did not take over the host screen. The original D7VK resolution override and all source files stayed unchanged.

Isolated Xvfb attempts were unsuccessful: the AMD presentation path reported `VK_ERROR_SURFACE_LOST_KHR`; a software-device attempt also exited during startup. Logs and launch records are retained as failures, not validation. The working host Wine desktop used the original AMD/D7VK renderer. It exposed an original busy-wait problem when a menu action paused the native timer while `0x44b2b1` still waited for the timer to exceed the current simulation tick. Read-only debugger snapshots showed this exact loop at tick2211. The process was detached and then closed; no binary or process-memory writes were made. Runtime `DXVK_CONFIG='dxvk.maxFrameRate = 60'` and later30 capped presentation for subsequent bounded UI/state samples. These captures do not establish uncapped performance parity or prove the pause race is universally avoided.

`bounded-capped-save-empty.png` shows the native Save Game screen: nine centered `EMPTY SLOT` rows, heading `SAVE GAME`, footer `MENU`, with no visible slot numbers. Saving the first empty slot created clone-only `kao1.sav` and returned directly to the bare world map (`bounded-capped-save-first.png`). The named save was byte-identical to current. `campaign-save-byte-comparison.json` confirms the browser codec's fresh Normal campaign and round-trip output are byte-identical to the supplied1168-byte native current save; a fresh native New Game also reproduced those bytes. Save-load integration in the browser has independent tests; this byte comparison is not a full campaign-playthrough claim.

The map's bottom counters are `*3`, `*1`, `*0`, using native format string `*%i` at0x4cf118. Selected-stage counters are `0/0`, `0/0`, `0/100`, using `%i/%i` at0x4e00c8. `bounded-capped-map.png` is an exact640×480 capture. Map music changes to track101 on Back to Map and completion; `0x449b50` and `0x44aad0` call the stream replacement routines, matching `waves.win/stracks/101.adp`.

`bounded-final-save-populated.png` shows the occupied row as `KAO1.SAV`; the other eight remain `EMPTY SLOT`. Selecting it overwrote the clone file immediately and returned to the bare map (`bounded-final-overwrite.png`), without an overwrite confirmation. This corrects an earlier interpretation of command29 as a general confirmation path; Windows command12 directly saves when the pending-save global is negative. Projection captures now also establish level1 defaults Fx320/Fy300/Cx320/Cy240 and configFov0, while the menu's explicit45° setting produces Fx=Fy772.54833984375 (horizontal FOV45°, not vertical45°).

`tools/measure_reference_enemies.py` reads all active records from0x513c40, stride0x2e0, without sending input or modifying memory. `enemies-level1-bounded.json` contains128 observed samples of all16 first-level enemies plus player/RNG state. Simulation ticks can be skipped between observations because the30/60FPS presentation caps batch several125Hz logic ticks. The tool retains the last sampled state per observed tick rather than inventing intermediate records. The complete follow-up adds pending animation fields, bobbing scale and culling configuration. Enemy replay conclusions belong to the binary agent's parity evidence.
# Bounded first-boss/anvil capture

The follow-up original executable ran in a verified640×480 Wine desktop at(400,100), with a30FPS presentation cap and unchanged original D7VK/assets. A synthetic **clone-only** native save selected/unlocked campaign index6 (`boss.01`), Normal difficulty and3 lives. This is an entry fixture, not evidence that prior stages were completed. The backed-up clone current save was restored afterward; all21 tracked original files still match and no owned Wine processes remain.

`evidence/reference/boss1-idle.json` captures128 observations of the two native actors. `boss1-anvil-approach.json` captures normal drop/ground-impact cycles and boss contact. `boss1-targeted-anvil.json` captures three anvil/player collisions, each taking25health, and their bounce fields. The original boss walks a ring beyond its300-unit alternative chase range, so remaining directly under the anvil does not lure it.

`boss1-lure-anvil.json` and `boss1-lure-input.json` capture777 enemy-state observations and logged XTest steering during a24-second attempt. The test driver approaches the boss, retreats toward the anvil and dodges late; it presses Control only after observing native state`0x41`. At the first observed tick1749, the anvil has made the boss vulnerable (`state65`, anvil-hit lock1). At the first observed tick1815, a punch has raised the native hit counter from0 to1, out of3 required. By observed tick2186 the boss has returned to walking and the hit lock clears. Later player death/retry resets the boss hit counter. This establishes a bounded vulnerability/punch sequence, **not** a complete boss fight or campaign.

The sampler reads process memory without writes or a debugger. Enemy records are read in one block; player/timer/shared fields are read separately. At30FPS, several8ms logic ticks occur per presentation frame. Event timestamps above mean *first observed*, not proven exact single-tick transition times. `boss1-observations.json` records scope, observations and trace hashes. `tools/control_reference_target.py` is a bounded external keyboard test driver, not a game-state mutation or port implementation. The original game also naturally exhausted the first fixture's lives, deleted its clone `current.sav` and disabled Continue; that observation is recorded separately in`boss1-gameover-observation.json`.

