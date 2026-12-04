# Feature and content parity inventory

Status date: 2026-10-29. Asset extraction and visual loading are not playable-content verification. This file deliberately lists outstanding original systems. A fresh-game campaign-to-ending run has **not** passed.

The latest user instruction stops full campaign validation and continues
comparison against the exported original code. Post-decompilation corrections
and their exact verification boundaries are maintained separately in
[post-decompilation-changes.md](post-decompilation-changes.md). Its current
register supersedes older implementation-gap wording where it explicitly closes
that gap; historical campaign observations below retain their original build
identities and are not silently transferred to the latest source.

## Source content

| Map | Kind | Native enemy placements | Source event verbs | Implementation / verification |
|---|---|---:|---:|---|
| bonus.01 | bonus | 0 | 1 | Fresh Normal Level1 trusted zone entry on BieDL2jE and1271 subsequent live ticks pass; bonus route/completion and native visual parity unverified |
| bonus.02 | bonus | 0 | 2 | Assets parsed; gameplay/visual parity unverified |
| bonus.03 | bonus | 0 | 2 | Assets parsed; gameplay/visual parity unverified |
| bonus.04 | bonus | 3 | 10 | Assets parsed; gameplay/visual parity unverified |
| bonus.05 | bonus | 22 | 2 | Assets parsed; gameplay/visual parity unverified |
| bonus.06 | bonus | 2 | 5 | Assets parsed; gameplay/visual parity unverified |
| bonus.08 | bonus | 1 | 7 | Earned frozen0u ordinary portal entry, ice route and timed parent return pass; six of60coins collected before genuine Level08 exit. Full bonus collection and native audiovisual parity remain |
| bonus.09 | bonus | 0 | 8 | Earned CRP course2 collected60/60 without bonus damage/fall/retry and returned normally. Level09 completion committed all60; Current/Slot9 and clean-restart Continue/Load pass. Native audiovisual parity remains; see bonus09-full-collection.md and level09-completion.md |
| bonus.11 | bonus | 2 | 3 | Earned latest-D7 full snowboard route and normal parent return pass,11/100coins,health100 throughout,no falls/deaths. Level11 checkpoint2472 restored; bonus coins remain live until parent completion. Full collection and native course audiovisual comparison remain |
| bonus.12 | bonus | 0 | 5 | Assets parsed; gameplay/visual parity unverified |
| bonus.14 | bonus | 0 | 13 | Assets parsed; gameplay/visual parity unverified |
| bonus.16 | bonus | 0 | 3 | Assets parsed; gameplay/visual parity unverified |
| bonus.17 | bonus | 0 | 8 | Assets parsed; gameplay/visual parity unverified |
| bonus.18 | bonus | 1 | 1 | Assets parsed; gameplay/visual parity unverified |
| bonus.20 | bonus | 0 | 3 | Assets parsed; gameplay/visual parity unverified |
| bonus.21 | bonus | 0 | 15 | Assets parsed; gameplay/visual parity unverified |
| bonus.23 | bonus | 1 | 7 | Assets parsed; gameplay/visual parity unverified |
| bonus.25 | bonus | 6 | 13 | Assets parsed; gameplay/visual parity unverified |
| bonus.26 | bonus | 0 | 5 | Assets parsed; gameplay/visual parity unverified |
| bonus.28 | bonus | 11 | 4 | Assets parsed; gameplay/visual parity unverified |
| bonus.29 | bonus | 0 | 3 | Assets parsed; gameplay/visual parity unverified |
| boss.01 | boss | 2 | 2 | Native seeded anvil/vulnerability/punch/recovery comparison matches119 observations. Earned Bq65D7IE fight completed through all3 accepted punches and original death/celebration/exit at4654,100health throughout, no deaths. Continue/Slot7 restart checks pass. Native32 full fight now reaches hits1025/2758/4395, celebration4591 and map4870 at100health; native result save matches browser bytes. One currentCRP full-fight AV check also passes with the same save and visibly correct3→2→1→0HUD. Matched-input audiovisual parity remains |
| boss.02 | boss | 4 | 2 | 187 original phase/melee/death cases,66 approach cases and840 actor control steps pass; complete fight and normal-route completion unverified |
| boss.03 | boss | 1 | 1 |632 original ordered-crossing calls and1,254 predicate geometries match after a narrow rounding correction; full fight/trajectory and normal-route completion unverified |
| boss.04 | boss | 1 | 5 | Assets parsed; gameplay/visual parity unverified |
| boss.05 | boss | 18 | 2 | Assets parsed; gameplay/visual parity unverified |
| extra | extra | 6 | 7 | Assets parsed; gameplay/visual parity unverified |
| level.01 | level | 21 | 13 | Fresh Normal route completed with50coins and natural checkpoint retry; Level2 unlocked and persisted after reload/Continue. Older build snapshot recorded. 32-bit native comparison drove the proxy rotation and authored camera corrections; bounded frame/vertex evidence is retained in reference-environment.md. Full pixel parity remains open |
| level.02 | level | 24 | 12 | Earned Normal route completed on Sz0-0Ekm: cave button/bridges,93total coins/3lives, Level3 unlock; Continue and Slot2 reload persist. Optional branches and complete native comparison remain |
| level.03 | level | 15 | 19 | Earned Normal route completed on Bf7Azv-y: glider, plates/button/gates, rolling logs, conveyors and pendulums.121total coins/1life/health80; Level4 unlock and ordinary Continue/Slot3 reload verified. Three checkpoint retries retained. Native32bpp glider obstacle death corroborated separately; full visual comparison remains |
| level.04 | level | 15 | 20 | Earned Normal course3 completed on CY6SjLO1 at tick38582 after cave, cradles, pillars, boulder,33-section collapsing bridge and final climb.190coins/2lives, five unlocked stages; clean-restart Continue/Slot4 select Level5. Zero sampled deaths/falls in successful course; optional paths and full native comparison remain |
| level.05 | level | 16 | 20 | Earned Normal course2 completed on 7Ff1pqH5 at tick16018: windmill, river, checkpoint, corrected bridge crossing and complete snowboard chute. All sampled health100, no falls/deaths, zero browser/network errors; Level6 unlocked with204coins/3lives. Current/Slot5 saves match. Optional pickups and full native comparison remain |
| level.06 | level | 23 | 25 | Earned frozen7F route completes at11274,246coins/2lives, with one boulder death and ordinary checkpoint retry. Continuous corridor/lower/pool route reaches exit with60health; Continue/Slot6 restart checks pass. Optional pickups and native audiovisual comparison remain |
| level.08 | level | 25 | 14 | Earned frozen0u complete through ordinary exit: worldmap30974 selects level.09 with9unlocks,325coins/1life; final health20. Genuine checkpoint/retry, bonus08 partial return, final cradles/gaps and last seal are recorded. Current/Slot8 match1272bytes and both pass clean restart; full collection and native audiovisual parity remain |
| level.09 | level | 14 | 18 | Earned Normal CRP course2 completed26254, unlocking Level10 with444coins/3lives; no course2 fall/death/retry. Durable59main+60bonus coins; Current/Slot9 and clean restart pass. Main detours, remaining31main coin value and native audiovisual parity remain |
| level.10 | level | 4 | 4 | Earned Normal CRP completion19526, all100coins/10items committed, Level11 unlocked. Current/Slot1 and clean restart Continue/Load pass. Three earlier deaths retained; third retry completed100health. Native audiovisual parity remains; see level10-completion.md |
| level.11 | level | 23 | 6 | Campaign stopped; CcNev4b6 course3 closed at21319 with checkpoint21292,100health/584coins/3reserve lives. These are historical in-level observations, not a restorable save. The latest genuine durable save remains completed Level10. No Level11 completion. The older D7 run reached pal8 at23783 before a user-scoped stop and later reboot; that live checkpoint was not restored. Native32 entry matches the earned save within recorded bounds. Remaining traversal, collections and whole-course audiovisual parity are unverified; see level11-playthrough.md |
| level.12 | level | 15 | 22 | Assets parsed; gameplay/visual parity unverified |
| level.14 | level | 23 | 20 | Assets parsed; gameplay/visual parity unverified |
| level.15 | level | 6 | 6 | Assets parsed; gameplay/visual parity unverified |
| level.16 | level | 11 | 14 | Assets parsed; gameplay/visual parity unverified |
| level.17 | level | 32 | 12 | Assets parsed; gameplay/visual parity unverified |
| level.18 | level | 35 | 15 | Bq65D7IE spawn-only original speed-pickup fixture verifies powered movement, pause and expiry at100health; earned progression and full visual parity unverified |
| level.20 | level | 19 | 20 | Assets parsed; gameplay/visual parity unverified |
| level.21 | level | 25 | 17 | Assets parsed; gameplay/visual parity unverified |
| level.22 | level | 8 | 9 | Assets parsed; gameplay/visual parity unverified |
| level.23 | level | 19 | 15 | Assets parsed; gameplay/visual parity unverified |
| level.25 | level | 16 | 12 | Assets parsed; gameplay/visual parity unverified |
| level.26 | level | 35 | 16 | Assets parsed; gameplay/visual parity unverified |
| level.27 | level | 11 | 5 | Assets parsed; gameplay/visual parity unverified |
| level.28 | level | 53 | 7 | ChFM9HDm authored-entry camera-hole endpoint189 passes in Chromium; later attempted fall route was rejected at a wall. Earned course and audiovisual parity unverified |
| level.29 | level | 25 | 16 | Assets parsed; gameplay/visual parity unverified |
| menu | menu | 4 | 6 | Ordinary startup/menu/map/save flows have Chromium coverage; four actors match the bounded unseeded native initialization capture. Complete visual/audio parity remains |
| movies/intro/intro-1a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-2a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-3a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-4a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-5a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-6a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-7a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/intro/intro-8a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the complete8-shot intro with source transition timing; native pixel/audio parity remains |
| movies/outro/outro-1a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the4-shot outro via an explicit synthetic boss-exit fixture; earned ending and native pixel/audio parity remain |
| movies/outro/outro-2a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the4-shot outro via an explicit synthetic boss-exit fixture; earned ending and native pixel/audio parity remain |
| movies/outro/outro-3a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the4-shot outro via an explicit synthetic boss-exit fixture; earned ending and native pixel/audio parity remain |
| movies/outro/outro-4a | movies | 0 | 0 | j3DdxKEk traverses this authored shot in the4-shot outro via an explicit synthetic boss-exit fixture; earned ending and native pixel/audio parity remain |

The 25 main levels and 5 bosses are ordered in decoded/world/levels.def. EXTRA is a separate order entry. The 21 bonus maps and 12 cut maps are accounted separately. Engine data, not generic level count, determines reachability.

## Character and vehicle inventory

Every original enemy.def character identifier found in decoded/charact:

`abodanc1`, `abodanc2`, `aborygen`, `boss1`, `boss2`, `boss3`, `boss4`, `boss5`, `chmurka`, `ciec`, `clown`, `eskimos`, `foka`, `kosmo0`, `kosmo1`, `kosmo2`, `kosmo3`, `kosmo4`, `kowadlo`, `motyl1`, `motyl2`, `nietoper`, `orzel`, `orzel-m`, `patiom`, `pchla`, `pchla.4x`, `pingwin`, `rekin`, `rekin-m`, `rekin2`, `rosica`, `roslina`, `rybki`, `snowman`, `strus`, `strus_s`, `swietlik`, `swinia`, `szczur`, `tasman`, `tukan`, `tukan_s`, `ufo`, `zaba`

These 45 identifiers include five bosses and ambient/noncombat characters; this is not a claim that every identifier is an enemy. The common ordinary controller and combat rules are implemented from native functions; per-character native behavior/damage/detection/animation/sound comparisons remain outstanding. CRP2wjzP corrects original patrol reset/query/facing branches with8 focused checks, selected actual/native Boss1 idle-state comparison and a passing production first hit (enemy-patrol-admission-port.md). All five boss phase handlers have source-derived tests. Boss1 has a bounded native component replay; boss2 has original-code phase/control/attack fixtures described in native-boss2-validation.md. A complete native32 Boss1 fight now passes all3hits/celebration/map with an exact browser completion save match (native-boss01-complete32.md). Other complete native boss fights and full campaign completion remain unverified.

Distinct vehicle configurations: `aligator`, `decha`, `decha_ex`, `lotnia`, `skuter`, `slizgacz`. They cover the manual’s crocodile, snowboard, hang-glider, motorboat, and spaceship sections, plus source variants. All six control profiles, attached motion/animation, floor and obstacle dispatch, entry/leave/fatal transitions, timers and archives are implemented.126 isolated native control/displacement cases and9216 cumulative samples agree exactly. Full courses, live attachment/failure timing and special camera parity remain unverified.

## Required systems

| System | Implementation | Verification / remaining work |
|---|---|---|
| Startup AVI / logo sequence | Original Titus→X-Ray→Tate order and media; explicitly requested port adaptation: hold E or the bottom-right Skip button, including touch, for 2 seconds (1.5 seconds before PD160) to skip the complete remaining Titus/X-Ray/Tate group; the group plays only on the first start in a browser profile (PD158); 3D intro remains separate | The earlier two-video stage BVhGgTMA passes all three focused Chromium checks: keyboard, emulated touch and natural playback/focus, with no errors or flaky results. Evidence: `evidence/browser/movie-skip-BVhGgTMA-20261026-results.json` and `evidence/browser/startup-hold-skip-BVhGgTMA-20261026-validation.json`. Physical touchscreen behavior remains untested. The original AVIs are unskippable; exact native audiovisual synchronization remains unverified |
| In-engine intro/outro | Original camera tracks, scripts, media and ordered scene timeline; requested E hold (2 seconds since PD160, 1.5 seconds before) skips the complete intro, including replay, while Escape remains; on touch screens one press skips the intro and the outro (PD100). Campaign outro has no hold control on desktop | Ct-EOBnV passes the full keyboard/touch startup paths to menu, including a touch hold across a natural intro cut, and natural videos plus intro Escape; nine lifecycle cases cover cancellation and completion. See `startup-hold-skip-Ct-EOBnV-20261026-validation.json`. Earlier j3DdxKEk traverses all8 intro and4 outro shots with original transition-mask timing. Outro uses explicit synthetic boss-exit fixture; earned ending and native pixel/audio comparison unverified |
| Menus / new / continue / loading / pause | Original artwork, navigation, eligibility, map/save flows and18 credits pages; Return-only map entry; P hotkey pause with "PAUSE" overlay (PD059); game over returns to the menu without a dialog (PD044); ride timer HUD (PD063); Continue keeps the live campaign, Controls Escape, in-level Restore Keys, slot previews and slider keys (PD061/PD068) | Chromium platform/campaign/credits tests pass; full native visual comparison unverified |
| Ordinary follow camera | Source Home/Look32-tick blend, heading/pitch, candidate search, smoothing and polygon collision fallback | Three native camera replays agree≤0.0002442units/1angle; source collision fixtures pass; special cameras and full visual comparison remain |
| Ordinary controls / root-motion jumping | Original animation graph, root vectors, local four-tick input, Look gating, ceiling/failed-collision ANIMBREAK, jump admission/timeout, ground-event latches and delayed jump controls | Native forward/backward/strafe and tap/held jump traces agree within documented bounded errors.97 original ANIMBREAK comparisons,331 sampler/floor/reset steps and283 directional-delay comparisons pass, with actual-player ceiling/landing/replay tests. Wider live interaction remains |
| Slopes / walls / edges / ceilings | Native body solver, contact damage/wall turning/push orchestration, marked-edge catch and unattached ice/steep modes |20 original x86 body cases,529 ledge-face cases,138 controlled catch cases,223 push-overlap cases and8 shipped-mesh translations match; earned Level08 ordinary catch/hang/edgeup and moving-floe chains now observed on0u. Wider live native ledge/steep/push/moving-contact comparisons remain |
| Material flags / ice momentum | Original named `ICE` and `ANIM0`–`ANIM6` masks, prior-material1 latch, floor-contact gate and shared material1 vector/root compensation |48 original floor/input/reset cases distinguish material5 snowboard from material1 ice. The material1 helper matches624 original root/state comparisons; actual ordinary, vehicle, dead-body and angel paths are checked in both coordinate conventions. Reset/floor/noGravity clears and replay-only vector archive are covered. A Level11 authored material1 browser fixture passes entry, measured inertia and exit at100health; complete ice courses in bonus.08, level.09 and level.11 remain unverified. See [native-player-ice.md](native-player-ice.md) and [native-player-surface-flags.md](native-player-surface-flags.md). The separate earned Level5 material5 chute completes on frozen7F with100health throughout. |
| Combat and projectiles | Source action windows, bounds melee, glove targeting/flight, boss class50 projectiles and vehicle class37 lasers | Static-rule tests and524 original x86 laser batches pass; native full combat, effects and target-selection replay remain |
| Enemies and five bosses | Ordinary AI/contact/freeze/respawn, all five boss phase handlers, emitter anchors and special attacks | 2048 original x86 patrol cases match exactly at measured FPCW007f; bounded live XZ/yaw/path replay matches within an explicit two-tick asynchronous-read window (raw mismatches retained). Boss1 component replay matches within0.000079; boss4 native charge/button/ray capture exists. Earned Boss1 completes at100health; the other four earned fights, full campaign and whole-fight native audiovisual comparisons remain unverified |
| Health / lives / hazards / death / game over | Pickup/damage arithmetic, script/surface/recent-object hazards, pain, ordinary death/retry and vehicle fatal transitions; enemy-cylinder push (PD037), pain suppressed while sliding/riding (PD041), enemy hazard deaths (PD049); damaging animated-object pass-through, lethal contact latch, recent-object test timing, pushable and attack arithmetic (PD062/PD065/PD066); underwater idle freeze and below-sea cue mute (PD064) | Rule tests pass; native captures show bounded damage/retry. Original angel/root/opacity/camera/audio fixtures and fresh CjZJtEMz/DOU_aJcz UI-only death/respawn pass; full native scene/video parity remains |
| Collectibles / temporary powers | Native pickup boxes, difficulty rules, inventory arithmetic, glow15/light/sound, original visuals, freeze and powered run selection/expiry | Rule tests and integrated checkpoint consumption pass;217 original speed-power comparisons exact and Level18 authored-pickup browser fixture passes. Complete native pickup/power replay remains |
| Carried checkpoint / manual placement | Original shared flag texture and31-frame stepped animation; source eligibility/cooldown/consumption; archives include enemies, scripts, objects, cameras, named particle descriptors, vehicles and pushables; live unnamed particles and global audio/RNG snapshots are excluded | D7-wt8RR ordinary textured placement/animation/pause passes (texture-integrity.md). Native archive/order fixtures and CSdXgknD automatic tick0 / placed nonzero retry fixtures pass; current entry creates the silent initial archive and queued manual placement follows original cooldown/commit order. Full scene and campaign restoration comparisons remain |
| Switches / triggers / moving objects | Native registry, script parser/queue, object/path/zone/bonus handlers and activation state | All-scene script/link tests cover implemented handlers; every scripted route and explosive fragment interaction remain unverified |
| Vehicles / traversal | Six original profiles, attached/waiting animations, cached controls, separate floor/body boarding, quarter-sampled airborne state, floor/sphere queries, count timer and archives |126 native kernel cases and9216 accumulated samples;47 input/animation boundaries;540 stored-control and126 floor-admission/tail rows exact. CUJ2D9ww passes51 affected source tests and all six targeted browser cases across the mixed batch plus isolated Level27 retry. Earned Level3 glider and Level5 snowboard routes complete; remaining courses, firing/failure sequencing and live native camera parity remain |
| Unlocks / bonuses / difficulties / EXTRA | Source31-entry map graph, committed/temporary progression, bonus archives, difficulty and EXTRA predicates; removed unsupported bonus metadata gate; original world-map cheat codes with the cheated flag and session unlimited flags (PD055); death TempSaveBonuses merge (PD056) | Campaign rule tests and browser save/map/reload pass;168 native bonus-transition cases and63 authored handler/difficulty combinations pass. Fresh Level1 Normal bonus entry passes; Level2/other entrances and normal route to ending/optional completion remain unverified |
| Portal departure / LeaveAni | Nearest class13/38 portal within300units, source graph override,124-tick pull and uniform hero shrink; player reset and replay boundaries |190 original selector/animation/movement/scale cases exact; real player and SceneEvents integration tests pass. CSdXgknD passes three explicit portal fixtures: healthy100, bonus-damaged35, and parent65 carried through bonus entry/return. Restored-tick dispatch and independent player phase are observed. These are not earned bonus completion or native pixel parity |
| Transition masks / death fades | Original Denis/game-over silhouette models, nonlinear mask scale, byte-alpha plain fade, source retry completion gates and125Hz completion sampling |3,042 original mask frames,1,258 fade frames,5,412 projected vertices and12 dispatcher sequences pass. Responsive outer coverage preserves original aperture geometry. Sixty isolated SVG cases and fresh trusted ordinary death/checkpoint retry pass on Chvqe3gB; remaining cinematic callers and native whole-scene pixel parity remain open |
| Original animation / materials / lighting / fog / effects | Original posed models, quaternion interpolation, palettes/procedural textures, shadows, fog, sky, dynamic lighting and recovered particle classes; sky.type 3/4 two-colour pitch-split background clear (PD053); trail and snow visibility boxes, glove flash texture, fuse sound, lavaspark range (PD069); mover camera boxes (PD074) | All65 scenes render in smoke audit; source unit/emulation tests cover selected systems. Complete direct-callsite/producer inventory is documented below; whole-scene native pixel parity remains unverified |
| Player hurt shell / space accessories | Original expanded red shell, damage opacity, bone-attached helmet/bottle and owner draw order; blink and underwater Head overrides integrated | Native pose/draw fixtures and fourteen WebGL opacity/bone/portal-scale cases pass; seeded entry to all six cosmos scenes passes. Blink adds96 exact original clock/RNG updates, six snapshots and four shipped full-pose fixtures within1.6e−5; CPU integration passes seven2000-tick rendering schedules, vehicle timing and native archive reset. No earned space route or native pixel parity claim |
| Camera-normal world UVs | Original flag0x10 mapping on150 owners/160 display parts across12 scenes, updated from original shared topology and current camera; explosion retention and replay-only snapshots | 34 original cases match3,888 transformed and2,592 UV components;28 focused integration tests pass. Two isolated GPU owners and all12 affected production entries pass; native rasterization/whole-scene pixel parity remains unverified |
| Inventory HUD | Source boss-prefix visibility, health easing/integer texture crop, hurt-triggered face animation, entry/respawn sampling and original boss remaining-hit icons | 440 original health calls,130 icon selections and10 accepted/rejected damage cases match;19 focused HUD/pickup checks pass. Fixed visual health cadence is a documented timing adaptation; nine isolated original-art Canvas2D panels pass. Separate boss-row restoration has23 native initializer/66 draw cases,4 focused source checks,8 art/count panels,3 layouts and an ordinary Boss1 source-app entry; production DZO build only, no separate bundle runtime rerun |
| Music / SFX / spatial audio | Original ADPCM/WAV conversion, source animation cues, attenuation, moving sound/pitch, native archive voice retention, scene/HUD/combat sounds and persistent music; bonus track rounding, restart on retry/load and non-looping films (PD036/038/050); original event-sound ranges and Boss4 shield hum (PD039/040) | Source listener at heroY+100, per-emitter volume and previous-volume duplicate counting have bounded native fixtures;27 frequency conversions pass. Original300-emitter/32-voice allocation, loop virtualization and orphan lifetime are integrated;61 focused audio checks and four real offline WebAudio renders pass. Timestamped delivery preserves completed short cues, disposal cancels pending active voices and failed live voices recover with bounded retry/history. Bounded original32/browser recordings cover menu levels, four selected normal levels and two bosses; their corrections and mixture/timing limits are recorded in audio-parity-sample.md. Whole-game mix/synchronization equality remains unverified. Shared engine/prad beam-center loop has18 original-code cases and a voice-lifecycle check |
| Keyboard / pad / touch | Original action bindings, standard pad mapping, full Options navigation and browser touch adaptation. 2026-10-29 (PD097): the original camera-relative mode (`CameraRelativeControll`, `0046ba60`, 2,149 matched original calls) is the default for keyboard, controller and touch, with analog axes from the controller's left stick and the touch stick; Options → Movement controls offers the original tank controls; explicit UI/focus clears release touch captures and suppress held pad actions until release. 2026-10-28 touch rework: automatic touch-device detection, full-screen game, overlaid movement stick (Spookkasteel graphic, eight-sector digital tank directions) and action/camera/checkpoint buttons | 7Ff1pqH5 passes three production input tests for held Start, options/bindings persistence and simultaneous touch/orientation cancellation, plus existing keyboard/platform checks. On `index-Dj0k12ET.js` the touch cases (landscape/portrait CDP touch: no overlaps, inventory row clear, stick runs Kao, Jump holds) and the platform phone-portrait case (touch cancel on Jump and stick) pass. Gamepad data, touch and orientation are synthetic; physical controller/mobile tests remain |
| Portrait / landscape / widescreen | Responsive layout and native focal/projection handling | Chromium portrait and resizing checks pass; physical-device and full visual matrix remain |
| Resolution /25–200% scale / settings | Persisted browser graphics/audio/input settings | Chromium25/100/200% checks pass; broader platform/hardware measurements remain |
| Browser saves / continuation | Native v4 codec/checksum, current plus nine named slots, staged progress and world archives | Supplied save and fresh native campaign bytes match; browser save/reload/Continue checks pass. Full campaign continuation unverified |
| Render-rate independence / stalls / focus |125Hz fixed scheduler, recorded player replay, deterministic AI/combat/boss/vehicle kernels | Controlled schedule fixtures pass; full gameplay and physical refresh-rate tests remain |
| Resource disposal / performance | Scene/resource teardown and repeated-load instrumentation; PD101–PD155 phone performance (level.01 only; `docs/post-decompilation-changes.md`); PD087–PD091 Android performance changes (catch-up cap, deferred proxy-collider rebuilds, no per-draw program lookups, touch Auto pixel budget, WebGL context recovery) | All65-scene audit and five repeated loads pass without errors. Android emulator (Chrome 153, CPU throttling): level.01 at 2× throttling 54–59 fps (was 20–27), at 4× no self-pausing (`evidence/browser/android-perf-20261028/`). PD092–PD096 (2026-10-29): per-tick work reduced without changing results. 4× throttling gives 23–34 fps at full speed (was 11–16); 6× gives 11–15 fps at 0.87–0.99× speed (`evidence/browser/perf-tick-20261029/`). Physical phone GPU/CPU and the wider hardware performance/stability matrix remain |
| Original-defect corrections | Enemy effect4 lifetime restored; narrow invalid-initial-state handling for28/35/45; fourth sky-sprite UV corrected | Original and corrected fixtures are distinguished in intentional-differences.md. Four-tick electricity/render normalization is a separate requested frame-independence adaptation. |

Full source-linked content inventory is evidence/native/content-inventory.json. Each row can be updated separately after implementation and native comparison. No direct loading/debug unlock is equivalent to normal progression verification.

## Particle coverage checkpoint

All20 authored classes are implemented and integrated: rain0, snow1, smoke3, bubbles5, waterfall9, electricity10, ring teleport13, quake14, Denis smoke18, torch21, lava22, flamer23, wind29, bomb31, light32, laser37, teleportB38, footprints41, cold breath44 and impact smoke46. The inactive malformed Denis18 record remains inactive; its undefined texture mode is not silently replaced. Dependent splashes/ripples, trail17, impact7, object smoke19/flash30, teleportB39, footprint40/breath43 and boss cork50 are present. Dynamic snowmark42 spray/ribbon simulation and rendering are implemented and match seven original x86 cases (627 snapshots, 63240 ribbon vertices); scene integration and player trigger orchestration are connected. Each manager has source-linked notes and bounded tests; full scene visibility, draw ordering, audible and pixel parity remain separate. See evidence/assets-particle-inventory.json for1417 named records.

The supplied savegame.bin includes authored camera state after the player block. Extraction/runtime integration now preserves its initial orbit and smoothing values while retaining level-config follow/angle settings; the level1 starting camera composes to the measured native position and angles exactly. The live Z6p9_Ly9 comparison at native tick502 passed exactly for all three position components and packed angles; see evidence/reference/camera-authored-browser-comparison.json.

Native player idle selection now follows completed animation cycles and shared RNG, with2300 original frame comparisons. Clock/skipping-rope extra models and their source selection are integrated, with54 original render-selection cases. Native checkpoint/bonus loads recreate named effects and reset the player; they do not preserve live particle ages, global voice snapshots, RNG, health or transient animation.

Particle visibility recovery now includes the original renderer allocation/cache rules, eight-corner view predicate,94 constructor-bound cases, fixed class17 boxes and rain's persistent expanding bounds. `particle-visibility.js` matches1,136 original-code view/predicate cases exactly, including27,264 transformed corner coordinates. Its helper/cache tests also cover manager storage shapes, prepared camera reflection, and the explicit widescreen-plane adaptation. Runtime cached visibility is integrated; full native screenshot/campaign comparisons remain separately tracked; these fixtures do not establish complete particle visual parity. The RNG seed's protected import is now resolved toWINMM!timeGetTime+18; browser clock-origin adaptation is documented and tested.

Dynamic vehicle33/34/35/36/48, electrical hurt24, pickup15 and enemy4/8 are integrated into the shared native pool. Enemy4 explicitly corrects the proved original lifetime overwrite; that correction changes its lifetime and subsequent RNG consumption. Water entry25, material7 cache, splash/ring/bubble children and periodic wading sounds are integrated in DOU_aJcz. I3oMd4UJ also integrates anvil28, shield sparks16 and glove49/run-smoke51; anvil28 has a documented nonfinite initial-pose guard. Source now adds character attachment17 lifecycle and player stun45/hit46 producers. D-KEuouL adds menu actor orchestration and boss47/52. PUEsgBzI integrates pooled shield26, the extra initial actor dispatch, laser/flame enemy-death particles and boss rain/impact producers. The complete direct-callsite audit finds no remaining known particle constructors or live producer omissions; rendered presentation and normal content coverage remain separate. See the focused native effect notes and intentional-differences.md.

| Dynamic effect integration | Current evidence and remaining work |
|---|---|
| Pickup15, enemy4/8, water25, vehicle33–36/48, death angel | Original kernel/producer fixtures plus bounded browser entry, death and vehicle presentation checks. Full scene pixel/audio parity remains unverified. |
| Anvil28, shield16, glove49/run51 | Integrated in I3oMd4UJ;611 unit checks pass at that build. Browser batch15/16passed; the steering-limited Level27 case passed an isolated retry. Normal boss/glove scenes still need live comparisons. |
| Character17, stun45 and hurt46 producers | Integrated in D-KEuouL; focused33-test batch and seven2000-tick mixed schedules pass. Live presentation checks pending. |
| Boss47/52 and menu characters | Integrated in D-KEuouL;11/11 bounded menu/platform/campaign/boss browser checks pass. Separate32bpp native menu actor replay and attachment poses pass declared tolerances; the initialization correction now matches all four unseeded actors exactly (native-enemy-initialization.md). Full boss presentation comparison remains. |
| Shield26 and initial actor dispatch | Integrated in PUEsgBzI.206 native shield samples match; extra initialization now matches all four unseeded native menu actors exactly.667 full unit checks and11/11 focused menu/platform/campaign/boss browser regressions pass. |

Normal progression is separately tracked in the Level1–5 playthrough journals.
Level3 completed on Bf7Azv-y and unlocked Level4. The interruptedCY6 course2
runtime was not restored. Course3 reopened ordinary Continue from the genuine
121coin/1life save and replayed the level. The lower chamber platform chain
and east-bank ledge exit now have actual input evidence, ending at tick12751
with80health/148coins/1life and checkpoint10224. Course3 subsequently completed the cradles, pillars, boulder, collapsing bridge
and final climb at38582, unlocking Level5 with190coins/2lives. Continue and
Slot4 survive a clean restart; see the Level4 completion summary. Bonus01 has a successful fresh trusted entrance on BieDL2jE;
its full route/return remains unverified.

Current rendering includes the original world-family/pass order, map strip
alpha/blending, model command culling,1,024-slot particle ordering, byte fog,
additive diffuse upload, sea, character shadows, sun/moon sprites, all328
authored billboards, pickup popups and reflective owners. Windows flare444630
is a verified no-op. The shipped resolver audit covers7,959 commands with no
missing handlers/references; every scripted route still requires execution.

DeaomcWs passed60 isolated popup WebGL cases and its all65-scene regression.
BTVHtgTY integrates reflective pickup/character/hero/vehicle draws and native
cache/archive semantics, plus the distinct checkpoint graphic archive. It
passes793 source tests, eight isolated real-asset mirror cases and seven
browser regressions including all65 scenes and all four reflective gameplay
entries. Source reflection probes match265 shipped cases plus ten boundaries.
The original uninitialized character reflection RGB is a documented
intentional correction. Full native pixel/audio comparison remains open.

Ordinary animated pickups and the active checkpoint use the source global
four-tick stepped frame clock and independently lit model buffers. Ordinary
sprites use exact upright view-space corners and16-unit whole-quad rejection.
Popup state/drawing matches883 original samples, with125/250-tick lifetimes.
See `native-pickup-popups.md`, `native-reflections.md`, `native-model-draw.md`
and `native-world-draw-order.md` for implementation evidence and limits.

Boss2 now has187 original phase/melee/death cases,66 approach cases and840
control steps. Its missing nonpositional contact sound is corrected; no
complete fight or normal-route boss victory is claimed by these fixtures.

## Current controller audit follow-up

The DSZTXMt6 snapshot implements ceiling/failed-body-solver ANIMBREAK, authored
AnimsWithDelay steering, jump admission/timeout and distinct ground/contact
grace;1,034 source tests and25 Chromium checks pass on that build. Five later
native32bpp traces include275 exact observed forward scalars, with explicit
sampling/branch limits. See native-player-animation-break.md,
native-player-jump-input.md and native-player-direction-delay.md.

The0uLME36y vehicle correction passes32 focused source tests and six affected
Chromium checks. DCRAtiXF then corrects Turn180 movement/collision ordering:
all80 original yaw comparisons,18 focused source checks and one trusted-binding
Chromium case pass. The laterDjH1NqmF native trig lookup resolves all80 XYZ
rows exactly, with10 focused source checks, two timing schedules and only the
two affected jump/turnaround Chromium cases passing. Historical residuals and
their causes remain documented in native-player-turnaround.md. No broad suite
was repeated.
The laterCUJ2D9ww cached-control/floor-boarding follow-up has540 original cached
control rows and126 actual floor-query/tail rows exact;51 affected source tests
and the focused60Hz/irregular scheduling comparison pass. Six vehicle browser
cases pass across a five-case first batch and one isolated Level27 retry after
a tracing-induced observation-gap guard. The mixed runs remain preserved.
Earned route evidence retains its exact frozen build; Level08 starts on0uLME36y.

The actual Boss1 completion save has274 coins still needed across Levels1–6
for their EXTRA thresholds:50/17/42/41/76/48 respectively, with zero bonus coins
committed there. `earned-boss01-extra-coin-backlog.json` records the read-only
save audit. Ordinary campaign exits do not satisfy this separate collection
rule. Level08 ordinary exit is now earned; optional collection and later stages remain additional work.

The new glove-launch fixture records69 complete original calls:63 durations
match, while six prove the original logarithm/cancellation defect. The existing
stable formula is now documented as an intentional correction with real-combat
regressions; runtime behavior was not otherwise changed by that investigation.

## Named-zone correction (ChFM9HDm)

Original loader-derived types now reach scene events, vehicle admission and
the camera. No-jump admission matches112 original manager comparisons with
24 affected source checks; hole height matches162 endpoint comparisons with
23 affected source checks. Two selected Chromium cases pass: authored Level28
hole clamp with hero outside its Y bounds, and Level10 snowboard boarding.
The latter does not reach the distant no-jump finish zone. No broad regression
suite or native course was repeated. See native-vehicle-nojump.md and
native-camera-hole-zones.md. Kill/kill2 camera latches remain separately open
in native-zone-prefix-followup.md; normalized types alone do not implement them.


## Camera fall policy and falling voice (Cw89kEZO)

The subsequent build implements the original kill/kill2 latch ordering,
retained floor-query success and source-or-target falling-camera gate. It
also adds the missing target-only engine/fall voice with original attempt,
sea, kill2, emitter-lifetime and player-reset behavior. Native endpoint
comparisons are112/112 exact;25 affected camera/floor checks and five voice
checks pass. One focused Level2 spawn-only Chromium case confirms a real
48000Hz WebAudio source at positive gain and an unchanged camera endpoint
while falling. All route/test failures remain preserved separately.

Authored kill-zone traversal, native audible-mix/pixel parity and complete
earned campaign/optional-content coverage remain outstanding. This focused
case does not replace them. See native-zone-prefix-followup.md and
native-player-fall-voice.md. No broad regression was repeated.

## Push and impact sound producers (BJtlFwMf)

Original push-loop and NoGndX target-exit impact cues are integrated, including
precommit bounds, blend gates, death/vehicle paths and native reset lifetime.
Final push translation now follows quarter input/graph and portal interpolation;
releasing on the sampled quarter prevents the old extra box movement.132
producer updates and16 loaded reset/archive comparisons are exact.19 distinct
relevant source checks pass across focused batches, and one Level23 spawn-only
Chromium case passes after a test-only clock-observation correction. Both cues
reach WebAudio at48000Hz with positive gains; source WAV rates do not cap output.
Earned Level23, speaker capture and matched native audio remain separate.
See [integration evidence](player-action-audio-validation.md).

## Glove-defeat enemy contact prefix (C4EJp4cE)

The original state6 contact check now runs before shrink/lifecycle dispatch,
after frame advancement.94/94 original-code comparisons and10 distinct affected
source checks pass. This preserves the original brief contact opportunity after
glove defeat, including declined-damage particle/cooldown side effects; it is a
port correction, not an original-defect correction. No new browser fight is
claimed forC4EJp4cE. Earned Level09 remains onBJtlFwMf. See
[native contact evidence](native-enemy-contact-timing.md).

The independent native32 Boss1 radial attempt now reaches one accepted hit
with100health and recorded window/audio evidence. This was an earlier one-hit checkpoint. Later full native32 and CRP browser captures cover all three hits, celebration, map and identical completion saves; see `native-boss01-complete32.md` and `boss01-complete-browser-native-av.md`. Matched-input pixel/audio identity remains unverified.

### Historical front-end priority update — 2026-10-25

Titus startup and main/difficulty/loading presentation now follow the shipped drawing rules. Track80 persists through the complete eight-shot browser intro; intermediate cuts no longer show loading cards. Focused Chromium and native640×480×32 evidence is in `startup-menu-loading.md`. Later source-backed submenu styling/transitions, original unskippable AVI behavior, complete timed native intro capture and matched intro observations supersede those historical investigation gaps; see `frontend-native-capture.md`, `native-intro-complete32.md` and `intro-audiovisual-comparison.md`. The user's 2026-10-26 request adds a port-only adaptation: hold E or the bottom-right Skip button, including touch, for 1.5 seconds to skip either startup video or the complete in-engine intro. The earlier two-video stage BVhGgTMA passed three focused Chromium checks in 53.898 seconds. The complete-startup stage Ct-EOBnV passes the full keyboard and emulated-touch paths to menu plus the existing natural-video/focus and intro Escape case in 83.576 seconds overall, with no page errors or flaky results. The touch hold crosses a natural internal intro cut without resetting. Pause/resume needs a fresh hold; replay uses the same control, and the campaign outro has no hold control. Nine new lifecycle cases and the affected pause/resume case pass; the unchanged control module retains its prior 17-case baseline. See `evidence/browser/startup-hold-skip-Ct-EOBnV-20261026-validation.json`. Physical touchscreen behavior remains untested. Exact audiovisual/pixel equality is still not claimed. The earlier D7 Level11 pause at23783 is retained as historical evidence; a later2026-10-26 request stops the Cc campaign after the portal correction; its session is closed and the genuine durable save remains Level10.


## Latest non-campaign verification

The completed bounded scope is recorded in `verification-without-campaign.md`; the later2026-10-26 instruction stops full-campaign checking for decompilation comparison. Native32 pause/audio comparison exposed and corrected continuing music/game buffers during ordinary pause. Original menu clicks and Music/Sound previews remain operational in the same bounded pool. Build xkOLjxtO passes the focused built pause/focus case and34 audio checks; see `pause-audio-port.md`. Source-backed carry cutoff, isolated UI/settings/save restart and failure recovery, fresh asset preparation and focused two-schedule results retain their exact reports. Full-campaign completion remains unverified. The closed CcNev4b6 run and historical receipts are tracked in `level11-playthrough.md`. The completed menu/four-level/two-boss audio comparisons, original-code fixes and measurement limits are in `audio-parity-sample.md` and `audio-parity-analysis.md`.


2026-10-27 requested startup update: PD035 groups the Titus bitmap and both logo
movies under one 1.5-second skip hold. The 3D intro retains its separate fresh
hold. Earlier per-video reports above retain their original scope.

2026-10-28 fourth comparison pass (build `index-CxQVqZPW.js`, PD077–PD085):
- **Corrected:** Restore Keys closes the map pause after Back To Map; the countdown step is unsigned; the ride timer survives attaching; sea, particles and the hero shadow use a strict depth test; full-screen pictures use the original `004479d0` resize.
- **Confirmed against native:** the fuse sound handle, renderer entry 42, the background split row and the enemy push.
- **PD086 (build `index-DLTvJT6x.js`):** boss2 no longer starts its chase about 200 ticks late; enemies are grounded before the reset pass, as in the original, and boss2's opening matches the original track exactly. Details and remaining exclusions are in the register.
