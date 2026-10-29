# KAO the Kangaroo browser port

Authority: `kao-port-prompt.txt`, authorized by the user on 2026-10-22. Updated 2026-10-29. The supplied Windows disc edition is the reference. The latest interface request uses game/browser-port branding, starts the intro automatically, removes the visible asset-inspection action, and launches unlocked map levels directly when clicked. Original-code comparison continues; full-campaign validation remains stopped. Earlier campaign-resume instructions below are historical.

## Current state

**Latest (2026-10-29): touch skipping (PD100).** The latest build is `index-DeBn_U0R.js`. On touch screens a single press skips the logos, the intro or the outro, and no Skip button is shown. Verified on the Fairphone 5.

**2026-10-29: portrait main menu (PD099).** That build was `index-TNmNvgys.js`. In portrait the menu keeps its 4:3 vertical framing and crops the sides, so the edge of the menu water no longer shows. Verified on the Fairphone 5.

**2026-10-29: first physical-phone check (PD098).** That build was `index-yt-JXwaw.js`.
- **Device.** A Fairphone 5 (Chrome 156, Adreno 643) over USB.
- **Finding.** Keyed sprites (coins) drew as black squares, because the GPU ignored discards inside uniform branches. The shader is restructured and the fix is verified on the phone.
- **Touch layout.** The 180° touch button moved to the right-hand row.
- **Evidence.** `evidence/browser/coins-adreno-20261029/`.

**2026-10-29: camera-relative controls (PD097).** That build was `index-rQ5M1qAP.js` (PD001–PD097).
- **What changed.** At the user's request the original hidden `CameraRelativeControll` mode is the default for keyboard, controller and touch, as an intentional improvement. Options → Movement controls offers the original PC tank controls.
- **Verification.** The adapter `0046ba60` matches 2,149 original calls. Four Chromium cases cover the keyboard, the Tank option, a virtual controller and touch. The original-parity browser suites run in tank mode.
- **Details.** PD097 in the register.

**2026-10-29: per-tick CPU cost (PD092–PD096).** That build was `index-CTFn3oTV.js`, which adds PD092–PD096 to PD001–PD091 and the touch controls.
- **Problem.** On slow CPUs every frame runs many 8 ms ticks, so per-tick work dominates.
- **What changed.** Five changes reduce it without changing any result:
  - collider poses are computed only when a collision query needs them;
  - proxy display poses are computed once per presented frame;
  - query bounds are copied directly instead of with `structuredClone`;
  - object-state mesh lists are cached;
  - the per-tick matrix refresh covers only the proxy meshes.
- **Measured** (Android emulator, CPU throttling, previous build `Dj0k12ET` interleaved):
  - at 4×, 30–34 fps standing and 23–27 fps running (previously 12–16 and 11–14), at full game speed;
  - at 6×, 14–15 fps at 0.99× game speed (previously 8 fps at about 0.65×).
- **Equivalence.** Idle level.01 traces compared by tick show identical player, actor, camera and vehicle state. Details are in `evidence/browser/perf-tick-20261029/` and under PD092–PD096 in the register.

**2026-10-28: touch controls and Android performance.** That build was
`index-Dj0k12ET.js` (PD001–PD091 plus touch controls).
- **Touch controls (user request).** Detected touch devices fill the screen with the game. The overlay has a movement stick using the Spookkasteel graphic: digital tank directions in eight sectors, aiming the camera while Look is held. It also has Punch/Tail/Glove/Jump, Step, Look, Camera, Flag and 180° buttons. Tested only with Chromium phone emulation (`evidence/browser/touch-controls-*`).
- **Android Chrome performance (PD087–PD091).** In the Android emulator with CPU throttling, level.01 had been CPU-bound. At 3× throttling and slower it paused itself repeatedly through a catch-up spiral.
  - **Fixes.** A 10-tick catch-up cap (browser adaptation); deferred and reused proxy-collider rebuilds; no per-draw program lookups for suppressed model-draw controls; a 1280×720 Auto budget on touch devices (browser adaptation); WebGL context recovery.
  - **Result.** At 2× throttling, 54–59 fps (previously 20–27); at 4×, real-time or close to it with no pauses.
  - **Gaps.** No physical phone has been tested; its GPU cost is unknown.
  - **Evidence.** `evidence/browser/android-perf-20261028/`.
- **Checks.** 1,582 Node tests, ten PD077–PD086 Chromium cases, three touch cases and five platform cases pass. Two stale browser cases (phone portrait, world-map audio) were updated.
- **Archive.** `evidence/browser/build-Dj0k12ET/`.
- **PD084 follow-up.** Native level.25 Look frames (Wine run j) now match the port at identical camera states: colour-1 background regions overlap at IoU 0.96–0.98. Colour 2 is never visible in level.25, so that half still rests on emulation. No product change.
- **Open.** The campaign stays stopped. Physical devices, Safari, Windows/macOS and controllers are untested.

The PD077–PD085 fourth pass is complete (2026-10-28). Its build was
`index-CxQVqZPW.js`. It checks the remaining open items against the original through
the Wine reference and Unicorn:
- **Corrected:** Restore Keys on the map, the countdown edge cases, strict depth, and the original image resize for the splash, loading screens and map.
- **Confirmed or traced:** the fuse sound, renderer entry 42, the background split rule and the push.
- **Not reproduced:** the hardware Z-bias, a rendering defect.

PD086 then corrected the boss2 chase start: enemies are grounded before the reset pass, as
`00408570` does, and boss2's opening matches the original track exactly. Its build was
`index-DLTvJT6x.js`; the full suite and ten Chromium cases passed.

The PD061–PD076 third pass was completed earlier (2026-10-28) in build
`index-VqKDi08k.js`. It covers save, options, pushables, hurt, attacks, water, the ride
timer, particles, the anvil sound, camera boxes, the push measurement and the 14
formerly failing tests. 1,117 affected tests and seven Chromium cases pass; open items are
listed at the end of `docs/post-decompilation-changes.md`.

The PD036–PD060 second comparison pass is complete (2026-10-28). Its build was
`index-X19rR9e1.js`. It adds:
- bonus-stage music and music restarts;
- enemy-cylinder push;
- original event-sound ranges, the Boss4 shield hum and the hurt-mode gate;
- vehicle collision flags, archive field resets, native camera trig and ride-tick
  merges;
- object expiry and difficulty handling, hazard deaths and the chase return;
- the original cheat codes with Return-only map entry;
- the death TempSaveBonuses merge, Boss3 fall rounding and the camera owner clip;
- the P pause with its "PAUSE" overlay;
- the sky.type 3/4 two-colour background.

Focused Node checks and six Chromium cases pass. No full campaign, Wine capture or
full suite was run. The inspected, unresolved and not-examined areas are tracked at
the end of `docs/post-decompilation-changes.md`.

PD035 is complete. Its build `index-5kSWNAqO.js` adds one 1.5-second hold
for all remaining Titus/X-Ray/Tate logos; the 3D intro keeps a separate fresh
hold. Thirty-six affected source checks and three Chromium cases pass on their
first runs. The source review found no blocker. Keyboard, emulated touch,
natural autoplay and cancellation are covered; no full campaign, physical
device, map or unrelated suite was run. See the separate change document and
`evidence/browser/PD035-final-validation-20261027.json`.

The preceding PD034 batch retains automatic startup, neutral product branding,
no visible asset-inspection action and direct unlocked-level entry. Its 52
source checks and two scoped Chromium scenarios retain their actual build
identity, including preserved earlier harness failures.

The available original-code corpus is exported and integrity-checked, with
protected-code limitations retained in `docs/full-game-decompilation.md` and
`recovered-source/README.md`. PD001–PD033 remain included, with their original
source/native/runtime scopes unchanged.

The preceding PD030–PD033 batch corrects player reset controls, body/reflection publication,
retained animation inputs for player effects, and hero-shadow inputs and cached
planes. Focused checks and source reviews are retained for each correction;
PD032's saved five-pass output has a separately preserved reporting-wrapper
failure and an unavailable Node exit code. The combined build succeeds. No new
full-suite, browser, Wine or campaign run was performed for this batch. Earlier
runtime observations retain their original build identities.

The supplied vehicle-animation inventory does not select the separate NoGravity
query-control difference. The conditional stale footprint-slot and delayed-event
ordering concerns have no demonstrated ordinary shipped failure within their
recorded scopes. Other reset paths, dormant selectors, protected code and broad
rendering/gameplay/device coverage remain qualified. Whole-game parity remains
unverified; full campaign validation remains stopped.

- **Latest steering,2026-10-26: portal, then decompilation comparison.** The Level1 exit-portal texture/transparency investigation and its source-proven
  two-sided rendering correction are complete on `index-Dz42124S.js`. Four
  focused source checks and six isolated original-asset GPU cases pass. Stop full campaign traversal, preserve
  the recorded course3 pause21319/checkpoint21292 and all saves, and decompile the
  entire supplied original game's executable/modules. Compare the port against
  the recovered code and correct demonstrated differences without milestone
  pauses. The separate prospective and completed change register is
  `docs/post-decompilation-changes.md`. Earlier full-campaign continuation
  instructions below are historical and superseded by this explicit stop.
  The separate campaign browser has closed (retained Target page/context
  closed error);21319 is now historical, not a restorable save. Original-format
  durable progress remains completedLevel10. See
  `evidence/browser/level11-campaign-stop-for-decompilation-20261026.json`.
  The previously observed user Level1/Ct tab is no longer available in the
  app browser inventory. No reload or live-state change was performed. The
  corrected build and isolated original-asset GPU evidence will be retained.


- **Historical startup correction,2026-10-26:** holding E or the bottom-right touch Skip
  button for1.5seconds now skips each logo movie and the complete in-engine
  startup intro. Final build `index-Ct-EOBnV.js` preserves holds across intro
  camera cuts, cancels incomplete holds at focus/loading boundaries, preserves
  normal playback and intro Escape, and leaves the campaign outro unchanged.
  Nine affected lifecycle checks, one pause/resume check and three actual
  Chromium checks pass. The unchanged17-case controller baseline is retained
  without a rerun. See
  `evidence/browser/startup-hold-skip-Ct-EOBnV-20261026-validation.json`.
  The then-paused Cc tick17687 and checkpoint2764 are historical; the later
  campaign stop closed the session at21319. No live resumption is authorized.
  The immutable Ct archive and its185-file source admission remain preserved:
  `evidence/browser/Ct-EOBnV-validation-index.json`. Current preview identity is
  recorded above. Physical touch remains untested.

- **Historical instruction, superseded by the campaign stop:** resume full campaign verification through the final level, fix encountered issues and compare with the original. Finish the remaining observed conveyor one-shot audio discrepancy before starting the latest build. No live old campaign process remains after the environment restart; the preserved23783 observations are historical, not a restorable native save. The genuine durable starting boundary remains completed Level10, Current/Slot1 SHA256 `27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`,544coins/0reserve lives, opening Level11. Preserve the old profile and evidence; use a verified copy of its saved profile for the resumed run.

- **Follow-up audio request:** compare menu sound levels and music/effects in four random normal levels and two different bosses. Recorded selection: Levels17,18,29,28 and Bosses2,3. Isolated original32/browser fixtures are authorized; the earned campaign remains stopped. Music-slider, ambient-zone start, character/scenery range/center/order and overlapping one-shot corrections are validated with focused native/source and actual-recording checks in `docs/audio-parity-sample.md`. This bounded audio task is complete; the later instruction stops full campaign verification.
- **Historical user stop (2026-10-25, superseded by resume on2026-10-26):** stop checking the full campaign and preserve the current state; finish current work and all subagents, fix encountered issues, compare against the original Windows game, and complete the original prompt's remaining verification without routine milestone stops or checking whether every level can be completed. No further campaign traversal is authorized by this task.

- **Latest user priority: checkpoint texture/animation and other broken textures.** Fixed the missing original shared flag texture and made two Windows accessory texture aliases explicit. Static integrity audit and focused original animation/WebGL/gameplay checks pass on D7-wt8RR; see `docs/texture-integrity.md`. No further broken mappings or conversions were found; whole-game visual parity remains open. New isolated verification uses its stated latest build; the older campaign browser has since closed, with profiles and observations preserved.

- **Previous user priority: intro → menu → loading.** Titus, source-sized main/difficulty labels, correct default selection, full original loading artwork and continuous intro music are restored. Focused native32/browser checks are recorded in `docs/startup-menu-loading.md`. That stage restored original options/controls/save/load/pause tables and page transitions, originally unskippable AVIs, preloaded film shots and first-shot configuration inheritance. BHP2tYz4 passed complete intro and integrated submenu browser checks. Newer builds add original pause presentation, focus-loss/cancellation handling, native cut bootstrap and readable portrait controls. The delayed-film-focus regression passes; DJv4uqi0 corrects continuous sky time and V-axis scrolling with a bounded native shot4 comparison. Matched native/browser intro captures closely align geometry/actors and continuous audio, with residual filtering/timing differences documented. Final of-cUQJ6 passes the integrated submenu check, including portrait controls, pause inventory, full map save/load background and ordinary named saving. Native32 settled submenu comparisons are retained with their limitations. The front-end checkpoint is retained. The current user-scoped stop and preservation instructions below supersede earlier continuation notes.

- The reference uses original version 1.18.6, Wine 11.15 and D7VK XP 0.1 in the writable workspace clone. The launcher and live globals select **640×480×32**. The original 4:3 view is separate from the wrapper's 2560×1440 override. All 21 protected original installation/prefix/save digests remain unchanged. Use the bounded host-display Wine desktop; failed Xvfb presentation is diagnostic only.
- Prepared assets cover 2,979 PAK payloads, 65 scenes, 303 models, 1,279 source images, 363 audio sources and two videos. The browser runtime uses relative URLs and does not require Wine, the disc or Linux source paths. The last linked-asset validation covered 1,503 URLs with zero errors and 17 recorded warnings.
- Source-linked systems include the measured 125 Hz simulation, 31.25 Hz ordinary animation, 15.625 Hz film animation, player/collision/camera, ordinary AI, five bosses, six vehicle profiles, checkpoints/saves, particle producers and all 80 shipped script verbs. The corpus audit resolves 7,959 commands and 479 typed references. Implementation and fixture coverage do not establish complete gameplay or presentation parity.
- Keyboard, gamepad/touch actions, original startup/menu/map/save/credits flows, portrait/widescreen, resolution/render scale and persistent settings are implemented. Actual Linux Chromium and Firefox checks exist. Physical controllers/mobile devices, Safari, Windows/macOS and physical high-refresh displays remain untested. WebGL stays full color; Web Audio uses the device rate without a 22,050 Hz cap.
- **Audio correction baseline: CcNev4b6**, including music-slider/ambient/range/center/order/one-shot fixes from the completed bounded audio task. Menu12 isolated level checks pass; final Level28 voice counts4/6 and sound centers match the original. Actual recordings retain CUE/B9/Cc build identities and mixture limits. Full source/runtime archive: `evidence/browser/CcNev4b6-validation-index.json`. The later Ct-EOBnV stage added the requested complete startup hold control. The latest combined build is identified above; the Cc earned session is closed. Earlier xk pause/carry and non-campaign checks remain recorded at their original builds. The old D7 and Cc live processes are gone; no Level11 resumption is underway.

## Earned campaign and ownership

**Historical closed run:** `earned-level11-course3-latest`, exactCcNev4b6 previously served from its immutable archive on127.0.0.1:4179 with inspector9229. It closed at21319 with checkpoint21292; the following entry describes earlier observations, not current live state. It uses the separately verified course3 profile copy. Ordinary Continue verified the genuine Level10 save; Level11 entered at544coins/0lives/1checkpoint and paused at319. The first route passed564; a natural penguin hit reduced health to80. Ordinary recovery collected549coins and1life, then placed checkpoint2764 and paused2795. Both failed route observations remain retained. Root alone owns runtime inputs; later receipts/status supersede these ticks. No old live snapshot was restored.

The fresh Normal campaign has completed Levels1–6, Boss1, Level08, Level09 and Level10 with ordinary controls and preserved natural failures/retries. Clean-restart Continue/named-slot checks pass at those durable boundaries. Detailed histories and hashes remain in each `docs/levelXX-playthrough.md`, `docs/boss01-playthrough.md` and their completion reports.

Latest durable save: Level10 completed at19526, unlocking Level11 with544coins and0reserve lives. Current/Slot1 are identical1296-byte saves, SHA256 `27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`. Clean-restart Continue and LoadSlot1 pass on exactCRP with zero browser/network errors. All100Level10 coins/10items/mask1023 are committed. Prior Slot1 was exported before ordinary reuse; Slot9 and the Level09 all60bonus boundary remain unchanged. See `docs/level10-completion.md`.

- **Historical stopped ownership (process no longer running on2026-10-26):** root alone owns `earned-level11-course2-latest`, exact D7-wt8RR on 127.0.0.1:4179, inspector 9229. Actual pause **23783** is pal8, position [10153.497070,-413.001404,-1991.534180], health100/coins589/reserve lives0, grounded owner336050, checkpoint20020, no fall/death state. All keys are released and no command is active. The last corrected chain passes and retained route failures are in `docs/level11-playthrough.md`. Course2 completed Bonus11 with11/100bonus coins and normal return. Current/Slot1 remain the completed Level10 boundary. The old profile and recorded state remain preserved; no internal snapshot is injected to recreate uncommitted progress. The observation, screenshot, state/planning/context, route receipts, raw storage and all ten native saves are copied with19 verified hashes in `evidence/browser/level11-user-stop23783/manifest.json`. These snapshots preserve evidence; they do not turn live Level11 progress into a durable original-format save.
- **Historical Level11 CRP course1:** closed cleanly atpaused4226,80health/549coins/1reserve life/0carried checkpoints, placed checkpoint2228, no death/fall and one natural20-point hit. Those in-level gains were not durably committed. A subsequent ice route was rejected by the detached model for damage; no further actual input was sent. The closed profile and all observations are retained, but course2 starts from the genuine completed Level10 boundary.
- **Historical course1:** the genuine BJ run reached Bonus09 paused5037 with19/60 bonus coins,25health/385coins/1life andfall0. Its earlier retry, losses, glove kill, health pickup, freeze climb and melee victories remain recorded. No bonus return or parent completion was observed, so those pickups and checkpoint2072 are not durable progress and cannot be restored as an earned continuation.
- **Bonus09:** all60 coins and original return are now durably committed by Level09 completion. Historical synthetic and failed-route evidence remains separate. Other bonus/optional content is outstanding.
- **Historical Level10 preparation:** the source model now passes the rock/tree corridor and collects the raised third ten-coin item, ending4853 with30coins/100health, grounded on the board. Earlier sign, pickup-waypoint, late-steering and missed-waypoint failures remain retained. Routes change only external inputs, with original physics unchanged. That historical C4 preparation was later superseded by actual CRP course completion; it remains separate evidence.

Full campaign traversal is stopped under the latest instruction. Preserve old profiles, saves and evidence; never manufacture live checkpoint progress. Further isolated checks must have a stated comparison purpose and remain separate from earned progression.

## Latest corrections and focused evidence

CRP restores original enemy patrol reset grace2, quarter-zero query admission, blocked-facing preservation and float query coordinates. Eight affected checks pass, including 44 native query cases, 12 sequence calls, reset/subtick cases and the existing 2,048-patrol fixture. Actual production idle146 matches the source model; explicitly phase-aligned native145 retains a 0.000055-unit XYZ and 0.000214-degree yaw residual. Those small residuals do not justify an invented arithmetic correction. See `docs/enemy-patrol-admission-port.md`.

Earlier DZO restores the missing original boss-head HUD; C4 restores the glove-defeat contact prefix. Earlier archived corrections cover push/impact sounds, falling camera/voice, named no-jump zones, exact player trig, floor boarding, turnaround, vehicle controls, original render ordering/shadows/reflections/effects and source-proved defect corrections. Their exact scopes, failures and passing checks remain in `docs/validation.md` and the per-build indexes; old broad runs are historical evidence, not tests to repeat after every edit.

The complete native32 Boss1 reference now passes hits1025/2758/4395, celebration4591 and map4870 at100 health. Its 60-second owned-window/game-only recording, observations and exact restoration are preserved in `boss01-full32-20261024-a-manifest.json`. It starts from a browser-earned Level6 fixture; native-earned Levels1–6 are not claimed.

One isolated current CRP full-fight capture passes hits981/2666/4401, celebration4597 and map4878 at100 health. Its 2,290 PNGs and device-rate stereo audio visibly show the restored 3→2→1→0 head counter. The resulting 1,244-byte save exactly equals the native result and earlier earned browser Boss1 save (`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`). Different input/camera trajectories prevent matched-input pixel/audio claims. See `docs/native-boss01-complete32.md` and `docs/boss01-complete-browser-native-av.md`.

## Verification policy

**Run only checks relevant to the changed behavior or newly uncovered gap. Do not rerun every test, every scene or the full browser matrix at each step.** Reuse retained evidence when the implementation is unchanged. A new route candidate is bounded source planning, not a reason to rebuild or repeat a test suite. Broaden checks only for a concrete failure, new affected path or unresolved risk.

Keep source/emulation checks, modeled timing, actual browser integration, earned campaign, native audiovisual comparisons and real-device validation separate. Direct scene inspection, injected save fixtures and successful builds never replace earned progression. Preserve unsuccessful attempts and distinguish controller/tool failures from established product defects.

## Optional-content backlog for complete verification

The durable Boss1-save audit records Level1–6 deficits of 50,17,42,41,76 and48 coins (274 total), with zero committed bonus coins there. Level08 adds a 41-coin deficit against its120 requirement, for a seven-stage shortfall of315. These are EXTRA-unlock requirements, not gates on the next normal stage. Even with sufficient bonus collection, at least75 fixed main-route coins remain across Levels1/4/5/6 in that planning budget.

Level09 now has119committed main+bonus coins against90 required, so it adds no shortfall. The fresh durable audit includes100for newly unlocked Level10, making415across currently unlocked entries at the Level09 boundary; the earlier completed-stage deficit remains315. Level10 now commits100/100, adding no deficit; newly unlocked Level11 requires110, so the latest unlocked shortfall is425 and all-stage shortfall2075. These deficits are an unverified optional-content backlog, not an active traversal instruction. Any future authorized EXTRA verification must use legitimate revisits. Refresh `tools/audit_earned_coin_backlog.mjs` only after new durable saves; exclude live uncommitted pickups. See `docs/optional-coin-collection-preparation.md` and retained audit reports.

## Historical completed bounded verification

The non-campaign work is complete within the recorded evidence boundaries in `docs/verification-without-campaign.md` and the focused UI ledger. Native carry integration, isolated settings/save restart and visible-failure flows, virtual-pad original-menu navigation, measured pause/audio behavior, repeated-load/resource/performance, standalone runtime, preparation reproducibility and available Linux browser checks are recorded. Unchanged rendering/input checks were reused; only affected timing was refreshed. Unavailable physical devices/OSes remain explicitly unverified. All work within that earlier bounded scope was integrated; the current comparison status is recorded above.

`docs/feature-parity.md` is the content/feature inventory; `docs/validation.md` is the scoped evidence ledger; `docs/reference-environment.md` records launch/preservation; `docs/intentional-differences.md` separates requested adaptations and demonstrated original-defect corrections. Whole-game reachability, optional-content completion, exact native pixel/audio identity and broad physical-device certification remain unverified and must not be relabeled as passed by bounded fixtures.

## Historical user-scoped closure, superseded by2026-10-26 resume

Full campaign checking stays stopped. That historical read-only check confirmed
the then-live23783 gameplay/lifecycle/dispatch state and all ten saves unchanged,
with no held keys or active command. Historical stop19492 and the subsequent
resumed route retain their records; `docs/level11-work-stop.md` is historical.
The source/runtime/evidence archive closed that earlier task scope without
claiming full-game completion. The original-format durable save remains the
Level10 completion boundary. The Level11 browser subsequently closed; its
checkpoint is historical evidence, not a newly created durable save or a
currently live browser state.
