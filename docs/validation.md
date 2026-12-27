# Validation ledger

The 1.x test suites, route planners, comparison tools and browser evidence were removed on 2026-12-25. The documents still name them; every file is in the tag `v2.3.0` (`git show v2.3.0:<path>`).

Validation is incomplete. A successful parse/build, direct scene inspection and ordinary-controller tests do not establish complete game parity or campaign reachability.

## Current decompilation comparison,2026-10-28

Current build: `index-DLTvJT6x.js`, SHA-256
`caa6babb781fa6a6eaf17ccf5901ae4dd6de63ad0aafe3ac399c85c0452fce03`, containing PD001–PD086. PD086 grounds
enemies before the reset pass, as `00408570` does; boss2's opening now matches the original track exactly
(native runs `pass4-native32-20261028-i` and `-d`). The full Node suite (1,574 tests in 270 files) passes, and ten focused Chromium cases pass. The isolated 32-bit Wine reference
was used for Restore Keys, the sound registry, renderer state, 1:1 2D frames and the boss.02 push
(`evidence/reference/pass4-native32-20261028-d`); Unicorn runs of the original cover the push, the image
resize and the background split row. The area tracking at the end of the change document lists what
remains unresolved. No campaign traversal is claimed.

Previous build: `index-VqKDi08k.js`, SHA-256
`c8558b03ce08ef403f10eda6dfc7c2d2cc5a71b6f3f317850b4d9886753c8627`, containing PD001–PD076, with 1,117
affected tests and seven Chromium cases passing. A later full-suite run found two stale tests there,
fixed in the fourth pass.

Previous build: `index-X19rR9e1.js`, SHA-256
`78c471e5dbf525ec8f674bf93d8604f878a9a6422cdca30d9cab896a62586faf`, adding the PD053
two-colour sky.type 3/4 background clear. The area tracking (inspected, corrected,
unresolved, not examined) is the last section of the change document.

Previous build: `index-CktRI47M.js`, SHA-256
`12cc830717b542c635b52b737b1f36c72ff2d5761f072a3df84b50945f35737e`, including
PD001–PD060 (PD053 and PD060 reviewed without change) with Return-only map entry.
The previous `DdYiA7GB` build used jump-on-release map entry. Focused Node checks
and Chromium cases are recorded under "PD036–PD060 outcomes" and the PD055 addendum in the
[change document](post-decompilation-changes.md); 14 pre-existing failures in the
affected suites are identical on the PD035 sources. No campaign, Wine or full-suite
run is claimed. The PD034/PD035 builds were `sa_kkrlg` and `5kSWNAqO`.

Previous combined build (PD001–PD033): `index-DEapE1-N.js`, SHA-256
`4b248e24a332746369f048a23c9eebf25d0f758cc2ebc8a9168fbc4c5f2f5a03`, including PD001–PD033.
The new player/particle/reflection/shadow corrections use focused checks and
independent source review, with each exact scope and failure recorded in the
[separate change document](post-decompilation-changes.md). The build succeeds;
no new browser, Wine or campaign run is claimed. The PD032 output reports five
passes, but its reporting wrapper failed afterward and did not save Node's exit
code. The historical checks below retain their original build identities.

The latest instruction stops full campaign traversal after the portal fix and
replaces it with complete supplied-binary decompilation and port comparison.
The campaign browser is closed; the last live Level11 tick21319 is historical,
and durable progress remains completed Level10. The frozen original-code audit
contains11 analysis views,9,331 function records and9,330 generated C files,
with protected-code and coverage limits retained. These are decompiled analysis
outputs, not recovered original developer project files. A separately verified
startup/shutdown supplement adds seven entries and seven C files; the combined
reading index totals9,338 records/9,337 outputs and retains the same one failure.
See `recovered-source/verification/recovery-index-20261026.json`.

Prospective corrections, original evidence, changed files and focused outcomes
are tracked in the requested separate [post-decompilation change document](post-decompilation-changes.md).
The preceding validated combined build is `index-DcwY-OKG.js`, SHA-256
`eb34ada6f0ee5613f354fd4f9ca34b0b682fcba0e5173b86e8ed4130f4cde098`, with
PD001–PD015 and the earlier portal correction. Relevant original/source/GPU
checks remain at their recorded identities. The combined build passes two new
isolated Chromium155/SwiftShader checks: 1,345 frame observations across the
natural first intro cut, hidden resource retention, pause/resume and settled
menu; and36 rotating-bridge samples with75.604807 world units of carry,
-8190 heading units and zero local-anchor drift. The bridge fixture replaces
only its test HTTP scene response; it is not earned gameplay. Both checks have
zero JavaScript/HTTP errors and close their browser/server. Two aborted music
requests during deliberate scene skipping are retained in the bridge report;
this is not a claim of zero cancelled requests or a new audio comparison.
Root visually inspected both retained screenshots. Receipts:
`evidence/browser/pd012-dcwy-okg-browser-20261026-a.json` and
`evidence/browser/pd013-dcwy-okg-browser-20261026-a.json`.
No new campaign result or whole-game audiovisual parity is implied.

PD016's later build`index-CsmEoyF-.js` has SHA-256
`402e54574110da3d5976e2557d7fecac0ba1929f645ced10366acd56fafa26eb`.
Its new canonical proxy collision path matches606 original vertices exactly,
with9/9 focused checks and no independent-review findings. Only the affected
production bridge fixture was repeated; it passes36 samples with the same carry,
heading and zero anchor drift, no JavaScript/HTTP errors, and the same two
cancelled music loads at deliberately skipped scene boundaries. Screenshot
inspection and cleanup completed. Receipt:
`evidence/browser/pd016-csmeoyf-browser-20261026-a.json`. The unchanged Dcw
intro/resource evidence above retains its exact build identity. Csm remains retained at its original identity; full campaign traversal remains stopped.

The retained combined PD001–PD021 build is `index-BjW5GLyA.js`, SHA-256
`4b1f36bd064e5413e8bb677c493621e2fc0354b971cd4657c8553d549b9ed8e0`.
PD017–PD021 each have original evidence, a pre-edit proposal, focused source
checks and independent review in the separate register. Exactly eight source
files differ from Csm. The two relevant Chromium155/SwiftShader checks pass:
unchanged Level1 loader integration (40 observations, all four interpolation
weights, original raw metadata retained), and the isolated bridge fixture
(36 samples,75.604807 carry,-8190 heading,zero anchor drift,100 health).
Both report no JavaScript/HTTP errors, missing/pending/unsupported systems;
each retains two deliberately aborted music loads. Screenshots were inspected;
both browser/server pairs closed. Receipts:
`evidence/browser/pd018-bjw5glya-browser-20261026-a.json` and
`evidence/browser/pd020-bjw5glya-browser-20261026-a.json`.
No full suite, Wine or campaign was run, and earlier unchanged checks were not
repeated. These observations do not establish whole-game equivalence.

The retained PD022–PD023 combined build is `index-CeLAj1VN.js`, SHA-256
`47520e12446ee8588ea6c79338f25432dba3e26241779ffd8a4f894201b307bc`,
with PD001–PD023. PD022 has six relevant source checks; PD023 has two, including
four original full-static dispatcher controls. Both are independently reviewed.
Only a new production audio-cache constructor observation was run in Chromium155/
SwiftShader: unchanged Level3 via the asset-inspection UI, exact retained raw
initial bounds and midpoint at tick18, unchanged placement metadata and no
JavaScript/HTTP/missing/pending/unsupported errors. Two deliberately aborted
music requests remain in the report, and both browser/server close. Screenshot
inspection shows a largely dark view; it is not visual-parity evidence. No
waveform/audible cue or campaign result is claimed. Receipt:
`evidence/browser/pd022-celaj1vn-browser-20261026-a.json`.
The earlier loader/bridge, intro/resource and audio-mixture checks were not
repeated and keep their original build identities.

The retained PD024 combined build is `index-SJSFouPn.js`, SHA-256
`ee76d67e0018549da18ac3ecefe7fd4fa8a168a3f87761d1bc57488c0eb7bbf3`,
with PD001–PD024. Only collision.js differs from Ce's product source. PD024's
four focused source checks and independent review pass. One fresh Chromium155/
SwiftShader observation queries the normally loaded menu at tick206, matching
all seven retained original floor fields exactly. Its47 static owners,23 proxies
and normal scripts remain present. It changes no player/storage state. The
tick216 menu screenshot renders normally and was inspected. No JavaScript,
console, HTTP, missing/pending/unsupported errors occur; one startup music80
request is deliberately cancelled during skipping. Browser, debugger and
server close. Receipt: `evidence/browser/pd024-sjsfoupn-browser-20261026-a.json`.
This artificial query is not an observed authored caller or native pixel proof.
No earlier browser/native/full-suite or campaign checks were repeated.

The preceding combined build is `index-C2NBoAdF.js`, SHA-256
`30d75c283c8b8497c9db79d21419e99e72915ba83eb009396a135ac76f9da5d0`,
with PD001–PD026. Only model-draw.js, scene.js and new proxy-display.js differ
from SJS. Eight PD025 and two PD026 focused checks pass, with independent
source review. A corrected isolated Chromium155/SwiftShader fixture passes20
graphics cases, including exact retained-world/reference raster comparisons,
absolute keyed-edge/RGB controls and nonvacuous material-borrowing witnesses.
Retained failed attempts concern fixture setup and server resource use; no
product change or assertion weakening followed them.

One ordinary production Level3 observation passes on this same build:744
canonical and744 local position components match, a visible compiled command
view consumes the canonical attribute, and placement/matrix/player/storage
remain unchanged. No JavaScript/console/HTTP/missing/pending/unsupported errors
occur; only the two known startup music80/100 media cancellations are retained.
The normal rendered Level3 screenshot was inspected. Owned browser/debugger/
servers close. Source/GPU receipts:
`evidence/browser/PD025-PD026-proxy-display-webgl-20261026-c.json` and
`evidence/browser/pd025-c2nboadf-browser-20261026-b.json`.
These establish bounded graphics composition and production wiring, not
original-driver pixel equivalence or full-game semantic parity. No unrelated
suite, earlier native/audio/browser check or campaign traversal was rerun.

## Historical campaign resumption and audio checkpoint,2026-10-26

The following records predate and are superseded by the campaign stop above.

The user resumed full-campaign verification from the latest genuine save.
The prior live Level11 process no longer exists after the environment restart;
its23783 snapshot remains historical evidence. The genuine completed-Level10
Current/Slot1 bytes remain SHA25627f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357.
A separate copy of the earned profile verifies all1026 files/216106219 bytes
before launch. No internal checkpoint or uncommitted progress is injected.

The corrected CcNev4b6 audio checkpoint preserves the exact source/runtime and
focused evidence. Music now uses original4070e0's nonlinear gain curve; ambient
zones auto-start; characters and scenery use original sound ranges and animated
centers; scenery dispatch follows original cached bounds/order; old animation
one-shots retain their tails after their completion link is detached. Source
checks remain scoped:9 music/backend,18 scene/enemy,8 proxy/order and19 final
one-shot/sound checks. These are separate focused runs, not one repeated suite.

Original32 and browser recordings cover the menu, Levels17/18/29/28 and
Bosses2/3. All12 isolated menu gain comparisons are within0.21dB; the old half
music error was11.719dB. Extra Level29/Boss2 music-only comparisons pass within
0.01dB in accepted windows. B9 fixes the Level17 sign center and volume range;
final Cc fixes Level28 conveyor overlap, observing the same4/6 voice counts,
all13 matching centers and raw volume differences at most5.96e-8. Other scene
mixtures, rejected/clipped fits and unmatched combat actions retain their
explicit limits and actual older CUE/B9 build identities. See
[audio results](audio-parity-sample.md), [analysis](audio-parity-analysis.md),
and `evidence/browser/CcNev4b6-validation-index.json`.

The prior audio task's final read-only check matched23783 gameplay/lifecycle/
dispatch state and all ten save hashes. Original installation hashes and all
owned native/browser capture routes were restored. The port remains full color
with unforced device audio rate. This audio checkpoint does not certify the
remaining campaign, every gameplay mixture or unavailable physical devices.

## Historical scoped verification after campaign stop,2026-10-25

The latest user request stops full-campaign checking and preserves Level11 at
23783 while finishing other verification. `verification-without-campaign.md`
tracks that scope. Entries below retain their historical build and runtime
ownership; an old entry called "current" does not supersede the stopped D7 run.
The19-copy preservation manifest is `browser/level11-user-stop23783/manifest.json`.

Latest built xkOLjxtO corrects ordinary pause music/buffer handling against fresh
original32 PCM and instruction evidence. The built pause/menu-preview/focus
case passes with exactly zero music advancement during the four-second pause;
three gameplay sound playheads stay frozen while menu cues remain operational.
All34 relevant audio checks pass. See `pause-audio-port.md`; matched audible
waveform/device latency is outside this bounded check.

The earlier ooNM carry check passes native99/100/101 behavior and73 ordinary
boat-support samples with health100. Seven isolated UI checks pass native pad
navigation, settings/save failures and recovery, and same-profile process
close/reopen persistence. Clean preparation reproduces all2928 asset paths;
all307 byte differences are classified, and explicit encoder threads reproduce
both videos. Focused60Hz/irregular2000-sample histories match. These reports
retain exact original builds/source hashes; they are not rerun wholesale after
the local pause correction. See the corresponding focused audit documents.

Latest Firefox158.0.1 passes23 trusted actions, native menus, gameplay and
save/reload/Continue/manual Load with zero errors or network failures. The
controlled ending fixture passes all four authored shots and masks, with
prepared uninterrupted cuts,81.947seconds of natural playback and final
EXTRA/map save commit. This is not earned Boss5 victory.

The copied static build completes twelve ordinary Level1/map cycles with zero
retained scene graphics or active sound resources. Heap/DOM/cache observations
meet the declared bounds. The raw report remains failed because its classifier
rejected expected music source cancellations; independent offline review and
full2,931-file rehash support a separate bounded acceptance. Positive heap
slope60,759bytes/cycle does not prove absence of a long-term leak. See
`runtime-standalone-resources.md` for criteria, performance and limitations.

The exact source/runtime/evidence is frozen by
`browser/xkOLjxtO-validation-index.json`. The final read-only preservation check
confirms all183 source files match the built-source audit and the genuine
Level11 state and all ten saves remain unchanged. Owned test browsers/servers
are closed; the paused campaign remains intact. This closes the revised
non-campaign verification scope, not whole-game parity.

## Historical browser Boss1: full fight and native outcome agreement

One isolated CRP2wjzP full-fight AV run passes hits981/2666/4401, celebration4597
and map4878 at100health,2lives and zero observed falls/deaths. Its completion
save exactly equals the complete native32 result.1,908fight/221tail observations,
2,290PNG frames and actual48kHz stereo audio are retained; the maximum observed
simulation gap is5ticks with zero browser/network errors. All3→2→1→0HUD stages
are visually checked. Owned browser/audio resources are closed and the genuine
BJLevel09 profile resumes at its unchanged11816 checkpoint.

This is new later-cycle/death/map coverage after the patrol/HUD changes; no
product edit, build, broad test suite or unrelated scene check accompanied it.
Different ordinary input trajectories prohibit matched-input pixel/audio claims.
See [complete browser/native captures](boss01-complete-browser-native-av.md).

## Native Boss1: complete32-bit fight and exact completion save

The original now completes all three hits at observed ticks1025/2758/4395,
celebration4591 and normal map4870 from the exact browser-earned Level6 fixture.
Stable observations retain100health,2lives and zero fall/death counters. The
1,244-byte completion save exactly matches the earlier browser-earned result.
A60-second owned-window/game-only recording and six visually checked stages
show three/two/one/zero boss heads, defeat, celebration and the map. Original
sources and clone state are restored; the owned audio sink is removed.

This is a complete native Boss1 reference, not native-earned Levels1–6 or
matched-input pixel/audio parity.31 crossed reads, a29-tick observer handoff
and unknown capture latency are documented. Only four new capture guard checks
and the refined radial integration case were run; no broad suite was repeated.
See [complete native Boss1](native-boss01-complete32.md) for source retention,
video/audio metadata, the cleanup-helper failure/fix and evidence manifest.

## Native Boss1: captured first-cycle failure in32-bit mode

One bounded original-game attempt now has a30-second640×480/30fps FFV1 video,
game-only stereo48,000Hz audio and987 raw native observations. The launcher/live
mode is640×480×32; the wrapper render resolution remains separate. The owned
audio sink isolated Wine without changing the desktop default. FFmpeg's Pulse
input was16-bit PCM stored as float; this does not imply extra source precision.
Unix/monotonic timestamps permit approximate alignment, not a measured audio
latency or exact synchronization claim. The extracted four-frame contact sheet
was visually checked and shows the original scene, boss, HUD, anvil and pause.

The unchanged external first-cycle controller aborted on ordinary20-point boss
contact at tick722, health100→80 and zero accepted hits. The anvil had armed
before the boss was aligned with it; the observed native starting patrol state
differed from the successful browser trial. No stun/punch or complete fight is
claimed, and this unmatched route is not evidence of a port defect. Five crossed
tick rows were retained but did not steer; maximum stable observation gap was5.
All owned keys were released and the original was paused normally after abort.

Wine then exited normally. Clone INI/control/save bytes were restored, BPP32
retained, all21 originals matched their protected hashes, and only the temporary
audio module was removed. The earned browser stayed frozen at Level08 tick16502
through this window. `reference/boss01-first-cycle32-av-verification.json`
indexes the capture, metadata, audio statistics, contact sheet, trial and cleanup
hashes. At this earlier milestone there was no full native fight; the later
complete32-bit run above fills that gap. Matched browser audiovisual comparison
remains separate. A separate idle setup exposure before this attempt is retained in
`reference/boss01-av32-idle.json`; it is not another controller run.

## Ordinary player trig: targeted numerical correction

Production `index-DjH1NqmF.js` uses the original float32 sine-table coefficients
and exact cardinal entries for ordinary player displacement/root rotation.
All10,240 captured values and65,536 angle mappings match. The existing80
Turn180 XYZ/yaw/phase rows are now exact: the32 remaining position residuals
were table-coefficient differences. The older two blend residuals had already
been resolved by correct float32 cached-control seeding. No additional blend
or PC24 arithmetic change was justified or made.

Ten relevant source checks pass, including existing forward/backward/strafe
and tap/held native traces. The two simulated scheduling fixtures compare
2,000ticks each at60Hz and irregular cadence, with identical state/event/audio
hashes. The181-module production build succeeds. Only two Chromium cases were
run: trusted jump/release/pause/landing and stationary/running turnaround.
Both pass in10.7s, retaining102 and121 observations respectively,100health and
zero browser/network errors. Both turnaround motions supply18 consecutive
yaw intervals matching819 units per tick.

Evidence is `native/player-native-trig-comparison.json`, the named source-test
logs and `native/player-native-trig-two-schedule-comparison.json`; browser
reports, screenshots and results use the `player-native-trig-` prefix.
Exact source, runtime and reports are indexed in
`DjH1NqmF-validation-index.json`. Vehicle, AI, all-scene, Firefox and full-suite
checks were not repeated. This establishes the bounded numerical correction,
not a prior gameplay failure, cumulative drift bound or broader root-arithmetic
equivalence. Earned Level08 remains on frozen0u until a durable boundary.

## Floor boarding: corrected source and targeted integration

Production `index-CUJ2D9ww.js` closes the actual floor-acquisition predicates
left outstanding inCKz. The original query clears an airborne owner, requires
moving/proxy category1, reuses firstFloorY for the mask16 query, and applies its
final gravity/snap to the copied ride pose. A rejected material still affects
the later snap. Complete original45f4b0/444d60/45f320 fixtures yield126 exact
comparisons across both Z conventions. The51 affected source tests pass,
including real proxy category, ordinary/checkpoint retry and player-archive
cache clearing. See [floor evidence](native-vehicle-floor-boarding.md).

Only the affected player and power/ice scheduling fixtures were compared at
simulated60Hz and irregular scheduling:2,000 ticks per fixture/schedule have
identical state, event and audio hashes. Both player state hashes now include
the stored controls. The broad seven-rate/AI/hazard suite was not repeated.
Evidence is `native/boarding-floor-two-schedule-comparison.json`.

The six affected Chromium vehicle cases now have passing results on this
build. The first batch passed five; Level27 stopped on a44-tick observation gap
before boarding, still100health. Its failure/trace remains
`floor-boarding-level27-cadence-*`. Only Level27 was repeated after removing
per-API tracing from the feedback harness. It passed with146 observations and
4–17tick gaps, original class36 effect allocation and the expected supplied
obstacle death. The other five cases were not rerun. All six final scene
reports identifyCUJ2D9ww and have no JavaScript/HTTP errors; three intentional
obstacle deaths and three surviving100health rides match their scoped checks.

The harness retains state observations, error/network records and terminal
screenshots, sends only changed turn-key states and fails gaps over32ticks.
The trace-option configuration diagnostic is also retained. Product behavior
and expected assertions were not changed to make that isolated retry pass.
`floor-boarding-results.json` is the mixed first batch;
`floor-boarding-level27-retry-results.json` is the single-case pass. This is
bounded boarding integration, not six completed courses or earned progress.

Exact source, runtime and explicit evidence are indexed in
`CUJ2D9ww-validation-index.json`. Earned Level08 continues on its original0u
runtime; a failed gap was recovered through ordinary checkpoint retry, with
265coins retained,100health and two lives. No live checkpoint migrated.

## Cached controls and boarding: historical mixed result

Production `index-CKzThVmZ.js` retains the original three movement controls
until the next local wrap, and moves floor/body boarding into their distinct
native dispatcher phases. Its45 original six-update cases compare in both
coordinate conventions:540 cache, phase and animation rows match exactly.
Eighteen final focused tests pass. The earlier102-test affected run passed101;
its one older fixture omitted the preceding cached store. After explicit
seeding, that ten-test file passes separately. No native expected result or
tolerance was changed. See [source scope](native-vehicle-control-cache.md).

The six targeted Chromium vehicle checks passed five: glider, snowboard,
watercraft, spacecraft and extra snowboard. Level27 boarded, but timed out
waiting for its class36 effect and subsequently died on material0 at1974.
Its28 approach observations have54–77 logical-tick gaps and include one20damage
hit. The cause remains unresolved; this is not a six-case pass. Results and
failure/trace are preserved as `boarding-cache-results.json` and
`boarding-cache-level27-*`. No full suite or unrelated browser cases ran.

A subsequent read-only native audit found two floor-admission mismatches:
45f4b0 clears the selected owner above firstFloorY+10, and its mask16 underlying
query reuses the first query's updated floor Y. That snapshot lacked the
contact gate and queried from pre-gravity player Y. Attachment also preceded
the native final floor snap. The laterCUJ fix above resolves these findings;
the540-case fixture deliberately controls owner admission and does not prove
these geometric predicates. This exact source/runtime and its mixed result
are archived in `CKzThVmZ-validation-index.json`. Earned Level08 remains on0u.

## Turnaround ordering: focused follow-up

Production `index-DCRAtiXF.js` moves the authored Turn180 yaw increment after
movement/collision and before input/animation selection, including the attached
and dead paths. Forty original dispatcher fixtures compare in both coordinate
conventions: all80 collision/final-yaw and phase results match. The complete
XYZ comparison retains34 small pre-existing arithmetic residuals, maximum
1.1920928955078125e-7; it is not claimed bit-exact. Eighteen focused source tests
pass. The initial68 collision-yaw and four final-yaw failures are preserved.

One targeted Chromium test passes on this production build. Fresh Normal entry,
trusted ShiftLeft and ArrowUp select both stationary and running turnarounds;
each supplies18 observed yaw intervals matching819 units per logical tick.
The106 frame observations end at100health with no death or browser/network
errors. A150ms UI pause freezes the observed state. See the turnaround fixture,
results and [source evidence](native-player-turnaround.md).

No full source, broader vehicle/browser, Firefox, campaign or rendering suite
was repeated. Their prior scopes remain below. The exact source/runtime and
explicit reports are frozen in `DCRAtiXF-validation-index.json`; the ongoing
earned Level08 course remains on0uLME36y until a durable boundary.

## Vehicle input correction: focused follow-up

Production `index-0uLME36y.js` changes only the vehicle adapter's control source
and airborne-counter use relative toDSZTXMt6. Steering/firing use the filtered
player sample. Slope carry and ground/flight animation share the original
quarter-sampled counter, with the old value used during movement and its new
value at the animation wrap. Forty-seven original instruction fixtures and32
focused source tests pass; see `native/vehicle-input-boundary-tests.txt` and
[the source scope](native-vehicle-kernels.md).

All six affected Chromium vehicle checks pass: glider, crocodile, snowboard,
watercraft, spacecraft and extra snowboard. They use controlled save fixtures
and trusted keyboard boarding. Each allocates its original effect; obstacle
detachment/death checks pass for glider/crocodile/extra, while the other three
remain alive at100health. No JavaScript or HTTP errors occur. These are bounded
boarding/riding checks, not full courses or earned progression. Exact results
are `vehicle-input-results.json` and the six named scene fixture reports.

The earlier1,034-test/25-Chromium controller snapshot remains attributed toDSZ.
It was not rerun for this local fix. Firefox, campaign, rendering and unrelated
save checks likewise retain their prior build scopes. The current production
build succeeds; its source/runtime/evidence snapshot is indexed separately as
`0uLME36y-validation-index.json`.

## Jump and landing controller snapshot

Production `index-DSZTXMt6.js` integrates original ANIMBREAK, jump admission/
timeout, distinct floor-event latches and AnimsWithDelay direction counters.
Independent original-code fixtures cover97 ceiling/latch/graph,331 input/floor/
reset and283 direction-delay cases. The1,034-test source suite passes. Its first
run found one older idle test bypassing the floor producer before a direct graph
call; the corrected fixture supplies that native boundary and keeps its RNG
assertions. The failed report remains `unit-tests-jump-input-initial.txt`.

There are25 passing Chromium checks: the fresh Normal jump/release/pause/landing
check plus24 existing regressions covering five boss entries, both checkpoint
retry paths, three portal cases, save/Continue, input/platform behavior,
material1 ice, speed power and all65 scenes. The jump run uses ordinary New Game
and trusted keys without asset/save/pose writes. Its counter reaches16, retains
14 after the forward bit clears, freezes with all control state during pause,
and returns to0 after landing at100health. See `player-jump-fixture.json`,
`player-jump-results.json` and `jump-input-suite-results.json`.

All seven simulated rendering schedules retain identical full input/delay/latch
state; the new airborne forward release lasts56 observed simulation ticks.
Explicit pause and oversized-gap checks include the new transient fields.
The preserved runtime/report snapshot is `DSZTXMt6-validation-index.json`:
61 artifact files and a complete2,929-file runtime, every copy hash verified.
Development source continued with a separately scoped vehicle-input correction,
so this index explicitly preserves the built runtime rather than attributing
later source files toDSZTXMt6. Original21 hashes remain unchanged.

Firefox and fresh ordinary checkpoint evidence remains tied to the earlierBq
snapshot below; those tests were not rerun for this batch. Following the user's
request, subsequent changes use checks targeted to the affected paths. Broad
campaign, rendering and platform suites are not repeated for each local fix.
Five new native32bpp jump cases are complete:320 same-tick observations and43
crossed-tick rows retained, with4/5-tick observation cadence. Four cases include
cached speed/displacement fields: all275 observed forward scalars match the
runtime helper, including130 delayed-motion rows. The separately declared
three-observation stable-operand subset contains168 rows,61 delayed; reversal
has no stable delayed plateau. Release/repress reaches17. Live airborne timeout
and ceiling behavior remain unmeasured. Native Wine is closed, clone state is
restored and all21 original hashes are unchanged. See `native-jump-controls32.md`
and `reference/live-direction-delay-comparison.json` for scope and evidence.

## Earlier ice and speed-power correction snapshot

Production `index-Bq65D7IE.js` includes the original material1 inertia vector and
powered run animation/timer. The combined source suite passes1014 tests. The controlled timing fixture also passes2,000 state/event samples at125,30,60,
120,144,240FPS and irregular schedules for the new power/ice paths, including
explicit pause and oversized-gap freezing. These are simulated display schedules,
not physical high-refresh hardware tests. There
are19 passing Chromium checks: the17-check regression batch, including all65
scene loads, plus separate authored ice and speed-pickup fixtures. Reports are
`ice-speedup-suite-results.json`, `player-ice-results.json` and
`player-speedup-results.json`, with corresponding logs and detailed fixture JSON.

The Level11 fixture changes only spawn and uses a synthetic Normal current-save.
Trusted forward input enters material1, released input retains8.6083984375 units
of inertia beyond the original root-only integral over86 ticks, then a trusted
turn returns to ordinary floor. Health stays100. The Level18 fixture likewise
changes only spawn, onto untouched type9 pickup78. Powered movement covers
186.6082 units in66 ticks, compared with105.5939 in66 ticks after expiry. A250ms
pause leaves the pose and simulation clock unchanged. Both fixtures have no
browser/network errors. They establish local production integration, not earned
entry or full native course/pixel parity. See [ice](native-player-ice.md) and
[speed power](native-player-speedup.md) for624 and217 exact original-code
comparisons respectively.

The initial speed test's Level1 spawn bypassed the zone trigger that enables its
floor. That invalid fixture fell through the disabled section and reached game
over. Its report, trace and screenshot remain in `player-speedup-initial-attempt/`.
The final Level18 fixture retains every original script and pickup record.

Installed Firefox158 passes23 trusted actions with zero browser or unexpected
network failures in `firefox-Bq65D7IE-validation.json`. The fresh ordinary
checkpoint/death route also passes: checkpoint132, first retained draw133/live
phase0,100health and all17coins restored, lives3→2. Its988 observations include
160 trusted key actions,126 retry frames and185 exact fade samples. The original
500-tick fade and125-tick opening pass; no engine state writes or browser/network
errors occurred (`fresh-checkpoint-Bq65D7IE.json`). The temporary browser/server
are closed. All21 protected original hashes remain unchanged in
`evidence/reference-preservation-ice-speedup.txt`. The immutable snapshot is
recorded in `Bq65D7IE-validation-index.json`.
Physical controllers, mobile/Safari/Windows/macOS and physical high-refresh
hardware remain unverified; neither these fixtures nor the build completes the
campaign or native audiovisual comparison requirements.

## Earlier input and surface correction snapshot

Production `index-7Ff1pqH5.js` passes **1002 source tests and 17 Chromium checks**.
The source count includes five new material 1 inertia evidence tests; that
separate movement implementation is still pending in this build.
The batch includes all 65 scene loads and repeated returns, campaign/save flows,
automatic and placed checkpoint retries, three portal health variants, platform
loading/pause/layout cases, and four new input/descent checks. Logs are
`input-surface-final-run.txt`, `input-surface-final-results.json` and
`evidence/unit-tests-input-surface-final.txt`.

The original executable distinguishes material 5 (`ANIM5`) from the material 1
inertia/contact condition (`ICE`). Correcting the port's mapping removes a false
ice-animation hover above Level 5's chute without changing gravity or animation
root data. The isolated production fixture starts at `[-2300, -32, -2993]` and
uses trusted forward input. It enters `snowbord` at Y−1922.88 with 100 health,
no pending/unsupported handlers, and no JavaScript/network errors. There are
126 recorded frames. The old `CSdXgknD` failure is retained in
`level05-descent-before-fix/`. This is a spawn fixture, not earned progression.
The 48 original-instruction cases and replay/reset distinctions are documented
in [native-player-surface-flags.md](native-player-surface-flags.md).

The input tests exercise held controller Start, navigation and persistence of
options, binding-section activation, abandoned capture, and simultaneous
forward/jump touch cancellation. They use synthetic standard Gamepad API data,
CDP touch and a controlled orientation event, not physical hardware. The first
`TU7z1OEN` batch passed 15 of 16 checks and exposed hidden bindings remaining in
navigation after their section closed. The real-browser diagnostic and failed
trace/source/bundle are retained in `input-surface-initial-TU7z1OEN/`; the final
build excludes those hidden controls. See [input-coverage.md](input-coverage.md).

Installed Firefox 158 passes 23 trusted pointer/key actions on this final bundle,
with zero JavaScript or unexpected network errors. Output is RGB8/8/8 with
stencil8 and the device-default 48000Hz sample rate. Its owned browser and HTTP
server exited; see `firefox-7Ff1pqH5-validation.json`.

A first fresh checkpoint-route attempt stopped advancing at tick4771 with
20 health because the game had automatically paused. Its first paused sample
was at22:14:39.524, during the parallel source suite that ended at22:14:40.629.
The route observer did not resume it and exhausted its110-second bound without
a death. This timing supports CPU contention as the cause; no browser or asset
errors occurred. The failed report and screenshots are retained in
`checkpoint-7Ff1pqH5-paused-attempt/`. The dedicated browser-only rerun passes.

The successful fresh Normal route admits Enter at128 and commits checkpoint132.
After ordinary enemy damage and death it restores health100, all16 collected
coins and lives3→2. Its first retained draw has next tick133 and live phase0;
the next update releases the draw latch. There are1001 observations,186 trusted
key actions,126 retry frames and197 fade samples, with the original500-tick
fade and125-tick opening. No player/save/health/clock writes or browser/network
errors occurred. See `fresh-checkpoint-7Ff1pqH5.json`.

The exact source, tests, selected original-instruction fixtures, production
reports and preserved failures are indexed in `7Ff1pqH5-validation-index.json`.
The separate full runtime copy is `.local/reference/earned-level05-7Ff1pqH5-site`;
all runtime files are copied and hashed. Earned Level5 continues from the durable
Level4 save without transferring the old runtime checkpoint.

All 21 protected original installation/configuration/save hashes remain unchanged
in `evidence/reference-preservation-input-surface.txt`. Full campaign, native
pixel/audio comparison and physical-device coverage remain incomplete.

## Earned Level 5 completion

Frozen `7Ff1pqH5` completes Level5 through ordinary Continue from the verified
Level4 save, without runtime checkpoint/pose/save injection. The windmill, river,
checkpoint, bridge and full chute lead to the authored exit at tick16018. The
world map selects Level6 with six unlocked stages,204coins and3lives. Across
2808 samples health remains100, with no falling/death samples or JavaScript/HTTP
errors. The trace records50 commands and554 trusted input actions. The2103
observed-position chute decisions have a maximum centerline distance105.094
units and maximum observation gap9 ticks.

Ordinary Slot5 and current saves match:1232bytes, SHA256
`f251240be5936fccab2a56d0b4a4adfc7dfdf0d9064fb29eae0f3630856b0028`.
The browser closed normally, and both ordinary Continue and Slot5 passed after
a clean restart (`earned-level05-reload.json`). The closed completed profile is
preserved separately. See `earned-level05-completion-summary.json`,
`earned-level05-course2.json` and [the route journal](level05-playthrough.md).
The old CSd plateau crossing remains historical evidence of the incorrect
material flag; the corrected opening was freshly played. Optional pickups,
native audiovisual comparisons and the remaining campaign are still outstanding.

## Earned Level 6 completion

Frozen `7Ff1pqH5` completes Level6 at tick11274 through ordinary controls. A
boulder killed the first corridor attempt; ordinary retry restored checkpoint1524
and reduced lives3→2. The corrected input harness holds keys across waypoints,
avoiding the observed stop/run delays between commands. All18 corridor targets
and12 lower-bend targets passed with100health. The seven-target pool route took
two20-point hits and reached the authored exit with60health and246coins.

The three continuous traces contain661/440/423 observations and96/58/52 trusted
key actions respectively, with maximum observation gap7ticks. The main trace
retains56 commands,1407 observations and290 actions, including the failed
attempt and retry. One redundant Pause click timed out after the failure handler
had already paused; this harness error is retained. JavaScript/HTTP errors are
empty throughout. No runtime pose, health, checkpoint or storage was injected.

Current and ordinary Slot6 match1,244bytes, SHA256
`322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b`.
Clean-restart Continue and named Load both select boss.01 with seven unlocked
stages,246coins and2lives (`earned-level06-reload.json`). See
`earned-level06-completion-summary.json` and [the journal](level06-playthrough.md).
The closed profile is preserved before starting Boss1 on frozenBq65D7IE.
A cached7F document failed the new build guard before gameplay; same-origin
build-specific navigation then passed the exact bundle and unchanged save hash.
Boss1 then completed all three accepted punches at observed819/2470/4181,
with100health throughout and no deaths. Its three control traces contain956
observations and152 trusted key actions. The original death/celebration/exit
commits the Level08 map at4654 with eight unlocked stages,246coins and2lives.
Current and ordinary Slot7 match1,244bytes, SHA256
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
Both Continue and named Load pass after a clean restart, with zero JavaScript
or HTTP errors. See `earned-boss01-completion-summary.json`,
`earned-boss01-reload.json` and [the fight journal](boss01-playthrough.md).
This is earned port progression; the earlier119 native component observations
remain separate from full native audiovisual fight comparison.

## Earlier entry, checkpoint and bonus boundary snapshot

Production `index-CSdXgknD.js` passes 969 source tests and 13 distinct Chromium
checks. Coverage includes all65 scene loads and repeated returns, save/Continue,
five ordinary gameplay entries and disposal, queued checkpoint admission/commit,
automatic tick0 and manually placed nonzero checkpoint retries, loading-time
pause, portrait/render-scale controls, map stall recovery and three portal cases.
The portal cases return health100/35 and carry parent health65 into and out of
the bonus. They alter only documented response-fixture initialization commands;
they are not earned entrances or completed bonus routes.

Fresh entry initializes its post-script automatic archive without spending a
flag, sets the125-tick placement cooldown, and dispatches tick0 once before the
first presentation. Paused loading leaves next tick1, phase1/draw0 and particle
lastSimulation0. Ordinary nonzero retry retains the completed death draw, renders
restoredT without a warmup, then starts the next real update atT+1. Bonus return
instead dispatches restoredT under the return guard and restores carried health
after that dispatch. Independent original-instruction fixtures establish these
different boundaries; browser checks exercise their production integration.

The initial ten-test Chromium batch passed9 and failed one overly immediate
audio assertion. Its report and trace are preserved in
`entry-initial-audio-failure`. Scene graphics, native voices, emitters and owners
were already released; one completed short cue still awaited WebAudio resume.
The corrected test retains that immediate observation, then requires resumed
audio to settle within3 seconds. All five cycles pass (maximum111ms), with
constant87 decoded buffers. No product audio change was made to suppress the cue.
Logs are `entry-regression-run.txt`, `entry-audio-settlement-run.txt` and
`entry-portal-run.txt`, with their corresponding preserved results.

Installed Firefox158 passes23 trusted pointer/key actions on this exact bundle,
with no page errors or unexpected network failures. It confirms RGB8/8/8,
stencil8 and48000Hz device output without a22050Hz cap. See
`firefox-CSdXgknD-validation.json`.

A fresh Normal keyboard-only route places checkpoint132 (admitted128), collects
17 coins and takes ordinary enemy damage to death. It observes the angel/body
fade through death counter850, then restores health100 and17coins with lives3→2.
The first retained draw has world next133, player live phase0 and particle tick131;
its mesh uses the retained death position. The next real update clears that latch.
All201 sampled fade values follow the500-tick arithmetic, and restored132 starts
the125-tick opening. There are1010 observations,214 trusted key actions and no
JavaScript/HTTP errors. No player, health, save or simulation state is injected.
See `fresh-checkpoint-CSdXgknD.json` and its run log. This is browser integration,
not matched native pixel/audio equality.

Exact source, tests, native boundary fixtures, production bundle, reports and the
initial failed assertion are preserved by `CSdXgknD-validation-index.json`. The
full runtime copy at `.local/reference/earned-level05-CSdXgknD-site` is separate
from later builds; its asset files are copied, not linked. The next earned route
starts Level5 from the verified Level4 save. Full campaign, optional content,
native audiovisual parity and physical-device coverage remain incomplete.

## Latest cinematic and earned-route evidence

Cinematic production `index-j3DdxKEk.js` passes914 source tests and eight
Chromium tests: all8 unskipped intro shots, all4 unskipped outro shots, and six
platform/campaign regressions. Intro closing starts at556; the final outro
closing starts at3716. Only the first outro shot opens a mask. The outro test
uses a synthetic save and appends the original `vNext` command to boss05's
initialization, then exercises the real ending/map/save path. It does not
establish earned boss or campaign completion. Zero JavaScript/HTTP errors;
exact bundle and25 hashed files in `j3DdxKEk-validation-index.json`.

Separately, the genuinely earned Level4 course3 on frozen `CY6SjLO1` completes
at38582 and unlocks Level5 with190coins/2lives. It includes the cave, cradles,
pillars, boulder,33-section collapsing bridge and final climb. Its350 commands,
5641 samples and1452 key actions contain zero JavaScript/HTTP errors; the
successful course records no death/fall and minimum health20. Clean browser
restart verifies ordinary Continue and Load Slot4. Current/Slot4 native saves
are1220bytes with SHA256
`30f4580989e7a85d52337693472389a2082372946785b402dc77837d57ecb69d`.
See `earned-level04-completion-summary.json`, `earned-level04-course3.json` and
`earned-level04-reload.json`. Offline route plans never changed live state;
this older frozen build is distinct from current source validation.

The player-phase, bonus-return, queued-checkpoint, retry and first-entry changes
are validated in the newer snapshot above. They remain excluded from the older
cinematic and browser snapshots below.

## Earlier broad validated snapshot

`index-Chvqe3gB.js` passes905 source tests, eight production Chromium checks
and23 trusted Firefox158 actions, with zero JavaScript/network failures.
The production batch covers all65 scenes and repeated returns, portal entry
and trusted bonus return, save/Continue, five-load resource disposal, ordinary
controls, portrait layout, render scale and real stall recovery. The portal
fixture has29 entry and60return elapsed samples, including zero scale; its
parent archive retains the correct floor position at tick126. That fixture
changes the initial spawn and applies one original zone-enable command; it
does not count as earned bonus progression.

All60 isolated real-asset SVG mask cases pass across both original models,
opening/closing and4:3/wide/portrait views, including opaque bounds, apertures,
paused resize, input pass-through and disposal. Fourteen isolated player WebGL
cases also pass, including the unit-sized hurt shell at body scale zero.

A fresh keyboard-only route places checkpoint128 and deliberately takes
ordinary enemy hits. The corrected retry remains dead through observed
counter849, then restores health100,16coins and lives3→2. Its197 fade samples
match500-tick byte-alpha arithmetic, and the restored scene starts the125-tick
opening mask. No runtime/player/save state is injected. Exact native gates
are covered by independent dispatcher fixtures; this browser run is not a
native pixel/audio comparison. Evidence has991 observations and no errors.

The exact bundle and37 hashed files are preserved in
`evidence/browser/Chvqe3gB-validation-index.json`. Actual output remains
RGB8/8/8, stencil8 and48000Hz. Native audiovisual comparison, full campaign/optional content and physical-device
coverage remain incomplete. Later cinematic results and the separately frozenCY6
earned Level4 completion are recorded above.

## Earlier UV and HUD snapshot

`index-CMecMehb.js` passes875 source tests,19 production Chromium checks and23 trusted Firefox158 actions, with zero JavaScript/network failures. The Chromium batch includes all65 scene inspections with repeated returns, active gameplay startup in all12 scenes affected by camera-normal UVs, ordinary save/Continue and five-load disposal checks, keyboard movement/pause, portrait controls, render scale/settings, and the real650ms world-map stall. These active entries use isolated seeded saves; they are not earned progression.

The isolated original-art presentation checks also pass two authored UV owners (static and moving, including explosion cache retention/reactivation/disposal) and nine HUD panels. The HUD check uses36 loaded images and production player/damage/pickup code; health crop, healed entry/respawn before a tick, hurt versus life-award icon timing, boss/bonus visibility and frozen draws pass. Native fixtures separately match440 health updates,130 life-icon selections and10 damage gates; the early damage gate now inherits the release flag. Actual device output remains RGB8/8/8, stencil8 and48000Hz without a source-rate cap.

Exact build, logs and37 hashed evidence files are preserved by `evidence/browser/CMecMehb-validation-index.json`. Portal departure, vehicle banking, Boss3 crossing and transition-mask work followed this older snapshot and are excluded from its results. Earned Level4 recovery and optional entrances remain separately journaled; complete campaign and native audiovisual/device parity remain outstanding.

`index-B6YGyUWb.js` adds a successful bounded production portal fixture:26
entry and60return elapsed states match position/scale arithmetic, including
zero scale. The parent archive is captured at tick126, after departure and
ordinary floor correction; trusted bonus return resets the leave latch and
remains alive/grounded through tick303. Nine hashed evidence/build files are
in `B6YGyUWb-validation-index.json`. The fixture moves only the Level1 spawn
and applies its original zone-enable setup command; this is not an earned
entrance or bonus completion. The first failed spawn-only fixture is retained.
The full CMecMehb regression above does not cover this newer build.

## Prior validated snapshot

`index-d7GSns6o.js` passes857 source tests, four focused Chromium checks and23
trusted Firefox158 actions with zero JavaScript/network failures. The corrected
world-map test blocks the main thread650ms, verifies unchanged logical audio
time during automatic pause and700ms paused intervals, and resumes through
both pointer and keyboard without catch-up. The earlier pyUgsYxw batch passed
14/15: all65 scene loads, campaign/save/disposal, six space entries, both
Level15/22 vehicle boarding cases and ordinary platform checks passed. Its
failed map test exposed a stale pause notice blocking the Menu button after
resume. The notice now clears and status text cannot intercept pointers; the
failure trace is preserved in `build-pyUgsYxw`.

Isolated source fixtures also pass eight player GPU cases, nine reflection
cases and four real Chromium OfflineAudioContext renders. At48kHz and96kHz,
the shipped31.84ms tick sound matches its complete decoded PCM exactly after
either per-tick or five-tick-batch delivery (maximum residual0). This is not a
physical96kHz device test or a native audible-mix comparison. Real-time device
contexts use48000Hz, RGB8/8/8 and stencil8. Native reference images confirm
32bpp water reflections and helmet/bottle draws but are not frame-aligned
pixel matches. The source/test/build evidence is hashed and copied under
`evidence/browser/d7GSns6o-validation-index.json`; its predecessor index retains
the earlier batch and failure. Earned progression remains separate and incomplete.

## Acceptance criteria for further native comparisons

1. Use identical source edition, difficulty, starting save/level and tick-aligned action sequences. Record source hashes, tick phase and original input polling boundaries.
2. Require equal discrete state transitions (animation, pickup, damage, checkpoint, death, unlock, save fields) on the same native tick unless an explicitly measured input-sampling phase explains a bounded difference. Do not loosen tolerances to hide drift.
3. For recovered arithmetic on matching unobstructed inputs, first compare positions/turning within0.1 original world unit and1 angular unit at each125Hz tick. This is an initial numerical target, not a passed result. If native single-precision accumulation needs a different tolerance, record its measured magnitude and cause before changing it.
4. Compare tap/held jump height, apex time, airborne duration, landing coordinates; ground contact, edges/ceilings/moving surfaces; hit/knockback/invulnerability; AI/hazards; checkpoint and vehicle behavior independently. Missing systems cannot pass scheduler tests by omission.
5. Render replay at30,60,120,144,240FPS plus irregular schedules must produce identical simulation records for a shared tick-indexed input stream. Actual display testing is a separate result. Long suspension must pause with no invisible catch-up and no stale inputs.
6. Visual comparisons need the same source camera/aspect, tick and graphics settings. Check mesh orientation/scale, UVs, transparency, actor pose, camera composition and visibility before comparing pixel metrics. Wrapper resampling and color differences must be measured separately.
   The user's2026-10-23 instruction explicitly excludes reproduction of the original16-bit display limit: compare content and lighting without requiring the port to recreate reference framebuffer quantization/dithering.
7. Verify asset preparation from explicit sources, clean build and production runtime via HTTP with source directory inaccessible. Record browser console/network failures and source preservation after native testing.

## Cumulative validation history (2026-10-23)

- Original source/configuration protected by21 digests; the latest preservation check after floating-point captures passes all21. Native validation uses a copied prefix and a verified640×480 Wine desktop at(400,100); all owned Wine processes are closed and the clone current save is restored byte-for-byte. Isolated Xvfb launches failed and are not a validated recipe.30/60FPS wrapper caps enabled bounded host-window tests after an uncapped paused-timer deadlock, but a pause recurrence means they are not a proven universal workaround. These are reference-only settings, not browser rendering caps.
- All65 map files and303 models are decoded, with2,979 PAK identities retained. `evidence/assets-validation.json` currently reports0 errors and17 explained warnings (11 unreferenced textures,6 invalid shipped sound definitions),69,440 original normal faces and11,226 object states. It also records422 enabled enemy records,176 excluded records and344 model sound cues. The20 Python converter tests pass, including all53 authored camera archives. These counts describe conversion/link coverage, not implemented behavior.
- The saved full JavaScript run (`evidence/unit-tests.txt`) passes474/474 tests after native archive/retry ordering, player idle selection, electrical ambience and fall recovery. Historical pre-PC24 fixture results are not the current parity authority.
-750 unobstructed native XZ samples match float32 exactly;240 native jump samples match animations and stay within0.0000153 units. Home/Look camera replay stays within0.000244 units and1 native angle unit. See `evidence/native/controller-comparison.json` and `camera-comparison.json`.
- `tools/validate_timing.mjs` compares a125Hz baseline with30/60/120/144/240FPS and irregular schedules for16 seconds. Each of three controlled fixtures produces2000 bit-identical state/event samples across all7 schedules: player/camera/pickup/power/death/events; AI/combat/anvil/boss/shadow caches; and electricity contact/jitter/mode1 drain plus cork flight/player/wall/expiry. The second fixture injects vulnerable boss phases and uses synthetic models; the third explicitly resets health. Clear/fixed collision adapters isolate timing. This is scheduler coverage of implemented code, not additional native parity, complete arenas/vehicles, rendered effects or actual high-refresh hardware validation.
- The latest Chromium platform/campaign/credits batch passes5 tests with0 unexpected failures. Platform coverage includes startup order/skip, fresh-menu eligibility, resolution25/100/200%, settings persistence, movement/jump/pause, portrait controls and touch cancellation. Campaign coverage includes checkpoint consumption, Look, BackToMap rollback, named save, reload, Continue through map and entry inventory/health resets. Credits coverage includes original page text, Enter and pointer Next, Escape/focus restoration, continuing scene ticks and the same music element/source advancing without restart.
- Installed Firefox158.0 on Linux passes the independent production-snapshot BiDi flow with23 trusted pointer/key actions: startup skip/menu WebGL2, Normal level1, checkpoint placement, movement, map, named save, reload, Continue, manual slot load and level entry resets. There are0 page errors and0 unexpected network failures. One intentionally replaced music request reports `NS_BINDING_ABORTED` and is retained separately; the corrected audio cancellation handling leaves the status empty. The1280×960 headless profile is isolated; its WebGL renderer string is privacy-masked. Owned browser/server processes were verified closed. See `evidence/browser/firefox-validation.json` and `docs/firefox-validation.md`; no audible synchronization, full campaign, mobile or cross-OS Firefox claim.
- The separate unskipped in-engine intro test passed all8 scenes in shipped order, with0 console/page errors. The source timeline totals7112 ticks/56.896s; the captured browser wall duration was57.746s including transitions/loading. The startup videos were skipped for this test. It does not establish audible synchronization or a native/browser pixel comparison. See `evidence/browser/intro-playthrough.json`.
- Corrected native level-1 enemy replay covers 16 records across 128 observations spanning 492 ticks. Under the measured PC24 arithmetic, XZ, yaw and path fields match within the explicitly allowed two-tick asynchronous-read window; raw mismatches are retained. Y, collision, chase and contacts are excluded. The separate 2,048 original-instruction patrol cases match exactly. These bounded comparisons do not establish full AI parity; see `evidence/native/enemy-comparison.json` and the enemy precision reports.
- Native boss1/anvil capture uses a synthetic clone-only Normal save selecting index6, not played progression. It records idle patrol, wait/fall/impact,25-damage anvil/player bounces and a lure sequence where the anvil exposes state0x41 and a punch raises hits0→1 of3. Subsequent death/retry resets hit count; natural game-over deletes clone current.sav. The777-observation lure trace and input log are recorded in `evidence/reference/boss1-observations.json`. At30FPS several logic ticks occur per display frame; event timestamps are first observed and shared reads are non-atomic. The seeded component replay covers119 observations over ticks1732–2186, with maximum position errors0.00000155 units for the boss and0.00007810 for the anvil and no compared discrete-field mismatches (`evidence/native/boss1-comparison.json`). It interpolates captured external player/camera poses, supplies the successful melee window at1812, uses the native flat arena floor and permits a preceding-two-snapshot actor-clock window for non-atomic reads. It is not an input-driven end-to-end replay. The complete boss fight remains untested.
- The repeated Chromium graphics audit passes all65 scenes and5 repeated loads with0 errors; menu resource counts return consistently after unload; exact counts are recorded per build in `evidence/browser/scene-load-audit.json`. The five boss save-fixture smoke tests each pass250 idle ticks with original models and no404/errors. These are scene/startup checks with synthetic saves, not normal progression, combat success or victories.
- Native boss4 capture records962 idle observations and450 button observations using a synthetic clone-only Normal save at index23. It captures charge reaching2700, mode1 beam ages1–7 paired with health19–13, natural death/retry, and the button disabling power, draining charge to0, opening a239-tick vulnerability window and recovering. At30FPS the original electricity manager can skip extra accumulated four-tick batches; observed beam ages occasionally span5 logic ticks. The port's regular four-tick updates are an explicit frame-independent normalization. No successful boss4 punch or victory was tested. See `evidence/reference/boss4-observations.json`; the initial-scene screenshot spans native ticks251–293, not an exact pixel-comparison instant.
- Live original-game hardware breakpoints confirm x87 control word0x007f (24-bit, nearest/even) at player, collision and particle updates. The10240-entry live trig table instead matches higher-precision initialization exactly. Canonical emulators now initialize trig under0x027f, then switch to measured0x007f for gameplay. Linux syscall state0x037f and fresh-Unicorn defaults are not substitutes for this measurement. See `docs/native-floating-point.md` and `evidence/reference/fpu-runtime.json`.
- Corrected original x86 vehicle fixtures cover6 shipped profiles and3 difficulties,126 one-step cases and18×512=9216 cumulative samples. After measured24-bit rounding corrections, all126 one-step cases and9216 cumulative samples match numerically exactly, including position, velocity, strafe, bank and integer angles. Earlier exact53-bit results are explicitly retained as sensitivity artifacts. Only animation helpers are stubbed; external yaw/air-rise inputs are controlled, with no course collision or input polling. Current `vehicle-motion-comparison.json` is authoritative.
- Ice/slope native-instruction fixtures cover155 control/movement cases and216 mode-selection cases. All216 discrete mode selections and all155 control/movement cases match numerically exactly after shared24-bit arithmetic and native roll truncation corrections. Floor/material/grounded/previous-motion inputs are controlled; this does not validate a complete sliding level. See `sliding-comparison.json`.
- Projection now follows0x495230 and measured native focal values: default focalX320/focalY300 at640×480; menu horizontal45degrees quantizes to angle8192 and equal focals772.54834. The corrected projection passes focused tests. Exact camera/scene/tick pixel parity has not passed.
- The current production output is approximately728MiB including prepared assets. Complete parity remains unverified; later source changes require a fresh build before delivery.

- Push overlap matches 223 original-instruction queries and eight translated shipped meshes. Ledge queries match 529 face cases; 138 catch cases in both coordinate systems match eligibility, query arguments, transition and root alignment. The catch fixture supplies explicit edge/floor/sphere results, so full moving-platform/ledge routes remain separate. See `native-pushing.md` and `native-ledge.md`.
- The shared particle pool matches original allocation/reuse and simulation/fast/render traversal fixtures. Quake, ring teleport and impact smoke compare original constructors/initializers/updates, shared RNG, light and rendering fields under PC24. Bomb/lava/trail and impact kernels are also integrated with source-backed fixtures. Initial mixed-scene visibility gates and missing dependent effects remain listed in `native-particle-scheduler.md`; this is not comprehensive pixel/RNG parity.
- Native sound pitch matches 27 original frequency conversions. Source-cursor component replay, one-shot duration, moving positions/ranges and browser playback-rate updates pass focused tests. Native checkpoints do not archive global audio voices; actual archive loading now retains current voices except sounds stopped/restarted by particle destruction/construction. Audible parity and native resampler coloration remain unverified (`native-sound-pitch.md`).
- A fresh Normal level1 run completed through trusted input, with50coins, a natural checkpoint retry, glove combat, cave platforms and marked ledges. It reached zone_end at tick16840 and the ordinary Level2-selected map by16962. Reload/Continue retained the same earned map state. Evidence: `fresh-level01-attempt2.json`, `fresh-level01-progression.json`, `fresh-level01-completed-storage.json` and completion/reloaded screenshots in evidence/browser. The snapshot was index-DSwgMJJq.js, predating the latest effects/checkpoint changes; it is not a current-build full-campaign certification. The first unsuccessful attempt with three retries then game over remains preserved separately.

- A separate mixed-particle scheduling fixture passes all seven schedules with2,000ticks each and bit-identical full-state/audio-command hashes, including full component snapshot restoration, two RNG streams and dynamic children. That replay snapshot deliberately differs from the original named-emitter checkpoint archive. It now includes footsteps, cold breath and player smoke with prescribed poses/animation. A fixed floor, prescribed player poses and moving camera with cached native bounds keep this separate from native scene/device parity (`evidence/native/particle-render-schedules.json`).
- All31 main-game entries pass full-player/AI/script/effect startup checks with125idle ticks and no page/network errors or unresolved event handlers. Each report is `evidence/browser/gameplay-entry-<scene>.json`; these use seeded current-save records and do not establish normal unlocks or completion. Latest snapshot:index-Sz0-0Ekm.js; the complete platform/campaign/main/bonus-entry batch passed57/57, including five ordinary gameplay-load/disposal cycles.
- Checkpoint suspension matches50 native branch cases and13 ordered dispatcher traces; integration tests verify paused world animation/scripts while object expiry and quarter interpolation continue. Ordinary saved-checkpoint loads and bonus returns start the183-tick window; fresh starts and retries without a checkpoint do not. Player/camera/pickups remain active. See checkpoint-suspension.md. The fresh CT7u0og9 UI-only respawn validation below passed; exact suspension boundaries remain source/unit scope.
- Per explicit user instruction, port audio keeps original WAV content and uses the browser/device output rate. A backend regression verifies that even a96,000Hz device rate is retained without a constructor constraint. Native effect-buffer downsampling is intentionally omitted; see intentional-differences.md.

## Coverage boundaries

| Environment | Actual coverage |
|---|---|
| Fedora Linux native Wine11.15 + D7VK-XP | Copied-prefix startup/menu, fresh-save behavior, normal entry, pause/map/manual-save overwrite, movement/jump/camera/enemy traces and bounded first-boss/anvil vulnerability/punch and fourth-boss charge/button/beam |
| Linux in-app Chromium, GPU | Manual startup and original-scene visual inspection |
| Linux Chromium headless, SwiftShader | Automated platform smoke tests; current result JSON is authoritative |
| Phone portrait viewport emulation |390×844 layout test; not a real Android/iOS device |
| Android Emulator (AVD Medium_Phone_API_36.1, x86_64/KVM, host GPU), Chrome 153 | 2026-10-28 performance probe of level.01 with CDP CPU throttling 1–6× and a forced WebGL context loss/restore (`evidence/browser/android-perf-20261028/`). Desktop-class CPU/GPU behind it; not a physical phone |
| Fairphone 5 (Android 15), Chrome 156, Adreno 643 | 2026-10-29: real device over USB. Found and fixed black squares around keyed sprites (PD098), verified on coins in level.01. No full gameplay or touch-input pass recorded on the device |
| Linux Chrome 145 headless, emulated 800×360 phone at DPR 2, 8× CPU throttle, SwiftShader | 2026-10-31: level.01 on `index-C5H87eci.js`, 41.5–45.1 fps standing and 31.3–34.4 fps running at 125 ticks/s on a quiet machine (`evidence/browser/mobile-perf-20261031/`). Compares builds; does not predict a phone. Level 1 only |
| Windows/macOS/iOS browser, other physical Android devices | Unverified |
| Linux installed Firefox158, headless WebGL2 | Original menu/level1, trusted movement/checkpoint, map/manual save/reload and entry resets |
| Playwright WebKit (build 2370, WPE WebKit 2.55, Safari 27.2 UA), Linux headless | 2026-10-29 against the live site https://games.nostalgiarealm.com/kao/ (build index-DeBn_U0R.js): desktop 1280×800 and iPhone 13 emulation each ran startup → intro → menu → level.01 with no failed requests and no HTTP error responses (the logged resource count of 250 is the browser's default resource-timing buffer limit, not the total number of requests), no console or page errors, no missing models, 125 ticks/s, forward movement (keyboard; touch stick on iPhone); both startup movies decoded and played unmuted; touch overlay shown in portrait. One "rendering interruption" auto-pause per run (headless; not seen as a site fault). iPhone emulation left the AudioContext suspended after synthetic taps. `evidence/browser/webkit-live-20261029/` |
| Real Safari (macOS/iOS) | Unverified |
| Physical game controller / high-refresh display | Unverified |
| Normal campaign through ending / optional content | Incomplete implementation; not tested |

No comprehensive performance, memory-leak, sound synchronization or full progression result is claimed. Those checks remain open and are distinct from asset and unit-test successes.

The active Wine reference has now been changed through the original launcher to640×48032bpp at the user's request. New comparisons use that baseline; older16bpp images remain historical evidence. The Chromium platform/campaign checks passed4/4 on build index-B_5G4FYw.js. The actual WebGL context reports8/8/8RGB bits and the unforced browser AudioContext reports48,000Hz (`evidence/browser/output-formats.json`).

All21 optional bonus-scene gameplay entry checks also passed on index-Z6p9_Ly9.js, alongside the31 main entries. Those bonus checks route a test progression entry to each scene; they are bounded entry checks, not normal bonus-entry/return completion.

Build index-C5IDb0Yk.js integrates snowboard42 rendering, dynamic ice/slope/lava emitter producers and the corrected proxy rotation order. The original matrix comparison covers2028 cases, including every2001 shipped proxy placement; normalized residual is at most2.06354e-7 against a declared5e-7 tolerance. Matched32bpp tick502 recapture reports0 browser errors. The central tree maxobj12 vertex residual fell from258.229 to0.707725 world units. All seven selected proxy animation frames match. Remaining residuals include up to11.159units on ROS3 and an18-unit smoothed camera-yaw difference; native last-presented geometry may precede the sampled logical tick, so these are not declared pixel-exact. See `evidence/reference/foliage-32bit-comparison.json`. The mixed-particle timing fixture now includes snowboard spray/ribbon; all seven2000-tick schedules agree exactly.

Native checkpoint reconstruction now preserves only named particle descriptors and recreates eligible groups, retaining global RNG/jitter/history on archive load. Full retry separately resets initial effects, resets the hero, runs the initial script, then loads a checkpoint and resets the hero again if present. The source-derived integration test verifies that order, disappearance of unnamed effects, fresh particle ages and correct clock rewind. The fresh CT7u0og9 live retry passed through168 trusted key actions and1023 read-only samples, with0 browser/network errors. Checkpoint tick124 rewound to125 in the first observed respawn sample, health returned to100, lives3→2,16coins remained and the original enter animation played. Suspension was observed at offsets35..183 and absent at189; exact4..186 boundaries remain source/unit scope. See `fresh-checkpoint-respawn.json` and its screenshots. Bonus return now restores the original26-byte player archive semantics: pose/yaw, reset to maximum health, then carried inventory; transient animation/speed/particle handles and saved RNG are excluded.

The authored-camera correction is now verified live on index-Z6p9_Ly9.js: fresh UI at tick502 matches the saved32bpp native reference exactly in all three position components and all three packed angles, with0 browser errors (`evidence/reference/camera-authored-browser-comparison.json`). This resolves the previous18-unit camera yaw difference without changing the smoothing formula.

The mixed-particle fixture now includes a moving camera and actual cached native visibility predicates/bounds. All seven2000-tick schedules still agree exactly, with nonzero culling samples. Unknown bounds cause the fixture to fail rather than silently passing. Native source fixtures verify1136 matrix/plane/predicate cases and94 constructor-bound cases.

Build index-GbmWgjkx.js passed5/5 platform/campaign checks after electrical ambience integration. Across five ordinary gameplay entries and Back to Map transitions, every post-disposal sample reported0 GPU geometries,0 GPU textures,0 audio voices and0 decoded buffers. Live entry texture counts vary because animated textures upload lazily. This is bounded renderer/audio-counter coverage, not a heap profiler or long-session leak certification (`gameplay-load-resources.json`).

The earned Level2 route exposed missing abyss recovery. The32bpp original reproduces the same gap and uses a separate fall timer while health remains100. The fix is included in index-Sz0-0Ekm.js;73 original-code counter cases and the retry/camera integration tests pass. See native-fall-recovery.md for exact predicates and live evidence. The earned browser-route replay passed: checkpoint7404 restores to first observed7405, health100, lives3→2 and57coins retained. The remaining Level2 course subsequently completed on Sz0-0Ekm through the cave button, raised final bridges and exit, with93coins/3lives/health80 and exactly three main levels unlocked. The course2 journal preserves both prior failed attempts and the final ordinary BackToMap retry.

Electrical/laser/shield contact24 and final-boss cork impact children are now connected in source. The58 focused contact/audio/archive tests pass (`evidence/effects-contact-audio-integration-tests.txt`). Cork producer fixtures cover seven original cases plus original flash initialization in both coordinate systems; manual pan covers60 original sound cases with identical integer DirectSound balance. These additions are included in production CjZJtEMz; they do not certify a completed boss fight.

Production CjZJtEMz validates the separate death angel in a fresh UI-only checkpoint route:220 trusted key actions,897 observations, health100→0→100, lives3→2 and17coins retained. Angel/body alpha and hidden hero shadow were observed during death; reset restored the visible opaque hero and hid the angel. No browser/network errors occurred. Evidence: fresh-death-angel.json and screenshots. Source coverage adds1080tick states,33presentation cases,32dead-body root cases,80transition-root cases and4camera-origin cases. Seven2000-tick full-player schedules, including death root/camera/audio, match exactly.

On that same build, all five platform/campaign checks pass. The extended six-vehicle presentation batch also passes: each original effect class is allocated after trusted boarding, with no pending systems or browser/network errors. Releasing controls for125ticks causes glider/crocodile/extra-snowboard obstacle deaths; their recorded spheres match supplied map/proxy faces, and mode2 displays the128-alpha angel. These are deliberately bounded boarding/release fixtures, not completed courses. The32bpp Wine glider release also reaches deathMode2 at the same obstacle neighborhood, within a different input-release/sample phase; it is not an exact tick replay. See vehicle-presentation-tests.txt and reference/level03-glider-release-32bit.json.

Production index-DOU_aJcz.js passed all63 platform/campaign/main/bonus-entry/extended-vehicle checks in4.2minutes (`water-enemy-entry-tests.txt`). Its separate fresh UI checkpoint-death route preserved16coins and restored100health with lives3→2 and the enter animation; the angel faded in and reset correctly (`fresh-water-enemy-respawn.json`). The later594-test source suite passes; anvil28, shield sparks16 and glove49/run-smoke51 integration is being validated separately before the next production build. These entry and effect checks do not replace the unfinished normal campaign or optional routes.

Production index-I3oMd4UJ.js includes anvil28, shield sparks16, glove49/run-smoke51 and their source lifecycle wiring. All611 unit tests pass. The mixed-particle replay now includes those classes and their retained globals; all seven2000-tick rendering schedules have identical state/audio hashes (`native/particle-render-schedules.json`). The scope remains prescribed positions/animations, cached visibility and component replay, not native audiovisual or full physical-device parity.

The I3oMd4UJ focused16-check browser batch passed15checks; Level27's feedback-steered boarding timed out during concurrent browser playthroughs. The retained trace has only8 steering observations, separated by264–556logicalticks (`level27-concurrent-steering-failure.json`). With both playthroughs paused, that same production check passed in18seconds (`level27-isolated-retry.txt`). The failed batch remains recorded; this is a successful isolated retry, not an unqualified16/16batch claim. Future failed vehicle checks retain their approach/state/errors automatically.

Character-configured trail17 and player stun45/hit46 orchestration are integrated in source. Their focused33-test integration batch passes; mixed effects still produce identical state/audio hashes across seven2000-tick schedules. Production rebuild and normal visual/route coverage for these latest additions remain pending.

D-KEuouL builds successfully with637 passing unit checks. The expanded mixed-particle timing replay includes real character attachment17, stun45/hit46 and boss47/52; all seven2000-tick schedules retain identical state and audio-command hashes. Menu birds/sharks now follow the ordinary enemy-update path with the original disabled-hero sentinel, and source fixtures cover57 dispatch cases plus four shipped actors. Browser menu animation now passes together with all ten platform/campaign/boss regressions (11/11 in55.8s; menu-boss-lifecycle-tests.txt). The separate32bpp native menu capture replays367ticks within the declared two-tick asynchronous-read window; attachment poses differ by at most0.000547units after one adjacent-key alignment. That capture also exposed a missing initial actor dispatch, so startup phase parity remains open. Enemy world archives preserve the live AI RNG and previous hero position; a full reset separately restores the original post-reset AI seed state. Glove XYZ/run-smoke count and previous hero position use process-owned state across scene replacement.

The D-KEuouL fresh empty-profile death/checkpoint route also passes:16coins survive, health0→100, lives3→2, and checkpoint128 reloads at129 with the source enter animation. The angel/body fade and shadow suppression reset correctly; no browser or asset errors occurred (`browser/fresh-menu-boss-respawn.json`). This verifies another ordinary retry after the process-global and enemy-archive changes, not full campaign restoration.

Production PUEsgBzI passed all11 focused menu/platform/campaign/boss-entry
checks in55.9seconds (`browser/boolean-shield-integration-tests.txt`). Its
667 unit checks and all seven2000-tick mixed-particle schedules also pass.
The latter now includes shield26, flying-boss rain0 and differently scaled
impact46 emitters; positions, floor probes and animation frames remain
controlled inputs, so this is deterministic component coverage. The earned
Level3 replay on this build has now passed both pressure plates, depressed
the central button and crossed both gates. The western course and level exit
remain in progress.

Production Bf7Azv-y adds scripted camera paths/controls, character depth fade,
sea rendering/activity, Continue and object attack-range script commands.
The preceding full source suite passed694 tests. The build's19 focused
browser checks passed in1.2minutes, including all nine enabled sea scenes,
five boss entries, ordinary menu animation and platform/campaign checks
(`browser/script-sea-render-tests.txt`). Entry checks now also reject shader
and other browser-console errors. Read-only rendering observations verify
nonempty sea geometry on its separate pass, shared enabled/active state and
finite wave positions; all entries report no pending/unsupported systems.
The original drawing order is world (including pickup shadows), sea,
particles, then hero shadows, sharing depth. Screenshots retain the bounded
entry viewpoints; this is not a live native/browser pixel comparison.

The corpus audit additionally resolves all7,959 commands/80 verbs and479
correctly typed references against production handlers, across65 prepared
scenes and every difficulty branch. It does not execute the actions or prove
full campaign behavior. See native-script-coverage.md and native-event-controls.md.

Production `index-NN0UNvCR.js` adds character shadows and original sun/moon/nebula sky sprites. Its710-test source checkpoint and13 selected browser checks pass (`browser/shadow-sky-integration-tests.txt`,2.3minutes). The batch includes all65 scenes plus five repeated returns, all eight unskipped intro scenes, menu/platform/campaign flows and five active boss entries. All22 active moon quads are present in19 sky-enabled scenes (bonus20 disables its three additional authored descriptors); shadow registration and GPU rendering cover all four source types. Boss1/2/3/4 entry observations include visible shadows; the boss5 entry viewpoint has none visible. No console, page or asset errors occurred. Five normal scene exits release all GPU geometries/textures and audio voices. Actual output remains RGB8/8/8 and48,000Hz, now with8 stencil bits.

The scene-inspection screenshots show bounded entry viewpoints; several sprites/casters are outside those views or occluded, so those images do not establish a visual match. Native geometry/material fixtures and original-model projection are documented separately in `native-character-shadows.md` and `native-moon-sky.md`. Native/browser pixel comparison, particle renderer order and original fog interpolation remain further work.

The earned Normal Level3 course is complete on Bf7Azv-y. Its authored exit selected Level4 with exactly four unlocked entries,121coins and1life; final health was80. Continue and ordinary Slot3 reload retained the same map state. The course records6,603 observations,1,332 trusted key actions and327 harness commands with zero JavaScript,HTTP or UI errors, including three ordinary checkpoint rewinds. See `browser/earned-level03-completion-summary.json`, `earned-level03-course5.json`, `earned-level03-reload.json` and `docs/level03-playthrough.md`. The native-format earned save SHA256 is8153d21ab609e9c799805207517d29c72c1c51980020535531feba7ddeccf96d. This establishes the browser route and persistence, not a native Level3 victory.


Build `index-DLKk5TBq.js` passed all65 browser regressions in4.6minutes (`evidence/browser/fog-order-integration-tests.txt`):31 main and21 bonus gameplay entries, six vehicle presentations, all65 scene inspections with five returns, menu/platform and campaign/save checks. All visible particle draws had source slot metadata and occupied the common ordered draw list. This exercises entry/presentation and resource handling, not additional earned progression.

Build `index-Bwyomq3N.js` adds exact native additive diffuse upload, mode2 particle fog, live sky-fog propagation and the model alpha-test correction. All21 selected browser checks passed in1.8minutes (`evidence/browser/additive-fog-integration-tests.txt`), including all65 scene inspections plus five returns, selected fog/sky scenes, all five boss entries and menu/platform/campaign flows. The preceding full source run passed734 checks;31 focused additive/sky/fog checks passed after the final lookup change. Actual WebGL readback independently matched all393,216 additive channel samples (65,536 channel/alpha pairs under six visibility settings), with no shader errors (`evidence/native/additive-upload-webgl.json`). These byte operations reproduce source diffuse arithmetic; the framebuffer remains full color and audio remains at the unforced device rate. World-owner ordering and model command material policies remain under audit, so these checks do not establish full native pixel parity.


The32bpp Level4 entry was captured from an unchanged copy of the earned native v4 save at native tick500, then compared with browser Bwyomq3N tick502 through ordinary Continue and map entry. All three packed camera angles match; prepared-axis position residual is[0,0.0001220703125,0] world units. Both use black fog2500..3500 and matching640×480 logical framing. The three static image regions have mean absolute RGB channel differences0.63..3.90bytes. These statistics are descriptive: source d7vk uses2560×1440 internally, and presentation phases/texture filtering differ. No pixel-exact equivalence is claimed. See `reference/level04-entry-browser-comparison.json`, the paired images, and `tools/capture_earned_reference_view.mjs`. A second32bpp trusted-input native capture exposes sea beyond the tunnel; it is not a native stage-completion result. `reference/level04-visual32-cleanup.json` verifies restored owned-clone save/INI, no remaining owned processes and21 unchanged protected original files.


Build `index-Kml9MKM7.js` integrates corrected world display metadata, native owner ordering, exact strip alpha and model command culling/alpha. All5 selected browser regressions passed in1.0minute: all65 scene inspections plus five returns, campaign/save/disposal, Level4 and boss4. Every visible world/particle draw had ordering metadata and the correct common-list membership; no shader, JavaScript or HTTP errors were observed. A second earned-save Level4 entry capture retained camera/framing and passed with no errors (`browser/level04-entry-Kml9MKM7.json`). This is bounded rendering integration, not complete fights or progression. The source checkpoint passed753 checks;13 focused world tests cover source state fixtures plus integrated glider, clock, map-alpha and activated-proxy behavior. The regenerated asset corpus passes with0errors and17 existing warnings (`asset-validation-world-materials.json`);23 parser/media/corpus tests pass, including independent byte checks of map display flags and every strip alpha.

The moving-track audit found no authored group4 alpha or group5 scale keys in53 original map files, so the current default alpha255 and scale1 cover shipped tracks. This does not claim support for hypothetical custom keyed tracks. See `native/world-presentation-usage.json`.


Build `index-DFlHSBVm.js` adds all328 authored billboards in14scenes, with exact texture-animation bindings, original view-space geometry and blend/pass state. All6 browser regressions passed in1.1minutes:65 scenes plus five returns, campaign/save/disposal, Level4, Level16 and boss1. The source checkpoint passed758 checks. Two focused archive/retry tests additionally verify that billboard visibility survives native checkpoint loading, resets on a full retry and restores in component replay. These tests do not establish native pixel parity for every sprite.

The earned Level4 Bwyomq3N run exposed a checkpoint restoration defect after a natural fall: SceneEvents.restore called ModelAnimation.set(undefined) for a static model without a motion table. Level4 contains nine such proxies. The retained original stack and failed route are in `browser/earned-level04-retry-error.json` and `earned-level04-bwy-blocker-summary.json` (767observations,236trusted actions,43commands;1942 repeated exceptions). The fix skips animation selection for models with no authored motions while restoring their owner state. The focused test uses every actual Level4 proxy and NativeLifecycle: checkpoint3812 restores,138coins remain, health becomes100 and lives1→0; all nine static geometries/visibility restore unchanged. The failed runtime is not migrated; normal live replay starts again from the unchanged earned Level4-unlocked save.


### Static proxy checkpoint retry, CY6SjLO1

The production build `index-CY6SjLO1.js` passed760 source tests and both
`tests/browser/campaign.spec.js` regressions (19seconds). Logs:
`evidence/unit-tests.txt` (subsequently updated by later batches),
`evidence/browser/static-proxy-restore-integration-tests.txt` and
`evidence/native/static-proxy-checkpoint-tests.txt`.

The separate earned Level4 replay froze that exact build and reopened the
unchanged actual profile. An ordinary fall after placing checkpoint5420
reached fall counter504 and successfully restored:100health,138coins retained,
1→0lives, fall counter0, and the original entry/grace phase. No JavaScript or
HTTP errors were recorded. `evidence/browser/earned-level04-course2.json` keeps
the actual trusted inputs and observations. The next two broken-bridge jumps
also passed; the level and campaign are not yet complete.

The prepared-data audit finds86 zero-motion proxy placements in six scenes
(boss04, EXTRA, Levels4/9/10/28). This establishes the restore guard's applicable
content scope; it does not claim six live retry runs.


### Pickup presentation, DeaomcWs

`index-DeaomcWs.js` passed780 source tests and four Chromium browser
regressions in58.8seconds:65 scenes plus five returns, campaign persistence,
repeated entry/disposal and active Level4 entry. The independent60-case popup
WebGL fixture passed with0errors and0retained GPU resources. See
`native-pickup-popups.md` for exact fixture scope and limitations. Original
command state/timing arithmetic matches883 native samples; full live native
pixel matching and earned random-item coverage remain separate work.


### Reflections and checkpoint visual archives, BTVHtgTY

`index-BTVHtgTY.js` passed793 source tests and seven Chromium regressions in
1.2minutes: all65 scenes plus five returns, both campaign/save/resource checks,
and seeded gameplay entry to bonus08 and Levels9/11/15. Source fixtures cover
265 shipped reflection probes plus ten boundaries,20 hero snapshots,18
reflected sprite transforms and six mirror matrices. Six coordinator tests
check logical-tick updates, detach/reset retention, live/dead/vehicle floor
plane propagation and checkpoint visual restoration. These are separately
bounded from actual normal progression.

All four reflective scenes register the expected owner draws. At entry, the
observed visible mirrored owners are9 (Level9),65 (Level11),11 (Level15) and54
(bonus08); the bonus08 hero mirror is visible in world pass0. Every visible
world draw has its native ordering metadata. Other scene inspections contain
no reflection owners. `evidence/browser/reflection-integration-tests.txt` and
the corresponding gameplay-entry JSONs retain the exact snapshots.

`tools/validate_reflection_presentation.mjs` additionally submits actual hero,
character, pickup and vehicle-proxy assets at full/partial alpha. All eight
cases produce normal and mirrored pixels without WebGL/browser errors, and
GPU counters return from9geometries/4textures to0/0 after disposal. This is a
shader/culling/resource fixture; it does not claim original pixel parity.
`evidence/browser/reflection-presentation.json/.png` records it.

The original uninitialized character reflected RGB is corrected by copying
current lit colors. Other owner-specific height, culling, pass, lighting and
lifetime rules retain native fixtures. See `native-reflections.md` and
`intentional-differences.md`.

### Player presentation and sound listener, CqcRLjOD

`index-CqcRLjOD.js` passes807 source tests and eight Chromium regressions in
39.2seconds: both campaign persistence/resource checks and all six seeded
space-scene entries. The added space helmet/bottle follow original animated
bones and draw order; the hurt shell uses the original summed-normal expansion
and existing damage opacity. Five isolated WebGL alpha/health cases pass with
no errors and GPU disposal9geometries/1texture→0/0. See
`native-player-presentation.md` for exact numerical evidence and limits.

The earlier menu-startup one-frame discrepancy is also resolved by the
separately tested pre-loop enemy initialization pass. The retained unseeded
menu comparison matches all four actors' XYZ, frame and clock at its first
captured sample; `menu-character-update.md` records the distinction from the
seeded subsequent-motion replay.

The source-backed sound listener now follows Kao atY+100 with his yaw when
enabled, and the camera in disabled-player scenes. Per-emitter volume and
previous-volume duplicate counting have bounded original-executable fixtures.
The full32-slot allocation/virtualization model is still being investigated;
this build does not claim it. See `native-scene-audio.md`.

Installed Firefox158.0 also passes23 trusted pointer/key actions against this
production snapshot, with no page or unexpected network errors. It reports
RGB8/8/8, stencil8,48,000Hz device output and the exact hero-position listener.
Both owned Firefox and HTTP-server processes are verified closed. Evidence:
`evidence/browser/firefox-player-presentation-validation.json` and screenshots.
This is Linux headless browser coverage, not physical-device, native pixel or
audible mix validation. The separate frozen Level4 run was later interrupted;
its retained trace remains evidence, but no live checkpoint survives.


### Earned Level4 recovery after interruption

The last completed course2 command174 paused at tick21112 with health100,146coins,
zero lives andone carried checkpoint, before the first lower-platform jump.
The complete trace retains3,123observations and174commands, withzero JavaScript
or HTTP errors. The browser ended during the later host interruption.

Read-only decoding of all20 CRC-verified records in the actual profile's complete
LevelDB WAL found only campaign slots0..3. Current andSlot3 match the genuinely
earned1208-byte Level3 completion save exactly (SHA256
8153d21ab609e9c799805207517d29c72c1c51980020535531feba7ddeccf96d):
121coins,one life andfour unlocked levels. In-level checkpoint5420 was memory-only
and cannot be recovered as normal saved progress. `browser/earned-level04-recovery-summary.json`,
`earned-level04-storage-audit.json` and `earned-level04-recovery-saves.json` record
the audit. Continuation must use ordinary Continue and replay from that saved entry;
no historical runtime or hypothetical platform state is injected.

Course3 has now followed that ordinary Continue path on frozenCY6SjLO1,
replayed the opening/bridges/cave and placed checkpoint10224 on the west bank.
Trusted input crossed the lower platforms1→3→2→8, then reached the east bank
through the actual catch/hang/edgeup states. The bounded tick12751 milestone
has80health/148coins/1life,113commands,1,882samples and zero JavaScript/HTTP
errors. `earned-level04-course3-east-bank-summary.json` records it. The rest
of Level4 remains uncompleted; offline phase planning is separate evidence.

### Focused named-zone build, 2026-10-24

ProductionChFM9HDm builds182 modules and passes two selected Chromium cases
in11.6seconds: one Level28 camera-hole entry and one Level10 snowboard
boarding/effects entry. Both use isolated controlled saves and ordinary UI;
neither is earned progression. Camera endpointY is exactly189 despite the
heroY−132 being below the zone minimum−56; smoothedY is188.998 at269. The
snowboard remains attached at100health with its native effect allocated.
Both have zero JavaScript/network errors. Evidence is camera-hole-level28.json,
level.10-fixture.json and ChFM9HDm-targeted-browser.txt.

Camera23 and vehicle24 directly affected source checks passed separately;
162 camera-height and112 attached-vehicle native comparisons are exact.
Only these affected checks ran: no full suite, all-scene sweep, six-vehicle
repeat, Firefox rerun, timing sweep or live Wine repeat. The earned Level08
page stayed paused/frozen on0u during the two GPU checks. Kill-zone latch
behavior is a separate open investigation, not covered by this correction.


### Camera fall policy and falling voice, Cw89kEZO

This183-module production build follows the named-zone correction. All112
original endpoint-policy comparisons match;25 affected camera/floor tests
and five fall-voice tests pass. The source hashes recorded by the comparison
still match the archived product. Only one selected browser case was used
for the new integration: a spawn-only Level2 first-stump support with ordinary
forward/release controls. Its final run passes in7.8seconds (case6.9seconds).
At530, one nonlooping engine/fall source has512/1024 radii and reaches a
running WebAudio context with positive stereo gains, mono content decoded at
48000Hz and playback rate1. At542 the camera endpoint is unchanged while the
target descends234units; health remains100 and errors/missing requests are0.

This is controlled browser integration, not earned entry, a complete course,
physical speaker capture or native audible-mix equality. The authored kill
and kill2 zones were not traversed by this browser case. The earlier Level28
backward-wall failure, bounded rejected Level28 CPU corridor and the initial
Level2 scheduled-start assertion race remain separately indexed. The final
test waits for the source's scheduled start and positive gains; no product
changes were made for those test-route/timing corrections. Evidence:
`Cw89kEZO-level02-fall-targeted-{browser.txt,results.json}`,
`player-fall-voice.{json,png}` and `Cw89kEZO-validation-index.json`.
No full suite, all-scene, six-vehicle, Firefox, timing or live Wine repeat
ran. Earned Level08 remained paused/frozen on0uLME36y during this check.

### Push/impact audio and push commit order, BJtlFwMf

The original producer comparison matches132 dispatcher updates and16 loaded
reset/archive endpoints exactly; four unloaded endpoints remain native-only.
19 distinct affected source checks pass across focused batches. One corrected
Level23 spawn-only Chromium case passes1/1 in8.3seconds, with actual WebAudio
playback at48000Hz and positive gains for both cues,100health and no errors.
The first browser attempt is retained: its test wrongly required simultaneous
logical and delayed playback liveness. Product stayed unchanged for the retry.
No broad suite, other browser scenario, Firefox, timing sweep or Wine rerun.
See [action-audio evidence](player-action-audio-validation.md) for exact source
ordering, intermediate attempts and scope.

Separately, earned Level08 completes on frozen0u through its original exit to
worldmap30974: level.09 selected,9unlocks,325coins/1life, finalhealth20. Current
and ordinarySlot8 match1272bytes and SHA256
`9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f`;
Continue and Slot8 both pass a clean0u restart. The native record commits
73main and6bonuscoins, with only6/60bonus08 collected. These earned-save proofs
are independent of the controlled Level23 fixture and new production build.

### State6 enemy contact prefix, C4EJp4cE

This184-module production build moves the existing contact call after frame
bookkeeping but before enemy lifecycle dispatch. It preserves the original
state6 glove-defeat contact while shrinking; melee state5 and absent255 stay
excluded. The original executable comparison has43 cases/47 updates in both
coordinate conventions:94/94 exact after the correction, versus58/94 before.
Accepted/declined damage, unscaled ESKIMOS frame bounds, cooldowns and producer
order are measured. Original before-fix and comparator setup errors are retained.

Only10 distinct source checks ran: three new native-fixture checks, one actual
glove-completion/lifecycle integration, and six selected adjacent lifecycle and
common/frozen-contact regressions. The integration's fixed-floor clarification
reran that one check only. All pass. No full suite,2048-case patrol rerun,
all-scene audit, timing matrix or browser case ran for this single-call move.
The previous targeted browser evidence belongs toBJtlFwMf; earned Level09
continues on that immutable build. Source/native success is not newly observed
browser combat. See `native-enemy-contact-timing.md`,
`enemy-contact-order-build.txt` and the separateC4EJp4cE provenance/index.

### Native32 Boss1 radial first hit and Level09 entry

One new original-game radial attempt reaches the first accepted hit at1024
with100health/2lives. Chase478 precedes arming633 and stun812. The trace retains
1511 rows,7 cross-tick exclusions and maximum5-tick stable gap. A separate
30-second640×48032bpp video with isolated48kHz stereo audio records the attempt;
892 decoded frames and PCM16 precision are stated explicitly. The contact
sheet shows two remaining boss icons after the hit. No full fight, later
recovery or matched port AV claim follows. Ordinary exit, clone byte restoration,
21 unchanged originals and owned audio-module removal all pass. See
`native-boss01-radial-session32.md` and `native-boss01-radial32-av.md`.

The earned Level08 save separately passes bothContinue andSlot8 after a clean
restart onBJtlFwMf, preserving SHA2569c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f.
Ordinary Level09 entry, first coin and first enemy/lower-bank route are observed
at full health; the course remains incomplete. Native capture froze and thawed
the earned page at the identical paused365 state. Later route observations and
ordinary checkpoint placement are journaled in `level09-playthrough.md`.

### Fresh native32 Boss1 component boundary

The radial trace now has a separately hashed comparison against archived C4
source. Both declared external-pose treatments reproduce42 sampled anvil
states from637 through807 exactly. Their later collision differs: interpolated
operands predict811, held operands miss the stun, while the native first
observation812 has a counter consistent with809. Missing808–811 boss/camera
operands prevent a product-defect conclusion; both failures are retained.

Starting from observed stun812, both treatments match51 subsequent sampled
states/animations/shared counters through1024. Boss XYZ is exact; maximum
anvil XYZ residual is9.54e−7. The punch at1024 is explicitly supplied and its
acceptance compared, not independently predicted. This is one bounded CPU
comparison, not full AI/input/AV parity. See `native-boss01-radial-component.md`.

Level10 separately has a current source geometry map and three bounded CPU
opening candidates: boarding passes, a left-side descent hits a sign, and one
revised corridor passes to near the first ten-coin item with100health/0coins.
All three results remain separate from the earned campaign; no broad tests
or additional build ran. See `level10-opening-preparation.md`.


### Boss1 radial32 normal chase crossing,24 October2026

One separate five-tick component case seeds the last stable native807 state and
executes unmodified chase/actor order through812. The808 chase predicts the exact
native812 boss position; the809 anvil update then produces the counter-inferred
stun before the next boss movement. At812 all selected actor scalar/animation
and shared health/hit/lock/RNG fields match. The anvil position residual is
0.0005042908590594709 units with an unobserved809 camera supplied by interpolation.
Previous-player history is explicitly assumed from surrounding stationary
observations. No player input, camera dynamics, punch timing or AV parity is
claimed. The earlier failed external-pose variants remain unchanged.

This was one coordinated subsecond case, not a product change, build, browser
case or broad suite. See `native-boss01-radial-crossing.md` and
`evidence/native/boss01-radial32-crossing-comparison.json`.


### Focused C4 Boss1 audiovisual capture

An independent ordinary-control browser first-hit attempt now passes on archived
C4: observed hit814, paused822,100health/2lives/fall0. It imports only the
unchanged genuine Level6 completion into an empty ephemeral context, uses the
same Python radial strategy as the native32 trial, and captures338lossless PNG
frames plus29.989s of actual isolated48000Hz stereo PCM.308observations have a
maximum5tick gap and zero browser/network errors. Startup attempt a's null-state
capture-script error is preserved; attempt b fixes that guard only. The owned
browser/recorder/sink are gone and desktop output is unchanged.

The native and browser routes are not input- or pose-synchronized. The retained
stage comparison identifies a clear missing boss-head HUD, now being corrected
in working source, but does not establish pixel/shadow/mix parity. Source
artifacts, frame selection, audio measurement and limits are in
`boss01-browser-native-stage-av.md`. No broad test suite or build was rerun
for the capture; the newer HUD change has its own focused validation.


### Restored boss-head HUD and DZO build

`boss-hud-port.md` records the fix found in the C4/native32 stage comparison.
Exactly3product files changed: HUD texture/count drawing, main-app counter and
async-entry wiring, and scoped pause-button placement.3new source tests compare
all65representable native render cases and23initializers;1existing inventory
gate test also passes. The separate nativehandle0 probe is deliberately not
modeled as an authored PNG asset. One focused browser invocation passes8art/
count panels,3layout sizes and ordinary Boss1 entry from exact earned Level6
storage, with3visible heads and an unobscuring44px pause control at(16,76).

One184module/417ms build produces `index-DZOuRK_h.js`, SHA256
`065485bd939867f53baa84a961a7cf7f7465b66f15c8c4d91baf85f2fa455a9c`,
and `index-D-drXq-v.css`. Browser-checked sources are unchanged at build time.
There is no separate new bundle runtime, fight rerun or broad suite. BJ earned
Level09 remains on its original live source; no checkpoint migration occurred.

### Patrol admission and CRP production check

The subsequent single-file enemy correction restores reset grace2, quarter-zero
patrol collision queries, blocked facing preservation and float query XYZ.
The four new original-fixture comparisons and four affected existing checks
pass; no full suite was run. The old idle model exactly reproduces retained
C4 browser XYZ, while corrected source removes the premature reversal.

One production CRP2wjzP check passes ordinary Boss1 entry and first punch1025
at100health.42 idle and402 fight observations include an actual tick146 sample
matching the CPU actor fields exactly; the explicitly phase-aligned native
sample retains a0.00005501635-unit boss XYZ residual and0.000213623-degree yaw
residual. The first hit changes HUD3→2. Maximum observation gap5ticks, no
browser/network errors, clean isolated-browser shutdown. Only this focused
case and one408ms build ran. Full native fight, matched-input audiovisual
comparison, campaign and target-device coverage remain separate. See
`enemy-patrol-admission-port.md` for exact files and limitations.

### Level10 first narrow-track preparation, 24 October 2026

The bounded C4 source route now collects the first two ten-coin items and
crosses the first narrow track section, ending at tick4065 with 100 health,
20 coins, a grounded board and no fall, detach or unsupported system. Earlier
sign-contact, overly tight pickup-waypoint and late-steering failures remain
retained. Read-only trace analysis guided the next route; the passing narrow
candidate changes only external waypoints and chosen steering inputs. Source
physics remain unchanged. The prefix through3473 matches the earlier approach
exactly.

Only new route candidates, their syntax checks and read-only evidence analysis
ran. No general suite, product build, original-game session or earned Level10
run was repeated. Full-course and live-entry validation remain outstanding.
See `level10-opening-preparation.md` and the failed/passed first-gap manifests.

## 2026-10-25: current earned restart and focused route checks

The prior BJ browser ended before Level09 committed. A copied genuine Level08
profile reopened onCRP with the exact1272-byte current/Slot8 save
9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f.
Course2 used ordinary Continue, new checkpoint1204 and trusted movement only.
Fresh bounded contexts precede each route; the first two trap crossings, original
health pickup and freeze-assisted ascent pass through9957 with100health/
360coins/1glove/2lives/fall0. The authored TNT20 hurt was separately observed
under the unchanged damage-stop guard. See `docs/level09-playthrough.md` for
current subsequent progress and historical uncommitted Bonus09 evidence.

Separately, the retained C4 Level10 source model reaches its raised third pickup
at4853,100health/30coins, grounded board/material3 andfall0. The six-file
`level10-third-pickup-gate-passed-C4EJp4cE-manifest.json` preserves that bounded
result. This is synthetic planning, not earned Level10 or a complete course.
Only affected helper syntax and bounded route checks were run; no full test
suite, product rebuild or repeat native audiovisual capture was performed.

## 2026-10-25: earned Bonus09 full collection and return

Current CRP course2 collected60/60 original Bonus09 pickups, preserved20health
andfall0 throughout, and returned normally to Level09 with424coins/3lives.
Read-only parent13810 confirms all60 staged bonus bits; durable Current/Slot8
remain the exact Level08 save. Cave reversal and source coin20 passed to
box10 staging16622 with425coins. See `bonus09-full-collection.md` and its
hashed evidence manifest. Retained rejected route models are separate from
actual gameplay. Only affected planning/helper checks and bounded sections
were used; no full suite, product rebuild or native replay.

## 2026-10-25: Level09 durable completion and restart

Original exit reachedworldmap26254; Level10unlocked,444coins/3lives. Normal
course2 had nofall/death/retry and finished20health. Current/Slot9 match1292bytes
SHA256`7344c8e2cca22a89bdb89261c000af364e0d861325dbd99529ed8b4aa01d33fc`.
Committed Level09 records59main/60bonus coins; Slot8 unchanged. One clean
restart onexactCRP passes Continue and namedSlot9 with zero browser/network
errors. See `level09-completion.md` and its completion manifest. The earned
Level10 harness now accepts only the exact verified save in an existing copied
profile; no storage migration is allowed for this stage. Syntax and actual
entry142 pass; snowboard traversal remains next. No full suite/build/Wine run.

## 2026-10-25: earned Level10 boarding, failed arrival and natural retry

Ordinary boarding289 and fresh exact-CRP planning passed. Actual first pickup
was collected955, but the external20-unit arrival circle was missed (closest
27.3256 at966); subsequent orbit hit obstacle307292 at1269. This remains a
failed actual run, not a physics-parity claim. Normal respawn retainedpickup3/
454coins and spent one life. Revised40-unit external arrival with pickup check
and receding guard passes actual964 at100health/2lives. No source collision,
pickup bounds or vehicle physics changed. Captured observations and
`level10-first-ten-live-route-failure-analysis.json` preserve both outcomes.

## 2026-10-25: Level10 rock corrections, third pickup and ramp

Two further actual rock collisions were preserved; ordinary retries retained
collected items and spent reserve lives. Third retry passed both revised rock
approaches3508, narrow rock clearance106.19units, and middle corridor4547.
A receding waypoint guard paused safely4089; continuation used that actual
healthy state. Third ten-coin item collected4917 (474totalcoins); first ramp
landing passed actual5127,grounded/attached/100health/fall0. Distinct rejected
route models remain separate, including the wider line hitting boundary332596.
Only new bounded route predictions and corresponding ordinary browser controls
were run. No product build, full suite or Wine replay. Durable save remains
Level09; course completion and native audiovisual parity remain outstanding.
See `level10-playthrough.md` for exact evidence and limitations.

## 2026-10-25: Level10 all100coins, original exit and restart

Earned CRP third retry completed19526 through original snowboard jumps,
safe surface detach18954, ordinary walking and `leave` transition. It finished
100health/544coins/0reserve lives, with no further damage/fall/death. Three earlier
actual failures and rejected route models remain recorded separately. Current
and Slot1 commit100main coins,10items,mask1023 and vehicleTicks[1]=18697;
1296bytes SHA256`27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357`.
Old Slot1 exported before reuse; Level09 Slot9 unchanged. One clean restart
passed Continue/LoadSlot1 on exactCRP with no browser/network errors.
External helper inventory-arrival replay and original Space routing were checked
only where affected. No product build, broad suite, Wine replay or native-parity
claim. Full details and evidence in `level10-completion.md`.

## 2026-10-25: earned Level11 entry

The harness now admits Stage11 only from the exact verified Level10 Current
and Slot1 hashes in an existing profile; no storage migration. Changed-helper
syntax and actual ordinary Continue/Start pass on exactCRP. Entry151 is paused,
100health/544coins/0reserve lives/fall0, with no pending/unsupported systems or
browser/network errors. This is entry coverage only. No broad suite, product
rebuild or Wine run. See `level11-playthrough.md` and its read-only entry record.

## Startup/menu/loading correction — 2026-10-25

See `startup-menu-loading.md` and `evidence/browser/startup-ui-validation-index.json` for the scoped source/native/browser record. Restored Titus, native main/difficulty font geometry/default selection, full4:3 loading with scanlines/shared bonus artwork, and track80 continuity through all eight intro shots. The native32 run confirms41 exact byte-alpha fade samples, menu/difficulty/loading presentation and original preservation. Browser full intro, held-load/focus behavior, responsive loading, credits and actual movie completion are focused checks; broad suites and earned campaign were not rerun. At this historical checkpoint, exact AV/pixel parity, original submenu presentation/transitions and browser movie-skip deviation were outstanding. Later submenu captures and movie-input corrections below supersede the latter two implementation gaps; exact AV/pixel equality is still not claimed.


## Front-end continuation (2026-10-25, ongoing)

The complete native32 intro reference and browser comparison are indexed in
`native-intro-complete32.md` and `startup-menu-loading.md`. BHP2tYz4 passed the
complete intro and submenu integration checks. At that milestone, later pause/film-load focus
changes and the cloud-scroll discrepancy were under focused validation; their later focused results are recorded in `startup-menu-loading.md` and `intro-audiovisual-comparison.md`;
see the current front-end document for precise build scope. No full source
suite, broad scene sweep or device matrix was rerun. The earned Level11
campaign stays isolated on CRP2wjzP.


### Front-end checkpoint of-cUQJ6, 2026-10-25

The current isolated Chromium integrated submenu check passed in38.0seconds:
natural startup/intro skip, native options/controls rebind/unbind, bounded
selection, held slider and gamma, phone390×844 layout with44CSSpx control rows,
difficulty focus cache, fresh Normal Level1, settled pause including rendered
inventory, full640×480 map-backed Save, named save and readonly Load preview,
then browser settings. Zero page errors and missing assets. The25 relevant
input checks pass, including active fade/mask rejection and focus-loss bypass.
The native32 comparison is scoped in `frontend-native-capture.md`; sky/film
checks remain attributed to their earlier exact builds. No full suite rerun.

Retained intermediate failures include DEMUoN-D's overly strict CSS subpixel
size assertion (639.984375 versus640), and CZSxiUCK's test navigation-key/frame
race. The test now allows0.05CSSpx rounding and drains the preceding navigation
frame before holding a slider key. The actual pause screenshot additionally
exposed a cleared inventory canvas on resize; the final source redraws the
frozen inventory immediately and asserts nonempty pixels.

Earned Level11 was independently rechecked at paused151,100health/544coins/
0reserve lives. This new front-end runtime does not replace its immutableCRP
site or campaign profile.


## Checkpoint and shared-texture correction, D7-wt8RR (2026-10-25)

The user-reported blank placed checkpoint was an omitted original shared texture assignment. Native `00419260` assigns the available checkpoint image to the active flag; preparation now records that exact relationship. Original `00419de0` confirms the existing31-frame, four-tick stepped active animation, including its near-duplicate final pose. No animation timing was changed. Two additional Windows accessory aliases follow `00461220`; their existing runtime hero-map substitution is preserved. Ordinary unassigned model textures now fail explicitly rather than render white; dedicated untextured world/mask paths remain valid.

The focused static audit passes across303 models,65 scenes/15,258mesh groups,771 referenced images,1,279 raw image conversions and135 keyed conversions. All122 null defaults are explained film overrides, debug/mask geometry or unused authored extras. The711 native untextured map headers are intentional. Five preparation checks and two loader checks pass. Isolated WebGL covers all30 available and31 active checkpoint poses, four-tick holds, color presence and loop wrap. The fresh ordinary Level1 placement/pause check passes in30.5seconds with170 loaded model owners and zero page/asset errors. One seeded Boss4 entry check passes in27.1seconds and verifies both accessory hero maps/visibility/finite attachments. No earned Boss4 progress is claimed.

See `texture-integrity.md`, `native-checkpoint-visuals.md`, `evidence/assets-texture-integrity.json` and the checkpoint/accessory browser reports. The initial close-view color check incorrectly expected gold in every pose; inspection corrected it to the original blue/red artwork. One anchored test-name filter selected no tests; the corrected filter ran exactly one accessory entry. Neither was a product failure. No broad suite, Wine rerun or earned campaign migration occurred; real Level11 remains paused4226 onCRP.


### Latest-build earned continuation

On explicit user instruction, campaign testing switches fromCRP to the latest D7-wt8RR. The old run closes normally at4226; the copied closed profile hashes match, and ordinary Continue/Start verifies genuine Current/Slot1,11unlocks,544coins and the Normal Level11 entry. No live checkpoint is imported and no save fields are edited. Entry307 has100health,0reserve lives,1carried checkpoint, zero browser/network errors. See `level11-playthrough.md` and `level11-latest-profile-copy.json`. Earlier records that state the campaign remained onCRP describe the texture-validation interval only.


D7-wt8RR earned Level11 has subsequently traversed the opening, first ice, enemy encounters, raised ten-coin bank and two moving platforms. One actual bank-jump fall and ordinary checkpoint retry are preserved; the corrected input sequence releases jump and confirms separate landings without changing product physics. Current pause9169 is on the bonus island at100health/562coins/1reserve life, with zero page/network errors. This is partial earned progress, not Level11 completion or Bonus11 coverage. The second-platform checkpoint is Easy-only and correctly absent in Normal.

## Level11 stop and DAkDqJGT corrections, 2026-10-25

The later earned D7 run completed the full Bonus11 snowboard course and normal
parent return with11/100bonus coins, then crossed the east bank, second ice and
middle enemy area. The user explicitly stopped the playthrough at Level11
tick19492. Ordinary Pause retained50health/587coins/2reserve lives and the real
placed checkpoint2472. The middle checkpoint pickup remains uncollected.
The independent read-only preservation report
`evidence/browser/level11-user-stop-preservation.json` confirms identical tick,
player state, lifecycle and all saved-slot hashes, no held keys or active
command, no pending/unsupported systems, no missing models and no browser or
asset errors. Current/Slot1 remain the actual Level10 completion save; current
Level11 gains are not durable. No Level11 completion or full native-course
comparison is claimed. See `level11-work-stop.md` and `level11-playthrough.md`.

The later production build **index-DAkDqJGT.js** succeeds and contains only
the following product changes relative to D7:

- Conditional parent-pickup restoration after a bonus visit: all22 original
  item outcomes match. The retained focused campaign/return batch passes23/23,
  and adjacent lifecycle/transition batch passes12/12. The real retry callback
  is consumed before the life check; canceling a pending retry leaves the flag
  clear. No persistence format changed.
- Native translation arithmetic for moving objects:255Level11 stone samples
  and231Level12lift/boat samples all match original executable results.
  Fourteen focused motion, dynamic collision and checkpoint-suspension checks
  pass. Complete moving-platform traversal, rotations and regenerated native
  collision precision are outside this arithmetic comparison.

`evidence/browser/DAkDqJGT-product-changes.json` records the exact five changed
product files and bundle SHA256
`69303cab0dd2c26770f4580d5f4cafa3aa0cdaf0bfd4bb14e050ac9baf4859e3`.
The paused earned D7 run is not refreshed or migrated to this newer build.

The isolated Chromium bonus-return integration passes **2/2** on this exact
bundle. The death-free case returns health35/lives3 with the consumed parent
healing pickup inactive and collected. The committed-retry case observes the
actual production retry at tick0, spends one life (3→2), and returns health100
with the parent healing pickup active and collected. Both settle at returned
tick923, retain identical browser storage and report zero browser/asset errors.
These are explicitly modified scene-response fixtures, not earned campaign
progress. They use original script damage, production retry and normal portal
transitions; the observer does not write runtime state or saves.

The initial two-case run failed before bonus entry because its scripted
knockback sent the test player off the small portal platform. The revised
fixture changes only its spawn/heading and healing-pickup offset so that the
same damage path stays on the original platform geometry. Original zone
bounds and delayed activation remain unchanged. Both initial failures are
retained in `DAkDqJGT-bonus-return-results.json`; no product fix was inferred
from this setup error. Exact fixture and passing evidence are indexed by
`tests/fixtures/bonus-return-pickups.md` and
`evidence/browser/bonus-return-pickups-DAkDqJGT-validation.json`.

The completed hazard investigation reproduces all four captured snowball
collision bounds exactly with frozen D7 source and confirms the authored
20-damage `kula4` corridor sweep. It does not attribute an individual recorded
hit; no product defect was found or hazard altered. Its focused geometry/phase
checks and evidence are in `level11-middle-snowball-diagnostic.md`.

The route observer's three targeted checks cover existing safety guards,
post-healing damage and explicit health-floor behavior. The final-pause guard
also records the actual14822hit in the route evidence. Historical failed route
predictions and the capture-name collision remain recorded. No broad test
suite, full-scene sweep or device matrix was rerun for these changes.

The resumed generic active-push integration uses the shared ordinary-scene
engine with an explicit experimental opt-in. Its frozen D7 combined fixture
matches153consecutive component snapshots across an active-push split and
passes nine focused guards/order checks, including one probe followed by one
commit and damage after healing. Earlier isolated mechanics evidence retains
193split updates and ten acquisition/release/rollback/carry checks. Default
mode continues to refuse active pushing. The D7-only allowlist, excluded
physical audio and missing actual browser/earned Level12 comparison are
explicit in `tools/campaign_push_context.md`. This tool validation does not
expand DAkDqJGT's gameplay or full-campaign verification scope.

The complete updated source, tests, tools, documentation, native evidence and
explicit browser/reference evidence are frozen with the DAkDqJGT runtime in
`evidence/browser/DAkDqJGT-validation-index.json`. Each copied file is verified
by SHA256. The standalone runtime is
`.local/reference/validated-DAkDqJGT-site`; this archive does not replace the
paused4179 D7 campaign server or its profile. Exact scope is retained in
`evidence/browser/DAkDqJGT-validation-scope.txt`.


## Original placed checkpoint,2026-10-26

A bounded original640×480×32 run from the unchanged genuine Level10 save
accepted ordinary Enter, consumed the carried checkpoint and captured all31
active flag frames. The available/active models share nonzero texture18,
scale0.5 and heroY+120 placement. Visual inspection shows the blue/white flag,
red boxing glove and pole. Failed attempt-a is retained: the helper incorrectly
read gameplay inventory on the map; the source-backed loaded-save field guard
corrected that check without changing the genuine-save requirements. Attempt-b
passes and restores the cloned files/links, private audio/default output and
all21 protected originals, with no cleanup errors.

`evidence/native/level11-checkpoint-presentation-continuity-20261026.json`
verifies18 unchanged D7/Cc files/assets and four exact checkpoint source slices,
linking this original observation to the earlier all-pose browser fixture and
new earned Cc checkpoint2764. Main/pickups full files have unrelated later
changes; the comparison does not claim whole-file equality. The current port
screenshot has another camera and pause overlay, so pixel equality is not
claimed. No broad fixture or suite was repeated for this unchanged path.


## PD034: automatic startup and direct map entry (2026-10-26)

`index-sa_kkrlg.js` builds successfully and includes the requested interface
changes. Fifty-two distinct affected source checks pass: 33 autoplay/audio,
five map-entry, five retry/loading, and nine intro-lifecycle checks. Existing
broader validation is retained without a rerun. The initial lifecycle fixture
failure and browser harness failures remain separately recorded.

The final bundle passes isolated Chromium map entry by click and focused Enter,
with locked levels disabled and no extra Start button. A separate strict-policy
run advances both videos and the engine intro with no user activation, then
unlocks sound through a trusted ordinary key and skips to the menu with E held
for 1.5 seconds. Both scenarios report zero page and HTTP errors. This measures
media state, not audible output or new native parity. Menu/map screenshots were
reviewed. No original files, user save, live tab, full campaign or unrelated
suite was used. Details and hashes: `evidence/browser/PD034-final-validation-20261026.json`;
prospective/implemented change record: `docs/post-decompilation-changes.md`.


## PD035: grouped startup-logo skipping (2026-10-27)

`index-5kSWNAqO.js` passes 36 affected source checks and three focused Chromium
cases on their first executions. A hold during Titus skips directly to the
separate engine intro without either AVI being requested; a hold during X-Ray
bypasses Tate. Held input cannot dismiss the engine intro without a fresh press.
Natural no-input playback, sound unlock, short release, focus pause, touch
cancellation and an intro hold across a natural shot cut remain functional.
The portrait Titus/Skip screenshot was inspected. No campaign, unrelated
suite, physical-touch hardware or original-game comparison was run.

Logs, source hashes, independent review and exact build identity are bound in
`evidence/browser/PD035-final-validation-20261027.json`. The separate proposed
and implemented change entry is PD035 in `docs/post-decompilation-changes.md`.


## Touch controls and PD087–PD091: Android performance (2026-10-28)

`index-Dj0k12ET.js` (PD001–PD091 plus the touch-control rework).
- **Node.** 1,582 tests pass.
- **Chromium (headless, SwiftShader).** All of these pass:
  - the ten PD077–PD086 cases;
  - three touch cases: landscape and portrait CDP touch, and desktop hidden;
  - all five `tests/browser/platform.spec.js` cases. Two stale cases were updated first: phone portrait now uses the stick and Jump, and world-map audio uses the 2026-10-25 map-pause audio behaviour.
- **Android Emulator (Chrome 153).** level.01 was measured with CPU throttling.
  - Before: 60 fps at 1×, 20–27 fps at 2×, and repeated self-pausing at 3× throttling and slower.
  - After: 5.6 ms of main-thread work per frame at 1×, 54–59 fps at 2×, 9–17 fps at 4× at real-time or near-real-time speed, and about 8 fps at 6× at 0.6× game speed.
  - A forced `WEBGL_lose_context` loss and restore recovers rendering after Continue.
- **Limits.** The emulator has a desktop-class CPU and GPU. Throttled figures vary by about ±30 % while the desktop is busy. No physical phone was tested.
- **Details.** The full tables and the profile attribution are in `evidence/browser/android-perf-20261028/README.md`. The change record is PD087–PD091 in `docs/post-decompilation-changes.md`, and the archive is `evidence/browser/build-Dj0k12ET/`.

## PD084: native background-split frames (2026-10-28)

**Native.** Wine run `pass4-native32-20261028-j` captured 20 level.25 Look frames at 640×480×32, presented 1:1.

**Port.** The port rendered the same 19 usable camera states exactly, through a diagnostic build that was not shipped.

**Colour 1.** In the 17 frames where background colour 1 is visible, the native and port regions overlap at IoU 0.959–0.982, and the mean RGB difference is 4.6–7.1. Hiding the port's sky dome shows these pixels are the background clear above the pitch row.

**Colour 2.** It is never visible in level.25.

**Details.** See `evidence/browser/PD084-comparison-20261028-b/comparison.json` and the PD084 follow-up in `docs/post-decompilation-changes.md`.

## PD092–PD096: per-tick CPU cost (2026-10-29)

**Build.** `index-CTFn3oTV.js`.

**Node.** 1,587 tests, including equivalence tests for each change.

**Equivalence in the browser.** Idle level.01 traces in headless Chromium, sampled by tick, were compared with the previous build `index-Dj0k12ET.js`. Player, actor, camera and vehicle state are identical at every common tick. Only the clock-seeded idle animation and the draw-call count differ, as they do between two runs of the previous build.

**Android emulator.** Chrome 153 with CPU throttling, interleaved against the previous build.

| Throttle | Before | After |
| --- | --- | --- |
| 1× | 5.9 ms of work per frame | 4.5–4.9 ms |
| 4× | 12–16 fps standing, 11–14 running | 30–34 fps standing, 23–27 running, at 125 ticks/s |
| 6× | 8 fps at about 0.65× game speed | 11–15 fps at 0.87–0.99× |

**Limits.** No physical phone was tested. Throttled figures vary with host load.

**Details.** `evidence/browser/perf-tick-20261029/README.md`.

## PD097: camera-relative controls (2026-10-29)

**Build.** `index-rQ5M1qAP.js`.

**Original routine.** The original `0046ba60` ran under Unicorn for 1,213 cases (2,149 calls). The port matches every call exactly (`evidence/native/camera-relative-adapter-emulated.json`).

**Node.** 1,592 tests, including player integration of the mode.

**Chromium.** Four camera-relative cases pass (`PD097-controls-20261029-b.json`): keyboard, the Tank option, a virtual controller and touch.

**Original-parity suites in tank mode.**
- The ten PD077–PD086 cases and the five platform cases pass.
- The touch cases pass on rerun; the first run had two intermittent layout failures.

**Not tested.** No physical controller or phone.
