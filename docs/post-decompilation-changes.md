# Post-decompilation changes

Requested on 2026-10-26. This is the separate change record for corrections made
after the supplied original-game inventory and available decompilation exports
are ready.
Readable decompiler output is recovered code, not the original developer source
repository; missing names, types and comments will remain identified as unknown.

## Scope and order

1. Finish the already identified portal rendering correction.
2. Stop full campaign traversal and preserve its recorded state, profile and saves.
   The campaign browser has closed; tick21319 is historical, and the latest
   durable save is completed Level10, not the live Level11 checkpoint.
3. Inventory and decompile the supplied game's original executable and modules,
   retaining hashes, tool versions, function coverage and unresolved failures.
4. Compare the current port against that recovered code and original data.
5. Record each proposed correction below before editing the port, implement it,
   and append only the validation relevant to that change.

The portal correction predates this comparison phase and is recorded separately
in `native-teleport.md` and its linked evidence. Existing intentional adaptations
remain governed by the user's instructions and `intentional-differences.md`.
Those include the startup hold-to-skip control, full-color rendering, device-rate
audio, uncapped presentation, responsive layouts and additional input methods.
They are not defects merely because the original executable lacks them.

## Current correction status

| Record | Correction | Current result |
| --- | --- | --- |
| PD001 | Dynamic-light arithmetic | Implemented; original instruction checks pass |
| PD002 | Procedural water pixel selection | Implemented; original pixel checks pass |
| PD003 | Recovered-code and port documentation | Updated; continuing with new findings |
| PD004–005 | Texture sampling and stored RGB filtering | Implemented; focused GPU checks pass |
| PD006 | Shared light allocation and visibility | Implemented; original-state checks pass |
| PD007 | Independent procedural animation clock | Implemented; production browser check passes |
| PD008 | Class11 ring dispatch | Implemented; original-state checks pass; no shipped occurrence claimed |
| PD009 | Keyed transparency and invisible-fade defect | Implemented; focused GPU checks pass |
| PD010 | Original BMP animation frames | Prepared assets corrected; exact pixel checks pass |
| PD011 | Model-normal lighting arithmetic | Implemented; live table and original arithmetic checks pass |
| PD012 | Procedural texture activation and upload lifetime | Implemented; original-state and focused checks pass |
| PD013 | Animated model support position and heading | Implemented; focused checks and independent integration review pass |
| PD014 | Packed-key quaternion and interpolation arithmetic | Implemented; original-component checks pass |
| PD015 | Reverse, stopped and endpoint proxy pose selection | Implemented; original callback, selection and affected support checks pass |
| PD016 | Ordinary animated proxy world collision precision | Implemented; exact original vertices, focused checks and browser support check pass |
| PD017 | Ordinary proxy collision-plane arithmetic | Implemented; exact original planes and independent review pass |
| PD018 | Proxy loader's forced interpolation flag | Implemented; independent review and unchanged Level1 browser check pass |
| PD019 | Ordinary proxy triangle floor-query arithmetic | Implemented; exact original queries, affected support checks and independent review pass |
| PD020 | Ordinary animated proxy collision-query bounds | Implemented; original contacts, lifecycle checks and independent review pass |
| PD021 | Static original map triangle/quad floor evaluation | Implemented; exact original queries, focused checks and independent review pass |
| PD022 | Raw initial sound bounds for ordinary animated models | Implemented; original bounds, independent review and production cache observation pass |
| PD023 | Floor-query maximum height construction | Implemented; full-static original controls and independent review pass |
| PD024 | Equal-height original static floor selection | Implemented; four focused checks, independent final review and production menu query pass |
| PD025 | Original world-position input for ordinary animated scenery draws | Implemented; eight focused checks, GPU comparison and production Level3 wiring pass |
| PD026 | Preserve each model draw material's transparency callback | Implemented; two focused checks and absolute GPU transparency controls pass |
| PD027 | Original raw-fade body-publication predicate | Implemented; six focused checks and independent review pass; built in DEapE1-N |
| PD028 | Retained animation selectors for footprints and cold breath | Implemented; four focused checks and parent review pass; built in DEapE1-N |
| PD029 | Original player reset control scalars | Implemented; eight focused checks and parent review pass; built in DEapE1-N |
| PD030 | Retained animation for stun, hurt and run-smoke producers | Implemented; five focused checks pass; built in DEapE1-N |
| PD031 | Original hero-shadow plane, vehicle and departure inputs | Implemented; six focused checks pass; built in DEapE1-N |
| PD032 | Raw-fade reflection-cache publication | Implemented; five focused checks report passed; reporting failure retained; built in DEapE1-N |
| PD033 | Original missing-floor and NoGravity presentation planes | Implemented; six focused producer checks pass; built in DEapE1-N |
| PD034 | Requested startup and level-selection changes (adaptation) | Implemented; focused and Chromium checks pass; built in sa_kkrlg |
| PD035 | Grouped startup-logo skip (adaptation) | Implemented; focused and Chromium checks pass; built in 5kSWNAqO |
| PD036–PD052, PD054 | Second comparison pass: music, enemy push, sounds, hurt gate, vehicle flags, archive fields, trig, ride ticks, expiry, hazards, difficulty, caseRandom, chase return | Implemented; focused checks pass; built in DdYiA7GB |
| PD053 | Two-colour background clear (`vBckgndColor`, sky.type 3/4) | Implemented after resolving rdx6f entry 24; nine scenes affected; focused and Chromium fixture checks pass; built in X19rR9e1 |
| PD055 | Original cheat codes; Return-only map entry | Implemented; focused and Chromium checks pass; built in CktRI47M (first in DdYiA7GB) |
| PD056–PD059 | Death TempSaveBonuses, boss3 fall rounding, camera owner clip, P pause | Confirmed and implemented; focused checks pass (PD059 also Chromium); built in DdYiA7GB |
| PD060 | Software clipper outputs | Reviewed; no difference found |
| PD061–PD076 | Third pass: saves, options, pushables, hurt, attacks, water, ride timer, particles, anchor, camera boxes, push measurement, stale tests | Implemented or reviewed per record; 1,117 affected tests and seven Chromium cases pass; built in VqKDi08k |
| PD077–PD085 | Fourth pass against native: map Restore Keys, fuse handle, countdown, strict depth, Z-bias, entry 42, 2D image resize, split rule, push | Implemented or resolved per record; full suite (1,571) and ten Chromium cases pass; built in CxQVqZPW |
| PD086 | Boss2 chase starts later than the original | Implemented and corrected: reset pass grounds enemies first (`00408570`); boss2 matches the original track exactly; full suite (1,574) and ten Chromium cases pass; built in DLTvJT6x |

The latest build is `index-DLTvJT6x.js` (SHA-256
`caa6babb781fa6a6eaf17ccf5901ae4dd6de63ad0aafe3ac399c85c0452fce03`), containing PD001–PD086 (see "PD086 outcome" and its correction).
Before it, `index-X19rR9e1.js` (SHA-256
`78c471e5dbf525ec8f674bf93d8604f878a9a6422cdca30d9cab896a62586faf`), adding the
PD053 two-colour background (see "PD053 resolution"). Before it, `index-CktRI47M.js` (SHA-256
`12cc830717b542c635b52b737b1f36c72ff2d5761f072a3df84b50945f35737e`), containing
PD001–PD060 except the unchanged PD053/PD060, with Return-only map entry (PD055
addendum); scope and checks are in "PD036–PD060 outcomes" and that addendum.
The first PD036–PD060 build, `DdYiA7GB`, used jump-on-release map entry. Earlier builds keep their identities: `sa_kkrlg` (PD034),
`5kSWNAqO` (PD035). The PD001–PD033 combined build was `index-DEapE1-N.js`, containing PD001–PD033 and the
earlier portal correction (SHA-256 `4b248e24a332746369f048a23c9eebf25d0f758cc2ebc8a9168fbc4c5f2f5a03`).
The latest seven corrections have focused source/component checks and source
reviews. The production build succeeds with exactly 11 changed product files
from C2NBoAdF; no new full-suite, browser, Wine or campaign run was performed for
this batch. PD032's saved output reports five passes, but its reporting wrapper
failed afterward and did not retain the Node exit code; that distinction remains
in the detailed entry. Original matched-input captures, source conformance,
synthetic adapter controls and visible rendering evidence remain distinguished.

Earlier graphics, audio, loader/bridge and intro/resource observations retain
their actual build identities. They were not repeated or relabeled as observations
of this build. Each entry retains its pre-edit proposal and actual outcomes;
component checks and a successful build do not establish whole-game parity.

The retained-animation consumer differences are corrected in PD028 and PD030.
The separate conditional stale-slot hazard remains unproven: existing source
searches and captured sequences do not demonstrate an expired/reused foreign
handle being renewed. The delayed-event review found no synchronous queue
mutation in its selected handlers and direct paths. Original model-bounds
culling, dormant selectors, protected code and broader rendering/gameplay/device
coverage remain explicit boundaries; none is silently treated as proven parity.

## Change register

The available decompilation corpus and integrity audit were frozen before product
edits. See `../recovered-source/verification/pipeline-status-final-20261026.json`;
its protected-code and coverage limitations remain explicit. The phase-start
record `evidence/native/post-decompilation-comparison-start-20261026.json` retains
all 185 source-file hashes and the pre-edit version of this proposal register.
Corrections and their scoped outcomes are recorded below.
The portal correction is complete and archived as `index-Dz42124S.js`; it is
not counted as a post-decompilation correction.

Each entry will contain:

- Identifier, date and status: proposed, implemented, verified, or unresolved.
- Original module/hash, function/address or data record, and evidence path.
- Observed original behavior and its confidence or remaining uncertainty.
- Port location and concrete difference, including affected content or flows.
- Planned correction and any interaction with an intentional adaptation.
- Changed files, resulting build identity where applicable, and focused checks.
- Outcome, limitations and follow-up work. Failed attempts remain recorded.

Static agreement, executable-kernel checks, browser integration and native
runtime observations will be distinguished. Full campaign traversal is stopped
under the user's latest instruction and will not be silently resumed as a check.

## PD001 — Preserve original dynamic-light arithmetic rounding

**2026-10-26 — Implemented; focused arithmetic and component checks passed.**

Original authority: installed `kao.exe`, SHA-256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
The complete main export's `00499a60`, `00499be0` and `004b3040` preserve the
light radius setup, per-vertex contribution and integer conversion. Assembly at
`00499cac–00499d02` subtracts coordinates, squares and sums in Z/X/Y order, takes
the square root, then subtracts distance, multiplies the channel and divides by
radius. Each arithmetic operation uses the observed gameplay x87 PC24 setting.

The port's `src/dynamic-lights.js:nativePointLightColor` currently performs most
of that work with JavaScript double intermediates. Controlled execution of the
original instructions found different RGB output at **145 of 1,280 deliberately
selected integer-byte boundary vertices**. These probes establish an arithmetic
difference; they are not a prevalence estimate or a native screenshot result.
Evidence: `evidence/native/dynamic-light-precision-probes-20261026.json` and
`evidence/native/dynamic-light-precision-before-20261026.json`. The probe generator
is `tools/native/review_dynamic_light_precision.py`, and its input/tool hashes
are retained in the result.

Planned correction: reproduce the original float rounding and Z/X/Y sum order in
the light contribution helper, retaining byte truncation and per-light clamping.
Use the same rounded light bounds as `00499a60` where relevant. This does not
reduce framebuffer color depth, alter assets or limit browser output quality;
it restores the game's light calculation before full-color presentation.

Validation planned: compare all 1,280 original instruction results, retain the
earlier light fixtures, and exercise only affected world-light integration.
The shared 128-slot allocator, light lifetime/order and camera admission are
separate unresolved comparisons and are not claimed fixed by this change.

Changed product file: `src/dynamic-lights.js`; independent fixture coverage was
added to `tests/dynamic-lights.test.js`. All 1,280 boundary results now agree with
the original instructions. The six earlier original light fixtures and the
existing transform/removal checks also pass. Combined PD001/PD002 run: 51/51,
recorded in `evidence/native/post-decompilation-PD001-PD002-tests-20261026.txt`.
Included in production build `index-RTBkHnns.js`; native whole-scene comparison
remains open. PD006 separately addresses the allocator and camera admission.

## PD002 — Match procedural water's original pixel-selection arithmetic

**2026-10-26 — Implemented; original-kernel comparison passed.**

Original authority: the same installed `kao.exe` hash as PD001; kernel
`004946d0`, loader `00494050`, scheduler `00494c00` and original conversion
`004b3040`. The kernel multiplies a signed 32-bit speed/clock product, rounds its
floating operations at gameplay PC24, executes FSIN at extended precision, then
rounds the amplitude product and scrolling sum before truncating pixel offsets.
This matters even at clock zero: a sine just below one can round to an exact
integer amplitude before truncation.

The port's `src/procedural-texture.js:distortWaterRGBA` currently retains double
intermediates through the sine/offset calculations. Original instruction
execution using eight shipped descriptors (362, 722, 934, 1001, 1176, 926, 1165,
720) and four clock values found **3,683 different indexed-pixel results among
376,832 probes**, across ten of 32 cases. Controlled source pixels distinguish
sample selection; they are not replacement game artwork or a whole-scene image
comparison. Evidence: `evidence/native/procedural-water-kernel-20261026.json`,
`evidence/native/procedural-water-before-20261026.json`, and the hash-bound
generator `tools/native/review_procedural_water.py`.

Planned correction: reproduce the source integer multiplication and operation
rounding while retaining the eight-tick update schedule, original descriptors,
source pixels, palette, wrapping and color output. The existing hand-calculated
unit expectation for a near-peak sine must be corrected to the independent
original result, with this discrepancy retained in the before record.

Validation planned: compare all 32 original-kernel outputs and run only the
procedural texture checks and directly affected integration. Mode0 fire/diffusion
and the original global procedural clock lifecycle remain separate comparisons;
this correction does not claim to implement or verify them.

Changed product file: `src/procedural-texture.js`; tests in
`tests/procedural-texture.test.js` now include the independent original outputs.
All 376,832 controlled pixel results agree across the 32 cases, and the earlier
cadence, wrap and buffer checks pass. The corrected hand-calculated near-peak
expectation is explicitly explained in the test. Combined run: 51/51 in the
PD001/PD002 record above. Included in production build `index-RTBkHnns.js`;
full original rendered water/shield comparison remains open.

The directly affected sea and shield resource/binding integration checks also
passed 5/5, recorded in
`evidence/native/post-decompilation-PD002-integration-20261026.txt`.

Additional cinematic coverage compares `pw-6` and `p-morze` at phases0,13,1024
and65535: all81,920 pixels across eight new original-kernel cases agree.
`evidence/native/procedural-water-cinematics-exact-phase-20261026.json` and
`procedural-cinematics-focused-tests-20261026.txt` retain the results. The earlier
32 cases were not rerun. Mode0 reachability was reviewed separately in
`procedural-mode0-reachability-20261026.json`: none of its four descriptors is
selected by the audited shipped maps, enabled sea or fixed shield paths. This
does not implement mode0 or prove arbitrary modified/indirect paths unreachable.

## PD003 — Synchronize status and recovered-code reading documentation

**2026-10-26 — Documentation corrected and checked; no gameplay change.**

The root README still says campaign traversal resumed, contrary to the latest
user instruction and retained stop record. The recovered-code guide and main
decompilation document still say exports are running despite the final frozen
audit. Update those descriptions and PLAN to link the exact final verification,
list readable module outputs and preserve the protected-code limitations.
Also update the lighting/water findings to reference PD001/PD002's independent
results. The model-runtime override audit
`evidence/native/full-game-model-runtime-overrides-review.json` also closes two
older candidate gaps: discovered secondary blending remains zero, while eye/head
overrides already have dedicated implementations. Correct the stale generic
"not yet exposed" claim without claiming all model rendering verified. These
changes do not upgrade campaign or audiovisual parity status.

Planned files: `README.md`, `PLAN.md`, `recovered-source/README.md`,
`docs/full-game-decompilation.md`, `docs/asset-formats.md`. Verification: compare
status, module counts and relative links against the frozen audit and existing
campaign stop record. Outcome: documentation synchronized; all44 relative links
resolve, and the11 views /9,331 function records /9,330 C files agree with the
frozen audit. The recovered-code guide now links every accepted module directly.
Evidence: `evidence/native/post-decompilation-PD003-docs-20261026.json`.
Historical campaign notes remain explicitly labeled as superseded.

After PD015 integration, current status documents were checked again against the
closed campaign, original-code index and combined build receipts. All84 local
links across nine current documents resolve. The DcwY-OKG combined record binds
those exact document hashes and its source/runtime evidence; older checks retain
their original scope and counts.

A subsequent read-only completeness review found a missed startup wrapper at
`004a68e0`: startup's pointer table contains its address at`004cc104`, and the
original CRT iterator calls each nonzero table entry. The wrapper loads its
global object address and jumps to already recovered`0045c3c0`, which clears
one object byte. Other startup/exit entries are still being classified.
The bounded review established seven missing entry points: game wrapper
`004a68e0` and CRT startup/shutdown routines`004b9c68`, `004b9d0d`, `004be1cb`,
`004be1dc`, `004b9070` and`004bf1da`. Their111 independently decoded instructions
contain322 bytes. The separate305 decoded-but-unowned bytes comprise301 shared
CRT tail bytes, two INT3 bytes and two already exported instruction bytes omitted
from body boundaries; they are not305 bytes of missing gameplay. Exact review:
`evidence/native/main-startup-exit-gap-review-20261026.json` (SHA-256
`4f0648450f2cdf5c6b7407f8b75d6ab28f329399dc14fa27429320bd1eca1776`).
No missing port behavior is established by these original Windows/CRT wrappers.
Planned recovery: preserve the frozen exports, record only demonstrated missing
entries and their reachability, and export those routines in a new targeted
supplement from a copied analysis project. Verify the new instruction bytes,
function bodies and generated C independently; do not rerun every existing
module or promote undefined padding/data to code. Any resulting product
correction requires a separate behavior finding and pre-edit register entry.

Outcome: the seven entries now have readable C and assembly in
`recovered-source/supplements/installed-kao-startup-exit-20261026/`. Only those
functions were decompiled in a copied project. Verification preserves all3,987
prior main function bodies, eight initialized memory blocks, the canonical
project, original PE and checked frozen exports/control files. Supplement
verification SHA-256 is
`814c635b1e8600bda70dc68148069a6714044b883e1b970f3b9266ab120b5ed0`.
Root's independent targeted review checks31 artifact hashes, all111 instruction
records/322 original bytes, seven new entry identities and24 explained tail
expansion origins, with no findings:
`evidence/native/startup-supplement-independent-review-20261026.json` (SHA-256
`68ce834c1e16bc8af090df3ef9ff6c2d59a15a2071b2dfef818604ca2772641f`).
The consolidated `recovered-source/verification/recovery-index-20261026.json`
links the unchanged base and supplement:9,338 function records/9,337 C outputs,
one retained failure. These are overlapping analysis counts, not unique original
functions. The source wrapper clears an already zero-filled byte; no product
change follows from this recovery.

## PD004 — Use the original single texture level for minification

**2026-10-26 — Implemented; focused sampler/GPU checks passed.**

Installed renderer 1.18.6 (`7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f`)
creates a single texture surface in `10006be0`, with no mipmap flags/count, and
uploads/updates only that image through `100069b0`/`100065f0`. Initialization
`100054f0` selects linear minification and magnification. The machine-code audit
`evidence/native/keyed-alpha-audit-20261026.json` captures the surface descriptor
and filter changes; `docs/native-keyed-texture-review.md` explains the scope.
`OriginalScene.texture()` currently enables generated mipmaps and trilinear
minification, including copies used for procedural textures.

Planned correction: use one original image level, linear minification and
magnification in the shared game-texture path, preserving explicitly established
owner overrides. Audit separately created textures before changing them. No
source RGB, output bit depth or wrapper-forced runtime behavior is assumed.
Focused checks inspect sampler configuration and minified original-art or
controlled pixel output; no campaign rerun.

Implemented through new `src/native-texture.js`, the shared `src/scene.js` loader
and procedural texture inheritance. The shared45-check PD004/PD005 source set
passes. The final isolated GPU fixture has18 records:15 numerical assertions
and three prior-policy controls, with at most0.5 output-byte difference from
expected values. The separate raw-byte mipmap control isolates minification
from the color-space change. Original ring art, loader caching and point-sampling
owner overrides are included. Exact files, hashes, initial fixture-only failures
and checks: `evidence/native/PD004-PD005-validation-handoff-20261026.json`.
GPU output: `evidence/browser/PD004-PD005-texture-webgl-final-20261026.json`
and its PNG. This is controlled production-shader output, not native-device
screenshot equivalence. Incorporated into `index-RTBkHnns.js`.

## PD005 — Filter stored texture RGB before the display transfer

**2026-10-26 — Implemented; focused shader/GPU checks passed.**

The same original texture upload path stores untagged RGB bytes. The port marks
textures sRGB, causing GPU filtering after sRGB decoding; re-encoding the result
in `applyNativeColorModulation` cannot recover the original component mixture.
This known limitation is now backed by the complete renderer review linked in
PD004. Original byte classification, full-color RGB and source diffuse/fog/blend
behavior must remain distinct.

Planned correction: sample/filter original texture component values, then apply
the necessary transfer explicitly in the shader so existing byte-RGB lighting,
fog and final browser output remain coherent. Audit standard material hooks,
clones and custom sky/sea/particle shaders together; changing only a texture flag
would be incorrect. Focused GPU probes will cover interpolation, point sampling,
color modulation, additive materials and clones. This entry does not authorize
an unverified inverse-alpha/fade change: keyed transparency remains a separate
comparison until its owner/blend behavior is established.

Implemented in `src/native-texture.js`, `src/model-lighting.js`, `src/scene.js`,
`src/procedural-texture.js`, `src/sky.js`, `src/moon-sky.js`,
`src/sea-visuals.js` and `src/bonus-visuals.js`. Original RGBA bytes remain intact;
texture samples receive the display transfer after interpolation. Standard
material clones and the three custom sky/moon/sea fragments are covered. The
keyed alpha cutoff is unchanged. PD004's shared45 relevant checks and18 GPU
records pass, including encoded-component interpolation, diffuse tint, additive
upload, fog and preserved uniform tint. Exact hardware sub-byte interpolation
rounding remains outside this fixture. Incorporated into `index-RTBkHnns.js`.

## PD006 — Share dynamic-light allocation, lifetime and render admission

**2026-10-26 — Implemented; focused allocation/camera/component checks passed.**

Main-game functions `00499e10`/`00499eb0` allocate/release first-free slots in a
128-entry pool; `00499720` visits light slots in allocation order and applies
the original `004a5800` sphere/camera test. The current port concatenates separate
manager arrays in family order without shared admission or the independent
light visibility test. Source/caller evidence and bounded original execution:
`evidence/native/full-game-dynamic-light-pool-review-20261026.json` and
`evidence/native/full-game-dynamic-light-pool-20261026.json`.

The original also contains a proven defect: release clears the allocation flag
but leaves light-enable/position/radius fields. A freed non-final slot continues
lighting a controlled vertex (RGB20/40/60 becomes120/40/60). Prompt Section8
requires correcting reproducible original defects, so the port must not acquire
this stale-light behavior when its allocator is corrected. Newly reused slots
must not emit stale light before their owning effect supplies a valid descriptor.

Planned correction: implement shared light handles at the proved constructor and
removal boundaries, including exhaustion and first-free reuse; render live valid
descriptors in slot order with source-backed camera admission. Preserve the
independent 512-particle/1024-render pools, replay capture/restore and named
checkpoint reconstruction. Establish conditional/multiple allocations from
their actual constructors; a render-time slice to128 is not equivalent. Actor
Link-light settings have no established nonzero shipped use and must be labeled
separately if left dormant. Focused tests cover interleaved producers, exhaustion,
release/reuse, no stale light, camera edges and checkpoint/replay state.
Implemented in new `src/game/light-pool.js`, the particle scheduler, owning
effect constructors, `src/scene-events.js`, `src/scene.js` and
`src/dynamic-lights.js`. Exact changed-file hashes and160 distinct focused checks
are indexed in `evidence/native/PD006-light-pool-validation-20261026.json`.
All16,186 original sphere-admission cases agree. The two initial failures were
obsolete fixture contracts; the limited corrective run passed, and the first
log is retained. `docs/native-light-pool.md` explains the source bug correction,
allocation order, two light-owning class38 children and old diagnostic snapshot
migration. PD001 arithmetic is retained. Actor Link-light support remains a
separate comparison; class11 is addressed by PD008. Incorporated into
`index-RTBkHnns.js`; no native whole-scene light comparison is claimed.

A later read-only selector audit found no positive shipped actor Link-light use:
44 definitions explicitly set0; only empty `chmurka` omits the field, and it has
no authored placement among598 actors in65 scenes. Its boss-cloud constructor
explicitly passes0. Constructor and film color/range setter review is retained
in `evidence/native/actor-light-shipped-selection-20261026.json`. The generic
facility remains unimplemented; this scoped finding does not infer missing
defaults or prove arbitrary computed/archive paths unreachable. No product
change follows from this audit.

## PD007 — Preserve the separate procedural animation clock

**2026-10-26 — Implemented; focused original-kernel and component checks passed.**

Original `00494c00` advances 16-bit phase `005b4584` independently of level tick,
and samples every eight calls using counter `005b457c`. Resource initialization
`00493ef0` and cleanup `00493f10` reset that counter and resource count, retaining
phase. `004485b0`/`00448b80` call it before particle updates, including checkpoint
suspension. `00494050` warms a new texture at the current phase. The complete
reference index contains only the clock's single phase write. Bounded original
execution confirms preservation, independent level-clock rewinds and16-bit wrap
in `evidence/native/procedural-clock-lifetime-20261026.json`; its scope excludes
active resource teardown and full checkpoint execution.

The port feeds water and shield textures the level/render tick, so returning to
a level, changing film shots or rewinding a checkpoint can restart or rewind
their phase. Rounding absolute phase down to a multiple of eight also differs
after resource reload at a non-multiple phase.

Planned correction: maintain a session procedural clock, advance it once per
actual scene dispatcher call, reset only its resource cadence when the native
resource collection changes, and sample stateless textures at its exact last
update phase. Preserve it across checkpoint/world-tick restoration and film cuts;
pause/loading must not advance it. Full developer replay state may capture it
separately; original campaign saves/checkpoint archives must not gain this field.
All world, sea and shield consumers must share the clock, while sea height and
other unrelated clocks retain their existing source semantics. Focused checks
will cover resource reset, wraps, pause/no dispatch, checkpoint rewind, film cuts
and consumer agreement.

Implemented in `src/game/procedural-clock.js`, `src/main.js`,
`src/procedural-texture.js`, `src/sea-visuals.js` and
`src/shield-particle-visuals.js`. The session clock advances before each actual
particle dispatcher, with cadence resets only at collection initialization or
teardown. Film cuts, checkpoint restoration and pauses do not reset it. An
exact-phase texture API preserves non-multiple-of-eight phases; sea height still
uses the level clock. The read-only browser diagnostic exposes a copied clock
state. No save/archive fields were added.

Focused source/component verification: 51/51 checks passed in
`evidence/native/post-decompilation-PD007-tests-20261026.txt`. This includes the
retained clock trace, resource/phase wrap boundaries, and agreement of world,
sea and shield consumers across a level-clock rewind. Nine additional original
kernel fixtures at phases13,21,65535 compare all73,728 pixels exactly in
`evidence/native/procedural-water-exact-phase-20261026.json`; these use original
shield362, sea722 and world1176 descriptors. No-dispatch clock stability is
covered; actual browser pause and film integration remain to be checked in the
combined build. Combined production build `index-RTBkHnns.js` has SHA-256
`9ce7c12ec99708e456ef7e538901723412d6d501781792bc407458a5665ef28c`.
The focused isolated browser run passed: the first natural intro cut retained
cadence/phase, a labeled synthetic blur paused both clocks, Resume continued
them, and menu load reset cadence while retaining phase2853. Source fixtures
cover exact pixels; this browser check covers the actual main dispatch wiring.
Evidence: `evidence/browser/pd007-rtbkhnns-browser-20261026.json`. Its PNG was
captured during the opening menu transition, so it is not a settled-menu visual
comparison. The browser and temporary server closed normally.

## PD008 — Resolve the dormant class11 particle dispatch mismatch

**2026-10-26 — Implemented; focused original-state checks passed.**

The complete original main export contains class11 constructor `0047ea50`,
initializer `0047e670` and update `0047e730`. The port routes class11 to
`NativeElectricity.spawnEmitter`, which accepts only class10. Its dispatch
inventory labels class11 implemented despite that rejection. No authored class11
records have yet been found. This proves an implementation/inventory mismatch,
not a visible shipped-level failure or unreachable original code.

Planned work: trace all original constructor/dispatcher callers and the
initializer/update semantics, compare class10's implementation, and establish
whether shipped dynamic effects can instantiate11. Record the resulting scoped
correction before edits. If dormant, distinguish implementation completeness
from an observed gameplay fix. No synthetic activation will be presented as a
normal campaign occurrence. The resulting correction and checks are recorded below.

The source review is now retained in
`evidence/native/PD008-class11-source-review-20261026.json`:72 generic creator
call sites, four exact constructor callers plus an inline internal case,14
hashed native functions,51 enemy/control definitions and1,412 authored particle
records. Class11 is the original CLASS_RING, not class10 electricity. No shipped
named/actor/vehicle trigger was found. The DW2 opcode40 handler reads an arbitrary
class byte from recording data; its contents and indirect paths remain a stated
reachability boundary.

Scoped correction proposed before implementation: add a dedicated class11 ring
manager reproducing its constructor and update, register normal simulation and
conditional param2 light ownership, and integrate SceneEvents dispatch, replay
and native checkpoint reconstruction. Reuse the original ring mesh through
separate renderer instances; class13 remains independent. Verify original
instruction fixtures for height motion/acceleration, scale/alpha, yaw/random
consumption, top-boundary recycling or termination and light updates. Correct
the stale dispatch label. This establishes dormant implementation completeness;
no ordinary campaign occurrence or visible gameplay repair will be claimed.

A bounded original-instruction fixture also reproduces NaN scale when class11's
minimum and maximum heights are equal (division by zero). Proposed narrow
Section8 correction: retain the original kernel state for inspection, but mark
that non-finite frame undrawn so invalid transforms are not submitted to the
browser renderer. This is a degenerate-input safeguard, not a claimed shipped
level defect; no authored CLASS_RING descriptor was found. Regular finite
height, scale and lifecycle behavior remain source-defined.

Implemented in `src/game/ring-particles.js`, SceneEvents dispatch and scene
visualization, with replay/checkpoint integration and conditional shared light
ownership. Class13 retains its separate manager and default visual naming.
Ten original-instruction cases compare221 states, covering direct and internal
creation, acceleration, recycling/removal, light exhaustion, fractional height,
unsigned descending size and random consumption. All26 focused checks passed,
including13 existing class13/dispatch/checkpoint checks. The degenerate NaN
state is retained but not drawn as proposed. Exact files and outcomes:
`evidence/native/PD008-ring-validation-20261026.json` (SHA-256
`4ce966a13b8fbfc64efffb20619027d3613eb821139c33dbb06d46dd42465fb3`).
Not yet included in a production build; no shipped class11 occurrence is claimed.

## PD009 — Restore the original key-mask test and correct invisible keyed fades

**2026-10-26 — Implemented; focused source/GPU checks passed.**

The installed renderer's machine-code packing, state and owner review is in
`docs/native-keyed-texture-review.md`. The menu-only native32 capture
`evidence/reference/keyed-renderer32-20261026-a/report.json` confirms the actual
normal path: workaround flag0, fallback0, mode1 A1R5G5B5 inverse alpha, with a
640×480×32 framebuffer. All21 protected originals and the clone's saves,
configuration and drive links were verified unchanged/restored. This is texture
format/state evidence, not a butterfly image comparison. Full-color source RGB
and port output remain required; no RGB555/565 quantization will be introduced.

The original mode1 mask uses black=1/nonblack=0. With conventional prepared PNG
coverage C and uploaded diffuse alpha D, its alpha test is
`(1-C)*D <= 8/255`. The port's `C*D >=0.5` is different. Additive upload forces
alpha1 after multiplying diffuse RGB; its key test must still inspect the
filtered mask before the port's additive hook replaces fragment alpha.

Proposed correction: explicitly mark proven mode1 owners, retain filtered
coverage separately, and use the original inclusive inverse-mask predicate with
the uploaded alpha. Apply it coherently through world/model material clones,
authored billboards, pickup sprites/popups and bombs. Nonkey portal ring and
other mode0 textures retain their policies. Native popup sprite upload forces
alpha255 before blend selection: these stay blend0, not partial-alpha fades.
Bomb blend0 must use its actual source descriptor alpha for the comparison;
original receipts include203/242 rather than the port's current forced1.

There is a separate source-proven original defect for keyed blend2. A nonkey
interior has packed alpha0; multiplying by any partial diffuse alpha still gives0,
and SRCALPHA/INVSRCALPHA therefore leaves the destination unchanged. At alpha255,
character classification changes to blend0 and the interior appears abruptly.
The shipped motyl1/motyl2 distance-fade path reaches this combination. Prompt
Section8 calls for correcting such defects. Proposed narrow fix for mode1+
blend2 only: test the same opaque key shape `(1-C)<=8/255`, then blend with the
original diffuse opacity D. This preserves holes and makes interiors fade
continuously. Do not apply the correction to nonkey materials or claim the
original renderer already behaved this way. No live butterfly fade capture is
claimed.

Focused verification will cover opaque/additive/faded key edges, inclusive
threshold, source alpha, clone and owner policies, and untouched mode0 output.
Record original state receipts, changed-file hashes and isolated GPU outcomes.
The implemented files, evidence and outcome follow below.

Implemented in `src/native-keyed-texture.js`, texture metadata/loading,
composed model-lighting hooks and bomb descriptor alpha. Material copies retain
the key policy and refresh their per-material state at draw time. Eight source
checks, three composition checks and19 isolated GPU records passed. The final
GPU run has no page, console or network errors; its retained initial run passed
pixel checks but exposed a fixture-only favicon404. A fixture HTML correction
removed that error. Two independent read-only source reviews found no blocker.
Evidence: `evidence/browser/PD009-keyed-alpha-implementation-20261026.json`
(SHA-256 `7df4ebc222cddbda0601bf3d06e9be8cc2d433032939854292b77d988d6a59ae`),
`PD009-keyed-alpha-webgl-20261026-b.json` and its PNG. The final source snapshot
contains190 files. `docs/native-keyed-owner-review.md` records the exact mode
policies and original-defect exception. Not yet in a production build.

## PD010 — Select original BMP frames for animated world textures

**2026-10-26 — Implemented; exact frame preparation and focused checks passed.**

Original world loader `004549c0` sends animated descriptors through `00454590`
with format selector1; that routine calls `00453440` with format0, which loads
indexed BMP frames. Static descriptors separately prefer an existing TGA; that
branch is correct and will be retained. The port's animated-frame preparation
instead selects TGA before BMP. Both formats ship for texture1146, making the
prepared animation use the wrong source and transparency data.

Proposed correction: give type1 world animations an explicit native BMP-only
preparation helper, preserving their original schedule/delays and black key for
keyed descriptors. Refresh only affected prepared scene descriptors, generated
frame images and their manifest provenance. Inventory all authored animated
world descriptors to establish the affected set; current prepared metadata
contains1146 in level21, bonus23 and level23 (three descriptors /48 frame URLs),
with25 rendered blocks across those three scenes. The initial two-scene wording
was corrected after checking all three raw descriptors: all are keyed. Do not
change the native TGA preference for static textures or replace original RGB
with generated artwork.

Focused checks: exact source-file selection, original BMP RGBA/key conversion
for every repaired frame, unchanged animation timing and unaffected prepared
files. Source/owner evidence starts in
`evidence/native/keyed-owner-policy-review-20261026.json`; the resulting files and
verification follow below.

Implemented the BMP-only helper in `tools/prepare_assets.py` and an incremental
refresh tool. The refresh independently parses BMP palette/pixel rows, checks
raw and manifest hashes, and preserves schedules. All48 repaired frame
references match original RGBA/key conversion. Exactly20 prepared files changed:
16 frame images, three scene descriptors and manifest provenance;2,924 existing
files remain byte-identical and none were deleted. Two focused tests passed,
covering all five authored animation names and69 unique frames plus missing-BMP
rejection. Evidence: `evidence/native/PD010-animated-bmp-refresh-20261026.json`
and `PD010-animated-preparation-tests-20261026.txt`. The inventory contains19
animated descriptors and353 frame references. No production build or rendered
scene comparison is claimed yet.

## PD011 — Match original model-normal lighting arithmetic and lookup values

**2026-10-26 — Implemented; original arithmetic/table checks passed.**

Original `00415580` and table construction use instruction-ordered arithmetic and
integer conversion that the port approximates with double-precision vector
operations and `Math.floor`. Controlled original execution over764 normals finds
234 table-index differences and115 output-RGBA differences in the current port.
These deliberately selected boundary inputs are not a prevalence estimate.
Original degenerate normals write opaque black; the port and its old comment
incorrectly use white. Three shipped meshes also expose normal-component
rounding differences, although all863 displayed vertex colors in the identity
samples agree. Twelve transformed fixtures spanning3,452 vertices likewise
show no sampled displayed-byte difference; this limits the visible-impact claim.

The menu-only native32 table capture
`evidence/reference/keyed-renderer32-lighttable-20261026-a/report.json` retains
all512 float entries. All505 valid lookup values match the original PC24
construction bit-for-bit; PC53/64 differ in93. Seven padding values are0.25.
Capture SHA-256: `a14cbb1a7d77752333687034efa417c2029f7d23f4c72d69609b910438268884`.
The game exited and all clone saves/configuration/links were restored; all21
protected originals remain unchanged. An initial interpreter import failure
occurred before launch; its log is retained separately from the successful
system-interpreter capture.

Proposed correction: reconstruct the PC24 table using the original CRT acos
sqrt/product/atan2 operation sequence and rounded scale/add; reproduce ordered
face subtraction, cross products, squared lengths, reciprocal normalization
and normal sums; implement the native rounded X²+Z² then Y² normal ratio and
nearest-even FISTP after subtracting0.5, including base-color conversion. Emit
black for zero normals. Preserve the existing pose/model/camera transformation
pipeline, which has not been independently isolated by this audit. Full-color
output remains unchanged. Focused checks will compare the live table, original
normal/color fixtures and the retained transformed-mesh samples. Changed files,
evidence and outcomes follow below.

Implemented only the normal/table/color arithmetic in `src/model-lighting.js`,
preserving the separately reviewed PD009 shader composition. All26 focused
checks passed, including505 valid live table entries,764 controlled normals and
20 model cases spanning4,332 vertices. All512 table entries including padding
match the retained live capture bit-for-bit. Independent read-only review found
no blocker. Handoff: `evidence/native/PD011-validation-handoff-20261026.json`
(SHA-256 `5163d0fece1d504a3084035df650e384c31ff43e46d28a1f5c8ae00585af3ad4`).
An earlier comparison draft copied the old formula incorrectly; it is explicitly
retained as invalid and excluded from the final comparison. The original and
corrected results were unaffected. No new production build or whole-scene
visual equality claim is made by this arithmetic check.

## PD012 — Preserve per-resource procedural activation and uploads

**2026-10-26 — Implemented; focused original-state checks passed.**

PD007 correctly separates the session phase from level time. The original also
tracks each texture's active and dirty state. `00494050` deduplicates names
case-insensitively across the complete resource collection, warms a new resource
at the current phase, and returns existing resources without reactivation.
`00494c00` generates only active resources every eighth cadence. `00494cc0`
uploads dirty resources before visualization and clears their active flags;
clean resources keep their flags. Owner admission then calls `00494c90` to
activate resources for a future generation. A previously hidden texture's first
return therefore uses its retained upload. The port currently updates every
consumer to the latest sample phase and creates separate film-shot resources.

Proposed correction: introduce a shared collection with separate generated and
uploaded pixel state, native active/dirty flags, case-insensitive acquisition
and cancellation-safe disposal. Bind world, sea and shield textures to it and
share it across all preloaded film shots. Activate owners at their original
admission points before triangle clipping, using the existing source AABB
helper for world and particle owners. The viewport-aspect adaptation remains
intentional. Film cuts detach bindings; collection reset follows the established
PD007 load/unload boundaries. Pause and checkpoint restoration retain resource
state, and campaign saves gain no new fields. Keep the standalone generator APIs
for existing focused fixtures. Only supported shipped mode1 resources may use
the stateless warm-generation optimization.

The complete proposal, owner inventory and verification plan are in
`docs/native-procedural-resource-lifecycle.md` (proposal SHA-256
`01c0cbb2cfd355c75aae8c3bff34500fd321c641b570c2e465c497372b1cbad2`).
`evidence/native/PD012-procedural-resource-proposal-20261026.json` binds92 inputs
(SHA-256 `59bac0714521a3d23ef4e075cccbebd723f1b61407b3604f6ebc0fa3566d0393`).
All281 procedural world parts have source bounds; one is moving. No shipped
procedural billboard was found. Focused verification will compare the original
acquisition, generation and upload trace, shared film ownership, delayed return,
render-only activation retention, canceled loads and consumer admission, then
check the combined browser integration. No campaign or full-suite run is planned.

Implemented a collection and native resource-state module, world/billboard/
shield admission helper, shared sea/shield bindings and main scene/film lifetime
wiring. The copied diagnostic exposes names, active/dirty flags and generated/
uploaded phases; it cannot mutate live resources. All87 relevant checks passed,
including18 new resource cases. They compare19 original state observations,
14 native owner-admission cases and23 uploaded-image observations, including
case-insensitive deduplication, hidden-return delay, multiple pending cadences,
shared film ownership and canceled-load cleanup. Independent read-only review
found no material blocker and did not rerun those tests:
`evidence/native/PD012-independent-review-20261026.json` (SHA-256
`c76e955461341f9330bb535026da9ee3628b330b4bc3fac9a8ae8972afa0f67e`).
Final36-file handoff:
`evidence/native/PD012-procedural-resources-validation-20261026.json` (SHA-256
`f397ad776c08ea196efa11d5917fc590cb416b586422eac38b5f8ab7b5e79865`).
The23 uploaded-image observations compare94,208 pixels exactly across six unique
images. The original proposal copy is preserved beside its evidence. Combined
production/browser integration passes on `index-DcwY-OKG.js`:1,345 observations
span the natural first intro cut with one shared `pw-6` resource. Its hidden
upload remains at phase2800 while the session advances; pause freezes state,
resume continues it, and menu entry replaces the resource with1176 while
retaining session phase. The settled menu screenshot was visually inspected.
Receipt: `evidence/browser/pd012-dcwy-okg-browser-20261026-a.json`; zero
JavaScript/HTTP errors and complete browser/server cleanup. No campaign or
whole-scene native pixel parity is claimed.

## PD013 — Carry the player with animated model supports

**2026-10-26 — Implemented; focused source and combined browser checks passed.**

Original `004554c0` assigns a model part to collision faces whose vertices share
that part. `0045f4b0` retains support owner/face/part. `00466f50` obtains the
part's current original key transform; `00467550` caches local position and
heading anchors. At the beginning of player update, `004671c0` transforms those
anchors, applies displacement and yaw, and detaches on incompatible normal
signs. Tail processing refreshes anchors when needed. The port updates posed
proxy collision vertices but supplies no part carry transform, so floor contact
survives while lateral support motion and rotation are lost.

Four bounded original-instruction fixtures use actual Level3 `tasciag1`
conveyor and Level8 `kladka_1` bridge keys, placements and upward support faces.
The original conveyor carries X/Z by0.876465/0.407227 over one quarter and
3.505371/1.630859 over one frame; the current port gives zero. The bridge also
changes heading8192→8079 or7743; the port retains8192. These fixtures isolate
carry with explicit support state, not complete original floor acquisition,
body response or live traversal. Original evidence:
`evidence/native/proxy-support-carry-review-20261026.json` (SHA-256
`acb496716bccd49fe04bd24d0e8ec660fef7e8e63fb6d0d972bb0060edd4a024`),
with the independent production-adapter comparison in
`proxy-support-carry-comparison-20261026.json` (SHA-256
`5f2b4b039d1d45e98dc88549294d02ff7bbb76b5d7ea5c49c3ac02d97eb33548`).

Proposed correction: retain source same-part face ownership and stable support
identity; provide current key/placement transforms and the source mixed-part
fallback. Add a dedicated cached position/heading-anchor component at the
original early-update and tail boundaries. Preserve owner/part changes, normal
detachment, the inclusive MovingObjMaxDelta limit, movement threshold, quarter
interpolation flags and paused state. Prevent double carry from the old map
motion path. Establish reset/archive field lifetime before wiring checkpoint,
bonus and diagnostic replay; serialize stable identifiers rather than pointers.
Keep this bounded to support transport, not a general collision rewrite.

Detailed proposal: `docs/native-proxy-support-carry-review.md` (initial recorded
revision SHA-256; the document was subsequently extended with lifecycle/outcomes:
`65fc143c367197f99f069d7f010908e0ac1f0420c328747f3b3da17f3fbd9645`).
Focused checks will cover the four source cases, mixed-part fallback, support
changes, retained/heading-only anchors, normal detachment,99/100/101 displacement
and actual-player early yaw/no-double-carry integration. No campaign restart.
Implementation and results follow below.

Implemented the cached support component in `src/game/player-support.js`,
same-part ownership/transforms in `src/proxy-collision.js`, floor support metadata
and transport suppression in `src/game/collision.js`, early/tail player hooks
and scene pose-tick/replay wiring. Ten new focused checks pass, including exact
original matrices, anchors, positions and headings for all four shipped cases;
five existing carry/archive checks also pass. Actual `NativePlayer` and
`SceneEvents` component checks cover early heading, current quarter-tick wiring
and absence of double carry. The pre-PD015 handoff is
`evidence/native/PD013-validation-handoff-20261026.json` (SHA-256
`afe031f76266539e5a383781d9f6fbaff391c1777d025ddb745178cb09762709`).
PD015 shares the already correct support key selector; all four directly affected
checks passed after integration. Final source handoff:
`evidence/native/PD013-final-source-handoff-20261026.json` (SHA-256
`b2c0ffa3a87437685cb4833c042f99cfc01fa23d28fc5f27e61a5f82cbc911d3`).
Independent final review found no material blocker:
`evidence/native/PD013-independent-final-review-20261026.json` (SHA-256
`93d6e72a53f21a56fdbd7deb259a25710c039d186fd030788c335cfc3a9211b2`).
The combined DcwY-OKG browser fixture also passes. Its temporary Level1 response
contains the unchanged Level8 rotating bridge and an explicit diagnostic spawn,
with a test script delaying movement until tick400. Across36 moving samples
(ticks404–479), an idle production player moves75.604807 world units, turns
-8190 heading units and retains its local anchor exactly, at100health with no
pending or unsupported systems. Receipt:
`evidence/browser/pd013-dcwy-okg-browser-20261026-a.json`. There are zero
JavaScript/HTTP errors; two aborted music requests during deliberate skipped
scene transitions are retained separately. The paused diagnostic screenshot was
visually inspected, and the browser/server closed. No earned traversal claim.

Before implementation, the original reset/archive review established that
`00460600` clears support owner/face, both local anchors, prior normal and the
refresh flag. The native player archive remains its existing26-byte block and
does not contain support pointers. Accordingly, native checkpoint/bonus loads
will reset this support state and reacquire it through normal floor processing;
only detached diagnostic replay may serialize numeric owner/part/face and
anchors. This is the source-defined lifetime, not a new save-format feature.

The key-format review closes the supplied-content branch: all2,001 scene proxy
references use85 original T83d v12 models,79 animated with75,415 packed20-byte
keys. Complete key ranges match the extracted originals. Original `0040fb60`
loads those keys into model+44 and `0040fb40` clears the alternative+48 pointer.
Receipt: `evidence/native/PD013-proxy-key-format-20261026.json` (SHA-256
`d09a8120d48446417c57e683b5ae927b622920d513dc60e86dfba313faec798d`).
The alternative translation-only key path remains outside supplied-content
coverage; no speculative implementation was added for it.

## PD014 — Preserve packed-key quaternion and SLERP arithmetic

**2026-10-26 — Implemented; focused original-component checks passed.**

Original `00410590` and `00498400`, executed at measured PC24 with the captured
sine table, differ from `src/animation.js` in37/72 sampled combined-axis keys
and137/195 equal-input interpolation cases. Maximum component difference is
1.19e-7. This is a small reproducible numeric discrepancy; no visible or gameplay
effect is demonstrated. All10,240 existing sine entries already match the
captured table and require no change.

Proposed correction: round the remaining packed-key products, preserve original
X+Z+Y+W dot and Y²+Z²+W²+X² normalization order, use the CRT acos
product/sqrt/atan2 sequence, and round interpolation weights and reciprocal
multiplication. Leave frame/pose selection, angle quantization, translations,
group interpolation, quaternion-to-matrix construction, overrides and camera
unchanged. Coordinate with PD013 because its transforms consume animation data.

The diagnostic source-order formula matches all72 key and195 interpolation
fixtures exactly. Proposal and bound original evidence:
`evidence/native/animation-quaternion-precision-proposal-20261026.json`,
`animation-quaternion-original-20261026.json` and
`animation-quaternion-comparison-20261026.json`. Focused implementation checks
will reuse those independent fixtures and affected animation contracts. These
samples do not establish every transcendental input, every JavaScript engine
or complete model-pose arithmetic. Implementation and results follow below.

Implemented only `src/animation.js` (SHA-256
`000f3d8450e50d56408078d55a98373c8194c6aebc6b8f433ebc646147adcc77`).
All eight focused checks passed:72 packed-key and195 equal-input interpolation
cases exactly match original execution, plus six existing animation behavior
and converter checks. No sine-table change was needed. Exact11-file handoff:
`evidence/native/PD014-validation-handoff-20261026.json` (SHA-256
`1713f1e0ae2855ddc85285701b8266ef685eceef27914c1ff230313d7412fac6`).
The preceding source bytes remain available as
`evidence/native/PD014-animation-before-PD015-20261026.js` at the same source
hash. The small numerical-impact limitation remains; no full pose equivalence
claim follows from these component checks.

## PD015 — Select original proxy animation source and target keys

**2026-10-26 — Implemented; focused checks and independent review passed.**

Original proxy callback `004ac6e0` selects an explicit current and next integer
key for `004136d0`/`00411d70`. Reverse selects the previous key; flag0x200000
controls endpoint wrapping, flag0x100000 admits interpolation, and pause makes
the weight zero. A flag-clear owner uses `00413360` with target frame0 and zero
weight. The port instead renders `frame + quarter/4` for any playing proxy,
which always blends forward and ignores these selection gates.

The original Bonus16 script sets four Normal-enabled wheel owners to reverse.
Actual callback execution finds approximately3.331 world-unit vertex differences
at quarter1 and9.992 at quarter3. Keeping the explicit original current→previous
pair reduces the residual to0.00006103515625. Subtracting a quarter from the
frame is insufficient because it changes which key supplies reversal/group
policy. Fifteen bounded actual callback poses include those four wheels,
stopped/forward/endpoint controls and Level3/8 samples; twelve separate cases
check direction, pause, interpolation and endpoint flags. Original sampled
model groups, motion keys and initialization scripts are hash-validated.

Proposed correction: add one shared selector returning current source, selected
target and weight, and an explicit-pair `ModelAnimation` entry point using the
existing pose implementation. Apply it only to ordinary animated map proxies.
Reuse the selector in PD013 support while preserving its separate native raw-key
path at weight0 and single SLERP otherwise. Keep vehicle, film and hero entry
points and remaining pose-matrix arithmetic unchanged. This corrects the port;
it is not an original-game defect correction.

Proposal: `docs/native-proxy-pose-selection.md` (SHA-256
`282d130e61732b4d38fab9c4cc02bb9acc83adad907cd5646d1f5183c4f3cc9b`).
Evidence: `evidence/native/proxy-render-pose-original-20261026.json`,
`proxy-render-pose-comparison-20261026.json`, `proxy-render-pose-inputs-20261026.json`
and `proxy-pose-selection-original-20261026.json`. Focused checks will compare
all15 poses within their recorded preexisting matrix residuals, all12 exact
selection cases, source-key reversal and affected support integration. The
remaining conveyor/bridge pose residuals0.00048828125/0.0001220703125 have no
demonstrated visible/gameplay effect and are outside this selection correction.
Implemented the shared selector in `src/proxy-animation.js`, explicit pair API
and cache invalidation in `src/animation.js`, and ordinary proxy render/support
selection in `src/scene-events.js` and `src/proxy-collision.js`. All eleven focused
animation checks passed, covering the twelve original selection cases, fifteen
callback poses within their recorded residual bounds, source-key reversal,
cache invalidation and ownership guards. All four affected PD013 support checks
also passed. Independent source review found no blocker. Final handoff:
`evidence/native/PD015-validation-handoff-20261026.json` (SHA-256
`efadffb6a27f29ffdda52d38de64df4d23335c1cb7e7fdde9ba0d088ce10f449`).
PD014's preceding whole-file source is preserved separately. No remaining pose
arithmetic was changed. The combined `index-DcwY-OKG.js` build and affected
moving-support production-browser check pass as recorded under PD013.

## PD016 — Preserve original world-pose arithmetic for animated proxy collision

**2026-10-26 — Implemented; focused source and affected browser checks passed.**

The remaining PD015 world-coordinate differences are reproducible in the
original `004ac6e0` → `004136d0`/`00413360` → `00411d70` → `00494e60` chain.
Original code rounds matrix/translation/shape operations at PC24 and composes
the part, axis exchange and type6 owner before transforming a vertex. The port
first rounds local posed vertices and then applies its owner matrix. On the
Level8 bridge, even an already exact local pose leaves28 differing world
components. Merely rounding local arithmetic does not remove the discrepancy.

A diagnostic preserving original composition and operation order exactly
matches606 world vertices across21 cases and41 nonempty parts. These include
the15 prior conveyor/bridge/wheel cases and six controlled cases using original
BOX_1, ROS4 and ROS1-NEW assets. The latter explicitly exercise another motion,
different groups, reverse selection, disabled interpolation and a labeled
reversal-bit toggle. No supplied asset was changed. Maximum prior sampled
residuals remain0.00048828125/0.0001220703125; no visible or gameplay impact
has been demonstrated for these small differences.

Proposed correction: add `src/proxy-world-pose.js` to compute canonical world
vertices for ordinary animated proxies, with original PC24 arithmetic and
composition order. In `src/proxy-collision.js`, select the original source and
target motions/keys and write those vertices directly, without a second owner
transform. Flag-clear `00413360` explicitly selects target motion0/frame0.
Use effective pose changes in `src/scene.js` collision-cache refresh even if the
display geometry version is unchanged. Preserve vehicle/static/no-pose fallback,
the generic local display path, mesh transforms, sound bounds and the distinct
PD013 support-key arithmetic.

Require zero numeric tolerance for all606 captured vertices and their bounds,
production-adapter output, fallback guards and pose-only cache refresh. Recheck
only affected proxy/support integration, including the four exact PD013 support
cases. The original projected `00494f00` path was disabled in these probes, so
this is collision-coordinate evidence, not camera/GPU equality.

Detailed proposal: `docs/native-proxy-world-pose-precision.md` (initial SHA-256
`17a864e50a74952df808667248415daca9c7543bc628b75c836c167a00ad5625`).
Bound evidence: `evidence/native/PD016-proxy-world-pose-proposal-20261026.json`
(SHA-256 `4a4a246d98f1c0ed0a85a21a2c8a2581abff380e258abe03e3bd0ecd2084ce10`).
The initial diagnostic analyzer's zero-vertex indexing failure is retained and
disclosed; its repair did not modify original execution or product code.
Implementation and outcomes follow below.


Implemented exactly the proposed three product-file changes. All194 preceding
Dcw source files were compared against the frozen snapshot: only
`src/proxy-collision.js`, `src/scene.js` and new`src/proxy-world-pose.js` differ.
Generic animation, display, audio and support arithmetic remain unchanged.
Nine focused checks pass: four new checks include all606 exact original world
vertices and bounds, adapter/fallback paths and pose-only cache refresh; four
affected support checks preserve their exact source fixtures; one existing
static-placement check also passes. Independent read-only implementation review
found no blocker and repeated no tests. Final source handoff:
`evidence/native/PD016-validation-handoff-20261026.json` (SHA-256
`99d2e60e47d3f9c91e1096c50c06523c165b0c0f32070ca83c13f7ec7f541932`),
with independent review`PD016-independent-final-review-20261026.json` (SHA-256
`5184991c91d4ab2feaf1686ee73a6a6c66c1471203dbeb832fa01589d47af6d2`).

The affected production bridge fixture passes on`index-CsmEoyF-.js`:36 moving
samples retain zero local-anchor drift with75.604807 world units of carry and
-8190 heading units,100health and no pending/unsupported systems. Receipt:
`evidence/browser/pd016-csmeoyf-browser-20261026-a.json`. Zero JavaScript/HTTP
errors; two cancelled music loads at deliberate scene skips remain disclosed.
The paused diagnostic image was visually inspected and browser/server cleanup
completed. The unchanged Dcw intro/resource check was not repeated. Original
projected494f00 output, native collision-plane arithmetic and whole-game parity
remain outside this correction.

## PD017 — Preserve ordinary proxy collision-plane arithmetic

**2026-10-26 — Implemented; focused original-component checks and independent review pass.**

Original ordinary proxy callback `004ac6e0`, at `004acae5..004acbf6`,
rounds edge subtraction, cross products, normalization and plane distance at
PC24 in a specific operation order. The port currently uses Three's double
precision normal and dot product. Direct execution of that original loop with
the retained PD016 world vertices yields937 planes across21 cases;764 current
planes differ numerically. Maximum component and plane-distance differences
are4.1673479631021415e-7 and0.0017764342064765515 respectively. A diagnostic
using the original order matches all937 planes bit-for-bit, including signed
zero. No enabled/sign/wall-classification difference occurs in these samples.
Controlled centroid floor queries differ by at most0.00241851806640625; this
is not an observed player contact, native full-query comparison or visible bug.

Proposed correction: add a dedicated original plane helper, mark ordinary
nonvehicle parts explicitly in `NativeProxyCollision`, and consume that marker
in `TriangleWorld.updateDynamicPart`. Preserve triangle/support identity,
allocation reuse, broadphase bounds, enabled/degenerate policy and timing.
Unmarked parts, vehicle parts and static/moving map planes remain outside this
change. Independent caller review found no demonstrated refresh-order defect:
native callers request planes before use, while the port refreshes before the
player step. Native cached endpoint bounds and degenerate-face query behavior
remain separate unresolved correspondence questions.

Require exact937-plane results through both helper and production adapter,
focused cache/refresh checks, zero-cross controls and unchanged unmarked,
vehicle and static-map behavior. No Wine, campaign or complete test-suite run
is planned. Proposal: `docs/native-proxy-collision-plane-precision.md`
(SHA-256 `aaff9e3d0d020a804d94bd3d7c0ef4251261c717f40ce0b0a741325651fd2759`).
Bound receipt: `evidence/native/PD017-plane-proposal-20261026.json`
(SHA-256 `13a90fbb4e6a04c79e277d912c092afb5432b596b055c2802f1f951364908295`).
Implementation and validation outcomes will be recorded below.

Implemented the three proposed product files: new`src/proxy-collision-plane.js`,
producer metadata in`src/proxy-collision.js`, and its conditional consumer in
`src/game/collision.js`. The helper and actual producer/world adapter match
all937 original planes exactly. Five initial focused checks passed, including
six original branch controls, scoping guards and unchanged static-map planes;
the existing changed-pose/cache-reuse check also passed. An added static-proxy
control initially compared unequal signed-zero inputs after the unchanged
fallback transform. That failed fixture and explanation are retained; only
the fixture was corrected, and the affected check then passed. No product
change was made for that fixture failure.

Final source handoff:`evidence/native/PD017-validation-handoff-20261026.json`
(SHA-256`e0ab49a8177341ce4b740b6596e74f21f6a78db79fe4b1cdb3e60d49c780d14e`),
with preserved source snapshot before any later floor-query edit. Independent
review verified all23 handoff files and found no blocker; no tests were repeated.
Review:`evidence/native/PD017-independent-review-20261026.json` (SHA-256
`8e5fd025340266aa686bce86e51f366ce7661f191383e82c8067848d42247005`).
No new browser/native live or campaign result is claimed at this stage.

## PD018 — Apply the original proxy loader's interpolation flag

**2026-10-26 — One-line correction implemented; production browser check pending.**

Original loader`004564b0` executes`OR EDX,0x100000` at00456565 before
storing the runtime flags at owner+0x34. Prepared metadata retains the raw
file flags, and`src/scene.js` currently copies those raw flags into the actor.
Static inventory finds1,784 animated nonvehicle owners with this bit clear in
their raw metadata. This is a source-data count, not a live visual-effect count.
Review the runtime flag consumers and script/reset behavior before proposing
the smallest initialization change. Keep immutable raw metadata intact and
record the scoped proposal and validation below before any product edit.

The completed read-only review confirms all2,001 prepared flag words match
original map bytes across65 scenes. Of the1,784 animated nonvehicle records
with this bit raw-clear,1,141 have matching authored vPlay text; textual
presence does not establish execution or visible motion. Six original PE
instructions are directly checked. Native vPlay/vPause/vReverse leave the
bit intact, reset preserves it, and NativeObjectStates already separately
adds it to nativeFlags. Actor capture/restore retains initialized source flags.

Proposed product correction is one initialization expression in`src/scene.js`:
actor flags become`p.flags | 0x100000`. Keep raw prepared data, placement flags,
collision masks, sound bounds, archive format and the valid controlled
flag-clear selector branch unchanged. Vehicle ownership remains distinct.
Level1 maxobj14 provides a shipped raw-clear example:69679 becomes1118255;
its authored script starts motion0 at frame9. Existing PD016 raw-clear direct
callback cases remain valid controlled branch evidence, not normally loaded
owner states. Do not modify or relabel their immutable captures.

Proposal:`docs/native-proxy-loader-flags.md` (SHA-256
`f90b86318ce410de0ff1e5a9c02794567f4fec010b3dfd2f75428f21d2221f61`).
Bound253-file receipt:`evidence/native/PD018-proxy-loader-flags-proposal-20261026.json`
(SHA-256`36a04b179f430d0032eae810fb2db31b93ef0044d3357aadd5deb57955be9dff`).
Validate the actual production actor boundary in a fresh isolated browser on
unchanged Level1 with ordinary New Game, read-only flag/pose snapshots and
observed fractional-quarter motion. Review already-set, static, vehicle and
capture/restore boundaries; reuse existing unchanged selector arithmetic
fixtures. Avoid a source-text assertion that merely mirrors the one-line edit.
Any affected support check remains separate from earned campaign traversal.

Implemented only that one actor-initialization expression. Preserved the
pre-edit proposal, source and registered-ledger snapshots. The resulting
`src/scene.js` SHA-256 is
`d8b05da950563a7f87488a36dd7a2ee475bd1bd7fec9f7b9c0ed7fdea145bc4c`.
Ten reviewed consumer/converter files remain unchanged; already-set flags,
static motion absence, vehicle ownership and capture/restore behavior retain
their contracts by source review. No selector arithmetic test was repeated
for this input-only correction. Source delta:
`evidence/native/PD018-scene-delta-20261026.diff` (SHA-256
`1493d7c573ceed2ff6ba919cc1e3c1f172e5fd3c5fb61e8d060bd0e087e121e2`).
Handoff:`evidence/native/PD018-implementation-handoff-20261026.json`
(SHA-256`72105a6daf51480015b921c86a2bab35f945dc1adbc645aeac06dde52ff95582`).
The actual browser boundary remains pending the combined build.

Independent source review found no blocker, checking the six original
instruction sequences and reconstructing the exact one-line delta. It verified
the unchanged consumers and retained historical ledger snapshot; no tests were
repeated. Receipt:`evidence/native/PD018-independent-source-review-20261026.json`
(SHA-256`fef1847dafc7011c90becbd2d96368cb872f7ca569588dd40a144320d56085ba`).

## PD019 — Preserve ordinary proxy triangle floor-query arithmetic

**2026-10-26 — Proposal and independent source review complete; implementation underway.**

The original dynamic-proxy reader`00444e90` invokes triangle evaluator
`00444990`, which selects winding by normalY and rounds edge products and
height arithmetic at PC24. Current`nativeFloorHit` uses double precision edge
cross products and rounds only the final height. Direct unmodified original
execution on retained PD017 geometry produces2,216 controlled queries over21
cases, with1,595 accepted. Current evaluation differs on seven edge admissions
and595 accepted heights. A source-order diagnostic agrees on all admission and
height bits, including negative zero. The seven edge differences are on the
original Bonus16 wheel samples.

The maximum36.088321685791016 height difference occurs on a nearly vertical
conveyor face at a controlled vertex; it is not observed player contact.
For abs(normalY)>0.05 the sampled maximum is0.00347137451171875. These probes
do not execute competing-floor selection, owner broadphase or live gameplay.

Proposed correction: a dedicated source-order evaluator selected only by
PD017's explicit ordinary-proxy marker. Preserve existing eligibility/slope
options, owner masks, ranking, support and broadphase. Leave unmarked parts,
vehicle and map geometry unchanged. Independent ABI/winding/caller review
must precede implementation. Reuse the2,216 original results for focused
helper and production-adapter checks and only affected support integration.
Do not rerun campaign traversal, Wine or the full suite.

Proposal:`docs/native-proxy-floor-query-precision.md` (SHA-256
`15604690e43917e67b523f200a8aa29e2a7977da90308d442bafdb1210abe7e4`).
Receipt:`evidence/native/PD019-floor-proposal-20261026.json` (SHA-256
`7bb2745396e59ef0d45955b4f2526f56b60c43ed8e7896a48e8e6e0422bfaa56`).
Original fixture:`evidence/native/proxy-floor-queries-original-20261026.json`
(SHA-256`ea359cc832da55c825aa9dae5dcca27f97e4f1b7ca6560d7f58f578847c74457`).
Independent probe review found no material blocker. It checked all bound
proposal/original/comparison inputs, six-argument ABI, global query pointers,
corner reversal and PC24 arithmetic without rerunning probes or tests.
Receipt:`evidence/native/PD019-independent-probe-review-20261026.json`
(SHA-256`075b1042930a8960d600f240786b5e30f16181bd616924709343425d47befb6b`).
Implementation proceeds within that registered scope. Copy/reset the explicit
ordinary-proxy marker on every reused collision item so a later unmarked or
vehicle update cannot retain the evaluator selection.

Implemented new`src/proxy-floor-query.js` and narrow routing/marker reset in
`src/game/collision.js`. Both the helper and actual marked TriangleWorld adapter
match all2,216 original query results and1,595 accepted height bit patterns.
Five initial focused checks passed. The sixth initially assumed the retained
native sample set contained an accepted downward face; it does not. The failed
fixture and source are preserved. Replacing that assumption with an explicitly
synthetic reversed-face caller control made the affected check pass; product
code was unchanged by the fixture correction. Both directly affected support
checks also pass. The unchanged plane suite was not rerun.

Handoff:`evidence/native/PD019-validation-handoff-20261026.json` (SHA-256
`a23c7390520f24eec441a7b793b067e15b8a92d06afd42412268c82d13d7e469`),
binding32 files including pre-edit and final source snapshots. Independent final
implementation review and the combined production-browser check follow.

Independent final review is now sealed with no material blocker; all32 handoff
hashes match. It retains six floor checks and two affected support checks, with
no reviewer rerun. Receipt:`evidence/native/PD019-independent-final-review-20261026.json`
(SHA-256`dd6dd02b5fb81ea5208481ff4e5443409ef520ee42e9e8696fb78ff5c57d9e57`).
The collision source snapshot is preserved before the subsequent PD020 work.

## PD020 — Preserve original animated-proxy collision-query bounds

**2026-10-26 — Prospective correction recorded before product edits.**

Original`004ad250` caches floor(min)/ceil(max) world bounds per integer motion
key. At the post-script bounds stage,`004aa890` selects the current box or unions
it with the selected adjacent key when interpolation is active. Original
initialization/reset uses raw frame0 bounds until that stage runs. The port
currently supplies instantaneous fractional-vertex bounds to collision queries.

This produces a demonstrated controlled contact difference, not merely different
box numbers. On original Level8 kladka_1 frame0/quarter1, a radius16 sphere at
the top-face tangent is accepted as face11 by original`00425240`/`004253d0`/
`00425820` with the native cached box. Replacing only that box with instantaneous
bounds rejects the same query before its callback. Four nearby controls agree.
The actual port query reproduces the miss; substituting the original owner box
makes all five contacts/face identities match. The canonical PD016 helper also
matches two newly captured integer endpoint poses,40 vertices and their raw/
rounded bounds exactly. These are controlled queries, not observed player
contacts, a camera route or campaign evidence.

Proposed correction: add a dedicated collision-only endpoint-bound cache and
selected query box for valid ordinary animated proxies. Keep instantaneous
vertex bounds separate. Refresh at the actual post-script bounds stage,
including suspension; preserve raw initialization/reset and replay/native-world
restore distinctions. Supply the selected box to owner admission while retaining
face boxes, planes, ordering and masks. Leave static/no-motion/vehicle/fallback,
audio's separate cache/timing, renderer culling, zone bounds, support matrices,
frame clocks and prepared data unchanged.

Require exact two-endpoint and five-query fixtures, current/adjacent selection
at quarter/pause/reverse/clamp/wrap boundaries, initialization/reset/restore
lifetime and fallback guards. On-demand caching is acceptable only for the
same pure original endpoint values. Existing per-face broadphase XZ filtering
and complete ray/camera equivalence remain outside the established evidence.
No full suite, native game launch or campaign traversal is planned.

Proposal:`docs/native-proxy-query-bounds.md` (SHA-256
`75c6d5cd7281ee81d1883cefcec506a3a8bd3725c31a968fe94347b06aee0c17`).
Receipt:`evidence/native/proxy-query-bounds-proposal-20261026.json` (SHA-256
`4343ca9c8eeb660cc9576edef074a3258c823d114b0df0ea273a23cf22931fa1`).
Original corrected capture:`proxy-query-bounds-original-20261026-b.json`
(SHA-256`91158fa694e010672f5fd265799183e3bcf1dc20065bf76f5f138d7d04c0dae5`).
Production comparison:`proxy-query-bounds-comparison-20261026.json` (SHA-256
`9202259f0965403d01746c34e689e10fb43c06d4bfdb4c707cd4e7863c3126eb`).
The earlier capture's late-installed observation hook gave unusable callback
counts; its helper/report remain retained. Attempt b observes the real cached
callback returns with unchanged geometry/planes and no patched instructions.
Host floor/ceil follows the original source; original CRT rounding routines and
the full loader were not executed in this component fixture.

Implemented a dedicated collision-only endpoint cache in `src/proxy-query-bounds.js`,
with narrow lifecycle integration in proxy collision, scene and scene events, and
separate owner-box selection in `src/game/collision.js`. Seven focused checks
pass: native endpoint boxes/40 vertices, ten original selection controls, all
five actual generated-bound contacts, update ordering including suspension,
query-only publication, replay/reset/nonreset and fallback behavior. Two initial
test fixtures lacked `enemy.resolve`; their failed log is retained and the fixture
was corrected without a product change for that failure.

Handoff: `evidence/native/PD020-implementation-handoff-20261026.json` (SHA-256
`81c965da6a1549e19bc9b8cd228b1260f9d9b7745d5e48d021be52665cb26562`).
Independent review found no blocker and verified 73 bound files without reruns:
`evidence/native/PD020-independent-final-review-20261026.json` (SHA-256
`1f1baf2bd7bccb05371782627114902fe4cd213d9709c73227de06b478e4701b`).
The release seal preserves the completed source snapshot before PD021's shared
file integration. The combined browser check remains separate and pending.

## PD021 — Preserve static source-map polygon floor evaluation

**2026-10-26 — Proposal recorded before implementation; independent review underway.**

Original`00444e90` uses source-order PC24 triangle evaluation, inline or via
`00444990`, and quad evaluator`00444b50`. The latter keeps the four original
edges and requires height strictly below the maximum; triangles allow equality.
Current map evaluation uses display triangles, double intermediates and the
same inclusive maximum for both shapes.

The bounded probe copies unmodified map vertex/face bytes for six triangles
and six quads each from Level1/8, directly checks selected prepared coordinates,
source planes and polygon order, and executes the original helpers. Across24
faces and300 controlled queries,223 are accepted by the original. Current
production face items differ on33 admissions and122 accepted heights, with
maximum0.00290679931640625. All33 admission differences are maximum-height
boundary probes; no edge hole, live contact or visible defect is demonstrated.
The source-order polygon diagnostic matches every admission and height bit.

Proposed correction: add a static source-map helper selected only for explicit
matching three/four-corner original polygon/type metadata and a stored source
plane. Preserve original corner order/Z reflection, PC24 arithmetic and the
shape-specific maximum. Keep owner masks, slope/below options, floor ranking,
face boxes/grid, support metadata, display geometry and rendering unchanged.
Generic/unmarked, malformed-metadata, moving/pushable, vehicle and ordinary
proxy paths retain their existing handling. Moving transforms require separate
evidence and are outside this proposal.

Require independent probe/source review, all300 original results through the
helper and actual static-map adapter, boundary/caller controls and unchanged
fallbacks. Recheck only directly affected floor integration; use the pending
combined-build browser checks rather than a campaign or full-suite rerun.
All sampled source normals are upward; downward reversal is currently source
reviewed, not an additional native runtime observation.

Proposal:`docs/native-map-floor-query-precision.md` (SHA-256
`68f6a9427a65e1d1bc7399175b208406d1e65dbf8753b5e6a21bac5d0dc708da`).
Receipt:`evidence/native/PD021-map-floor-proposal-20261026.json` (SHA-256
`10f45f58dc841f37057b28dea482d588b76cca3f3e66c60487dd913bccc80eb7`).
Original capture:`evidence/native/map-floor-queries-original-20261026.json`
(SHA-256`d9a2d815da1e759a906c2c0a628711ab3663fe0825fd46fbe2a4dcd38c5157dd`).
No full dispatcher, owner broadphase, competing-face ranking or gameplay was
executed in this per-face comparison. Implementation and outcomes follow.

Independent probe review found no blocker. It verified14 original and five
comparison input hashes, independently inspected all24 raw source face/corner
records, and confirmed the static inline triangle arithmetic as well as both
helpers' ABI and maximum predicates. No probes/tests were rerun. Receipt:
`evidence/native/PD021-independent-probe-review-20261026.json` (SHA-256
`52b50ce9207acb60eedb5d5e7bf6fa79be91dc83f648bcd7931ff8469bc93d13`).
The comparison's historical consumer is preserved in the PD019 source snapshot.
The separate proposal was bound while registered PD020 work was in progress;
its exact intermediate consumer bytes are retained in
`evidence/native/PD021-proposal-consumer-snapshot-20261026.js` with an explanatory
JSON. That is not a validated baseline. PD021 will take its actual pre-edit
snapshot only after PD020's review is sealed, preserving sequential evidence.

PD021 is implemented in `src/map-floor-query.js` and a narrow static constructor/
dispatch addition in `src/game/collision.js`. Nine unique focused checks pass,
with no failures: helper and actual static adapter match all 300 original queries
and 223 accepted height bit patterns; metadata/fallback/caller controls pass;
the affected 2,216-query ordinary proxy adapter and two moving-floor/plane
fallback checks remain passing. No whole suite was repeated. The actual adapter
check restricts nearby candidates to the admitted source face, matching the
native fixture boundary; it is not a broadphase or full-dispatch test.

Final handoff: `evidence/native/PD021-validation-handoff-20261026.json` (SHA-256
`62b757ef748409673c52056c31d9d3962ab667acf2aa6596ba4ced5efe1c8b2f`).
Root's independent read-only review verified all 43 handoff files, original
instruction predicates and exact source integration with no material blocker
and no test reruns. Receipt:
`evidence/native/PD021-independent-final-review-20261026.json`.
Combined build and affected browser checks follow.

### PD003 follow-up — Supplied vehicle mesh-collision selector

A read-only audit found all 12 supplied control/control2 definitions across six
placed vehicle models explicitly set `collide.mesh FALSE`; seven placements
use these models. Original encrypted text was decoded with the established
native text decoder and matches prepared text exactly in all 12 files. This
supports leaving the generic unimplemented mesh-collision branch unchanged for
these supplied definitions; it does not prove arbitrary runtime or modified
content cannot select it, nor revalidate ordinary vehicle gameplay.

The initial audit mistakenly tried to parse encrypted original bytes as text;
its absent original values are not parity evidence. It is retained and superseded
on that point by `evidence/native/vehicle-mesh-collision-shipped-selection-20261026-b.json`
(SHA-256 `87ea3bf99eba55c23aeb960521f4866b45d408b36129c1cf4220f54c7bf85215`).
No product change follows this audit.

## Combined PD017–PD021 build and focused browser verification

The five registered corrections are integrated in `index-BjW5GLyA.js` (SHA-256
`4b1f36bd064e5413e8bb677c493621e2fc0354b971cd4657c8553d549b9ed8e0`).
Compared with the preceding Csm build, exactly eight product source files
change: four new collision helpers, collision/proxy collision, scene and scene
events. The source snapshot contains 199 files; prepared runtime assets are
unchanged. Build succeeds with the existing bundle-size and mixed static/dynamic
import warnings.

Two affected Chromium155/SwiftShader browser checks pass with fresh temporary
profiles. Ordinary New Game Normal enters unchanged Level1 and observes the
original `maxobj14` actor: raw flags 69679 remain unchanged, runtime actor and
collision flags are 1118255, and all four interpolation weights appear. Forty
read-only observations cover ticks80–161; frame30 changes 150 collision
components between weights0.25 and0.75. No scene/script/player state is injected.
This confirms normal loader integration, not earned campaign progression.

The isolated bridge fixture separately passes 36 moving samples at ticks404–479,
75.60480727505288 world units of carry, -8190 heading units and zero local-anchor
drift, with100 health. Its diagnostic scene replacement remains explicitly
identified. Both checks have no JavaScript/HTTP errors, missing models, pending
systems or unsupported events. Each retains two aborted music requests caused
by deliberate scene skips. Both screenshots were visually inspected and both
browser/server pairs closed. No campaign, Wine, full suite or unchanged
intro/audio/GPU checks were repeated.

Receipts: `evidence/browser/pd018-bjw5glya-browser-20261026-a.json` and
`evidence/browser/pd020-bjw5glya-browser-20261026-a.json`. The immutable source
admission is `evidence/browser/BjW5GLyA-source-admission-20261026.json`.
Earlier component and browser reports keep their original build identities;
this combined result does not convert bounded evidence into whole-game parity.

### PD003 follow-up — Explicit pending-path and supplied-selector audit

A read-only audit of 65 prepared scenes found no new selected implementation
gap in the inspected enemy, boss and named-particle branches. It covers 422
Windows-enabled enemy placements/40 identities and 1,411 named particle
records/20 classes. Selected boss types and explicit configured motion names
resolve, named classes have managers, and the inspected dependency guards are
connected. Forty original encrypted enemy definitions and 372 scripts decode
identically to prepared text. Original `0043e9e0` rejects enemy hurt and
`0043ea30` succeeds without removal, so those matching error/no-op branches
are not changed based on their labels.

Evidence: `evidence/native/unsupported-selected-paths-audit-20261026.json`
(SHA-256 `d581c8edca9b367831792ab302236352211b0d890fe3c13daf7149d7ed9f1766`).
Its 578-file input manifest was independently hash-checked. This static selector
and wiring audit does not prove all dynamic paths, anchor outputs, gameplay or
whole-port semantics. No product edit or runtime/test rerun follows. The prior
BjW5GLyA archive retains the document as it stood at build verification; this
later audit is a separate continuing comparison record.

## PD022 — Preserve ordinary model sound endpoint arithmetic

**2026-10-26 — Prospective correction recorded before product edits.**

The original endpoint builder `004ad250` invokes the ordinary `004ac6e0`
callback and canonical world pose before `004a7cf0` computes bounds. The sound
cache still uses a raw-key/local transform path. A retained actual callback
sample for sound-bearing Level3 `tasciag1` frame0 gives a raw maxZ and float32
midpoint difference of0.00048828125 game units. The already verified canonical
world helper matches this raw box exactly. Three other callback observations
(two unique bridge endpoint states) also match canonical raw bounds.

All354 historical rounded boxes and128 previous-box selections still agree;
there is no demonstrated steady-state rounded-box mismatch or audible effect.
The older audio pose capture executes `00416440`, which is a different original
raw-key path; retain its identity and do not relabel it as loader-callback
execution. The supplied Level3 model has a frame1 sound cue and authored
vPlay(0,0), but this comparison is not a live initial-cue observation.

Proposed scope: use the established canonical endpoint arithmetic with explicit
immutable original placement inside the separate audio cache. Preserve fallback
for missing/unsupported inputs, raw initial/reset versus rounded selected state,
previous-box cue-before-refresh order, selection/union/wrap policy and replay
lifecycle. Do not share mutable collision state or alter display geometry,
playback rates, range/pan/gain, assets or scripts. Require independent caller/
fallback review and focused original-result plus lifecycle checks before a
new combined build. No Wine, campaign or full-suite rerun is planned.

Proposal: `evidence/native/proxy-sound-endpoint-proposal-20261026.md` (SHA-256
`23b419f610bfd3a1ebd8abae205c2a615e464731a41a77b22504cc54b7094190`).
Receipt: `evidence/native/proxy-sound-endpoint-proposal-20261026.json` (SHA-256
`49fc5d4b1f061a8989efde82da4e5c9ae114196d9caa410d917fff9f4c0510a2`),
with78 independently hash-checked inputs. A diagnostic's initial missing output
buffer error is retained; it was corrected only in that analysis tool and no
product edit occurred during investigation.

Independent prospective review of PD022 is sealed with no blocker:
`evidence/native/proxy-sound-endpoint-independent-proposal-review-20261026.json`
(SHA-256 `1d39e0e7dac10d2641080194f9b242cdeb627ddaabb33e32f43a8769182ed5d8`).
It verifies 82 bound files and confirms the original callback, source placement
requirement and separate fallback/lifetime contract without reruns. Implementation
proceeds within the registered scope. A focused production-browser check is
prepared to inspect the unchanged Level3 cache's retained initial box through
the normal asset-inspection interface; it will not inject a campaign save or
claim an audible cue comparison.

PD022 is implemented in `src/proxy-sound.js` plus explicit placement wiring in
`src/scene-events.js`. Six relevant checks pass, with no failures: exact retained
raw initial/reset bounds and midpoint, immutable original placement, legacy
fallbacks,354 historical rounded boxes,128 selected boxes and previous-box
cue ordering/replay lifecycle. No audio mix, timing or collision cache change
is included. Source handoff:
`evidence/native/PD022-validation-handoff-20261026.json` (SHA-256
`45810698ee4c5892c5d6b492c2c9f09f87994658769d7f093eb1391c10bd92ed`).
Root independently reviewed the exact delta and all53 handoff files with no
blocker or reruns; `evidence/native/PD022-independent-final-review-20261026.json`
retains that review. A distinct combined build and the focused constructor
browser observation remain pending. BjW5GLyA remains the served validated build.

## PD023 — Preserve the original floor-query maximum height

**2026-10-26 — Prospective correction registered before product edits.**

Original `00444d60` reads float32 positionY/above arguments, adds them at
`00444d82` and stores the float32 maximum at `0054dd64`. Current `floorAt`
passes a JavaScript double sum. At controlled Level1 position
[-3631.79345703125,57.446285247802734,2676.16015625] with above50/mask9, native
maximum107.4462890625 admits owner4850 face10 at that exact height; the port's
maximum107.44628524780273 rejects it. Three adjacent Y controls agree.

This executes the unmodified original dispatcher/readers/face kernels over
all137 static Level1 owners and2539 source faces, with original mask/box
initialization and the authentic `004acd50` callback. The actual port comparison
uses the complete static world without replacing nearby candidates. Changing
only maximum construction matches all four original results. Moving/pushable/
proxy lists and scripts are explicitly omitted; this is not a live player or
full-scene result. No ordering defect is established by this investigation.

Proposed correction: compute maximumY as the float32 sum of float32 positionY
and above once before iteration, and pass it to the existing evaluator. The
operand conversions follow the original ABI; the four controls already have
float32 operands. Leave query X/Z, position objects, below/slope policy, masks,
source face arithmetic, candidate order, support and winner semantics unchanged.
Require independent original-fixture review and four focused production-world
controls. No new native capture, full per-face suite, Wine or campaign rerun
is required for implementation.

Proposal: `evidence/native/floor-dispatch-maximum-proposal-20261026.md` (SHA-256
`4c2ee5e0a3b55c48696742d8acf1029a422d8a716fcf781b976f5243d57d1943`).
Receipt: `evidence/native/PD023-floor-maximum-proposal-20261026.json` (SHA-256
`11147cf6f6fbd6a9f2f236df0a106731bb6e4c849f7bf5c9a6fca1405d957d37`).
The first capture's callback observer was installed after translation and gave
unusable zero counts. It and its helper remain retained. Corrected attempt b
installs the observer before initialization and repeats only the same four
cases, with unchanged original results and valid callback ordering. Use b for
callback coverage; no substituted original callback or patched kernel is used.

Independent probe review confirms all137 source owners/2539 faces and the
original ABI/masks/callbacks. Its12 assembly listings contain1609 instructions
and5010 bytes matching the original PE. Receipt:
`evidence/native/PD023-independent-probe-review-20261026.json` (SHA-256
`d9b4979e0fc03fd9ad49732587aa1fe28ba2db70875b6e616ddeaaec12b70460`).

PD023 is implemented only in `src/game/collision.js` maximum setup. Two focused
checks pass, including all four native controls through the complete static
production world and relevant caller-policy/ABI controls. Exact source delta,
before/after snapshots and results are preserved in
`evidence/native/PD023-implementation-handoff-20261026.json` (SHA-256
`b7227ee844c95280e21a2db3568c014c7d3c4e78e264a047b60ea9d889cba247`).
Root's independent final source/result review found no blocker or need for
reruns: `evidence/native/PD023-independent-final-review-20261026.json`.
The next combined build includes PD022/PD023. Only PD022's new production
constructor observation is planned; the already passing bridge/loader browser
checks do not need repetition for this scalar floor caller correction.

## Combined PD022–PD023 build and focused cache observation

Build `index-CeLAj1VN.js` (SHA-256
`47520e12446ee8588ea6c79338f25432dba3e26241779ffd8a4f894201b307bc`)
contains the two corrections. Exactly three product files differ from BjW5GLyA:
`src/proxy-sound.js`, `src/scene-events.js` and `src/game/collision.js`.
Build succeeds with the existing chunk-size/mixed-import warnings. No prepared
asset changes are included.

A fresh Chromium155/SwiftShader profile loads unchanged Level3 through the
ordinary asset-inspection interface. A read-only production-cache observation
at tick18 confirms the exact retained original `tasciag1` raw initial box and
midpoint [-7318.90576171875,45.41240692138672,-8045.16455078125]. Original
placement metadata remains unchanged. There are no JavaScript/HTTP errors,
missing models, pending systems or unsupported events. Two deliberately
cancelled startup music requests are retained; browser and server both close.
The screenshot was inspected and is largely dark at this observation; it is
not used as scene-rendering or visual-parity evidence. No audible cue was
measured. This verifies actual production constructor wiring and arithmetic.

Receipt: `evidence/browser/pd022-celaj1vn-browser-20261026-a.json`.
PD023's full-static production component/native controls supply its focused
verification; the unchanged loader/bridge, full face suites and audio mixtures
were not repeated. Full campaign validation remains stopped. Source admission:
`evidence/browser/CeLAj1VN-source-admission-20261026.json`.

## PD024 — Preserve original static floor order at equal heights

**2026-10-26 — Prospective correction recorded before product edits.**

Original `00444d60`/`00444e90` retains the first source face at equal height.
`floorAt` uses one grid cell, whose ordinary entries preserve source order,
but the browser's separate large-triangle list precedes that cell. A single
native full-static menu query confirms a different selected face: owner6088
face0 in the original versus face6 in the current browser ordering. Both give
height0.5442820191383362 and category0. The actual returned plane/normal and
surfaceFlags differ; original64 is the source quad bit, not a demonstrated
damage or material change.

The query includes all47 original static owners/1091 source faces, authentic
original reset/mask/bounds initialization and static callback. Other categories
and scripts are absent. Its controlled prepared position is
[12828.255859375,0.5442820191383362,-26657.697265625], above100/mask9.
The original plane is [-4.712144345830893e-7,1,5.329551981958502e-7,
-0.5240297913551331]; current is [2.2401044574849038e-8,1,
-2.5336134967801627e-8,-0.5452448129653931]. No live caller or visual/gameplay
symptom at this point is claimed. Menu/movie floor consumers exist, so the
geometry is not labeled dormant.

The preliminary65-scene inventory found32 menu/outro source-order differences
in876 controlled queries; those are diagnostics. Level22's813 queries, including
77 distinct-face ties/14 cross-owner ties, showed no winner difference.
Only the single menu query has native dispatcher confirmation.

Proposed correction: retain a constructor source ordinal on explicitly marked
native static-map floor items. For exactly equal accepted heights only, prefer
the earlier ordinal when both candidates carry that provenance. Keep local
ranking metadata out of returned state. Leave higher-floor ranking and ties
where either contender is unmarked unchanged; do not reorder shared nearby,
grid, large list, sphere/ray queries or other owner categories. No face kernel,
mask, bound, query maximum, below/slope or support change is proposed.

Require independent original-fixture review, the retained full-static menu
query through actual floorAt, unchanged shared candidate ordering, and focused
higher/equal/unmarked/mixed caller controls. No new native capture or broad
floor/browser/campaign suite is needed for implementation.

Proposal: `evidence/native/static-floor-tie-proposal-20261026.md`.
Receipt: `evidence/native/PD024-static-floor-tie-proposal-20261026.json` (SHA-256
`2a021b39fc6544cfa2e50550821ff581c7d64ef3f283460449c056208119c988`),
with43 root-verified inputs. Original confirmation:
`evidence/native/static-floor-tie-dispatch-original-20261026.json` (SHA-256
`add7c8d4a7fdb48d71eff390508162b21db766c278b3412fcf5073cd589de11a`).
The observer was installed before initialization from the outset; this probe
and comparison passed on their first execution. Product edits follow review.

### PD003 follow-up — Retained player-separation comparison

The current separation implementation exactly matches all20 retained original
narrowphase results, including final success/offset and15 contact direction/
mode outputs. Source review independently matches1545 instructions/5104 bytes
across seven original listings. Wall normalization and the bounded nonnegative
bisection arithmetic follow the demonstrated source behavior; no correction is
proposed by this comparison.

A diagnostic found four of60 line constants differ by1.1920928955078125e-7,
but those retained wall cases do not consume perimeter lines in their direction
branch. This is not reported as a player defect. No retained direction contact
covers the near-horizontal perimeter branch, and arbitrary geometry/root
arithmetic remains unverified. The retained fixtures are controlled synthetic
faces with hooked sphere enumeration and original narrowphase/CRT sort, not
shipped/live contacts. No original rerun, product edit or whole test suite was
used for this review.

Receipts: `evidence/native/player-separation-retained-review-20261026.json`
(SHA-256 `2fa100d60eb4f2d415eb41760b9a14b20438d0f112c9b651f1271bfb08e8e980`)
and `evidence/native/player-separation-source-review-20261026.json`
(SHA-256 `d48ece7fd213af4f03710ad097de06cfe5109f9e9ac085b30498e187155ddd00`).

PD024 independent prospective review is sealed without a blocker:
`evidence/native/PD024-independent-proposal-review-20261026.json` (SHA-256
`161c7c539ad1a3229dcd70eeb27bd6c845130674b3cf0076a1b9d20b62e2180a`).
It verifies all43 proposal inputs,30 native inputs,seven comparison inputs,
1326 original instruction records and every raw menu owner/vertex/face. The
selected owner in this probe is mapped from the original returned face pointer;
it was not separately read from result+0x18. This distinction does not change
the unique source-face/owner mapping. The proposed marked-static, floor-only
correction proceeds, with no claimed live impact and no reviewer reruns.

PD024 is implemented only in `src/game/collision.js`. Four focused checks pass:
the retained full-static menu result, source-order ties/higher-floor ranking,
both mixed contender directions, and replacement of an earlier marked winner
by an unmarked higher floor. Internal ordering metadata is not returned.
The shared nearby, sphere and ray paths and face kernels remain unchanged.
This does not claim that every world containing an unmarked item has an
unchanged final result: a tie between two winning marked contenders can change.

Handoff: `evidence/native/PD024-validation-handoff-20261026.json` (SHA-256
`8c65a148badf0da38c7f12735581b71e4a58f4aeb76ca8fa1457b30e84d1a32f`).
Independent final review verifies all50 bound inputs and the exact delta,
without repeating tests: `evidence/native/PD024-independent-final-review-20261026.json`
(SHA-256 `ca9eab475c170486ea42eb0b1c5f53c5cedd5fb2de5337c8c0a3a27f9f1e50e2`).
The next build will receive one read-only query against the actual menu world;
it will not repeat the loader, bridge, audio, native or full campaign checks.

### Current comparison boundaries

`evidence/native/open-comparison-boundaries-20261026.json` (SHA-256
`c623be0e3d97b1de481e44a0de9905051c51c6dcad9b4a8065d455bbe3a6ec5b`)
separates demonstrated differences, investigation candidates, dormant supplied
capabilities, intentional adaptations and unverified coverage. Its snapshot
preceded PD024's final review. It identifies no additional demonstrated product
defect; this does not establish whole-game equivalence. Near-horizontal player
perimeter arithmetic remains one bounded comparison candidate, with no change
proposed before an original result difference is demonstrated.

The retained separation proof has a wording-only correction:
`evidence/native/player-separation-source-review-correction-20261026.json`
(SHA-256 `96b204a10c61b0b7f5b9d8fa7452378049874a9f1f178e6b62d3182d284cc0a8`).
The original double-width threshold stores0.10000000149011612, exactly
`Math.fround(0.1)`, rather than mathematical0.1. Its recorded numeric value was
already correct. The earlier receipt remains unchanged; this strengthens the
no-change finding and does not require a product edit or test rerun.

PD003 documentation follow-up also labels `docs/verification-without-campaign.md`
as the historical xkOLjxtO report. Its old paused-browser/server instructions no
longer describe the current session. Original results are retained; this only
adds the current-state pointer and requires no product test.

### PD024 combined build and production menu observation

Build `index-SJSFouPn.js` has SHA-256 `ee76d67e0018549da18ac3ecefe7fd4fa8a168a3f87761d1bc57488c0eb7bbf3`. Only
`src/game/collision.js` differs from CeLAj1VN's199-file product source snapshot.
The complete runtime has2947 files;2945 are byte-identical, with only the
JavaScript bundle and referencing index changed. The build succeeds with the
existing chunk-size/mixed-import warnings.

Fresh Chromium155/SwiftShader follows ordinary startup controls into the
unchanged menu. At tick206, the actual collision world returns all seven
captured original fields exactly for the controlled point, including source
quad flags64 and the correct plane/normal. All47 static owners,23 proxies,
23 dynamic collision buckets and the six normal script sections are present;
no world, response, player or save replacement is used. The same-call player
state and storage remain equal. This is an artificial read-only query, not a
captured authored caller or an observed gameplay symptom.

There are no JavaScript, console, HTTP, missing-model, pending-system or
unsupported-event errors. One obsolete startup music80 media request is
cancelled by normal skipping; the exact request remains recorded. The menu
screenshot at tick216 renders normally and was inspected, without claiming
native pixel identity. Debugger, browser and test server close successfully.
Receipt: `evidence/browser/pd024-sjsfoupn-browser-20261026-a.json` (SHA-256
`7b4314d59940aef2c7d145d275d8a9304e33c482371a0162310c5ae0e65220ac`).
Source admission: `evidence/browser/SJSFouPn-source-admission-20261026.json`.
No earlier suite, native capture, Wine, audio mixture or campaign was repeated.

The source/evidence archive contains6431 hash-verified files and the frozen
runtime2947 files. `evidence/browser/SJSFouPn-validation-index.json` indexes
the exact copies. The5173 preview now serves that archived runtime; its actual
HTTP bundle hash is verified in `evidence/browser/SJSFouPn-served-20261026.json`.
The user's browser was not reloaded and no campaign session was resumed.
Post-execution review binds32 files, verifies14 selected archive copies and
finds no blocker: `evidence/browser/PD024-independent-browser-review-20261026.json`
(SHA-256 `3b98a24c23509205f94c1f74a80c78aa04cdd3a23c7313663a722cf72ddf70c4`).
The reviewer authored the harness but independently assessed root's execution;
no runtime check was repeated. Later document updates do not alter the frozen
build archive or relabel its original snapshot.

### PD003 follow-up — Near-horizontal player perimeter comparison

The bounded follow-up finds no demonstrated contact defect. Eight controlled
contacts on three actual Level1 source faces execute original423820 clipping,
perimeter construction, direction, separation and sorting. All eight final
success/displacement/contact direction/mode results match the unchanged port;
eight direct native-input422fd0 direction replays also match exactly. Nine
original assembly listings independently match2748 instructions/9537 bytes of
the supplied executable. No product correction is proposed.

The probe design was frozen before original execution. Eight of the initial16
candidate positions failed existing admission guards; that intake remains
recorded, and excluded cases were not forced into the probe. Original sphere
enumeration is replaced with one already-admitted face per query. This does
not test competing contacts, world broadphase, player side effects or a live
gameplay trace. The earlier20-case artifact remains unchanged. This closes the
inventory's perimeter candidate only within the recorded scope.

Design: `evidence/native/player-perimeter-probe-design-20261026.json`.
Original: `evidence/native/player-perimeter-original-20261026.json`.
Comparison: `evidence/native/player-perimeter-comparison-20261026.json`.
Sealed no-change result: `evidence/native/player-perimeter-no-change-20261026.json`
(SHA-256 `74ce2d3dac0e5d2d0e229a6ec5507157a0f298c4e7448e59fb6500defbfa2d96`).

## PD025 — Preserve the original ordinary-proxy draw input

**2026-10-26 — Prospective scope recorded before product edits; review pending.**

Original display callers `004a9f30` and `004aa480` call the owner callback and
then pass its canonical world vertices at owner+0x38 into `00494f00` with the
view matrix at0057d728. The direct path requires a negative explosion tick at
owner+0x6c and clear deformation flag0x10 at owner+0x34. The source callers and
eight retained assembly listings match1992 instructions/6253 original bytes.

Current ordinary model draw views share `ModelAnimation.poseFrames` local
Float32 positions. Three combines the owner and view matrices before the GPU
vertex transform. A diagnostic materializes local+owner positions separately
for four retained Level3 conveyor/Level8 bridge poses:45/35/28/15 components
differ from the original world buffer, with maximum0.00048828125. The canonical
helper already matches all232 original source vertices exactly.

That diagnostic is **not an actual GPU intermediate or measured visible
error**. The demonstrated difference is the rendering producer/consumer path.
Original screen projection, clipping and rasterization have not been measured
by this comparison. No pixel-parity or visible-improvement claim is made.

Proposed correction, subject to final consumer review: supply the canonical
world-position buffer to eligible ordinary-proxy draws, then apply the existing
adapted view/projection once. Keep original local geometry available for other
consumers. Use positive eligibility for each actual draw; inherited attributes
or shared materials alone must not activate the path. Exploded/deformed draws,
vehicles, non-proxy models and missing-pose fallbacks must retain their existing
behavior. Preserve source placement, pose/reset scheduling, draw passes,
transparency, color, fog, aspect adaptation and independent collision/support/
audio caches. Do not silently extend this change to lighting inputs or other
consumers without separate source evidence.

Before implementation, require independent native-caller/selection review and
an explicit material-copy, explosion and reset design. Relevant validation will
cover retained original vertex buffers, actual draw-view wiring and a focused
GPU integration check, including no double transformation and inactive-path
fallbacks. It will not repeat the campaign, unrelated browser suites or native
world captures already available. Evidence:
`evidence/native/proxy-display-consumer-source-review-20261026.json` and
`evidence/native/proxy-display-producer-comparison-20261026.json`.

The full proposal and consumer constraints are now sealed. Root verifies all83
proposal inputs; independent prospective review verifies97 bound files and the
1992 original instruction records without rerunning their captures. It finds
no blocker to this source-conformance correction. The adapter must preserve the
existing projection include point so fog/additive/clipping consumers receive
the selected view-space position, and demonstrate that material/program state
changes take effect for each actual draw. The proposed product scope is one
new display adapter plus narrow scene registration/render/disposal integration.

Proposal: `evidence/native/PD025-proxy-display-proposal-20261026.json` (SHA-256
`d3b746bc970f9052e885cf563510abb89a527ae3ee99f9ae1209c24119eb32dc`).
Independent review: `evidence/native/PD025-independent-proposal-review-20261026.json`
(SHA-256 `3c2a511e0c0a9bf5162dd926fb08a2fd9267836971fbf42a04c247205e74ed88`).
Implementation proceeds within this registered boundary. Native projected
precision and visible impact remain unverified; no broader renderer rewrite
or lighting change is authorized by this finding.

### PD003 follow-up — Proxy lighting input comparison

Original499a60/499be0 reads the proxy world vertices at owner+0x38 and writes
its RGB buffer after visibility, source-flag and owner-box gates. Lighting
occurs before the final display callback, so the buffer's exact lifetime must
be considered separately from PD025's rendering input.

A bounded source-only comparison uses15 retained original poses/452 vertices,
128 fixed torch ages and same-scene authored torch descriptors. Across334848
vertex/light pairs,255 world-coordinate components differ between current and
canonical input materializations, but no RGB result differs;15567 pairs
contribute on each path. Six original listings match1457 instructions/4876
bytes. No lighting correction is proposed. No original execution, browser,
product edit or broader suite was performed. This does not establish arbitrary
lighting equality, actual scene-buffer timing or final visible output.

Receipt: `evidence/native/proxy-light-position-no-change-20261026.json`
(SHA-256 `17f20913d3ed46c990725b560d354f73f95db79f3b19a7b0787c4fdd9e7f72be`),
with36 bound files verified unchanged. The design and comparison are linked
there. PD025 remains restricted to the drawing producer.

## PD026 — Preserve model draw materials' own callbacks

**2026-10-26 — Prospective correction recorded before product edits.**

The actual `motyl1` model uses native keyed textures and is selected by supplied
Level1 actors. Original renderer key testing is already established by PD009's
retained32-bit renderer/source evidence. `Scene.model` creates its keyed
material with the fallback alphaTest0.5; the native shader hook must enable
the original mask test for its filtered edge rule and preserved fade policy.

`createNativeModelDrawViews` creates independent materials and keyed uniforms,
but its `update()` copies the control material's enumerable `onBeforeRender`
onto each view. That copied callback closes over the control's uniforms.
Four source-only observations using actual motyl1 command geometry, opaque/
faded draws and repeated synchronization leave the compiled view's key-enable
uniform at0 while setting the control's at1. A standalone correctly owned
callback sets its own uniform to1. The fixture uses a classified Texture marker
without pixels or a renderer; it isolates callback ownership, not native pixels.

Consequently the view bypasses its native mask branch. For example,75-percent
filtered coverage should fail the native inverse-mask threshold8/255 but passes
the ordinary0.5 fallback at full opacity. No GPU magnitude or live visible
artifact is claimed yet. The existing intentional mode2 fade correction, full
RGB textures and source coverage rule remain unchanged.

Proposed correction: add `onBeforeRender` to the properties deliberately not
copied from the model's control material. Each view keeps the callback installed
for its own shader uniforms and any later draw-specific wrapper. Preserve all
ordinary material properties, command ranges, pass/blend selection, shader
compile/cache hooks and geometry. Scope: `src/model-draw.js` only.

Require independent proposal review, a focused callback ownership check across
opaque/faded/repeated sync and clone paths, and the absolute keyed-edge controls
in PD025's already planned graphics fixture. Coordinate this small dependency
before PD025's first component run to avoid repeating those checks. No native
capture, unrelated suite or campaign rerun is needed.

Diagnostic: `evidence/native/model-draw-keyed-callback-diagnostic-20261026.json`
(SHA-256 `fe86cd5820b20f91bdcfc66166d497f35cab8e0c11ddeaf486f3047357f635c8`).
Every source version bound by that diagnostic is preserved under
`evidence/native/PD026-before/src/`; the in-progress PD025 scene integration is
not treated as the cause of this pre-existing callback-ownership defect.

### PD025 implementation outcome

The registered adapter and five scene integration insertions are complete.
A separate canonical-world attribute supplies eligible ordinary scenery draws;
local geometry, owner placement and other consumers remain available unchanged.
Per-draw eligibility includes identity, current flags/activation, supported
material features and child transforms. The projection include remains in its
original shader position for downstream fog/additive/clipping consumers.

Independent review found three issues before the first component run: callback
ownership after material synchronization, explicitly managed child matrices,
and GPU attribute disposal ordering. These were corrected before validation.
Eight focused checks passed on the first run in88.51066ms; source hashes stayed
unchanged. The exact two-file delta and after snapshots are retained. The
separate PD026 dependency is identified explicitly. Final independent review
verified99 handoff inputs and binds103 files without repeating the checks.

Handoff: `evidence/native/PD025-validation-handoff-20261026.json` (SHA-256
`2ec23a3cd338384532d7a62b5e12644a8aa469c0ade595fbbf5b8b5753fdec76`).
Final review: `evidence/native/PD025-independent-final-review-20261026.json`
(SHA-256 `27ce7afc050cc2982285b35030c9cd0429868659bb0d41ffe0f336ffca44c898`).
GPU and production integration remain separate pending checks at this point.

### PD026 implementation outcome

Independent prospective review confirmed the callback ownership defect and
accepted the one-line exclusion before implementation. Its19 bound files and
all12 proposal inputs were verified; the sealed receipt also compares the
subsequent edit with the preserved original. The only product change adds
`onBeforeRender` to the intentionally excluded material-copy properties.

Two focused checks passed on the first run in62.071138ms. Actual motyl1 command
geometry covers repeated synchronization, opaque/faded modes, keyed/plain
texture replacement and cloned materials with independent shader uniforms.
Ordinary property copying and geometry ranges remain unchanged. These source
checks do not measure native pixels or the visible size of the defect.

Prospective review: `evidence/native/PD026-independent-prospective-review-20261026.json`
(SHA-256 `6438671b62637588f835f9fe79394380a175ae8665adcdc36eb616b9ba6da548`).
Handoff: `evidence/native/PD026-validation-handoff-20261026.json` (SHA-256
`8ac339a0f1b6a95b4ab4902ff887f41cce2968397197b2e52062247a09f01c6c`).
The exact delta, before/after source and test log are bound there. Final review
and the planned combined graphics controls follow without unrelated reruns.

### Combined graphics validation — retained failed attempts

The first isolated attempt (`20261026-a`) exhausted the test development
server's file watchers and memory while scanning the large evidence archives.
It produced no graphics result. The original runner is preserved; the runner
now disables live watching and automatic dependency discovery for this immutable
check. No product edit was made for that infrastructure failure.

Attempt `20261026-b` then completed all20 rows and cleanup, with no browser,
console, HTTP or request errors, but14 rows failed acceptance. Most actual and
reference images agree byte for byte; preservation, additive-submission and
borrowed-reference controls require investigation. This failed record remains
unaltered and is not treated as a passing graphics result. Only the affected
fixture is being investigated; earlier component checks are not rerun.

Records: `evidence/browser/PD025-PD026-proxy-display-webgl-20261026-a-infrastructure-failure.json`
and `evidence/browser/PD025-PD026-proxy-display-webgl-20261026-b.json`.

PD026 final independent review is complete:19 bound files, exact one-line delta
and both passing checks reviewed without rerunning them. Receipt:
`evidence/native/PD026-independent-final-review-20261026.json` (SHA-256
`d8f57e1a8ac83d4c4b24ec7ce7ab9c9809a41c88bb7a0ca4e2aa652984d57ed8`).

Read-only independent diagnosis identified three fixture causes for attempt b:
(1) the owner matrix baseline preceded attachment to its identity scene parent;
(2) synthetic material alpha128 was incorrectly also used for ordinary proxy
owner-pass selection, which correctly omits these opaque command groups; and
(3) `addBorrowed(reference)` omitted its `{reference:true}` option, leaving
canonical world coordinates in a borrower that also applied source placement.
The reference borrower was therefore transformed twice. The failed run records
no visible contribution from it; that observation alone does not establish
offscreen clipping as the reason.

The fixture will capture its strict matrix baseline after parent attachment,
keep owner alpha255 while applying synthetic additive material alpha afterward,
and explicitly request local-coordinate restoration for the reference borrower.
Pixel equality, absolute key/RGB controls, draw eligibility and a visible
borrower-removal witness remain required. No product change is justified by
these fixture failures.

### Production build and first display observation

One production build produced `index-C2NBoAdF.js`,1209183bytes, SHA-256
`30d75c283c8b8497c9db79d21419e99e72915ba83eb009396a135ac76f9da5d0`.
Exactly three product paths differ from SJS: new `src/proxy-display.js`,
`src/scene.js` integration and the PD026 `src/model-draw.js` exclusion. All200
source hashes are retained in its admission receipt. Existing bundle-size and
mixed-import warnings remain; the build succeeds. No assets changed.

The first ordinary Level3 production observation (`pd025-c2nboadf-browser-20261026-a`)
matched canonical and local animation buffers and found the active canonical
attribute in a visible compiled command view. It then failed strict comparison
of the owner matrix: the standalone expected object lacked the identity scene
parent, so only signed zero entries differed. The expected object now includes
that parent multiplication; strict equality remains. This is a harness change,
not a product correction or reason to rebuild. The failed report, original tool
and correction receipt are preserved. Its owned browser/debugger/server closed.
Independent read-review accepts the corrected expectation and stronger current
visible-draw condition. Only this affected production check is repeated.

Correction receipt:
`evidence/native/PD025-built-display-parent-fixture-correction-20261026.json`.

The corrected production observation (`pd025-c2nboadf-browser-20261026-b`)
passes on the same build without rebuilding. In normally opened Level3 at
tick210, the conveyor selects frames12→13 with weight0.25 at poseTick209.
All744 canonical and744 local position components match; its visible command
view's actual compiled shader consumes `kaoProxyWorldPosition`. Source placement,
owner matrix and player/storage state remain unchanged. The tick225 screenshot
shows the normal stone/lava/torch scene and was visually inspected.

There are no JavaScript, console, HTTP, missing-model, pending-system or
unsupported-event errors. The only two request cancellations are the known
startup music80/100 replacements; all562 completed responses are200/206. The
owned debugger, browser and preview close. This establishes production wiring
and current source-helper agreement, not a new native capture, authored route
or original pixel parity. Receipt SHA-256:
`dacf789dde9211799a16b9ad400c9a827febbe4177320e6c43c1bb5cbc672f5b`.

### Combined graphics result

Corrected attempt `PD025-PD026-proxy-display-webgl-20261026-c` passes all20
isolated graphics cases. Every actual/reference image agrees byte for byte.
The four retained original world poses supply232 source vertices. Cases cover
correct single transformation, wide/portrait adaptation, fog/additive depth
consumption, repeated materials, borrowed-material program changes, and
previously active paths falling back after unsupported state changes.

Absolute texture controls reject zero and75-percent keyed coverage, retain
98-percent coverage with the expected RGB (maximum0.2byte rounding difference),
and preserve the encoded RGB midpoint exactly. The two borrowed-material
controls each show1533 changed channels when their reference borrower is hidden,
so their comparison is not vacuous. Additive controls visibly submit geometry.
All200 product-source hashes remain stable; there are no JavaScript, console,
HTTP or request errors, and the isolated browser/server close. Root inspected
the contact sheet. No earlier component, native, audio or campaign check was
repeated.

The corrected fixture is sealed in
`evidence/native/PD025-gpu-fixture-repair-20261026.json` (SHA-256
`cfddd9f72e5effbbf3a17165338bebe0ee87040db397f8953564357dbd0ac147`).
The successful graphics receipt is
`evidence/browser/PD025-PD026-proxy-display-webgl-20261026-c.json` (SHA-256
`b4db8500fa94b1d547a24713bb1d7f853812679444970d01aad482a7f369ba8a`).
The reference images use this browser's projection and shading on retained
original world geometry. They are not original-driver screenshots or proof of
whole-scene pixel equivalence. The fixture repair retains an initial diagnostic
assertion that overestimated the borrower's clipping; its corrected diagnostic
limits the finding to the proven wrong input and observed zero contribution.

### Final independent integration review

The corrected harnesses and retained passing executions are independently
reviewed without rerunning them. The review binds241 files, including all16
fixture-repair artifacts,200 unchanged product files and211 GPU input hashes.
It confirms20/20 byte-identical isolated comparisons and the same-build
production observation, while retaining every failed attempt and its limits.
No material blocker remains for this scoped build. Receipt:
`evidence/native/PD025-PD026-independent-integration-review-20261026.json`
(SHA-256 `31eedbadb713529ef8d6d917132619ac74883d473889c4cb70944f61973c9da6`).

The old open-comparison inventory remains historical. Its static-floor issue
became PD024, its bounded perimeter follow-up closed without a correction, and
its display-input investigation became PD025. No broader pixel, arbitrary
lighting-buffer timing, mixed-world contact, physical-device or whole-campaign
equivalence is inferred from these completed corrections. The campaign remains
stopped; read-only source comparison continues on selected shipped behavior.

### PD003 follow-up — Correct stale particle-scheduler description

Proposed documentation-only correction, recorded before editing: the object
breakup paragraph in `docs/asset-formats.md` still says separate effect managers
do not recreate the global slot order. Current `SceneEvents` registers explosion
particles with `NativeParticleScheduler`; their spawn/remove functions allocate
and release shared slots, and the scheduler controls their ordered updates.
The dedicated `docs/native-particle-scheduler.md` already records this
implementation and its retained original-manager checks.

Replace that obsolete absence claim with the current integration and preserve
the actual limits: original mixed-scene RNG/visibility, child/handle coverage,
arbitrary camera roll and screenshot parity are not established by component
checks. No product behavior or tests change.

Outcome: updated only that particle-format paragraph to match current source
and the dedicated scheduler document. The old wording and input hashes are
identified in `evidence/native/particle-scheduler-doc-correction-before-20261026.json`.
No source or runtime changes, no repeated tests. This later documentation update
does not rewrite the frozen C2NBoAdF source/evidence archive.

### PD003 follow-up — Level12 barrel completion and rearming

A bounded source comparison follows six supplied Level12 barrel owners (four
enabled on Normal) through activation, completion, the destructive
`bExplodedOnce` predicate, delayed rearming and animation restart. Thirteen
original assembly listings match1140 instructions/3877 bytes; three selected
PAK members match the extracted source, and all46 bound inputs verify.
Seven semantic comparisons find no discrepancy for this selected lifecycle.
No product correction is proposed.

The separate native `004aab00` expiry pass matters: it still runs during
checkpoint suspension while the running scripts wait. This rules out an
apparent timing mismatch without changing the port. The derived schedule is
source analysis, not a live runtime trace. Arbitrary activation rates, clock
wrap, re-unpausing an already exploding actor, damage/collision geometry, sound
and complete-course behavior remain outside this check. No native execution,
product test, browser or campaign traversal was performed.

Receipt: `evidence/native/barrel-completion-latch-source-review-20261026.json`
(SHA-256 `35721e20b94a3e6e74784dd2e63a793478a4f66cf3df59ef00cc7f6e9826c8fd`).
Independent read-review follows separately. The runtime remains C2NBoAdF.

Independent barrel review is complete with49 bound files and no material
blocker. It additionally verifies65 instructions/243 bytes in `004554c0`,
confirming that the common expiry table includes proxy barrels. The selected
Normal-enabled motion0 lifecycle and authored rate0.5 agree within this source
review; the excluded dynamic conditions remain excluded. No execution or
product test was repeated. Receipt:
`evidence/native/barrel-completion-latch-independent-review-20261026.json`
(SHA-256 `036027bafd200b975db7c20e60d695690da68aa4f7a8be7ecfb9cff110993367`).

### PD003 follow-up — Campaign completion and EXTRA eligibility

The completion/EXTRA source comparison finds no discrepancy across seven
bounded semantic comparisons. Eleven original functions match1663 instructions/
5943 bytes;35 selected PAK members, all31 map entries and all93 coin requirements
are verified. The regular entries require2590 coins per difficulty. All107
receipt inputs match. No saves, native execution, product tests or browser
were used.

Original `004b18e0` unlocks the next ordinary entry before testing EXTRA's
conditions. It requires regular entries to be unlocked, including the final
boss; it does not additionally require that boss to be defeated. The port
preserves this order, so eligible Normal/Hard players can unlock EXTRA on
Level29 completion. Final-boss progression waits for the outro, and bonus
return does not advance the ordinary unlock sequence. These are selected
source/caller comparisons, not an earned completion or full save-I/O test.

Receipt: `evidence/native/extra-unlock-source-review-20261026.json` (SHA-256
`bedcaf88b2868a0b23833a65accae08d8eb2b7fa8369e929bc96c7d1c4eae5f5`).
Independent review is separate. No product correction is proposed.

### PD003 follow-up — Footprint child support and stale handles

The controller41→footprint40 path and raw scheduler-slot handles are implemented
in the current port. Selected emitters exist in EXTRA and Levels6/8/9/10/11;
Level6 enables its initially inactive controller through the authored grate-zone
rule. Retained active group/particle/handle and RNG comparisons agree. They do
not compare inactive descriptor writes or the original error arrays;80 native
inactive-handle diagnostics in the retained capture are not newly claimed
matched. The separate injected-inactive-handle source check covers one case.

This33-input read-only review proposes no correction to those bounded cases.
Receipt: `evidence/native/particle-footprint-handle-readonly-review-20261026.json`
(SHA-256 `ca784c9537fea6ec7e7bbbe423cf8fc74e01d6a6e433d3a5c3531ab86decded3`).

A newly isolated conditional boundary needs investigation before a correction:
a stale footprint slot may be reused by another effect manager. The port's
refresh assumes a Map-backed group with a record, although some registered
managers use arrays/other shapes. Native refresh also writes param1 of the new
occupant; for teleportB child39 this can alter its orbit divisor, while the port
caches that value. Coexisting classes alone do not establish an observed shipped
sequence or justify reproducing an original defect. Follow the actual allocation/
lifetime path and source descriptor semantics, then register any proposed fix
and focused validation before product edits. No PD027 product edit is underway.

The follow-up isolates a conditional port exception: explosion groups19/30
use an Array and descriptor rather than Map/record; electricity uses beams.
`renewFootprints` assumes Map/record, so resolving those foreign occupants would
throw. The original raw-slot descriptor lookup logs inactive handles instead
of throwing and permits active cross-class writes. A generic collection lookup
alone would not fix the missing record or decide whether to preserve the
original cross-class mutation. No implementation is proposed yet.

Read-only evidence includes115 existing earned snapshots and4558 retained
footprint handles; all point to active class40 groups. Sixteen snapshots contain
explosion groups and78 contain electricity, establishing coexistence without
observed aliasing at those saved boundaries. A separate88-input selection
review verifies six authored controllers,24 original PAK members,18 scripts
and ten relevant producer objects. It finds that vOff and checkpoint recreation
lose controller handles; common culling/suspension do not selectively age the
children; owner activation hides alpha without freeing the child. The missing
condition is a real sufficiently long no-renewal emission sequence (or another
proven remover), followed by exact slot reuse. No saved alias does not prove
that such a sequence cannot occur between snapshots.

Hazard: `evidence/native/footprint-stale-slot-container-hazard-20261026.json`
(SHA-256 `501c161a5713f126b982c82b92eddbbf1b5350bcc2631566753cc2e952d0a4b5`).
Saved observations: `evidence/native/particle-footprint-earned-handle-observations-20261026.json`
(SHA-256 `747abe2975e2d8984f9d549c49cc27e60bb18b574d3b6f3adc5751ee108fd24e`).
Selection: `evidence/native/footprint-lifetime-selection-20261026.json`
(SHA-256 `9f577413339624c2145f52da8959831ab00821ff788428224e70f29824e13ba9`).
Independent original-source assessment:
`evidence/native/footprint-stale-slot-independent-assessment-20261026.json`
(SHA-256 `6018f0327f879385b7a7cdec11702209fb3ec4f1a3d8583424baf39d07d93291`).
All referenced inputs verify. The next investigation targets legal animation/
control transitions; the older artificial alternating0/7 fixture is not promoted
to proof of ordinary gameplay. Product source and served build remain unchanged.

### PD003 follow-up — Planned legal-motion footprint reachability audit

Before further product changes, run a bounded read-only finite-state audit of
the authored ordinary grounded movement rules. Use the27 filtered legal
six-key direction combinations, actual source-order transition/blend gates,
and a reset-to-enter-to-stop prefix. Track source/target animation frames,
blend length/progress, prior animation and the shared previous-foot frame.
Preserve the original controller-before-player ordering and previous draw
snapshot; retain all four local/world phase prefix schedules. Phase states may
be quotiented at particle-visit boundaries only after a real first draw, where
each four-tick interval contains exactly one graph update. Do not seed arbitrary
frames or use the pre-first-draw reset snapshot as a gameplay witness.

Bound graph size, elapsed time and memory, and report any truncation rather
than claiming closure. Search for sufficiently long consecutive emitting paths;
resolve the exact child-update off-by-one if a candidate exists. A negative
result covers only the modeled ordinary grounded subset. A positive candidate
requires actual-player legal-input replay and then a bounded original
00464b90/004695f0/0048d6b0 chain before it can establish a stale-slot sequence.
This audit proposes no product correction and no PD027 yet. It does not run
native code, a browser, product tests or campaign traversal. Independent review
will inspect the sealed design and inputs.

The independent EXTRA source review is complete:108 bound inputs verify with
no material blocker for the selected source/data agreement. It introduces no
product change or broader earned-completion claim. Receipt:
`evidence/native/extra-unlock-independent-review-20261026.json` (SHA-256
`ca3f61799ebc83fe035771afe2fe59c3aec594489b2cdeb9dcbb2b335919cff5`).

The independent footprint companion also verifies230 bound inputs, including
the115 saved-boundary contexts and4558 retained handles. It adds673 original
lifetime instructions/2247 bytes to the source review. The conditional container
exception and foreign-descriptor mutation remain unresolved; coexistence and
controlled artificial frames do not establish an ordinary stale-slot witness.
It concurs that Section8 classification must wait for a reproducible admitted
state. Receipt:
`evidence/native/footprint-stale-slot-independent-companion-20261026.json`
(SHA-256 `07e34f25f80f2e0d5af8bbe36ee1965f973b27fe982c2758be21e3346efe3fa5`).
These read-only additions do not alter C2NBoAdF or its frozen archive.

The first legal-motion search closed its selected subset:60645 reachable states
and1665093 control/idle-choice edges, with a maximum of three consecutive
emitting controller visits. No26-visit candidate was found. It took10.06seconds
and observed224.5MiB peak current resident memory, within the declared bounds.
All25 bound inputs match. This models legal ordinary grounded material0
movement and idle choices; it does not execute the player, native instructions
or particle pool and does not cover jump/attack/hurt/ice/vehicle/reset overrides.
Independent semantic review is pending. No product correction follows from
this bounded negative result. Receipt:
`evidence/native/footprint-legal-motion-search-b-20261026.json` (SHA-256
`e239bc572c493d0a043658b0712e4ee7f2e8f86245564d2eda3cc6127de42ce6`).

The initial attempt stopped before expanding any state because the process
high-water memory statistic inherited the launcher's7092.96MiB value. Its
zero-work output and exact helper snapshot are retained. Only the observation
changed to the process's current VmRSS for the fresh successful run; search
semantics and work bounds did not change. Neither attempt ran product code.

A possible extension must first identify source-selected omitted transitions
and an explicit sound model; the ordinary-motion maximum is not relabeled a
universal upper bound. The conditional cross-manager hazard remains open.

### PD003 follow-up — Planned delayed-event mutation boundary review

Review the delayed-command mutation boundary exposed by the barrel comparison:
original00443150 invokes a due action before removing/swapping its queue entry,
while NativeEvents.update removes/swaps before invoking it. These orders can
differ if the callback changes the queue. First inventory the actual delayed
actions from the retained shipped-script corpus, verify their registrations
and original instruction bytes, and trace their direct callees and explicit
queue references. Separate resolved game logic from unresolved indirect/library
calls. Do not infer complete callgraph coverage from a text search. Check the
production handler chain for corresponding synchronous queue mutation.

Any correction needs a selected callback with demonstrated queue interaction;
the source-order difference alone does not prove an observable shipped defect.
This is read-only investigation, with no product change, tests, native execution,
browser, save or campaign traversal proposed.

Independent design and final result reviews found no material blocker within
the exact cold-start, zero-latch subset;32 and34 bound inputs respectively
verify. The original48ddc0 constructor does not reset the shared footprint
history, so this result explicitly excludes arbitrary retained-history resets
and late Level6 activation. The26-visit threshold is conservative for either
controller/child slot order. It is not evidence that a foreign occupant ever
reuses a stale slot. No search, product test or native/browser execution was
repeated for these reviews.

Receipts:
- `evidence/native/footprint-legal-motion-independent-design-review-20261026.json`
  (SHA-256 `25d23ee2f8a9685dcd4f3ba99e7400944adcd3a436e419649902cbc0e4af87a7`).
- `evidence/native/footprint-legal-motion-independent-review-20261026.json`
  (SHA-256 `d9ce8519f8a1f3de0e3dddd27257bbdc7e11b78d58db37dc518596194b7c88ae`).
- `evidence/native/footprint-legal-motion-observer-correction-20261026.json`
  (SHA-256 `0787f63206f33dc37e5d78a6c7bc3dfc8d7835a53717093637ae945a763eee0d`);
  all five observer-only history inputs verify.

### PD003 follow-up — Planned frozen-player footprint gate review

A distinct source-selected candidate needs inspection before broadening the
animation search. A repeated draw snapshot with two eligible different trigger
frames can alternate the shared previous-foot-frame latch, so frozen animation
is not itself a renewal cut. Original4485b0 visits particles before calling the
player conditionally on004daacc;46a7b0 immediately returns when0055b07c is zero.
Trace these gates and their writers/selectors in the six footprint scenes, and
any other skip of464b90/4695f0. Determine whether a controller with existing
handles can continue updating while such a dual-trigger draw snapshot persists.

This is a separate read-only source/gate inventory. A hypothetical frozen state
is not an admitted gameplay sequence. No native/browser execution, campaign,
product correction or artificial frame assignment is proposed. The ordinary
movement subset result remains bounded by its continuously updating player.

### PD003 follow-up — Planned jump/attack and retained-latch extension

The sealed33-input design extends the ordinary graph with the supplied jump,
punch, tail and required fly/splash exits, grounded/event predicate combinations
and idle-blocking branches. Effective input and ground histories deliberately
overapproximate physical admission; a positive path is only a candidate. First
derive animation reachability from authored enter0/1, then examine emitting-only
walks from those reachable snapshots with all relevant shared-latch classes
(including OTHER). This covers late activation/history conservatively without
assigning arbitrary animation frames or pretending the latches were really reset.

Group equivalent conditions/successors only when the ordered rule result agrees.
Keep the100000-state,3000000-unique-edge,90-second and512MiB bounds. Report each
phase's truncation or unexpected exit explicitly. Execute after independent
prospective review; no product/native/browser/campaign run is part of this audit.
Frozen draw, death, ice, speedup, vehicle, ledge and forced-animation branches
remain separate. Design:
`evidence/native/footprint-jump-attack-extension-design-20261026.json` (SHA-256
`56792cfa26ac6b93773ddafa49f1b0cb6504ef204e167f4eea29a5ff4bd28850`).

The freeze review additionally must distinguish the original retained4695f0
body snapshot from the current port's live player fields consumed by
NativePlayerParticles.state. They agree during visible ordinary movement at
the before-player sampling boundary, but this is not guaranteed once the body
snapshot stops updating. No correction is proposed until the selected path and
its interaction with original stale-slot behavior are established.

### PD003 follow-up — Delayed-event queue review outcome

The read-only review verifies29 positive-delay handler registrations and1738
retained authored commands,21 direct callees and68 original function bodies
(3225 instructions/10411 bytes). All158 bound inputs verify. None of the
selected handlers directly changes the event queue, and no synchronous mutation
was demonstrated in the reviewed direct paths. Next/bonus requests latch a
departure rather than load/reset the event system within that callback. The port
processes corresponding requests after the event update. No product correction
is proposed for the observed callback-before/after-removal difference.

Particle constructor subtrees, unresolved indirect/library/backend/error paths
and arbitrary queue-mutating callbacks remain outside this conclusion; direct
references are not claimed an exhaustive callgraph proof. No tests or native/
browser/campaign execution were performed. Receipt:
`evidence/native/delayed-event-queue-boundary-review-20261026.json` (SHA-256
`f22d395672bbe4fcfb0ff14b7a414f75b60ce84eabe65507ee91af985f6bc82c`).

Independent prospective review of the jump/attack extension found no material
blocker; all35 bound inputs verify. It requires exact splash-frame30 matching,
representative retained-history latches, one visit for landing's two emissions,
streak-sensitive deduplication and explicit phase-by-phase bound status. Receipt:
`evidence/native/footprint-jump-attack-extension-independent-design-review-20261026.json`
(SHA-256 `e7874537e108ba9946f78b017ef676cec8f7f40857be04ba69fd54f51eacd969`).
Implementation and a bounded run may now proceed under the recorded design.

The frozen-player gate inventory verifies100 inputs,6503 original instructions
and20 original PAK members. All six footprint scenes begin with the player
update flag1 and default denis.enable1. The keyboard freeze/disable rows are
disallowed in the supplied forced release mode. The checked movement-mode and
ledge branches are not simple arbitrary graph freezes. This does not cover
modified archives or every indirect writer. Receipt:
`evidence/native/footprint-player-gates-source-review-20261026.json` (SHA-256
`e36168348746a90c7e6407a88098b236e2ab39968a2dd67df08a4d728be6adf9`).

The hidden-body consumer discrepancy remains a distinct candidate, pending an
admitted entry state. Critically,48d6b0 reads retained draw animation keys but
uses LIVE player position/yaw for footprint placement. Replacing the whole
player record with completedDraw would be incorrect. The source snapshot-copy
gate also differs from final hurt-multiplied alpha; the supplied healthy hurt
range is70–100percent, not a zero-opacity blink. Existing death-angel fixtures
seed falldie and omit the retained body selectors, so they cannot stand in for
a boarding/death-entry witness. No product edit follows from that fixture.

Next inspect the retained floor-board/obstacle-death evidence for the same-tick
entry path, then design only the missing chain if needed: a legal authored
animation pose, selected Level10/EXTRA vehicle admission, fatal obstacle path
and original4695f0 snapshot. A controlled source-admitted sequence must remain
separate from an earned or original whole-scene observation. No new native run
or product correction is part of this design step.

The first extension run completed PhaseA animation reachability:25369 states
and90611 unique edges. PhaseB hit the shared100000-state cap while registering
its two-by-five history seed combinations, before expanding any walk. This is
INCOMPLETE for footprint history, not a negative result and not a stale-slot
witness. It took5.10seconds and observed142.35MiB current resident memory. The
exact pre-run helper and result are retained:
- `evidence/native/footprint-jump-attack-pre-run-admission-20261026.json`
  (SHA-256 `2f1f24baa8741ee06ed61d0abdf473cd7dc402dc4a20966104b6c4a732e9c747`).
- `evidence/native/footprint-jump-attack-search-20261026.json`
  (SHA-256 `3982d0b451d90ce5f81ee7b9a4b77419b8e1e7784a3dcfa00eb996dba2f30ba9`).

Any follow-up must first document a revised storage strategy and its equivalent
semantics. Candidate seeds examined, retained/expanded graph nodes and terminal
renewal walks must be counted separately; the earlier cap/result must not be
silently redefined. A streaming or emitting-only traversal may avoid storing
terminal histories while preserving initial landing visits, streak lengths and
witnesses. Reuse retained PhaseA state if available, otherwise disclose the
necessary re-derivation. No product changes or other test suites are justified
by this audit-infrastructure limit.

The105-input independent player-gate review passed its scoped checks, including
627 instruction/2585-byte publication-and-consumer checks, three keyboard rows
and20 selected PAK ranges. It preserves the unresolved hidden-entry boundary.
Receipt: `evidence/native/footprint-player-gates-independent-review-20261026.json`
(SHA-256 `cdffe776226a091464b20ba30726aab046cfa013dc9bd927d9ca2d164430b126`).

The retained same-tick floor-board/obstacle-death example is a port component
test, not a native chain capture. The earlier original cache fixture intercepts
obstacle, graph and draw calls; the floor fixture also intercepts damage. Neither
records the required retained body selectors. A new narrow original-chain design
is therefore needed rather than upgrading those earlier fixture claims.

### PD003 follow-up — Planned footprint history-seed quotient

A reviewed exact reduction keeps the original resource bounds. Let M be the
complete maximum streak over all reachable animation snapshots and five foot-
frame latch classes, starting with previousAnimation outside5–7. An inside-
history seed either has identical behavior (current source inside5–7), or emits
one landing visit, sets previousAnimation2, preserves the foot latch and then
reaches one of the ordinary-history seeds. Thus the original two-by-five history
set has the conservative upper bound1+M. This is not necessarily its exact
maximum. Internal previousAnimation must still update normally.

Complete animation closure and complete reduced-history closure are required
before using that bound. If1+M reaches26 without a direct candidate, report
inconclusive. Keep the first helper/output unchanged, use a new helper path,
retain the exact difference and record the fresh output. PhaseA must be derived
again because its first state/edge graph was not serialized; compare its counts
and digests to the retained result. No old product tests are being repeated.

The seven-input design and eight-input prospective review both verify:
- `evidence/native/footprint-jump-attack-history-quotient-design-20261026.json`
  (SHA-256 `991c22b179e20ffae07fc08dc5ef9df3561a7eae03875c5043d25d1b15bc935c`).
- `evidence/native/footprint-jump-attack-history-quotient-independent-design-review-20261026.json`
  (SHA-256 `72726b3cb5e9617daecabcfa83da9ad69d2f49810e293f5755e7ac8f0ae798f7`).
A retained legal-graph path to a dual-trigger snapshot, if present, is only an
abstract animation witness; it is not a frozen-body or foreign-slot witness.

The revised history search completed both phases under the unchanged resource
bounds:25369 animation states,9850 emitting-history states and103275 total
unique successor edges. It classified126845 core seeds. The exact core maximum
M is three; the reviewed all-history conservative upper bound is four, below
the26-visit expiry screen. The four bound is not asserted to be attained.
The run took5.51seconds and observed152.77MiB current resident memory.

PhaseA was necessarily derived again; its count, edge digest and original
combined-state prefix digest match the first run exactly. Its full graph is now
retained for reuse. All39 search inputs and six pre-run inputs verify. This
closes only the disclosed continuously updating jump/punch/tail/event-predicate
overapproximation, not hidden/frozen draw, omitted overrides, actual child
expiry or foreign-slot allocation. No product or native/player execution occurred.
Independent result review follows separately.

- `evidence/native/footprint-jump-attack-history-pre-run-admission-20261026.json`
  (SHA-256 `8edf31de91d29fe8c0ea667048cd4c210701e85514e307d9cab9da91fb6d6900`).
- `evidence/native/footprint-jump-attack-history-search-20261026.json`
  (SHA-256 `15a6b5dac78b9c3b39e417f860e64932aa2d58aa0707a9497c7adbc01ac44fe3`).

The earlier incomplete PhaseB and both prior helper files remain unchanged.
The source/archive/runtime still remains C2NBoAdF; no rebuild is warranted by
these read-only results.

The independent final review has now closed without a material blocker. The
handoff's 45 files and review's 46 inputs verify against the working files.
The result remains a conservative upper bound for the selected advancing
animation language; it does not establish a hidden-body or stale-slot result.

- `evidence/native/footprint-jump-attack-history-validation-handoff-20261026.json`
  (SHA-256 `c0a30a95553fade6e7131d512fdcbe1da055fc1ccf5fca7afba17a153ef040ae`).
- `evidence/native/footprint-jump-attack-history-independent-final-review-20261026.json`
  (SHA-256 `e5c717ccfd3a0a4948b631f23d023c22e40a14cb3a2e5178eb93bb82fe7d88b0`).

### PD003 follow-up — Planned controlled vehicle-death entry comparison

Before considering a product correction, run a narrowly bounded comparison
using the supplied Level 10 and EXTRA vehicle definitions, each with a fatal
contact and a no-contact control. First obtain an ordinary Forward/Backward
control trace from the unchanged NativePlayer on a disclosed synthetic flat
floor. Freeze that trace, then replay it through the original input sampler,
animation graph, full player dispatcher and body-publication routine. Do not
assign animation frames, phase, health, death mode or attachment after initial
state construction. The native harness supplies the world clock explicitly;
the dispatcher advances its own local phase.

Only after both predecessors agree may the controlled floor query admit the
selected vehicle at the next natural phase wrap. Run the original attachment,
movement, obstacle damage, graph and draw tail. Controlled floor-owner and
obstacle-contact outputs are explicit fixture boundaries; they do not prove
that the corresponding contacts occur in the shipped level geometry. Observe
the retained animation selectors alongside live placement and direction.
Run no particle scheduler or foreign allocation in this comparison.

The four cases are bounded to 512 warmup updates and 32 later updates each,
with an instruction cap and no automatic retries. A failed prerequisite stops
its case and remains recorded. Successful retention would establish a
controlled source-admitted input discrepancy only; particle lifetime, foreign
slot reuse, physical reachability and any proposed original-defect safeguard
remain separate questions. No product edit is proposed at this stage.

The final prospective design's 68 inputs and independent review's 71 inputs
verify. Earlier unexecuted design drafts remain preserved.

- `evidence/native/footprint-vehicle-hidden-entry-probe-design-c-20261026.json`
  (SHA-256 `b2794c3eeac8a000ea88a67ffdc4a0e1ecf9488ec84cbfed98254681b83270e2`).
- `evidence/native/footprint-vehicle-hidden-entry-independent-design-review-20261026.json`
  (SHA-256 `6e53399355a0534b5ea87704bc2fd2900351984c69150b49acee622d61049ca8`).

Consumer scope clarification: the same port state adapter serves footsteps 41
and cold breath 44. Original `0048e450` compares retained source animation
`566044` with ReadyAni `566c70`, then places breath using live position and yaw.
An eventual selector correction therefore needs to preserve that separation
for both consumers. This source finding does not independently establish the
unresolved publication-gate edge or any stale-slot sequence.

The saved graph now supplies a stable-ground input candidate: hold Forward
through 37 animation advances, then release it and hold Backward at advance
38. All four initial idle-delay cases reach run frame 7 / back frame 0 with
blend length 7. Each of the 152 bounded source-rule steps matches a retained
graph edge. The first particle read after that draw would be world tick 156
for a fresh phase-zero start. This is still a graph/input-design result;
actual player motion and the original dispatcher comparison remain pending.
All 16 inputs verify in
`evidence/native/footprint-grounded-dual-trigger-path-20261026.json`
(SHA-256 `ac593d316d1626b55d27ae1c70de1a83e1e3bc303edb2479d013afe62f290625`).

### PD003 follow-up — Body-publication gate clarification and planned check

The earlier late-fade timing argument assumed no accepted damage after the
fatal hit. Source review now identifies a relevant exception: ordinary death
mode zero continues the original floor pass, and lava/ground damage can refresh
the last-damage clock without a positive-health gate. The port also retains
that path. A persistent shipped-world contact has not been demonstrated here.

Plan a focused component comparison before changing this gate. Use the actual
player update with a disclosed stable hazardous floor and ordinary damage API
to obtain late-death states without assigning later frames, death clocks or
opacity. Compare those states against original `004695f0` publication, retaining
its pre-hurt body fade and final alpha separately. Include healthy, hidden-mode
and fully faded controls. A controlled hazardous floor and presentation-kernel
replay establish component behavior only, not a full native level/death route.

If the comparison demonstrates it, change only the body-snapshot publication
predicate to the original raw-fade/mode rule. Keep rendered opacity unchanged,
preserve the existing initial-state and retry behavior, and check the affected
particle selector adapter separately. This is a planned investigation, not an
implemented correction or a claim that the current gate is already repaired.

The unchanged-player vehicle comparison completed all four cases on its first
run (189 updates each). Every case naturally published run 7 / back 0 at tick
152 and reached phase 4 at tick 156. Both controlled fatal contacts then caused
health zero, death mode 2 and detachment through production vehicle code. Live
keys became run 8 / falldie 0 while the completed body draw retained run 7 /
back 0. Both no-contact controls published the normal vehicle animation.

The pre-run review's 10 inputs, run's 13 inputs and all 198 JavaScript source
hashes before/after verify. This establishes the synthetic unchanged-player
predecessor only. Original-instruction replay, particle-pool behavior and actual
Level 10/EXTRA contact geometry remain outside this result.

- `evidence/native/footprint-hidden-entry-player-independent-prerun-review-20261026.json`
  (SHA-256 `52196bd46c41b89f7090455c35a372a5456bf07dc56a0d5cb04bdb8b2cbdd29b`).
- `evidence/native/footprint-hidden-entry-player-20261026.json`
  (SHA-256 `051dd053ca5440fefba5cfe6ce0dcaab83cf219ab74eb4d49655c938cc76bbb2`).
- `evidence/native/footprint-hidden-entry-controls-20261026.json`
  (SHA-256 `c5c06f8154946d8ed452fe4787d483e26fe0a32304865a8a1ef6888105380188`).

The separate late-fade probe is now specified as two cases of 486 ordinary
player updates, followed by matching original presentation calls. Initialization
uses world tick 300 to be beyond the release damage grace period. The hazardous
case receives one ordinary fatal damage call; subsequent damage is solely from
the unchanged surface handling on a finite synthetic lava floor. No later
player state is assigned by the observer. The native presentation replay
explicitly restores those input states before each call, so it does not claim
to execute the complete original death route.

Original body-buffer writes, raw fade, final alpha and retained field values
are separate observations. A differing copy decision with equal retained values
must not be reported as a measured visual defect. Healthy and fully faded
states are controls; the separate vehicle probe supplies the hidden-mode check.
The exact helpers and 24 inputs are bound before execution in
`evidence/native/player-body-publication-probe-design-20261026.json`
(SHA-256 `139b7b64a88eb9d02262a33248f6fe2c01a29181fb393e4207afff91c3f54b4c`).

The late-fade comparison completed its first runs: 972 unchanged-player updates
and 972 original presentation calls. All rendered opacity bytes and retained
body values agree. At death counts 477 and 478 (world ticks 777 and 778), however,
original raw fade is 1 and final opacity is 0: the original copies the body
fields while the port retains its previous record. The values happen to be
equal in this stationary fixture. This demonstrates a publication-predicate
difference, with no measured visual or retained-value difference in these cases.
Healthy and fully faded controls agree.

The prospective independent review verifies all 25 inputs and all 301 original
instructions / 1,147 bytes. The actual run binds nine player inputs and eight
native inputs, all verified before any product edit. Its normalized angel-frame
fixture is sufficient for this body gate; it does not establish unwrapped angel
snapshot identity. Receipts:

- `evidence/native/player-body-publication-independent-prerun-review-20261026.json`
  (SHA-256 `b12eaec6d8b117f93788579b80f880e52aaf30aab79d95d87b83b9b7137b3aae`).
- `evidence/native/player-body-publication-player-before-20261026.json`
  (SHA-256 `351b3feca7ba4ebc2d2af07c1dc1e9228dcdf9eed79f16d3504ef6d8a0768f08`).
- `evidence/native/player-body-publication-original-before-20261026.json`
  (SHA-256 `235bcab32efb76a1e92a496016510a5d58f0bc7ab41591ad9c1d2006c1156b53`).

The vehicle component's independent final review also closes without a blocker:
217 bound inputs verify, including the 216-file handoff, all 198 JavaScript
sources and the complete 756-row control projection. Receipt:
`evidence/native/footprint-hidden-entry-player-independent-final-review-20261026.json`
(SHA-256 `3ae65c0844a2267726fd277521962dd4509fb9c3311fb9f27d2bb930213349d8`).

The first original vehicle-chain attempt stopped during fixture initialization
on an unsupported authored `cnt` token, before executing original instructions
or recording replay rows. Its exact helper and failure remain preserved:
`evidence/native/footprint-vehicle-hidden-entry-native-20261026-a.json`
(SHA-256 `2c7f858e2c916f6340e0ac926f605853449611d95739352f8703cfe22eb9c034`).
The first admission/review's helper hash verifies against that retained snapshot,
not the working helper now being corrected. Original `0045e160` identifies the
missing token as -3; a narrowly reviewed initializer correction is required
before another attempt. No product change follows from this fixture failure.

## PD027 — Use the original body-publication predicate

**2026-10-26 — Implemented; six focused checks and final implementation review pass. Not built yet.**

Original authority: the installed executable identified in PD001, specifically
`004695f0` and the exact matched-input evidence immediately above. The original
copies retained body fields when death mode is zero and the raw integer body
fade is positive. The current port gates that copy on the final hurt-multiplied
opacity instead. This is a source-conformance correction, not a claim of a
visible defect reproduced by the stationary late-fade fixture.

Planned change: factor the existing raw death fade calculation into a shared
helper and use its mode/fade predicate in `NativePlayer.snapshotDraw`. Keep the
final rendered opacity calculation byte-for-byte equivalent in the measured
cases. Preserve the current first-snapshot fallback, separate phase/angel update
and checkpoint retry record. The particle selector adapter is a separate change
pending the original vehicle-chain result; do not replace live particle
placement with saved body placement.

Focused validation: replay the 972 retained original results for raw fade,
rendered alpha, publication decisions and body values; check the directly
affected retry/draw behavior and hidden-mode retention. Do not rerun unrelated
tests, campaign routes or earlier graphics comparisons. Product edits will
follow the frozen original-chain run so its input hashes remain unchanged.

The independent outcome review verifies all 30 inputs and all 972 paired rows:
exactly two copy-decision differences, eleven original body stores each, zero
retained-value differences and zero alpha differences. The prospective two-file
implementation proposal preserves the original unsigned arithmetic and branch
order. The two pre-edit source files are now saved independently for resolving
the frozen before-evidence after implementation. Focused tests are written but
have not run; no product edit has occurred.

- `evidence/native/player-body-publication-independent-final-review-20261026.json`
  (SHA-256 `bbf3bcb0baf51829ab6a56e04aeb65e6407399a2d95f4ccdcaf553869d48a750`).
- `evidence/native/player-body-publication-source-conformance-proposal-20261026.json`
  (SHA-256 `61938cc5846da5cbfc458935997de725d66b2a34786cdf8d9334f9e39615dbca`).
- `evidence/native/pd027-pre-edit-registration-20261026.json`
  (SHA-256 `63b5fb77d4733a5126a28e4bbe042f254ebaa4d180a54258a6bbb00345a71773`).

Implementation changed only `src/game/death-angel.js` and `src/game/player.js`.
The original integer fade arithmetic is shared; the body-copy gate uses death
mode and raw fade, while final opacity arithmetic stays the same. All three new
checks pass against the 972 retained original rows and 33 prior opacity controls.
Three selected checkpoint retry/draw checks also pass. Both runs passed on their
first attempt; no native probes, broad suites or campaign routes were repeated.

New test file: `tests/player-body-publication.test.js`. Exact source delta and
test outputs are bound in
`evidence/native/pd027-body-publication-implementation-handoff-20261026.json`
(SHA-256 `0a9ecddc33028ad4b3cab7aaa2fd5a1fd555fc5f2c4fe24249e0acdc9f3ca45c`).
The served build remains C2NBoAdF until the next focused changes are ready for
one combined build. Earlier source-bound receipts resolve these two changed
files against their exact `pd027-before` snapshots, not the newer working files.

The independent implementation review is complete. All 41 bound files verify;
the 198-file JavaScript comparison finds only the two registered product changes.
It confirms the exact fade extraction, configured death-frame count, initial and
hidden short-circuits, preserved opacity API and retry behavior. The six passes
were reviewed without rerunning them. Receipt:
`evidence/native/pd027-body-publication-independent-implementation-review-20261026.json`
(SHA-256 `de6720bd21107c55534f5f8e5ddf607d31e0b07036762945b63c8bc2ab091435`).

### PD003 follow-up — Original vehicle-chain result and remaining consumers

After the narrowly reviewed `cnt=-3` initializer correction, original attempt
b completed all four cases and 756 dispatcher updates. All live/retained
animation selectors, local/draw phases, health, hidden mode and attachment rows
agree with the unchanged-player trace. The controlled fatal contact earns
hidden mode 2 before vehicle animation publication, leaving run 7 / back 0
retained while live keys advance. Both miss controls publish vehicle animation.

The comparison verifies 3,325 executed original instructions / 12,780 bytes and
19,004 protected writer records. Its independent final review and comparison
supplement retain the synthetic floor/obstacle boundary: this is not an earned
Level 10/EXTRA route, full movement equivalence or particle-pool result.
All 97 comparison inputs, 96 final-review inputs and 99 supplement inputs
verify, using the exact pre-PD027 player snapshot where appropriate.

- `evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json`
  (SHA-256 `b0ff6bb0b8ca85328abc78f24a7a4d68b505311a104b034664455798c346e477`).
- `evidence/native/footprint-vehicle-hidden-entry-comparison-20261026.json`
  (SHA-256 `2a6f76dd1670cf50955e0c1177ad14f35af277ad69363f19f33b6dce6b95f944`).
- `evidence/native/footprint-vehicle-hidden-entry-native-independent-final-review-20261026.json`
  (SHA-256 `5f2ce83e3b5ee8aeb58a495d2fafc47e84957caa1e4732bb9f706c879b6b0b95`).
- `evidence/native/footprint-vehicle-hidden-entry-comparison-independent-supplement-20261026.json`
  (SHA-256 `81ce5b40c9a485ee759a55e329a28c527b0f41957d0a4a7322d5a10eb28e4e01`).

Next compare the footprint and breath consumers at the recorded pre-player
quarter boundaries. Derive controller latches by replaying the retained prefix;
do not label them earned scheduler state because the original dispatcher probe
omitted particles. Capture child descriptors without child aging, pool expiry
or slot reuse. The run/back/death trace does not select ReadyAni, so it cannot
demonstrate a positive cold-breath emission difference by itself. Keep placement
and direction live while evaluating the retained animation selector input.

A separate pre-admission position residual remains outside the accepted selector
comparison (maximum 0.283203125 in Level 10 and 0.2265625 in EXTRA). Read-only
localization is underway. Do not assign that residual to interpolation or change
movement until the fixture boundaries and exact source cause are established.

The retained-consumer probe is now registered before execution. Its 33 inputs
verify, and both selected scenes explicitly enable controllers 41 and 44 for
the tested difficulty. It will replay 39 pre-player prefix snapshots and nine
focus snapshots per case through both original controllers (at most 384 calls).
Both original and port consumers receive the same original live placement,
retained keys and configured motion IDs, isolating selector sourcing from the
separate movement residual.

Shared latches and RNG start from disclosed cold-fixture values and advance
through the prefix; they are not represented as campaign-earned state. Child
creation is captured into unique active descriptor slots so renewal can run,
without constructors, aging, rendering, freeing, reuse or foreign managers.
The original callbacks' 420 instructions / 1,832 bytes verify. No run has occurred
at registration. Design:
`evidence/native/footprint-retained-consumer-probe-design-20261026.json`
(SHA-256 `5c030b5a8994dbbf654b863e96cad15072edb6278c43854e742f7257c7b13570`).


The retained-consumer design review verifies all 38 bound inputs and finds no
material blocker. Exact helpers still require review before their first run;
no native or port consumer execution is implied by this design result.
`evidence/native/footprint-retained-consumer-independent-design-review-20261026.json`
(SHA-256 `f14ef8ed74eecbf839cca8b7f1201cf9ed92212ed06fda7d8c79c6d0c114cf25`).

## PD029 — Match original reset control scalars

**2026-10-26 — Proposed before product edits.**

The pre-admission movement residual is now localized to original reset
`00460600`, not interpolation, root motion or controlled floor geometry.
Original forward scalar `00565fdc` starts at
`f32(ForwardSpeed * f32(.001))`; backward, strafe and turn scalars start at zero,
root scale at one. All three cached controls are explicitly zero at reset.
The port constructor and reset currently initialize multipliers to `[0,0,0,1]`.

Planned correction: change only those two multiplier initializers in
`src/game/player.js` to `[.001,0,0,0]`. Preserve zero cached controls, root scale
one, existing arithmetic, quarter-tail sampling and ordinary graph overrides.
Retry and archive loading already delegate to reset. The existing cache helper
rounds both factors and their product, reproducing the original forward scalar
`0.002300000051036477` for the supplied speed 2.3.

All 624 retained original pre-admission position rows are explained by 116 small
forward increments, first applied at tick 5 after the first quarter sample and
ending at tick 120. Enter animation root motion is zero throughout that period.
The original first differing store precedes root/floor queries. The turn-zero
initializer is a source finding; no native held-turn outcome has been executed.
This is source conformance, with no claim of a visible symptom, complete movement
parity or original-game defect.

Focused validation will compare the corrected player against the retained
original position streams at both initial coordinates, and verify constructor,
reset and delegated retry/archive cache behavior. Relevant held/released controls
will distinguish initializer conformance from executed native evidence. The
original probe does not need repeating. PD027 fade behavior and unrelated suites
will not be rerun merely because this file changes.

The source review verifies eight original listings, 3,990 instructions and
14,613 bytes. Its independent review checks 312 reset/cache instructions and
all 624 saved position rows. All 32 source-review and 33 independent-review
inputs verify before editing. Receipts:

- `evidence/native/player-reset-control-residual-source-review-20261026.json`
  (SHA-256 `eea3079e55eae210493f9e8a0c984af35a65513ca748e0f5d5e6ee138ea6a1fa`).
- `evidence/native/player-reset-control-residual-independent-review-20261026.json`
  (SHA-256 `0bf9bf4e310d7da5a5eb0ac122ddcdad6c4729d8f45602061589dcb92b98f072`).


### PD003 follow-up — Adjacent retained-body consumers

A direct-reference search of the recovered main executable also locates retained
body selectors in `00477610`, the post-pool stun/hurt/speed-smoke producer, and
retained body placement in `0046cf70`. Before proposing another correction,
inspect their port counterparts and actual scheduling/gates. In particular,
`glove-smoke-particles.js` currently reads the live source animation. A textual
reference alone does not establish an observable difference: the body may have
been freshly published at that call, or the producer may be inactive. This is a
read-only source investigation; no additional product edit or test is registered
by it. Keep any result separate from PD028's footprint/breath adapter.


PD029 implementation now changes exactly the two registered literals. The
pre-edit player file retains PD027 and is preserved at
`evidence/native/pd029-before/src/game/player.js`. Its registration is
`evidence/native/pd029-pre-edit-registration-20261026.json`
(SHA-256 `ed3c52db79006c5b3f3c1f1aeb77da4928f7c89e302e83185f66c45ddc9e81ae`).
The exact delta is `evidence/native/pd029-reset-control-source-20261026.patch`.
No test or build has run for PD029 at this entry; the original source review
remains a before-edit observation and is resolved through the preserved file.


The focused PD029 validation design is sealed before execution, with all 17
inputs verified. Five new checks cover constructor/reset/archive cache APIs and
the two unique 156-update original pre-admission streams. The duplicate hit
prefixes are deliberately not replayed. Three existing affected archive and
checkpoint-restore checks complete the planned eight-check batch. No original
probe, browser, campaign or full suite is included. Design:
`evidence/native/PD029-reset-control-validation-design-20261026.json`
(SHA-256 `3321da9ecbc1daf4d7417156161b7bd1b228466c7589f0d27c8e5f2b2ea4aa18`).


PD029's first filtered run passes all eight checks in 209.425132 ms. Both unique
156-update original streams match exactly for position, live/retained animation,
phase, health, yaw and retained body placement. Constructor/reset/archive API
controls and the three existing restore checks pass. All 22 handoff inputs
verify; the parent also confirms the final player file is exactly the two
registered literal replacements over its saved PD027 baseline. No original
probe, broad suite, browser or campaign was rerun. The turn-zero result remains
source conformance, without a native held-turn observation. Handoff:
`evidence/native/PD029-reset-control-validation-handoff-20261026.json`
(SHA-256 `aea2fd439046d098db965aaefda8b8fbda573dd5291cb012120e7c07a203f558`).

The PD028 exact-helper pre-run review now closes without a blocker, with all 43
inputs verified. Before any execution, dispatch flags, partial failure capture
and executed instruction-byte checks were tightened; the initial unexecuted
helpers and their observer-only patch are retained. This is probe bookkeeping,
not a port correction. Receipt:
`evidence/native/footprint-retained-consumer-independent-prerun-review-20261026.json`
(SHA-256 `069c1d85eb6308f191ec3fb7ebeff9fab0a360ad5e07e3c0330437fbd07ab43e`).


## PD028 — Use retained animation selectors for footprints and cold breath

**2026-10-26 — Proposed before product edits.**

Original `0048d6b0` reads source/target animation IDs and frame numbers from the
retained body record, while footprint position/yaw remain live. Original
`0048e450` likewise compares the retained source animation with ReadyAni and
uses live placement. `NativePlayerParticles.state` currently supplies live
animation selectors instead.

The first original and unchanged-port consumer runs completed without failure
or retry. In each controlled fatal-contact case, original class 41 emits one
class 40 child at pre-player ticks 160 through 188 (eight samples per scene),
while the current adapter emits none: 16 missing emissions in total. All paired
emitted descriptor fields agree exactly, and both miss controls agree. Class 44
produces no child or RNG calls in these non-Ready paths; its selector correction
is source-backed, without a demonstrated positive breath difference here.

Planned change: source only the four animation selectors in
`src/game/player-particles.js` from `player.completedDraw ?? player`. Keep
position, yaw, coordinate convention, model motions and configuration live.
Do not use `retryDraw` or the stored body position. Update the presentation-record
comment in `player.js` to acknowledge these consumers without suggesting a
physics or animation-graph feedback path. Preserve original controller, child,
RNG, shared history, scheduler and stale-slot behavior.

Focused validation will compare the corrected adapter with the retained original
consumer results, verify fallback/live placement/retry isolation, and retain the
existing 922-sample controller/child compatibility check. No original rerun,
full scheduler suite or campaign is needed. Frozen prefix history is a disclosed
cold fixture, and child construction was captured without aging or pool reuse;
this does not establish full gameplay, lifetime safety or a foreign-manager bug.

All 35 original-run and eight comparison inputs verify before editing. Receipts:

- `evidence/native/footprint-retained-consumer-original-before-20261026.json`
  (SHA-256 `d2779be3e5ef372fd5983a09bb0b8b9a42ef3d73aeee38317a5da8a4448e3710`).
- `evidence/native/footprint-retained-consumer-comparison-before-20261026.json`
  (SHA-256 `90b925c621f63eb266c1f9262271038b04d166c917eba86dc5d4c118055de1f8`).


PD028 now changes only the four selector reads plus the explanatory player
comment. Both before files are preserved under `evidence/native/pd028-before/`;
its player snapshot also preserves the exact tested PD029 result. The patch is
`evidence/native/pd028-retained-selectors-source-20261026.patch`
(SHA-256 `2b19141b35fac81037f8d2333109b6899f4cc3d67513c180b21d0c3a8eb8f0d4`).

The independent before-result review verifies 192 restored input rows, 483
executed original instructions / 2,025 bytes, 1,588 writer PCs and 24 captured
children. Eight children occur on both sides with identical fields; 16 are
absent from the old port. All 41 review inputs verify against the preserved
before particle source where appropriate. Four additional tick-zero adapter
rows have retained target frame 0 versus live 1 without affecting outputs or
latches. The new component fixture supplies an explicit retained record and is
not an actual cold-load integration check; the port's null-record fallback is
preserved. Review:
`evidence/native/footprint-retained-consumer-independent-before-result-review-20261026.json`
(SHA-256 `f81a27db1900da00d5964b4b0b98e5d99617b2fb45aa9059394e3b5d37e5c526`).


PD028 passes all three new checks plus the selected existing 922-sample original
controller/child comparison. Across 192 matched-input reads, all 24 original
children and every recorded latch/defined descriptor field now agree. Fallback,
retry isolation and live placement/direction controls pass. The parent reviewed
the tests and exact adapter delta and verified all 65 handoff files plus each
historical source resolution. No native run or unrelated tests were repeated.

A wrapper parse typo occurred before any statement or test executed. Its exact
text and error were preserved, then only token spacing was corrected; both
actual test batches passed on their first execution. Handoff:
`evidence/native/PD028-validation-handoff-20261026.json`
(SHA-256 `8b88039272fa4cb05830bbbff2c33fc53a2cf2d2c92cf4d859ecd68eab48cfb1`).
The exact tested after files are also retained under `evidence/native/pd028-after/`.


## PD030 — Use retained animation in the remaining player effect producers

**2026-10-26 — Proposed before product edits.**

Original `00477610` runs its class 45/46/51 producer tail after particle pool
traversal and before the next player update. These gates read retained source
animation/frame `00566044/40`, while spawn position and direction remain live.
The port's order already agrees, but `stun-particles.js` and
`glove-smoke-particles.js` use live source animation; the former also reads the
live source frame.

Planned correction: select only the required source animation/frame from
`player.completedDraw ?? player` in those two producer methods. Preserve live
spawn placement/direction, configuration/motion lookup, enabled/gameplay gates,
existing count/latch lifetime, pool order and child constructors. `retryDraw`
remains a rendering latch, not an effect selector source.

The retained original player prefix predicts one additional class 51 emission
at tick 184 in each fatal-contact case, with both miss controls unchanged. This
is currently source composition, not an executed producer result. A bounded
original-tail replay will check that prediction and existing positive producer
fixtures will remain the reference for stun/hurt gates. No complete particle
pool, child aging, full player route or campaign run is planned.

The adjacent source audit verifies 2,333 original instructions / 8,387 bytes and
all 36 bound inputs. It preserves six exact source snapshots. Its separate
hero-shadow candidates are being investigated independently; they are not part
of PD030. Receipt:
`evidence/native/retained-body-adjacent-consumers-source-review-20261026.json`
(SHA-256 `34edfcff55585bfcf683b9c1919aab2edfdd4f06b9a0bfca378d816a10034156`).


### PD003 follow-up — Reflection publication gate

While tracing the retained floor data for the hero shadow, a separate read-only
comparison found `scene-reflections.js` gates hero/vehicle reflection-cache
publication on final rendered body opacity. Original `004695f0` updates those
reflection fields inside the same raw-fade branch corrected for body fields in
PD027. Inspect the adapter and retained reflection/body fixtures before proposing
the smallest correction. This is presently a source-predicate candidate, not an
observed visible reflection defect; the prior late-fade body fixture's stored
poses were equal. No reflection product edit or new execution has occurred.


## PD032 — Match the original reflection publication gate

**2026-10-26 — Proposed before product edits.**

Original `004695f0` updates hero reflection fields `00566059/5c` and attached
vehicle mirror state inside its mode-zero, positive raw-fade branch, alongside
the body record fixed in PD027. The branch tests ESI at `004696f6`; mirror updates
are at `004698a8–0046993c`. The port's `scene-reflections.js` instead gates both
cache updates on final hurt-multiplied hero opacity.

Planned correction: reuse the existing `nativePlayerBodyFade` calculation in
`createSceneReflections.snapshotPlayer` with the original mode/raw-fade predicate.
Do not apply the player's first-null-record fallback to reflection caches. Keep
existing mirror-state APIs, plane arithmetic, attachment behavior, rendering
visibility and native-world/replay archive behavior. Existing mock tests that
intend a hidden death state must supply that state explicitly, rather than using
an inconsistent alpha-only mock.

Focused validation will reuse the 972 retained original body-publication branch
decisions and existing original mirror cases, checking the hero and attached
vehicle caches. This establishes source-predicate conformance; the late-fade
body fixture had equal poses, so it does not prove a visible reflection defect.
No new original run, broad reflection-render suite or campaign is planned.


The PD032 proposal verifies all 16 inputs and the original branch's 301
instructions / 1,147 bytes. Exact before source files are preserved under
`evidence/native/pd032-before/`. The reflection-state comment will also be
corrected from final-alpha wording to the raw body-publication gate; its API and
math remain unchanged. Proposal:
`evidence/native/PD032-reflection-publication-proposal-20261026.json`
(SHA-256 `6fc03209153ded3573310550c88ef23e7e6421319fd5ca1b5cf8d6346335807c`).

PD030's exact prospective design and independent pre-run review verify all 25
and 30 inputs respectively. The tail starts at `00477768` with the original
stack layout and exits through its original epilogue. Only child dispatch is
captured; prior pool traversal and displacement measurement are excluded.
Protected input writes, unexpected code/dispatch flags and bounded execution
failures stop the run and preserve partial output. Design/review:

- `evidence/native/PD030-retained-post-pool-probe-design-20261026.json`
  (SHA-256 `198d792e9714c196c3f7da56e6e6d42507f98750ae81be483722749e8f3ca096`).
- `evidence/native/PD030-retained-post-pool-independent-prerun-review-20261026.json`
  (SHA-256 `ca2ea6eebf75d360ed83bd3fa99f371a27ce9c88b4e6515f46c3db5a22d458ee`).


PD030's first original and unchanged-port tail runs complete without failure or
retry. Across 192 reads, the original requests 16 run-smoke children and the old
port 14. Each fatal-contact case misses its tick-184 class 51 request; the
counter is 6 versus 5 through tick 188. Both miss controls and all other captured
fields/counters agree. No stun/hurt children are selected by these paths, so
those branches retain source-based and existing positive-fixture authority.
All 27 original-run and 28 comparison input hashes verify before the two
registered source-selector edits. Exact before sources are saved under
`evidence/native/pd030-before/`.

- `evidence/native/PD030-post-pool-original-before-20261026.json`
  (SHA-256 `7056d2b489ff6bfbf61ce3ff62734ec6c2e302213affe0f2ad8c10e9a998b656`).
- `evidence/native/PD030-post-pool-comparison-before-20261026.json`
  (SHA-256 `96c0ad12734768c75e68c8a5d6df6a781cd24988a298f6f75a5ac2036eba2f2b`).


## PD031 — Restore the ordinary hero-shadow caller inputs

**2026-10-26 — Proposed before product edits.**

Original `0046cf70` excludes an active vehicle, takes the cached movement plane
`00566088`, and scales the shadow radius by the existing departure scale. The
current production caller omits the vehicle gate and scale and performs a fresh
floor query with different selection arguments. Add the small `heroShadowState`
adapter in `src/shadows.js`, and use it at the existing `src/main.js` call. Pass
through the displayed/interpolated or retry position and current body/angel/Look
visibility; use `player.floorPlane`, `player.leave.renderScale`, and the active
vehicle gate. Do not change the shadow kernel, material, physics or render order.

All 76 proposal inputs verify. The source audit covers 23 original functions,
4,510 instructions and 15,786 bytes. Retained controlled Level 10/EXTRA states
establish nonhidden attached characters; original leave samples establish scales
1, 0.5 and 0. These are source/argument differences, not measured shadow pixels.
Four focused caller tests and the two affected existing hero-shadow checks are
planned. No original replay, broad tests or campaign is required.

Reset-null and zero planes remain rejected. The normal missing-floor sentinel
is assessed separately before any producer edit. Recorded-demo playback,
original model-bounds culling, disabled-player gating and full rendering equality
remain outside this correction. Exact before files are already retained under
`evidence/native/hero-shadow-caller-before/`. Proposal:
`evidence/native/PD031-hero-shadow-proposal-20261026.json`
(SHA-256 `09fa7e8afd24e06f9e6a48fcb359c75a9c10d46b3058d0385d0eda2f30979943`).


### PD030 and PD032 focused outcomes

PD030 passes all five selected checks on the first attempt: three new checks
and two existing producer predicates. All 192 original tail rows and 16 requested
children now agree, alongside the 34 positive stun controls and fallback/live
placement checks. The parent reviewed the exact selectors and tests and verified
all 47 final-handoff inputs. No native, full particle or campaign run was repeated.
Handoff: `evidence/native/PD030-validation-handoff-20261026.json`
(SHA-256 `b355deecd7cbaf38cf614bce837374fa69f525995e09d732875a7d18dd98ba18`).

PD032's five selected checks report passing on their first execution: 972
retained original publication decisions, 20 original reflection cases and the
directly affected cache controls. The parent reviewed the gate and tests and
verified all 24 handoff inputs. The output-capture wrapper subsequently failed
because it expected TAP summary lines but received Node's Unicode spec summary.
The successful test output and wrapper error are preserved; the subprocess exit
code was not persisted and remains unknown. Counts were recovered from the same
log without rerunning tests. This remains composed source/fixture validation,
not a new original reflection-render capture. Handoff:
`evidence/native/PD032-reflection-publication-validation-handoff-20261026.json`
(SHA-256 `e76ff279cfa6a1e8a807e24aae1de1c35a7a41ba16f4b580b1e7ac02bcbd5028`).


## PD033 — Restore the original presentation plane after a floor miss

**2026-10-26 — Proposed before product edits.**

Original `0045f4b0` clears the four cached plane words for a NoGravity phase.
After an actual normal floor query misses, it writes `[0,1,0,65536]`: a plane at
−65536. The release default of `00578d88` is zero in the PE loader's zero-filled
virtual section tail; its separate debug toggle is not reproduced here. The
current movement and vehicle adapters leave this presentation plane undefined.

Change only `TriangleWorld.move`'s returned `floorPlane` and
`NativeVehicles.update`'s `player.floorPlane` assignment. NoGravity returns a
zero plane; a successful floor preserves its exact plane; an actual miss uses
the original sentinel. Hits lacking a plane preserve their existing undefined
contract. Keep local floor results, height, normal, surface metadata, contacts,
fall recovery, grounding and every physics decision unchanged. Reset stays null,
and skipped phases retain the existing cache. Do not make render-time queries
or add the sentinel to world geometry. The existing vehicle NoGravity query
control path is separate from this presentation-only correction.

The parent verified all 16 assessment inputs; independent source review agrees
with this narrow boundary. Save exact before modules and run focused differential
checks of the actual movement and vehicle producers, comparing every other
returned/state field against those modules. Check cache reset/retention and the
reflection rejection for zero/miss planes. No native, full vehicle suite or
campaign run is needed. This is source-backed cache conformance, not a new
missing-floor native capture or pixel-parity claim. Assessment:
`evidence/native/hero-shadow-plane-cache-assessment-20261026.json`
(SHA-256 `ed66c826041204aaa98aff1a6a8de6c0d2778fced87d92c33105c75c5050d5be`).


PD031 passes four new caller checks and two existing hero-shadow checks, all on
the first execution. The checks exercise actual shadow geometry, the two retained
attached/nonhidden controls, leave scale propagation, cached-plane identity,
no render-time floor access and reset/NoGravity/retry inputs. Both test batches
returned zero; no original or browser run occurred. The parent verified all 89
handoff inputs and the exact two-file source delta. Before/after files are
preserved under `hero-shadow-caller-before` and `pd031-after`. Handoff:
`evidence/native/PD031-validation-handoff-20261026.json`
(SHA-256 `6e0f67853f92e41bff78dc377f8223dcf0061e8090073b03bd9562fa687fc31f`).


The final PD032 independent review and PD030 boundary-integrity review verify
82 bound files, their exact
patches and the original `004695f0` listing's 301 instructions / 1,147 bytes.
It finds no material blocker and retains the PD032 reporting failure and unknown
subprocess exit code. No tests were repeated. Receipt:
`evidence/native/PD030-PD032-final-boundary-review-20261026.json`
(SHA-256 `cbbbe49329f9f4a424088b80b52c5d0b39ac4cc3d214b045fd0a2c2681cee5c8`).


The independent PD031 final review verifies all 90 bound files and all 23
original listings (4,510 instructions / 15,786 bytes) against the supplied PE.
It reconstructs the exact caller patch and confirms the preserved displayed
position/visibility wiring, finding no material blocker. Its six saved check
results retain recorded zero exit codes; no rerun occurred. Receipt:
`evidence/native/PD031-independent-final-review-20261026.json`
(SHA-256 `c27cb4155d90aa898a2c67ca33265588757a71ee92e74507634fb7191008647b`).


### Remaining vehicle and footprint boundary review — no product change

The read-only selection audit binds all 53 prepared scenes to their original
PAK maps. Their seven vehicle owners select six control models and 74 hero
animation rows; none selects the configured NoGravity animations (`catch`,
`hang`, `edgeup`). Those incoming animations are also NoCollision, excluding
both original vehicle-acquisition paths. The vehicle NoGravity floor-query
control difference is therefore dormant within these supplied ordinary
selections; no physics correction is made from a synthetic trigger.

The hidden-mode continuation can emit without renewing old footprints. Ordinary
retry destroys/recreates particle groups and empty controller handles before
player reset, while shared footprint history survives. Other demo/player-reset
paths remain unresolved; this is not proof that stale-slot failure is impossible.
All 179 audit inputs verify. Source verification covers 6,222 original
instructions / 24,021 bytes; no runtime tests were added. Receipt:
`evidence/native/vehicle-nogravity-and-hidden-lifetime-selection-20261026.json`
(SHA-256 `e9825c0fda690fdfdb5a303d7b830f2765e795c05a2cc41c7bc7b3d1fd423ed8`).


### PD033 focused outcome

The six selected checks pass on their first execution, with recorded exit code
zero and unchanged inputs. Three new checks exercise actual movement/vehicle
producers against the preserved old implementations, reset/skipped-phase cache
retention and reflection rejection. Three affected existing vehicle/archival
checks also pass. The controlled vehicle NoGravity case is deliberately
synthetic; the separate source-selection audit finds no supplied ordinary
vehicle row that selects it. All 28 handoff inputs verify. No original, browser
or broad test batch ran. Handoff:
`evidence/native/PD033-floor-plane-validation-handoff-20261026.json`
(SHA-256 `ee8bc091de71f84b534e35db2df65b41874843d4ebfb4e793ccfbcad1a191d37`).

### Combined build for PD027–PD033

`index-DEapE1-N.js` builds successfully in 476 ms with 206 modules. Its 1,209,832
bytes have SHA-256
`4b248e24a332746369f048a23c9eebf25d0f758cc2ebc8a9168fbc4c5f2f5a03`.
Exactly 11 product files differ from C2NBoAdF, and all product-source hashes stay
unchanged during the build. The existing mixed static/dynamic import and chunk
size notices remain nonfatal. The build is not a new gameplay or browser check.
The source admission, runtime comparison and frozen archive identify this exact
bundle; the campaign remains stopped and existing saves remain untouched.


PD033's independent final review verifies 51 bound files, the two exact
expressions, all preserved-module import substitutions, and five original
listings (1,008 instructions / 4,193 bytes). It confirms the default zero-filled
flag and the saved six passing checks with exit zero, finding no material
blocker. No test was rerun. Receipt:
`evidence/native/PD033-independent-final-review-20261026.json`
(SHA-256 `bb17fd6ac11af11b8e4a565d2fbb2d7e27f8a640cb273ca5be9a8ed2110179ac`).


## PD034 — Requested startup and level-selection changes

**2026-10-26 — User-requested proposal, recorded before edits.**

Remove development/reconstruction product branding from the active interface,
package identity and current project descriptions. Use KAO the Kangaroo/browser
port wording. Preserve original inputs, immutable historical evidence and exact
verification findings; this wording change does not establish additional parity.
Remove the visible Inspect assets button and its click binding.

Start the original splash, logo videos and intro automatically after graphics
initialization, without a Start screen. Preserve E/touch hold-to-skip, focus-loss
pause, scene disposal and actual-error recovery. Attempt video playback with
sound; when browser autoplay policy refuses sound, begin muted and unlock sound
on the first trusted interaction without requiring a separate Start step. Audio
context resume permission must not block asset preparation or intro progression.
Keep genuine media/network failures visible rather than disguising them as policy.

An unlocked map-level click selects and launches that level immediately. Remove
the separate Start level action. Preserve keyboard/gamepad directional selection
and confirm, locked-level protection, save previews and campaign-owned selection
and inventory. Guard duplicate launches while loading and permit retry after a
failed launch. No current user save or running browser state will be rewritten.

Validation is limited to the affected autoplay/audio and map interaction checks,
a production build and isolated browser startup/map checks. Full campaign and
unrelated parity suites remain stopped. These are requested interface adaptations,
not corrections inferred from the original executable.


PD034 implementation uses one playback owner per movie, so a delayed permission
result cannot resume or mute its successor. First-interaction handling invokes
video and Web Audio unlock within the trusted event. Initial audio preparation
works with a suspended device context. Before the first permission grant only,
expired native sound presentation history is discarded and live voices retain
their current phase; normal post-unlock catch-up remains unchanged. The device
sample rate is still unrestricted.

Independent integration review also identified two startup/loading edges to
correct before final delivery: publish font readiness only after successful
loading and retry unfinished front-end assets without duplicating listeners;
consume world-map navigation and pause input while a level is being loaded.
These protect the new automatic startup and immediate level-entry flows.

The nine intro-lifecycle checks initially failed because their older VM fixture
lacked procedural-resource/video fields introduced by prior changes. Adding
those missing fixtures, without altering assertions, yielded nine passes.
Both runs are retained. The first integrated browser run passed direct pointer
and keyboard level entry; its no-input assertion was invalidated by Playwright's
own Chromium evaluation granting user activation. The corrected observation
uses CDP with userGesture=false. That harness failure and its trace are preserved.


**PD034 complete, 2026-10-26.** The active interface and current project branding
use KAO the Kangaroo/browser port wording. Startup automatically plays the
original splash, both logo videos and the engine intro; the former Start gate
is now an error-only Retry panel. The visible Inspect assets action and separate
map Start button are removed. Unlocked regions launch directly, with selected
region focus, duplicate-launch protection, locked-level rejection and modal
preview guards. Startup retries now recover from font/front-end loading errors;
map input is consumed while level loading owns the campaign.

Focused validation passes: 33 distinct autoplay/audio checks, five map-entry
checks, five startup-retry/map-loading checks, and nine intro-lifecycle checks.
No unrelated suite, Wine session or campaign traversal was run. Two integrated
Chromium scenarios pass on the final bundle: direct pointer/focused-Enter map
entry (attempt B), and natural no-input playback of both videos followed by the
engine intro, trusted-key sound unlock and the retained 1.5-second E skip
(attempt D). Both have zero page and HTTP errors. These are playback-state
checks, not a new audible-output or original-game parity comparison.

Earlier browser attempts are retained: A/B's trace/evaluation machinery granted
activation; C correctly confirmed muted no-input startup, but its modifier-only
Shift key did not grant sound permission. Final D disables trace snapshots,
observes through CDP with userGesture=false and uses an ordinary neutral A key.
Other browser harnesses now use that same sound-enabling key instead of the
removed Start button; they were syntax-checked, not broadly rerun. Screenshot D
caught the menu opening transition; a separate short trusted-E capture records
the settled menu, and the test now waits for that boundary before its screenshot.

Final build: `index-sa_kkrlg.js`, 1,213,430 bytes, SHA-256
`d6229282d4018a946aa60c34047d1b2c955be98521bc9a207d6bce8644e6101d`.
The build succeeds with the existing nonfatal import/chunk-size notices.
The combined receipt is `evidence/browser/PD034-final-validation-20261026.json`;
source, runtime and listed evidence are frozen by the corresponding
`sa_kkrlg-validation-index.json`. User/original saves and the existing live
browser state were not changed.


## PD035 — Skip the complete startup logo sequence

**2026-10-27 — Requested proposal before implementation.** A single 1.5-second
E/button hold during the Titus bitmap, X-Ray movie or Tate movie will dismiss
all remaining startup logos and enter the separately rendered 3D intro. Keep
one hold owner across natural logo boundaries, cancel the active splash frame
or movie safely, and retain normal automatic playback when no skip is requested.
The 3D intro requires a separate fresh hold; the prior hold must not carry into
it. Preserve cancellation for short taps, focus loss and pointer movement.
Validation will cover only this startup sequencing and its direct consumers;
full campaign and unrelated tests remain stopped.


**PD035 complete, 2026-10-27.** One sequence owns the Titus/X-Ray/Tate skip
callback. A natural logo boundary preserves a partial hold; a completed hold
cancels the splash frame or releases the current movie and bypasses remaining
movies. Sequence completion clears ownership before the engine intro, whose
separate hold still requires a release and fresh press. Genuine media errors
also release the group so Retry can recover. Native assets/timing, audio
permission handling and the campaign outro are unchanged.

All 36 affected source checks pass on the first run (22 hold/sequencing, nine
intro lifecycle and five retry/loading checks). Independent source review finds
no blocker. Three focused Chromium cases pass on the first run: natural no-input
startup and sound unlock, grouped keyboard skip from X-Ray with no Tate request,
and portrait touch skip from Titus with zero AVI requests. Continued held input
does not skip the 3D intro; fresh intro holds, cancellation and a natural intro
shot boundary pass. No page errors occur. Touch uses browser-emulated input;
no physical-device or new original-game comparison is claimed. No campaign,
map, unrelated audio or full-suite checks were repeated.

Build `index-5kSWNAqO.js` succeeds: 1,213,809 bytes, SHA-256
`9beab7d4687119b23f11862efe67e1f42c3cf764772a305d4bc9a2ad6351f2b0`.
Receipt: `evidence/browser/PD035-final-validation-20261027.json`.
The exact source/runtime archive is indexed by
`evidence/browser/5kSWNAqO-validation-index.json`. The live app tab and real user
saves remain untouched; the refreshed local preview serves this build.


## PD036–PD060 — Second comparison pass: proposals

**2026-10-28 — Proposals recorded before edits.** A read-only comparison of the
PD035 tree (`index-5kSWNAqO.js`, all 201 source files matching
`evidence/browser/5kSWNAqO-validation-index.json`) against the original-disc
1.18.6 `kao.exe` export found the items below. The user approved items PD036–PD055
and asked that the PD056–PD060 suspicions be investigated and corrected where
confirmed without a further approval step. Evidence addresses refer to
`recovered-source/modules/installed-kao.exe/attempt-0003/export/`; confirmed
items were checked against instruction listings, not only decompiler C output.
None of these proposals changes an intentional adaptation; PD044 removes a
port-only dialog with the user's approval.

| Record | Area | Original evidence | Port location | Planned correction |
| --- | --- | --- | --- | --- |
| PD036 | Bonus-scene music | `0045d210`: track numbers above 1000 are reduced to the nearest lower thousand before the file is opened | `src/main.js:324-326` | Apply the same reduction; 14 shipped bonus scenes (tracks 1001–1005, 2001–2002, 3001–3002, 4001–4002, 5001–5003) currently select no file and play silence |
| PD037 | Enemy cylinders push the player | `0046a490`, called at `0046ad06` from `0046a7b0` before the body sweep `00423820`; radius/height from loader `0040d160`; live bit +0x140 bit 0 set/cleared by `0040b1f0`/`0040b420` | missing before the body move in `src/game/player.js` | Push out of each live actor cylinder by at most 10 units per tick, with the original gates (not riding, animation flag 0x2 clear, health above 0), Y range, zero-distance direction and single final store |
| PD038 | Level music after retry | `0044aad0` retry branch and scene loader `0044a96f` call `0045d2a0`, which restarts the stream at sample 0 via `00406b00(1)` | `src/main.js:954-970`, `src/audio.js:183-187` | Restart the current track on respawn and on every scene load; pause/focus-loss position keeping is unaffected |
| PD039 | Boss4 shield hum | `0041d470` creates `charact_b4_shild` (near 1200, far 2048); `0041c4e0` sets volume `(r*0.29+0.7)*min(1,10r)` and pitch `1+0.1r`, r = charge/2700 | `src/game/boss-shield.js:77-84` | Create and update the voice with the original formulas and lifetime; loop mode is to be confirmed from the call arguments |
| PD040 | Event sound ranges | respawn `engine_appear` in `0040b1f0` (`0040b209-22b`) uses 512/1024; punch, `enter` and `b4_r*` call the non-positional player | `src/main.js:930/942`, `src/game/sound-events.js:160` | Pass each routed sound's original near/far range and positional flag |
| PD041 | Pain animation in special movement modes | `00463690` at `004636fb-736` skips the hurt-direction write when `005661c0` is 1 or 2 | `src/game/pickups.js:24-25` | Apply the same mode gate |
| PD042 | Vehicle collision flags | attach `0045f320` sets word0 bit 0x1; safe leave in `0045f4b0` (`0045fd35-0045fe4c`) clears 0x1 and 0x10 except in level.03/level.22 (`00578dec`, `00578df4`, set by `00460600`); filter `004253d0` | `src/game/vehicles.js:115-135`, `src/game/vehicle-visuals.js:33-36`, `src/game/collision.js:144` | Apply the original flag writes and the two-level exception |
| PD043 | Enemy death animation blending | `0040d160` stores a constant 8 at `0040d6a0`; the death interpolation key is never read | `src/game/enemies.js:52` | Use 8 for the death animation only |
| PD044 | Game-over dialog | `0044aad0` game-over branch (`0044ab4c-63`) deletes the save and returns to the menu without a dialog | `src/main.js:973` | Remove the port-only dialog (user-approved removal) |
| PD045 | Non-archived object fields after reload | archive `004abf20` omits reverse +0x8c, D/A explode +0x1b4/+0x1b8 and hero-stand +0x88; reset `004a8310` | `src/scene-events.js:282-283,363-371`, `src/object-state.js:110-112` | Reset these fields to their load values instead of restoring the snapshot |
| PD046 | Camera and push trigonometry | `004273e0` and `00469ed0` use the native sine table and PC24 products | `src/game/camera.js:11,136-139`, `src/game/player-contacts.js:7` | Use `native-trig.js` and the original rounding |
| PD047 | Vehicle ride ticks in the save | `004b0880` max-merges ride ticks into `00647350` on death, bonus entry and completion | `src/game/campaign.js:146,203`, `src/main.js:749` | Merge at the same three points |
| PD048 | Activation expiry | `004aac30` at `004aacae` pauses motion when the 500-tick activation expires | `src/object-state.js:75` | Pause at expiry |
| PD049 | Destroyable enemies and damaging geometry | `00408430` from `0040c800`: sphere r32 at y+48, mask 1, face flag 0x1000 or owner damage → state 5, no respawn, particles 4 and 7 | absent | Port the test; shipped reach remains unproven |
| PD050 | Film music looping | `0045d2a0`/`004068b0`: tracks 80/81 are opened without looping | `src/audio.js:29` | Do not loop tracks 80/81 |
| PD051 | Difficulty-excluded objects | `004aac30` at `004aac5d` (`004d2d48 & +0x34`) does not advance them | `src/scene-events.js:221-233`, `src/object-motion.js:106-116` | Do not advance them |
| PD052 | `caseRandom` after the start script | `00443340` at `004434bd` clears it | script runner | Clear it after prog_ini |
| PD053 | `vBckgndColor` arguments | `0043f070` uses both arguments | script verb | Use both arguments |
| PD054 | Second chase-contact branch | `00409dc0` at `0040ac5a` calls `004a3b30` (return to path) | `src/game/enemies.js:204-208` | Add the missing return-to-path call |
| PD055 | Cheat codes | `cheatspc.def` loaded by `004b0500`/`004b0e70`; matched by `004b1580` from map input `004aea00`; cheated flag `00647340`; unlimited flags `00578d4c/50/54/58` | absent | Implement as original, including the cheated-save flag consulted by the unlock rules |
| PD056 | Collected items after a death | `004b0880` collected-bitmap merge | `src/game/lifecycle.js:86` | Investigate; correct if confirmed |
| PD057 | Boss3 fall-step rounding | `004200c0` | `src/game/boss-flying.js:59` | Investigate; correct if confirmed |
| PD058 | Camera collision candidates | `00421c00` and radius `005238e8` | `src/game/native-camera-collision.js:24-38` | Investigate; correct if confirmed |
| PD059 | "PAUSE" overlay | `00451e10` from `00448d60`, flag `00632cb4` | pause presentation | Investigate when the release build shows it; correct if confirmed |
| PD060 | Software clipper outputs | `0046e330`, `0046ec70`, `0046f5b0`, `00470e80`, clipper `00439440` | renderer | Investigate whether colour or fog is computed; correct if confirmed |

Validation is limited to focused source checks (executing original listings with
`tools/native` emulators where they apply), one production build and Chromium
checks of the directly affected flows. Full campaign traversal and unrelated
suites remain stopped. Results are appended per record below.


### PD036–PD060 outcomes

**2026-10-28 — Implemented and checked unless stated otherwise.** Build
`index-DdYiA7GB.js`, 1,221,762 bytes, SHA-256
`3495c9a32e3676578817b416d445b9920793fde63c75533e2af279723ee2b69c`, built from
the PD035 tree plus the source changes below. No asset, tool, original
installation, save or recovered-code file changed. Evidence: Node tests named
per record, `evidence/browser/PD060-browser-results-20261028-a.json` (six focused
Chromium cases, all passing) and `evidence/browser/PD059-pause-overlay-20261028-a.png`.

| Record | Result | Changed files | Checks |
| --- | --- | --- | --- |
| PD036 | Implemented. `nativeMusicTrack` applies `45d22f-45d241`; all 14 shipped bonus tracks now select 1000…5000 | `src/audio.js`, `src/main.js` | `native-music-selection` (every shipped scene track resolves); Chromium fixture with level.01 track 1003 opens `1000.adp.wav` |
| PD037 | Implemented as `nativeEnemyCylinderPush`, run inside the body-sweep gate just before `00423820`. The loader now reads "Enemy height"/"Enemy radius" (80/16 defaults). The port's three boss writes of +0x2dc were named `collisionHeight`; they are renamed `collisionRadius` (+0x2dc is the radius in `0040d84f` and `0046a4c9`), matching `boss-final.js` | `src/game/enemy-cylinder-push.js`, `collision.js`, `player.js`, `enemies.js`, `bosses.js`, `src/main.js` | `enemy-cylinder-push` (gates, inclusive bounds, zero-distance +X, cap, chained actors, loader). In-game push size was not measured |
| PD038 | Implemented: scene loads rewind the open track and retries call `restartMusic()`. Pause and focus-loss paths are unchanged | `src/audio.js`, `src/main.js` | `native-music-selection`; Chromium retry fixture: the track position drops to near 0 at respawn |
| PD039 | Implemented: looping `charact/b4_shild` voice (sample loop flag from its WAV) started at boss setup with 1200/2048, then position 1024/2048, volume and pitch per `41c587-41c645` with PC24 helpers (`nativeDivide` added) | `src/game/boss-shield.js`, `native-float.js`, `src/main.js` | `boss4-shield-hum` (start arguments, five charge levels, exact division over 0…2700) |
| PD040 | Implemented: respawn 512/1024; anvil impact 412/700; anvil player hit at player position 512/1024; boss3 fall 2048/4000; punch, enter, boss-vulnerable and `b4_r*` non-positional | `src/main.js`, `enemies.js`, `bosses.js`, `boss-final.js`, `boss-flying.js`, `boss-shield.js` | `event-sound-ranges`. Residual: the anvil impact's original position is the actor's +0x178 anchor; the port uses the anvil position |
| PD041 | Implemented: sliding mode 1 or a ride writes hurt direction 0 | `src/game/pickups.js` | `combat` (new case) |
| PD042 | Implemented as `nativeVehicleObjectFlags` on attach/leave, with the level.03/level.22 exception | `src/game/vehicles.js`, `src/vehicle-visuals.js` | `vehicle-object-flags`; the vehicle suites are unchanged. Camera hit size per vehicle was not measured |
| PD043 | Implemented: death interpolation 8; death speed key `Anim of death speed` (no shipped file sets either key) | `src/game/enemies.js` | `enemy-cylinder-push` loader case |
| PD044 | Implemented: game over returns to the menu without the dialog | `src/main.js` | Source review only |
| PD045 | Implemented for native-world restores only (replay snapshots unchanged): hero-stand false, explode enables true, actor/mover reverse false | `src/object-state.js`, `src/scene-events.js` | `object-archive-fields` |
| PD046 | Implemented: native table and PC24 sum in camera candidates and push acquisition | `src/game/camera.js`, `player-contacts.js` | `camera-native-trig`; the camera and contact suites still pass |
| PD047 | Implemented: every main-scene snapshot max-merges the ride timer immediately and marks the campaign dirty | `src/game/campaign.js` | `death-temp-save`; the campaign suites still pass |
| PD048 | Implemented: expiry returns the expired records; movers and animated objects stop | `src/object-state.js`, `src/scene-events.js` | `object-expiry-stop` |
| PD049 | Implemented as `hazardDeath` on quarter boundaries after the actor step (`tick&3` argument confirmed at `00448643`). Shipped reach remains unproven | `src/game/enemies.js`, `src/main.js` | `enemy-hazard-death` |
| PD050 | Implemented: tracks 80/81 play once | `src/audio.js`, `src/main.js` | `native-music-selection` |
| PD051 | Implemented: movers and animated objects outside the difficulty mask do not advance | `src/scene-events.js` | `object-expiry-stop` |
| PD052 | Implemented: caseRandom is cleared after prog_ini on start and restart | `src/scene-events.js` | `pd052-pd054-source` |
| PD053 | **Not changed.** Both arguments reach the renderer clear call `[0x005ccd88]` (`004a3190`), which belongs to the renderer module, not `kao.exe`; its two-colour behaviour cannot be established from this export. Every shipped call passes equal colours | — | Recorded as reviewed |
| PD054 | Implemented: both contact branches return to the path | `src/game/enemies.js` | `pd052-pd054-source` |
| PD055 | Implemented: `cheats.js` (parser `4b0e70`, matcher `4b1580`); campaign `applyCheat` with caps, cheated flag and immediate save; unsaved checkpoint stock (1 on new game/load, ≤50); session-only unlimited flags consulted by damage (`<100` only), retry, glove throw and checkpoint placement; `engine/cheat` 2D sound | `src/game/cheats.js`, `campaign.js`, `pickups.js`, `player.js`, `src/main.js` | `cheats`; Chromium NextLevel entry on the map unlocks level 2, saves and requests `cheat.wav` |
| PD056 | Confirmed and implemented: the retry runs TempSaveBonuses (`44ab2d`) via `campaign.snapshot`, so revived but uncollected items stay consumed and counted | `src/game/lifecycle.js`, `src/main.js` | `death-temp-save` |
| PD057 | Confirmed and implemented: `round24(y − round24(t·0.3333333333333333))` | `src/game/boss-flying.js` | `boss3-fall-pc24` against an exact BigInt x87 reference (20,000 inputs; 292→5.000000953674316 trajectory) |
| PD058 | Confirmed and implemented: `nativeSegmentBoxClip` reproduces `00421c00` exactly, including its false rejects, as the only effective owner prefilter; candidates are visited in native record order. The `005238e8` "radius" is the best-hit distance and never rejects | `src/game/native-camera-collision.js` | `camera-segment-clip`; the camera suites still pass. Residual: owner boxes for moving/proxy owners are assumed to match obj+4 as in the sphere query |
| PD059 | Confirmed and implemented: P (hotkey `4ccf40`) in scenes without `menu.enable` toggles a menu-less pause of the timer and audio; the Escape menu keeps it held; "PAUSE" is drawn centred at y=200 in the original font. Scene changes clear it | `src/main.js`, `src/hud.js` | `hotkey-pause`; Chromium: ticks freeze, no menu, overlay shown, P resumes |
| PD060 | **No difference found**: the submission routines compute palette colour/alpha, UV/256 and position only; the clippers interpolate those values. No colour, fog or UV value is missing from the port | — | Recorded as reviewed |

Integration notes:
- **World-map jump confirm.** Holding JUMP is the original cheat start key, so the port's map confirm on jump now happens on release, and only when the hold entered no sequence key. Enter and a plain Space tap still enter the selected level (two Chromium regression cases). Original builds enter only on Return. This is recorded in `intentional-differences.md`.
- **Test edits.** `launch-retry-lifecycle` asserted the old jump-press confirm; only that input changed, to a release. Two VM fixtures received missing bindings (`nativeMusic*`, `cheatMatcher`). `boss2-native`/`bosses` read the renamed +0x2dc field into the frozen fixture's `collisionHeight` key. No assertion value changed.
- **Test results.** The same 133 affected suites were run on the archived PD035 sources and on this tree. The 14 failures that remain are identical on both and predate this work: stale fixtures for `forw`, the removed Inspect anchor, the floor-plane field, the angel sound sequence and suspension.
- **Not run.** No full suite, campaign traversal, Wine capture or physical-device test was run. Wine captures were not needed because each item was settled from the listings and exact arithmetic. Chromium ran headless through the host's Chromium 156 with SwiftShader.
- **No parity claim.** These checks establish the listed behaviours only, not whole-game parity.
- **Correspondence inventory.** A new link inventory, `evidence/native/full-game-port-correspondence-20261028.json`, was produced by the read-only builder; the 20261026 output is unchanged. It now covers 203 port files. It counts address mentions only: 513 retained main-module C functions are referenced, and 2,280 are not linked by a direct or paragraph mention. An unlinked function is not necessarily missing behaviour, and a referenced one is not necessarily verified. The fresh triage in this pass found about 344 reachable gameplay functions that nothing references; the items above are the ones confirmed from that work.
- **Archive.** The validated sources, tests, harness and bundle are copied to `evidence/browser/build-DdYiA7GB/`, indexed by `evidence/browser/DdYiA7GB-validation-index.json`. Runtime assets are byte-identical to the archived `5kSWNAqO` site; that index records the verification.


### PD055 addendum — Return-only world-map entry

**2026-10-28 — User decision after PD036–PD060.** The user chose original map
entry over the port's jump confirm. Only Return (the checkpoint action, `4588f0`)
and pointer clicks enter the selected level. A held JUMP belongs only to the
`4b1580` sequence matcher. Space no longer enters, and Enter during a held JUMP is
consumed as a sequence key. On a gamepad, the confirm is the action bound to
checkpoint (View/Select by default). The matcher's `holdUsed` tracking was removed.

Changed: `src/main.js`, `src/game/cheats.js`. The `launch-retry-lifecycle` map test
now asserts that a jump press does not enter and that the checkpoint action does;
it previously asserted the jump entry the user has now removed. `cheats` drops its
`holdUsed` assertion. The Chromium regression case was replaced: on the map a
Space tap stays on the map, then Enter enters level.01.

Build `index-CktRI47M.js`, 1,221,629 bytes, SHA-256 `12cc830717b542c635b52b737b1f36c72ff2d5761f072a3df84b50945f35737e`. All five focused
Chromium cases pass (`evidence/browser/PD060-browser-results-20261028-b.json`),
and so do `cheats` and `launch-retry-lifecycle`. Archived in
`evidence/browser/build-CktRI47M/` and indexed by
`evidence/browser/CktRI47M-validation-index.json`. The earlier `DdYiA7GB` build and
its archive remain the record of the jump-on-release variant.


### PD053 resolution — two-colour background clear

**2026-10-28 — Supersedes the PD053 "not changed" outcome above.** That outcome said the
clear call belonged to a renderer module outside the export. The renderer
`installed-rdx6f.dll` (SHA-256 `7989ea65…7669f`) is in the corpus, so the claim was
inaccurate. Evidence:

- `kao.exe` `00499350` copies 0x2b dwords of the table returned by the renderer's sole
  export `_QueryInterface@4` (`10001014`→`10004a10`, table `1001e2b0`) into `005ccd28`.
  `[005ccd88]` is entry 24, which is `10001186` → `10004820` → `10001e70` (read from the
  DLL's bytes).
- `10001e70(row, color1, color2)` performs two DirectDraw colour Blts: rectangle
  (0,0,W,row) with color1, then (0,row,W,H) with color2.
- `004a3190` passes `row = [00628c74]` (screen height, so one colour) unless
  `sky.type` (`0055b1c4`, parsed at `0045b878`) is 3 or 4. In that case
  `t = (pitch+0x2000)&0xffff` clamped (above 0x8000 → 0, above 0x4000 → 0x4000) and
  `row = trunc(H·t/16384)`. The pitch is the composed camera pitch `[0057d774]`
  (`004263f1`).
- The colours come from `background.color1`/`background.color2` (`0045b957`/`0045b972`,
  default black) or `vBckgndColor(c1,c2)` (`0043f070`).

**Shipped reach: nine scenes.** `level.04`, `level.12`, `level.17`, `level.25`,
`level.26`, `level.29`, `bonus.17`, `boss.01` and `boss.02` use `sky.type` 3 with two
different colours. The port filled the whole background with color1. Below the
pitch-dependent row (which can be most of the screen), the original shows color2:
for example blue 28,125,228 below the light 233,253,253 in the island levels. The
shipped `vBckgndColor` calls pass equal colours.

**Correction.** `nativeBackgroundSplitFraction` and an optional split in
`renderNativeScenePasses`: clear the whole viewport to color1, then scissor-clear the
rows from `row` down to color2, before the world pass. The scene keeps
`background.color2`. `vBckgndColor` sets both colours and the snapshots keep both.
`main.js` supplies the follow camera's composed pitch (`angles[0]`). The row is the
viewport-height fraction, so widescreen and portrait views and render scale keep the
original proportion. Other sky types and the films are unchanged.

Changed: `src/render-passes.js`, `src/scene.js`, `src/scene-events.js`, `src/main.js`.
Checks: `background-split` (row clamps, full/lower clear order, scissor rectangle,
restored state). `render-passes`, `events` and checkpoint suites still pass, with the
same pre-existing suspension failure. A Chromium fixture gives level.01 level.04's
`sky.type` 3 settings and a 60-unit far clip, so the clear is exposed. At camera
pitch 0xE986 (split about 15% down), the presented frame is exactly 28,125,228 at
the lower-left and lower-middle samples
(`evidence/browser/PD053-background-split-20261028-a.png`). The upper colour sits behind
the panorama at that pitch and was not sampled. No scene with this sky type was
compared against a native capture.

Build `index-X19rR9e1.js`, 1,222,760 bytes, SHA-256
`78c471e5dbf525ec8f674bf93d8604f878a9a6422cdca30d9cab896a62586faf`. It contains
PD001–PD060 with Return-only map entry and this PD053 correction. All six focused
Chromium cases pass on it (`evidence/browser/PD060-browser-results-20261028-c.json`). Archived in
`evidence/browser/build-X19rR9e1/`, indexed by `X19rR9e1-validation-index.json`.

## Area tracking after PD036–PD060

**2026-10-28.** This separates what the second comparison pass inspected, corrected,
verified and left unresolved. "Consistent" means the listed original functions were
compared with the port's arithmetic, order and state handling and no difference was
found. It is not a parity claim for the subsystem.

**Corrected and verified (focused checks):** PD036–PD059 as tabulated above, and the
PD053 resolution. PD060 was inspected with no difference found.

**Inspected and found consistent:**

| Area | Original evidence | Port |
| --- | --- | --- |
| HUD layout, race timer, boss icons | `0041ab90`, `0041aec0`, `0040f2e0` | `src/hud.js` |
| World-map drawing, map music | `004ae130`, `00449b50` | map view, `src/main.js` |
| Level completion, EXTRA rule | `004b18e0` | `completeNativeLevel` |
| Loading screen, menu/pause/map tables | menu tables | `src/startup-ui.js`, frontend menus |
| Sound mixing and gain | `0049f060`, `0049f370`, `0049f880` | `src/game/sound-events.js`, `src/audio.js` |
| Camera Look/Home, step helpers, target, death angle, script setters | `004264b0`, `0046d050`, camera verbs | `src/game/camera.js` |
| Player contact callback, vehicle obstacle | `00469ed0`, `00469380` | `player-contacts.js`, `vehicles.js` |
| Death/retry windows, lives, checkpoint admission | `004485b0`, `0044aad0`, `0041b9a0` | `lifecycle.js`, `pickups.js` |
| Enemy loader conversions, respawn timing, freeze, chase, melee, glove | `0040d160`, `0040b1f0`, `0040b420`, `00409dc0` | `enemies.js`, `combat.js` |
| Boss setup, hit handling and phases (bosses 2–5) | `0041c010`–`0041c1b0`, `0041d470`–`004212b0` | boss modules |
| Script dispatcher, parser, most verbs | `00443080`, `00442ea0` | `scene-events.js`, events |
| Pickups, damage gates, TempLoad | `004678f0`, `00463690`, `004b06b0` | `pickups.js` |
| Software clipper/submission outputs (PD060) | `0046e330`, `0046ec70`, `0046f5b0`, `00470e80` | renderer |

**Unresolved or partly verified:**
- **Anvil-impact sound position.** The original uses the actor's +0x178 anchor; the port uses the anvil position (PD040).
- **Hazard deaths.** Shipped reach is unproven (PD049).
- **Camera owner boxes.** Moving and proxy owner boxes are assumed equal to the original obj+4 box (PD058).
- **Not measured in play.** How far the enemy push moves Kao, camera contact with ridden vehicles, and the Boss4 hum by ear. A 32-bit Wine capture would settle these.
- **Background split.** Not yet compared against a native capture.

**Not examined in this pass:**
- save v4 layout, field by field;
- pushable arithmetic;
- countdown/results verbs;
- swimming and underwater states;
- hurt knockback;
- player attack hit windows and invulnerability;
- credits timing;
- options and controls behaviour beyond the menu tables;
- particle classes not linked by address;
- boss-specific cameras.

Rendering, texture, animation and effects systems were not re-audited in this pass;
PD001–PD033 cover parts of them. The correspondence inventory still lists 2,280
retained C functions without an address mention in the port.

**Pre-existing test failures (outside this scope).** These 14 failures are identical
on the archived PD035 sources: stale `forw` fixtures (2), the removed Inspect anchor
in `input` (9), the floor-plane field in `collision`, the ordinary-death angel sound
sequence and checkpoint suspension.


## PD061–PD076 — Third pass: unexamined areas, open uncertainties and stale tests

**2026-10-28 — Investigation scope recorded before edits.** The user asked to examine
and implement the "not examined" areas, the rendering/texture/animation/effects
re-audit, the four open uncertainties and the 14 pre-existing test failures. Each
area is investigated against the 1.18.6 listings first. A concrete correction is
recorded below as a proposal before it is implemented. An area with no confirmed
difference is recorded as reviewed without change. Intentional adaptations remain
excluded.

| Record | Area | Starting evidence | Port location |
| --- | --- | --- | --- |
| PD061 | Save v4 layout, field by field | writer `004aeca0`, loader `004af120`, new game `004af730` | `src/game/native-save.js`, `campaign.js` |
| PD062 | Pushable arithmetic | `00424840` overlap, pushable update callers | `src/game/pushables.js` |
| PD063 | Countdown/results verbs and display | `vCountStart/Stop/Down/Results`, HUD `0041aec0` | `vehicles.js`, `hud.js` |
| PD064 | Swimming and underwater states | water floor/material 2 paths in `0046a7b0`, `004689f0` | `player.js`, water effects |
| PD065 | Hurt knockback | `00463690`, pain transitions | `player.js`, `pickups.js` |
| PD066 | Player attack hit windows and invulnerability | `00465cb0`, `00466300`, `0040cca0` | `combat.js`, `player.js` |
| PD067 | Credits timing | `00458a90`, `00459e40` | `src/credits.js` |
| PD068 | Options and controls behaviour beyond the menu tables | options handlers in `00449b50` and helpers | frontend menus, `main.js`, `platform/input.js` |
| PD069 | Particle classes not linked by address | particle dispatch tables | `src/game/*particles*` |
| PD070 | Boss-specific cameras | boss camera code paths | `camera.js`, boss modules |
| PD071 | Rendering, textures, animation and effects re-audit | unlinked render/animation functions | renderer, `animation.js`, effects |
| PD072 | Anvil impact sound anchor (+0x178) | `0041de70`, anchor writers `00408660`/`00408a40`/`00408f20` | `bosses.js` |
| PD073 | Hazard death reach in shipped content | `00408430` | `enemies.js`, scenes |
| PD074 | Camera owner boxes for moving/proxy owners | `00421c00` box obj+4, owner box updates | `native-camera-collision.js`, collision world |
| PD075 | Enemy push distance in play | `0046a490` | isolated 32-bit Wine reference and browser |
| PD076 | The 14 pre-existing test failures | test fixtures vs current code | `tests/` |

Validation follows the existing policy: only the checks relevant to each change, one
production build, focused Chromium cases, and the isolated Wine/Lutris reference in
32-bit colour only where runtime magnitude is needed. Full campaign traversal remains
stopped. No original installation, disc, configuration, real save or historical
evidence is modified.

### PD075 and PD076 outcomes

**PD075 — Enemy push distance in play.**
- **Port, measured.** A Chromium fixture places one stationary `pchla` (attack power 0, default radius 16 and height 80) 70 units ahead of the level.01 spawn, and Kao holds forward.
  - Kao approaches at about 1.6 units per tick. From tick 201 he is held at 16.00 units from the enemy centre (15.9998–16.0034 over the following samples), then slides around the cylinder.
  - The enemy is therefore a solid radius-16 cylinder at walking speed. The 10-unit cap only matters for faster entry or larger radii (Boss4 128, Boss5 90).
  - Rows: `evidence/browser/PD075-push-in-play-20261028-a.json`.
- **Original, arithmetic only.** The original side rests on the exact listing port of `0046a490` (`enemy-cylinder-push` tests).
- **No Wine capture.** The nearest hostile level.01 enemy is about 2,500 units along a winding route from the spawn. No route controller exists for the original in this environment, and Unicorn is not installed for an emulator run. A matched Wine trace therefore remains unresolved.

**PD076 — The 14 pre-existing failures.** Each is a stale fixture or expectation that
predates a later evidence-backed change; none was a product regression.
- **2 × `forw` (`player-bone-integration`, `player-leave`).**
  - Cause: the stubbed ride `active:{}` lacks the `profile`/`definition` that every production ride carries (`vehicleProfile`). `refreshControlCache` (465740) reads it since the CUJ2D9ww control-cache correction.
  - Fix: the stubs now carry neutral multipliers.
- **9 × `input`.**
  - Cause: the section anchor `$('#inspection-button').onclick` was removed by PD034. The anchor now ends at the next statement (`$('#load-scene').onclick`), capturing exactly the code the pre-PD034 section captured (`build-DEapE1-N/src/main.js:771-773`).
  - A tenth case then failed because the fixture's `window` stub kept only the last keydown listener, and PD055/PD059 add later listeners. The stub now keeps the first, the binding-capture handler the test drives.
- **1 × `collision` floor plane.** PD033 changed a floor miss to present `0045f4b0`'s `[0,1,0,65536]` sentinel. The expectation is updated to that documented value.
- **1 × `death-angel`.**
  - Cause: `emulate_death_angel.py:31` labelled every `0049f840` call `stop`. `0049f840` is a single store of the emitter completion link (`0049f85d`); playback continues, as the later animation-sound-overlap emulation established.
  - Fix: the test now excludes that one `0049f840` entry from the expected events. The evidence file is unchanged.
- **1 × `checkpoint-suspension`.** The context predates `proxySoundBounds.refresh` (`004aab00`, run while suspended) and lacked the difficulty bits that PD051 checks. The fixture gains those production fields.

No assertion value was weakened. The collision and angel changes follow documented
original evidence; the others complete fixtures to match production object shapes.

### PD063, PD067, PD070 outcomes

**PD063 — Ride timer HUD: confirmed and implemented.**
- **Original.** `0046bfc0` (render pass 1) draws the ride timer `00578de4` at `0046c1d3`–`0046c2ae`.
  - Gates: no demo (`005581a8`/`005581a4`), no menu (`00557d40`), and a function-entry gate of Look blend below 29 (`00426280`: `[00524930] < [004cf688]−3`).
  - Visibility: drawn while riding outside bonus.26 (`00578de0` and not `00578df0`), or otherwise while the timer is positive.
  - Text: `"%4i:%02i"` (`004dc5ac`), seconds `t/125`, hundredths `(t%125)·100/125`, centred at (320,10) with monospace digits, through the same text call as the race timer `0041aec0`.
- **Port.** Previously the timer was never drawn in level.03, 10, 15, 22 or 27, or in EXTRA. `nativeRideText` and a shared timer-text routine in `src/hud.js` now draw it before the race timer. `src/main.js` passes `rideVisible` only in gameplay mode (not under the pause menu; still shown during the P pause, whose menu flag is 0) and while Look is below 29. Spaces advance by the font's space width and are not drawn.
- **Checks.** `ride-timer-hud` covers the text, the bonus.26 and dismount rules, and the gate wiring. The HUD suites still pass.
- **Checked consistent.** The vCountStart/Stop/Results/Down handlers (`0043f6b0`, `0043f730`, `0043f780`, `0043f7b0`), the countdown step (`00443080`), the race HUD (`0041aec0`), and the absence of any countdown consequence.
- **Latent differences left unchanged, with no shipped reach.** Only bonus.08 uses `vCountStart(0)`/`vCountStop`; none uses vCountDown or vCountResults.
  - The original never resets or archives the countdown (`005495d0`). That stale state is not reproduced.
  - A negative vCountDown wraps in the original.
  - Re-attaching resets the port's ride timer. Each scene has one vehicle, which cannot be re-boarded.

**PD067 — Credits: reviewed, no difference.** Checked against `00458a90` and `00459e40`:
- page records and their 250 timeouts (exe bytes);
- the strict elapsed comparison;
- the 62-frame shrink/switch transition with input blocked;
- the `engine/mnu_entr` sound for Enter, Escape and timeout;
- Escape and the final page returning to the main menu;
- logo and music untouched.

The demo idle timeout is dead code (`005581e8` is only ever written 0). The real-time clock source was already documented as a limitation.

**PD070 — Boss cameras: reviewed, no difference.**
- The original has no boss-specific camera code. The camera globals are written only by the follow-camera composition (`004262b0`), the view build (`00429330`), debug keys, demo record/playback and the vCamera verbs.
- Boss code (`0041c000`–`00422000`) calls no camera function. Its one camera-adjacent read is the PD072 anchor.
- Boss scenes use only generic `cma.*` keys, and there are no boss films.

### PD064 outcome — water states

KAO 1 has no swimming. There are no swim, dive, float or breath strings or
animations, and no buoyancy, speed, fog or colour change in water. On foot, wading
water is material 7 with material-6 surfaces; material 2 matters only to vehicles.
Two confirmed differences were corrected:

- **Underwater idle freeze.**
  - Original: `004695f0` (`00469856`–`004698a2`) sets `00565a98` while Kao is underwater and `waterHeight − HeadY − y > 0`, and clears it otherwise. `00464b90` skips the idle counter while it is set (`00464cd5`).
  - Port: the flag (`idleVerticalBlocked`) was read but never set. Deep wading water kept firing idle animations and drawing extra random numbers.
  - Fix: `player-bone-presentation.js` now sets the flag with the head lift; `resetIdle` (`00460600`) still clears it.
- **Hero animation sounds below the sea.**
  - Original: `0046978d` calls `004a09f0`, which is true when the sea is enabled and active and `y < sea height`. In that case `0045b090(&565a40,1)` sets the cue-disable field, so `0045ada0` neither starts cues nor moves voices. Playing voices are not stopped.
  - Fix: `main.js` now marks the hero animation-sound call disabled under the same condition.

Changed: `src/game/player-bone-presentation.js`, `src/main.js`. Checks:
`water-idle-sea-mute`; the player, water, idle and fall suites still pass (180).

**Checked consistent.**
- The material-7 probe and underwater flag (`0045f4b0`).
- Sea height (`004a09f0`) and the fall counter (`00578d84`).
- The fall voice.
- Sea and wading entry/exit effects with their sounds (`004689f0`, class 25, `engine/brodzeni`/`engine/splash`).
- Bubble and ring timing.
- The reset at `00460600`.
- The underwater camera clamp (`0046d050`), the head-lift precision, and the sea loader and verbs.

**Not reproduced.**
- The original never resets the wading height `00566a7c` between scenes. That stale cross-scene state is not reproduced.
- A suspected probe-position difference on unmanaged moving supports had no observed shipped case.

### PD061, PD068, PD071 outcomes

**PD061 — Save v4.** The header, level records, bitmaps, vehicle words, the loader's
rejection rules, the new-game state, slot naming, cheats and the commit/EXTRA rules
match. Three differences were corrected:
- **S1, main-menu Continue.** Command 17 (`00449c84`) enters the map with the live campaign; only startup (`004afee0`) and an actual Load read current.sav. The port reloaded the save, which reset a cheat-raised checkpoint stock and discarded unsaved map state. Continue now reloads only when no campaign is live; an unfinished level is discarded as with Back to Map.
- **S2, trailing data.** The writer sizes a file from its records (`004aecfa`–`004aed54`: 0x34 + Σ(0x24 + 4·words)), so loading drops any trailing words. The slot's own import/export stays byte-exact. `campaign.test` previously expected current.sav to copy trailing words after loading slot 9; that expectation now matches the original writer.
- **S3, ride-tick merge.** `004b08ca` does not set the dirty flag `006473d0`. PD047's merge no longer marks the campaign dirty.

**Not changed.**
- Difficulty 3 and item counts above 0xFFFFFFE0 occur only in hand-crafted files, which the game never writes.
- The original's non-transactional failed-load fallback would corrupt state. The port keeps its safer error report.

**PD068 — Options and controls.** Four differences were corrected:
- **O1, Escape on Controls.** `00458a90` Escape follows the terminator link (Controls → Options, `0x4d8a18`). The port closed the whole dialog; Escape (dialog cancel and the pause action) now returns to Options.
- **O2, Restore Keys in a level.** Command 25 (`00449ee0`) with `menu.enable` 0 requests a menu close, and the pause controller (`0044bf22` → `0044c034`) resumes play. From the in-level pause menu the port now restores the keys and resumes. The main-menu and world-map behaviour is unchanged; the map case is unresolved because it depends on `0055ace8` there.
- **O3, slot previews.** Save rows (command 12) do nothing on select (`0x44a264[2]=5` → `00449dc8`), so the port no longer previews other slots on the Save page. Load pages' MENU row (commands 10/11, argument 0) reaches `0044a0b4`, which previews current.sav or, if it is missing or invalid, a new-game state (`00402c7f`). The port now does the same (`previewCurrentOrNew`).
- **O4, slider keys.** The original moves a slider only by held left/right in 0.01 steps (`00458c84`–`00458cc9`). The browser's Home/End/PageUp/PageDown jumps on the sliders are now blocked (Home is also the default Camera Home key).

Changed: `src/main.js`, `src/game/campaign.js`. Checks: `frontend-save-options-pass3`; the campaign, save, input, cheat and launch suites still pass.

**Checked consistent.**
- Default keys (`004a4f00`) and key capture.
- Immediate music and brightness application, and the slider step and clamp.
- Music and effects previews.
- `kao.set` ranges.

The joystick and storage differences are documented adaptations.

**PD071 — Rendering re-audit: no new confirmed difference.**
- **Coverage.** Every renderer interface entry the game calls was mapped to its `rdx6f` target. The 2D back-buffer blits (entries 8/9/14/17) were not compared pixel by pixel. Covered and consistent:
  - the 17 dispatcher states;
  - the filter, wrap and keyed alpha test;
  - blend modes and fog;
  - ZFUNC and ZWRITE per pass;
  - stencil and shadows;
  - frame order;
  - fades, texture animation, sky, sea, pose selection, glove frames, tint and far clip.
- **Empty or debug-only.** Lens flares are empty functions in the original. Its debug overlays are unreachable in release builds.
- **Suspected, not changed:**
  - The blend-mode Z-bias (state 8 from case 5: 0/2/1/2) depends on hardware ZBIAS support, and its sign differs between the software path and the reference wrapper.
  - Sea, particles and the hero shadow keep GREATER (strict) depth after pass 1. The port uses less-or-equal, which differs only at exact depth ties; no shipped tie was found.
  - Entry 42's results in four particle functions were not traced.

### PD062, PD065, PD066 outcomes — pushables, hurt and attacks

Nine confirmed differences, verified against the listings, all corrected:
- **D1, quantised angles.**
  - Original: `00469fb1`–`00469fc7` and `0046a27c`–`0046a293` run `FPATAN`, then PC24 `FMUL 65536.0`, then `FMUL ±0.15915493866300567` (`004c7630`/`004c7620`/`004c7640`), then truncate.
  - Port: one double product, one unit low for cardinal and 45° normals. For example, (1,0) is 16384 natively (102943.7109375 → 16384.0) and was 16383 in the port.
  - Fix: push acquisition and wall turn now use the native form, as `ledge.js` already did.
  - `player-contacts.test` expected the old 65535 wall-turn result for a +X normal; it now expects 0, and the derivation is in the test.
- **D2, push acquisition position.** `00469ed0` reads `00578d24` during the body callbacks: the position after floor snap, carry, sliding and the enemy push. The port used the proposed pre-floor position. `TriangleWorld.move` now returns `bodyStart`, which contact processing uses.
- **D3, push arithmetic rounding.** Progress (`00466dfe`–`00466e28`) and offsets (`00466e48`–`00466e91`) now round each subtraction, product and sum (`pushables.js`).
- **D4, override order.** `00464b90` applies push start/stop (`00464ed2`) before the boss-victory override (`00464ff9`); the port had them reversed.
- **D5, pass-through after damage from an animated object.**
  - Original: an applied contact or floor hit from an object whose `+0xf8` motion count is nonzero (animated map objects, `004564b0`) is recorded as `00565a2c` (`00469f2d`, `0045ffcc`). `0046a904` releases it after `NoHurtTime·4`. Meanwhile runtime bit 8 excludes it around the floor query (`0045f5f1`/`0045f62e`) and the body solver (`0046ad46`/`0046ae4d`).
  - Port: none of this was implemented, so Kao stayed on or against the object.
  - Fix: `player.damageOwner`, set from both paths, cleared at the window end and on reset, and excluded around the floor query and body solver.
- **D6, lethal-hit latch.** A lethal hit sets `00566998 = 999999` (`004637e6`, `0046361b`), so a dead hero can no longer be contacted. `damagePlayer` now does the same.
- **D7, recent-object damage test.**
  - Original: `004603e0` runs at `0046abc7`–`0046abec`, after floor, water and sliding and before the push and body stages, testing y+50 (`004c7190` = 50.0).
  - Port: it ran after the player update at y+64.
  - Fix: it now runs in the floor hook with the post-floor position and +50. Paths without that hook (rides, NoCollision) keep the previous post-update call.
- **D8, combat rotations.** `00466840` (native table, rounded products and sums), `00465970` (table × 20) and `00407b50` normalisation (squares summed z²+y²+x², `FDIVR 1.0`, component × reciprocal × reach + point) are now exact. The port used `Math.sin`/`Math.cos` and a division.
- **D9, glove angles.** The glove sector and flight angles use the D1 form.

Changed: `src/game/player-contacts.js`, `combat.js`, `pushables.js`, `player.js`, `pickups.js`, `collision.js`, `player-effects.js`, `src/main.js`. Checks: `push-hurt-attack-pass3`; the 151 affected suites plus the push, ledge, glove and effects suites pass, 914 tests in total.

**Checked consistent.**
- Acquisition gates, the angle window, the straddle test and direction snapping.
- Push commit and rollback, and the push sound.
- Pain override handling, damage gates and directions.
- Attack windows, melee targeting and glove targeting.
- The invulnerability window; there is no blinking, only the opacity ramp.

### PD069 outcome — particle classes not linked by address

Constructor, init and update addresses were tabulated for every class; draw is generic
(`00496e50`). Every class is reachable in shipped content. Five confirmed differences
were corrected:
- **F1, class 17 trail box.** `00480d30` rebuilds the renderer box at the current position ±256 on every update (`00481011`–`00481091`). The port kept the spawn box, so long lava and bomb arcs (100 of 101 lavasparks, all 27 bombs) were culled by a stale box, and the update gate of `00477610` diverged with its random-number draws.
- **F2, class 1 snow box.** `0047a390` extends the group box with each flake and its floor point and publishes it on every init (`0047a558`–`0047a56e`); the constructor restores the authored box after the initial inits (`0047a9f6`). The port used a fixed box in 7 snow scenes. Snow now keeps an accumulated box plus a published `renderBounds`, which visibility prefers.
- **F3, class 30 flash texture.** `00485a0f` selects explode2 when Flags is nonzero. The glove hit (Flags 1) drew explode1.
- **F4, class 21 fuses.** For Flags 1 (fuses) the constructor plays the handle before `engine/torch`, which is `engine/lont` (`004829b9`–`004829d6`), at 0/512. This applies to 18 fuses in bonus.08, level.08 and level.09. The registry ordering makes this high-confidence rather than proven.
- **F5, lavaspark landing cue.** The far range is 1204 (`00483123`, `0x44968000`), not 1200.
  - The same constant (`0041d702`) was misread as 1200 for PD039's Boss4 shield hum. Its near range is corrected to 1204, together with the `boss4-shield-hum` expectation.

**Minor corrections.**
- A class 7 star index above 3 selects star2 (`0047c2c9`).
- The class 30 growth factor multiplies by the double 0.005 (`004859fe`).

**Corrected docs.** `docs/native-particle-visibility.md` (class 17 row) and `docs/asset-formats.md` (flamer Param2/Param4).

**Not changed.**
- The class 23 re-emit gate compares Param4, but shipped values never re-emit.
- Class 19 rounds once, within the fixture tolerance.
- The class 9 degenerate-box fatal error has no shipped record.

Changed: `src/game/ballistic-hazards.js`, `weather.js`, `flame-hazards.js`, `object-explosion-particles.js`, `boss-shield.js`, `src/explosion-particle-visuals.js`, `src/particle-visibility.js`. Checks: `particle-classes-pass3`; the particle, weather, ballistic, flame, explosion, environment, ambient, glove and Boss4 suites pass (260).

### PD072, PD073, PD074 outcomes

**PD072 — Anvil impact sound position: resolved and corrected.**
- **Original.** `0041de70` passes `actor+0x178` (`0041df5c`) to `0049e620`, which copies the three floats once.
  - The anchor writers (`00408660` via `00401703`, `00408f20` via `00402522`) run only for boss types 3, 4, 6 and 7, and for the boss slot from `0041da80` (`0041dbf2`/`0041dbfa`). None runs for the type-5 anvil, whose states 8 and 0x40 use no anchor.
  - The loader only reads +0x178, and the actor array is zero-initialised.
  - So in a normal session the sound plays at the world origin. boss.01's arena is centred there (the anvil spawns about 103 units away), so the cue stays audible.
- **Port fix.** The cue now uses (0,0,0) with near 412/far 700.
- **Not reproduced.** If boss.03–05 ran earlier in the same process, slot 0 instead holds those bosses' last anchor. That cross-level stale value is not reproduced.

**PD073 — Hazard death reach: confirmed reachable; no further change.**
- **Method.** Scripted check of every scene at difficulty 2: Hermite patrol paths with floor snapping, chase regions, every moving-hazard track frame, every proxy motion frame and the live frames of the level.12 barrels.
- **Reach via patrol paths.** The enemy sphere (radius 32 at y+48) meets falling stalactites:
  - level.08 PINGWIN0 at 0.0;
  - level.06 SWINIA0 and PCHLA0 at 0.8–8.3;
  - level.16 and level.29 TASMAN1 at 0.2–25.6.
- **Reach via chases.** level.11 and level.16 rolling balls, static level.11 cubes, and the level.12 bouncing barrels.
- **Never reached.** Damaging floors stay about 48 units from the sphere centre.
- **Result.** The PD049 implementation is exercised by shipped content.

**PD074 — Camera owner boxes: proxies match; movers corrected.**
- **Original.** `004ad250` (from `004ad5c0` at load) caches each mover's obj+4 box for every track frame. The cache is the vertex AABB at the frame-endpoint pose (quarter 0), stored as floor(min)/ceil(max) integers. Per tick, `004aab00` → `004aa890` refreshes a mover's box only on quarter 0 with `cache[track][frame]`, and holds it through quarters 1–3.
- **Port before.** The port transformed the file box's corners with the interpolated matrix every tick.
- **Fix.** `TriangleWorld` now caches the native per-frame integer boxes and applies them on quarter 0 only, using `poseTick`. The same box feeds the camera clip (PD058), the sphere query and the floor-query prefilter.
- **Unchanged.** Proxy query bounds already matched. Pushables keep their recomputed box; `004acfd0` uses a vertex AABB rather than box corners, a minor difference that was not changed.

Changed: `src/game/bosses.js`, `src/game/collision.js`, `src/scene.js`. Checks: `moving-owner-boxes`; `event-sound-ranges` now expects the origin position. The collision, camera, dynamic-collision, level12 and checkpoint suites pass.

### PD061–PD076 build and validation

Build `index-VqKDi08k.js`, 1,226,197 bytes, SHA-256
`c8558b03ce08ef403f10eda6dfc7c2d2cc5a71b6f3f317850b4d9886753c8627`. It contains PD001–PD076.
No assets, tools, original installations, saves or recovered code changed.

- **Node.** All 1,117 tests in the 190 affected suites pass, with no remaining failures; the 14 pre-existing failures are resolved under PD076.
- **Chromium.** Seven focused cases pass on this build (`evidence/browser/PD076-browser-results-20261028-a.json`):
  - bonus-track rounding, retry music restart and the PD055 map cheat;
  - Return-only map entry, the P pause and the two-colour background;
  - the PD075 push measurement, with Kao held at 15.995 units (`PD075-push-in-play-20261028-b.json`).
- **Discarded run.** In one earlier full run the PD075 case passed with a stalled simulation: Kao never moved and the tick stopped at 61. Its assertion only required a distance above 12. That run is discarded; it did not reproduce in four reruns. The case now requires 15 < distance < 17.
- **Not run.** No full suite, campaign traversal, Wine capture or physical-device test.
- **Archive.** `evidence/browser/build-VqKDi08k/`, indexed by `evidence/browser/VqKDi08k-validation-index.json`.

### Area tracking after PD061–PD076

This supersedes the "Not examined" and "Unresolved" lists in the earlier area-tracking section.

**Now examined.**
- With corrections: save v4 (PD061), pushables (PD062), the countdown/results display (PD063), water states (PD064), hurt handling (PD065), attacks (PD066), options/controls (PD068), unlinked particle classes (PD069), the anvil anchor (PD072), camera owner boxes (PD074) and the 14 old tests (PD076).
- No difference: credits (PD067), boss cameras (PD070) and the rendering/texture/animation/effects re-audit (PD071).
- Reach established: hazard deaths (PD073).
- Measured in the port: the enemy push (PD075).

**Still unresolved or suspected.**
- A matched Wine trace of the enemy push (PD075).
- The fuse sound's registry ordering, which is high-confidence (PD069 F4).
- Restore Keys during the world-map pause, which depends on `0055ace8` there (PD068 O2).
- The blend-mode Z-bias and strict depth ties (PD071).
- Renderer entry 42's particle use (PD071).
- The 2D back-buffer blits, not compared pixel by pixel (PD071).
- Latent countdown edge cases with no shipped reach (PD063).
- Cross-scene stale wading height and anchor values, deliberately not reproduced (PD064, PD072).
- The background split and the push, not compared against native captures.

**Not examined.** No listed area remains unexamined. The correspondence inventory still
counts retained C functions without an address mention in the port. That figure measures
mentions, not missing behaviour, and no whole-game parity is claimed.

## PD077–PD085 — Fourth pass: remaining open items against native

**2026-10-28 — Proposals recorded before edits.** The user asked for the items still
open after PD076 to be checked against the original and implemented. Native evidence
comes from the listings, the renderer DLL, Unicorn runs of the unchanged executable
(through the host's `re-python`, which provides Unicorn 2.1.4; the PD075 note that
Unicorn was unavailable was wrong), and the isolated 32-bit Wine reference. The
cross-scene stale values (PD064 wading height, PD072 anchor, the PD063 countdown
carry-over) stay excluded under the rule against restoring stale state.

| Record | Item | Evidence so far | Proposed action |
| --- | --- | --- | --- |
| PD077 | Restore Keys from the map pause | `0055ace8` is written only by the scene reader `0045b770`. Back To Map (state 0xE) loads no scene, and the earlier native capture `frontend-submenus32-20261025-d` shows `level.01` still loaded on the map. With `menu.enable` 0, command 25 sets `005581b8`, and `0044bf22` → `0044bf3f` → `0044bf76` closes the map pause. From the main menu the menu scene (1) stays loaded and nothing closes. | Track the most recently loaded scene's `menu.enable` across map entry; close the map pause on Restore Keys when it is 0. Confirm in Wine. |
| PD078 | Fuse sound handle (PD069 F4) | `00492d00` loads `engine/lont` then `engine/torch` back to back with eviction flag 0 (`+0x6c`), so `0049d6c0` never evicts them; the free-all `0049e550` has no caller; slots are first-free (`0049d85a`). | No change expected; read the live registry in Wine. |
| PD079 | Countdown edge cases (PD063) | `00443080` decrements with an unsigned compare (`0044308d JC`), so a negative `vCountDown` wraps and keeps counting. `00578de4` is reset only by `00460600` (`004609ba`); attach does not reset it. | Unsigned countdown step; stop zeroing the ride timer on attach. |
| PD080 | Strict depth after pass 1 (PD071 S2) | `00448d60` and `004a0470` select ZFUNC 5 (GREATER, strict nearer) for sea, particles and the hero shadow. The port uses less-or-equal there. | Use strict `LessDepth` on those materials. |
| PD081 | Blend-mode Z-bias (PD071 S1) | `10005760` sets ZBIAS 0/2/1/2 by blend mode. Without the hardware cap (`10003190` → `10025d2c`=1) the renderer adds n·2⁻¹⁵ to the 16/w depth (pulls nearer). d7vk reports `D3DPRASTERCAPS_ZBIAS` and maps n to −n/65535 (pushes away). | Read `10025d2c` in Wine; decide from the measured path. |
| PD082 | Renderer entry 42 (PD071 S3) | Entry 42 (`10004940`) returns the selected adapter's vendor and device IDs. Four routines (`00487d20`, `00489c40`, `0048a850`, `0048caa0`) special-case only ATI Rage Pro (vendor 0x1002, devices 0x4742/0x4744/0x4749/0x4750). The port models both branches with vendor 0. | Read the reference IDs in Wine; no change expected. |
| PD083 | 2D back-buffer images (PD071 S4) | `004471e0` writes 8-bit images through a 256-entry palette converted to the surface format (lossless at 32 bpp). Callers: Titus splash `0044bbb0`, loading screen `00451ed0`, map `004ae130`, `004539d0`. The default reference renders at 2560×1440 and its captures are filtered. | Capture 1:1 native frames (`DXVK_CONFIG` `d7vk.resolution = unforced`, no file change) and compare pixel by pixel. |
| PD084 | Background split (PD053) against native | Not yet captured natively. `level.25` has `sky.type` 3, colours 233,253,253 / 28,125,228 and no fog. | Native and port frames at the level.25 start. |
| PD085 | Enemy push against native (PD075) | No existing native capture has Kao inside a live cylinder (closest about 77 units). A missed boss2 attack sets radius 130 (`0041c081`) with attack power 0, so the push occurs without a route. | Unicorn run of `0046a490` against the port, and a Wine boss.02 trace. |

### PD077–PD085 outcomes

Native runs used the documented copied 32-bit reference
(`tools/native/capture_pass4_32.py`; reports and frames in
`evidence/reference/pass4-native32-20261028-a` … `-d`). Run d completed every step.
Runs a–c stopped on dropped menu key presses or an over-strict check and were rerun.
For this tool only, `DXVK_CONFIG` added `d7vk.resolution = unforced`, so the 640×480
back buffer was presented 1:1; no prefix file changed. Every run restored the clone's
saves, `kao.ini`, `kao.set` and drive links byte for byte. One aborted start-up (run e)
left the clone's `e:`/`f:` links on the disc copy; they were restored by hand to the
recorded targets.

**PD077 — Restore Keys from the map pause: confirmed and implemented.**
- **Native, live (run d).** After Back To Map the loaded scene is still `level.01`, with `menu.enable` (`0055ace8`) 0 and map mode 2. Map pause > Options > Restore Keys closes the pause (menu flag 0, still on the map). From the main menu (`menu.enable` 1) the Options page stays open. From the level pause, play resumes.
- **Port.** `main.js` keeps `sceneMenuEnabled`, written on every scene load as `0045b770` does and kept through map entry. Restore Keys now also closes the map pause when it is 0, as `44bf76` does.
- **Checks.** `pass4-native` and the updated `frontend-save-options-pass3` regex. Chromium PD077 covers both the map case (closes) and the main-menu case (stays open).

**PD078 — Fuse sound: proven, no change.**
- **Native, live.** The registry holds handle 10 = `engine/lont` and handle 11 = `engine/torch`, both in use and non-evictable.
- **Why it is stable.** The free-all routine has no caller, and the engine sounds can never be evicted. So `torch − 1 = lont` holds for the whole session, as the port already plays.

**PD079 — Countdown: two corrections.**
- **Unsigned countdown step.** `stepCountdown` now uses the unsigned compare (`0044308d`): a negative `vCountDown` wraps and keeps counting, and the race text follows in 32-bit arithmetic. `vehicles.test` expected the old signed stop (−1 → 0); it now expects −5, with the listing reference.
- **Ride timer on attach.** Attaching a ride no longer zeroes the ride timer; only the player reset `00460600` clears it (`004609ba`, ESI = 0).
- **Not reproduced.** The cross-scene countdown carry-over remains excluded as stale state.

**PD080 — Strict depth after pass 1: implemented.** Particles use `LessDepth` through
`setNativeParticleRenderOrder`, as do the sea and the hero shadow. Pickup shadows are
unchanged. Differences arise only at exact depth ties.

**PD081 — Blend-mode Z-bias: measured; not reproduced.**
- **Native, live.** The renderer's no-hardware-ZBIAS flag (`rdx6f+0x25d2c`) is 0, so the reference takes the hardware path. d7vk maps ZBIAS n to a depth bias of −n/65535.
- **Effect.** The game's depth is 16/w with GREATER tests, so blended geometry (ZBIAS 2/1/2 for blend modes 1/2/3) is pushed about w²·n/1,048,560 units *away*. That is 0.5 units at w = 500 and 7.6 units at w = 2000 for n = 2. At distance, near-coplanar shadows, footprints and decals sink behind their surfaces.
- **Why not reproduced.** This is the opposite of ZBIAS's purpose and of the renderer's own software fallback (+n·2⁻¹⁵, pulling nearer). It is a rendering defect of the hardware path under reversed depth.
- **Result.** The port keeps no bias, the neutral choice between the two original paths.

**PD082 — Renderer entry 42: traced; no change.**
- **What it returns.** Entry 42 (`10004940`) returns the selected adapter's vendor and device IDs. Live, the reference reports 0x1002/0x73df (RX 6700 XT).
- **Where it matters.** Only ATI Rage Pro IDs (0x4742/0x4744/0x4749/0x4750) change the four snowboard and wake routines.
- **Port.** The port models both branches and passes vendor 0, which selects the same ordinary path as the reference.

**PD083 — Full-screen 2D images: confirmed difference, implemented.**
- **Original.** Every full-screen picture is resized by `004479d0` before `004471e0` copies it out: Titus/X-Ray/`scr0x` (`004538e0`), loading screens (`00451ed0`, followed by halving every even row) and the world map (`004ad790`).
  - Sampling is at `x·(srcW−1)/dstW` at PC24, so even the 640×480 Titus bitmap is resampled.
  - Weights are truncated to 1/1024, and each channel is `((row1·w)·wy1 + (row0·w)·wy0) >> 20`.
  - The map's selected region blends as `(unlocked·α + selected·(255−α))/255`, truncated (`004addf0`).
- **Port before.** The port scaled with canvas smoothing, showed the splash 1:1 and blended with `globalAlpha`.
- **Fix.** New `src/native-rescale.js` is used by `world-map.js`, `startup-ui.js` (loading) and the splash. The map's selection uses the integer blend.
- **Checks.**
  - `native-rescale` matches a Unicorn run of `004479d0` bit for bit on 24 random sizes and all six shipped images (`evidence/native/image-rescale-emulated.json`).
  - In the 1:1 native frames, the emulated output matches the map, the full-strength Titus splash and the level.01 loading screen at every compared pixel, after one display mapping.
  - Chromium PD083 finds 0 mismatched pixels for the splash, loading screen and map; the selected region matches the blend at α = 108.
- **Residual: display gamma ramp, not implemented.** The renderer's ramp at the default γ = 1 is `trunc((i/256)^(1/γ)·65535)` = 256i − 1 (`10001d80`). The wrapper turns this into i (145 values) or i − 1 (103 values); a truncating RAMDAC would give i − 1 throughout. This at-most-one-level, device-dependent display shift applies to the whole screen. The port shows i.

**PD084 — Background split: verified natively by emulation; frame capture not obtained.**
- **Emulation.** `004a3190` ran in Unicorn for every pitch and sky type (`evidence/native/background-split-emulated.json`). The port's row equals the original's in all 327,680 cases (`background-split-native`).
- **Frame capture.**
  - In run d, level.25 starts with the camera pitched down, so no background is visible.
  - A Look-mode capture (runs e–g) failed three times: the game exited during start-up, after d7vk's first device probe and before creating a device. The clone state was unchanged.
  - No frame comparison of the split exists.

**PD085 — Enemy push against native: confirmed.**
- **Unicorn.** `0046a490` matches the port bit for bit on 4,010 cases, including zero distance, the cap boundary, span ends and chained actors (`enemy-cylinder-push-native`).
- **Wine.** In boss.02, walking into boss2 during its state-4 approach (radius 130, set at `0040baab`) held Kao at 130.0000 ± 0.0001 for about 70 ticks, sliding 0.07–0.18 units a tick (`boss02-push-trace.json`).
- **Port.** The Chromium case follows the same route and holds Kao at 130.0000 ± 0.00002.

**Two stale tests found by the first full-suite run.** Pass 3 ran only the affected
suites. A full run now found two older failures, each contradicted by original evidence:
- **`floor-presentation-plane`.** It compares `TriangleWorld.move` with the preserved pre-PD033 module. It now excludes PD062's added `bodyStart` field.
- **`character-shadow-visuals`.** Its floor height (−34.97211075) was a host reproduction from before PD021. The original `00444b50` query on that face returns −34.97211456 (`evidence/native/pig-shadow-floor-query-20261028.json`), which is the port's value.

## PD086 — Boss2 starts chasing later than in the original (corrected)

The matched boss.02 traces show the boss reaching its approach at tick 758 in Wine and
tick 913 in the port. Both are entered the same way with Kao standing at the spawn.
- **Native.** The boss is already chasing (state 2) at the first native sample, tick 137, about 50 units from its first path point.
- **Port.** The boss patrols (state 1) from that point until about tick 200.
- **Ruled out.** The port's admission terms (`enemies.js:155`) hold from tick 34, and all three visibility rays are clear in the port's static world at every yaw.
- **Not yet checked.** The runtime proxy geometry and the original's initial boss dispatch.

This is outside the listed items and needs approval before investigation or change.

**2026-10-28 — Approved for investigation.** The user approved investigating PD086. The
native chase admission for boss2 and the port's gate are compared first; a correction is
recorded here before any product edit.

**Proposed correction (recorded before the edit).**
- **Admission matches.** The original admission (`0040b781`–`0040b931`) has the port's terms, and `00408000` with argument 1 passes only when all three rays are clear. Its centre distances are 3-D where the port's are 2-D, which makes no difference here.
- **The cause is the reset pass.** The port runs the one-off reset pass of the actor kernel (`initialize`, after `0040e5f0`) against Kao at the new spawn. Boss2 is admitted while still at its authored height, 77 units above the floor. The same update's chase probe (`nativeEnemyBlocked`, 45 units up) finds the floor 122 units down and returns 2, and the boss returns to patrol with cooldown 400, about 200 ticks.
- **The original never sees the spawn there.** Its scene loader `00451a30` first calls `00461220` (`00451ae2`), which writes 999999.0 to all three components of Kao's position. Only then does it call the scene start `00443340` (`00451c0c`), whose `0040e5f0` pass (`00443485`) runs the kernel before the player reset `00460600` (`00443494`).
- **Correction.** Run the port's reset pass with Kao at that loader position, in native coordinates, and leave every other player field unchanged. This uses the loader's own value, not stale state.

### PD086 outcome — boss2 chase start: corrected

- **Native, live (run i).** A short Wine run (`pass4-native32-20261028-i`, section `boss02`) sampled boss2 from scene load with no input. At the first sampled tick (3) the boss is already chasing (state 2) with cooldown 0 while Kao is still falling from the spawn. Two earlier attempts stopped: run h lost window focus while the desktop was in use, and runs e–g are described under PD084. Every run restored the clone.
- **Port before.** The reset pass admitted the chase against the new spawn, failed the elevated floor probe and returned the boss to patrol with cooldown 400. The boss patrolled until about tick 200 and reached its approach (state 4) at tick 913; at matching ticks it was 45–72 units from the original.
- **Fix (superseded below).** `NativeEnemies.initialize` ran the reset pass with Kao at the loader position (999999 in native coordinates). That removed the 400 cooldown but was not the original's mechanism; see the correction after the residual.
- **Result.** The port boss chases from its first update and reaches state 4 at tick 754 in Node and 757 in Chromium; the original's first state-4 sample is 758.
  - Against run i's per-tick opening, the state matches at every sample and the position is within 0.25 units at tick 3 and within 0.93 units up to tick 290.
  - Against run d (ticks 137–400) the position is within 0.6 units.
- **Residual, not changed.** That sub-unit difference grows slowly with time, so it lies in the chase-step arithmetic rather than its start. It is not investigated here.
- **2026-10-28 — Residual approved for investigation.** The user asked for the sub-unit chase drift to be investigated; findings and any correction are recorded below before product edits.

**Correction to the PD086 mechanism (recorded before the edit).** The drift showed that the PD086 fix had the right effect for the wrong reason.
- **Native evidence (run i).** At tick 3 boss2's path-blocked timer (`+0x220`) is still 2. The patrol `004099c0` always decrements it, so no patrol ran. The position (7594.7354, −251.5802) and yaw 5131 are exactly five chase steps from the first path point at yaw −132°.
- **Patrol confirmed.** A Unicorn run of `004099c0` from boss2's reset state reproduces the port's patrol exactly (−134°, fraction 0.0075, timer 1), so the patrol itself is not the difference.
- **What actually happens.** The persisting reset pass therefore admitted the chase. It saw Kao at the spawn, not the parked position, and took the first chase step inside the pass.
- **The step the port lacks.** It works in the original because `0040e5f0` first calls `00408570` (`0040e9dd`). That routine samples each actor's path (`004a3ca0`/`004a3ab0`) and, for gravity-bound non-flying enemies, runs the kernel's own floor query (probe 16 units up, `004013fc`) and sets the height. So the boss is already on the floor when the chase probe runs.
- **Correction.** Remove the parked player. Apply `00408570`'s floor snap at the start of `initialize`, then run the pass against the real player.
- **Predicted fit.** In Node this reproduces every native sample from tick 3 to 290 with zero position and yaw error, apart from at most one irregular sample.

**Correction outcome — the drift was the reset pass.**
- **Fix.** `NativeEnemies.initialize` first grounds every gravity-bound, non-flying enemy with the kernel's floor query, as `00408570` does. It then runs the reset pass against the real player. The parked-player view is removed.
- **Result in Node.** Boss2 is now admitted inside the reset pass and takes its first chase step there: state 2, cooldown 0, path timer 2, as at the original's first sample. Its track matches the original to 0.001 units and the same yaw:
  - run i: 70 of 72 samples, ticks 3–290;
  - run d: 150 of 157 samples, ticks 137–750.
- **The remaining samples are read skew.** Each is off by exactly one or two whole steps (0.25/0.5/1.0) and matches the neighbouring update. They are the samples where the native tick counter and position were read up to two ticks apart, not a behaviour difference.
- **Result in Chromium.** The in-browser boss track equals this model on all 73 sampled ticks; the page's scene tick runs one ahead of the enemy tick. Kao's own fall timing has no effect on the boss track (0.0000 difference when swapped).
- **Checks.** `boss2-reset-pass` now has three exact-match tests. Both the original pre-PD086 behaviour and the parked-player version fail all three. The full suite (1,574) passes. All ten Chromium cases pass on `index-DLTvJT6x.js` (`evidence/browser/PD086-browser-results-20261028-b.json`, tag `20261028-p86b`).
- **Scope.** The grounding applies to every scene's reset pass, as in the original. Previously the port ran that pass with enemies at their authored path heights.
- **Checks.** `boss2-reset-pass` (three tests; they fail without the fix). The full suite (1,574) passes; all ten Chromium cases pass on `index-CvYhzGir.js` (`evidence/browser/PD086-browser-results-20261028-a.json`, tag `20261028-p86a`).

### PD077–PD085 build and validation

Build `index-CxQVqZPW.js`, 1,227,611 bytes, SHA-256
`aa27d95cf6797db73fd1ef751b54828035df41a3fa97fede6c24606929ce8451`. It contains PD001–PD085.
No assets, original installations, saves or recovered code changed.

- **Node.** The full suite, 1,571 tests in 269 files, passes with no failures.
- **Chromium.** All ten focused cases pass (`evidence/browser/PD085-browser-results-20261028-a.json`, evidence tag `20261028-p4a`): the seven earlier cases and PD077, PD083 and PD085.
- **Wine.** Covered under PD077–PD085 above.
- **Not run.** No campaign traversal or physical-device test.
- **Archive.** `evidence/browser/build-CxQVqZPW/` (563 files, hash-verified), indexed by `evidence/browser/CxQVqZPW-validation-index.json`. All 2,945 runtime assets are identical to the PD035 build.

### PD086 build

Build `index-CvYhzGir.js`, 1,227,711 bytes, SHA-256
`51b4a78770ee8bf07d7e0f17602ff2508a9a14dbecbb8b800be6180f7c642bd6`, had the first, superseded
PD086 fix (archived in `evidence/browser/build-CvYhzGir/`).

Build `index-DLTvJT6x.js`, 1,227,745 bytes, SHA-256
`caa6babb781fa6a6eaf17ccf5901ae4dd6de63ad0aafe3ac399c85c0452fce03`, has the corrected PD086
(reset-pass grounding). Only `src/game/enemies.js` changed in the product. Archived in
`evidence/browser/build-DLTvJT6x/`, indexed by `evidence/browser/DLTvJT6x-validation-index.json`.

### Area tracking after PD077–PD085

Supersedes the "Still unresolved or suspected" list after PD061–PD076.

**Resolved in this pass.** Restore Keys on the map (PD077), the fuse handle (PD078),
the countdown edge cases (PD079), strict depth (PD080), entry 42 (PD082), the 2D images
(PD083), the split rule (PD084, by emulation) and the push (PD085, emulation and Wine).

**Still unresolved or deliberately not reproduced.**
- The Z-bias of the hardware path (PD081): a rendering defect, not reproduced.
- The display gamma ramp's ±1 quantisation (PD083 residual): device-dependent, not reproduced.
- No native frame of the background split (PD084): the reference stopped starting.
- The boss2 chase start (PD086): corrected; the boss2 opening now matches the original track exactly.
- Cross-scene stale wading height, anchor and countdown: deliberately not reproduced.
- Wine window captures lag the game by about a frame; memory readings, not pictures, are the evidence for menu state in these runs.

No whole-game parity is claimed.

## PD087–PD091 — Android Chrome performance

**2026-10-28 — Proposals recorded before edits.** The user reported very poor performance
in Chromium on Android and approved implementing all five proposals below. Measurements
come from Chrome 153 in the Android Emulator (`Medium_Phone_API_36.1`, x86_64 on KVM, host
GPU) on build `index-BZk-Kuht.js`, through `.local/android-perf/probe.mjs`. The evidence is in
`evidence/browser/android-perf-20261028/`.

**Limits of the evidence.** The emulator's CPU and GPU are desktop-class. Phone CPU cost is
approximated with CDP CPU throttling. Phone GPU fill rate is not reproduced, and no physical
device was tested.

- **Unthrottled.** level.01 holds 60 fps at 1080×2190, with the game's `frame()` taking about 10 ms (median).
- **2× throttling.** 20–27 fps; 125 ticks/s are still maintained.
- **3×, 4× and 6× throttling.** The game pauses itself ("Paused after a rendering interruption") again within 1.5 s of each resume. After a resume, frame intervals grow 133 → 233 → 433 → 633 ms until one exceeds the 0.5 s gap.

| Record | Item | Evidence | Proposed action |
| --- | --- | --- | --- |
| PD087 | Catch-up spiral | `src/platform/clock.js` runs every owed 8 ms tick with no maximum. When a tick costs more than 8 ms of CPU, the owed work grows each frame until the 0.5 s interruption guard pauses the game. Native `0044aad0` also runs every elapsed tick (`0044b2b1`–`0044b415`; `125.0 / 0x4d2d50` with `0x4d2d50` = 125 is a minimum of one tick per render, not a maximum), so the original would slow to a slideshow on such a machine. | Browser adaptation: cap ordinary catch-up at 10 ticks (80 ms) per rendered frame and discard the excess owed time. An overloaded device then runs slower than real time instead of pausing repeatedly. Tick order and per-tick arithmetic are unchanged; the 0.5 s guard still pauses on real interruptions. Record it in `docs/intentional-differences.md`. |
| PD088 | Per-tick proxy-collider refresh | Source-mapped profile: `TriangleWorld.updateDynamicPart` takes 15.6 % of main-thread time, all of it from the per-tick `updateCollisionWorld`. Every call allocates new polygon arrays, `Vector3`s, index slices and corner arrays for each triangle of each changed proxy. | Reuse the per-item corner and polygon storage. The values written stay the same; the triangle corners are already mutated in place, and all readers use polygons within the tick. |
| PD089 | Program lookup on every draw | A diagnostic build trapped about 225 `material.needsUpdate` bumps per frame. 142 come from three.js's two-pass path for transparent double-sided materials, run on the 72 model-draw control meshes. These meshes draw nothing (draw range 0) because their views draw instead. The other 79 are `model-draw.js:69` view recompiles, triggered because those bumps change the control material's version. Each bump forces `getProgram`/`getParameters` (about 9 % of main-thread time). | While a control mesh's draw is suppressed, set `forceSinglePass` on its material for that one zero-length draw only, restoring it in `onAfterRender`. Rendered output is unchanged; the needless version bumps and view recompiles stop. |
| PD090 | Auto resolution on touch devices | Auto renders at CSS size × devicePixelRatio: 1080×2190 (2.37 Mpx) with MSAA on the emulated phone. The emulator's host GPU cannot show the phone fill-rate cost. | Browser adaptation: on detected touch devices, Auto limits the effective pixel ratio to a 1280×720 (921,600-pixel) budget, never below ratio 1. Explicit resolution presets and render scale are unaffected. Record it in `docs/intentional-differences.md`. |
| PD091 | WebGL context loss | The emulator's GPU process crashed three times; each crash loses the WebGL context. The port pauses and asks for a page reload. While the context is lost, `resize()` reads a null `MAX_RENDERBUFFER_SIZE` and sizes the buffer to 1×1. | Skip resizing while the context is lost. On `webglcontextrestored` (three.js re-creates its GPU state), resize and tell the player rendering is restored and to continue. |

### PD087–PD091 outcomes

All five are implemented. Measurements are from the Android emulator described above (Chrome 153, CDP CPU throttling). Full tables are in
`evidence/browser/android-perf-20261028/README.md`.

- **PD087 — catch-up cap: implemented as a browser adaptation.**
  - `SimulationClock` takes `maxStepsPerFrame`; `main.js` passes 10. When the cap is reached, whole owed steps are discarded and the fraction is kept.
  - The class default stays unbounded, so the render-schedule replay tests keep the original's catch-up.
  - Before: at 4× throttling, frames grew 133 → 233 → 433 → 633 ms after every resume until the 0.5 s guard paused the game. After: no spiral.
  - The browser platform case for a real 650 ms stall still pauses without catching up.
  - Test: `platform` "PD087: a per-frame step cap …".
- **PD088 — proxy collider refresh: implemented in two parts.**
  - **Storage reuse.** Item corner and polygon storage is reused instead of re-allocated.
  - **Diagnosis.** level.01 has 109 animated proxy colliders, 5,674 triangles, rebuilt every tick. Their positions repeat between ticks only about 10 % of the time.
  - **Deferred rebuild.** `nearby()` reads a bucket's triangles only when the bucket's owner box overlaps the query, and that box comes from the part's owner bounds. Each update now captures the part's values, copying its positions because the producer mutates them in place, and sets the box. `bucket.items` rebuilds the triangles from that capture on first read, writing exactly the values an immediate rebuild would. Parts without owner bounds still rebuild at once.
  - **Observable difference.** An item reference held across an update now reflects the new pose only after `bucket.items` is read. No game code holds items across ticks: contacts are consumed within the tick, and support and ledge state keep owner and face ids. `proxy-floor-query` "reused TriangleWorld items…" held stale `items` copies, so it now reads through `bucket.items`, keeping its intent.
  - **Tests.** `dynamic-part-reuse` (reused equals fresh across pose and topology changes; capture semantics; queries trigger the rebuild).
- **PD089 — per-draw program lookups: implemented.**
  - While a model-draw control mesh's own range is suppressed, its `onBeforeRender` sets `forceSinglePass` for that zero-length draw, and `onAfterRender` restores it. Detach removes both hooks.
  - Output is unchanged because those draws contain no triangles. The control and view material versions now stay constant across frames.
  - The share of `setProgram` (including `getProgram`) in the profile fell from 12.7 % to 3.4 %, and garbage collection from 7.7 % to 1.9 %.
  - Test: `model-draw` "PD089: …", which reproduces Three r186's `renderObject` branch.
- **PD090 — touch-device Auto budget: implemented as a browser adaptation.**
  - `renderDimensions` takes `{autoPixels}`; `main.js` passes `TOUCH_AUTO_PIXELS` (921,600) when `isTouchDevice()`. The emulated phone renders at 674×1367 instead of 1079×2189.
  - In Auto mode `aspect` is now the stage's exact aspect. Without that, pixel rounding at a fractional ratio left a one-CSS-pixel letterbox, which the touch landscape case caught.
  - The options panel names the budget when it applies.
  - GPU benefit on a phone is not measured here.
  - Test: `platform` "PD090: …".
- **PD091 — context restore: implemented.**
  - `resize()` returns early while the context is lost.
  - `webglcontextrestored` resizes and shows "Graphics restored. Continue when ready."; resuming clears that message.
  - On the emulator, a `WEBGL_lose_context` loss paused the game and kept its 674×1367 size. After restore and Continue, the scene rendered fully lit and textured, with 63 of 64 sampled pixels lit, and ticks advanced (`pd091-after-restore.png`).

**Measured result (emulator).**

| Throttling | Before (`index-BZk-Kuht.js`) | After |
| --- | --- | --- |
| 1× | 9.6 ms per frame | 5.6 ms per frame |
| 2× | 27 / 20 fps (idle / running) | 59 / 54 fps |
| 4× | Repeated auto-pause | 10–17 fps idle and 9–13 fps running, at 95–126 ticks/s |
| 6× | Repeated auto-pause | About 8 fps at 0.6× game speed |

The 2× and 6× "after" figures are from `index-CdTKjQdz.js`, which has the same performance code. The 4× range covers four runs on `index-CdTKjQdz.js` and `index-Dj0k12ET.js` while the host was under load. In the profiler, simulation fell from 44 % to 22 % of main-thread time, and the thread is now idle 44 % of the time.

**Remaining costs, not changed.** Three.js rendering takes 12 %, the scene-events update 8 %, and the per-tick `poseNativeProxyWorld` and animation posing about 9 %. A physical phone has not been tested, so its real CPU and GPU speed relative to these throttled runs is unknown.

### PD087–PD091 build and validation

Build `index-Dj0k12ET.js`, 1,231,976 bytes, SHA-256
`3b2215cdd55955833ac620e7e403f80f55928e3c922f7a9a15017e96e373b843`, CSS `index-BpsmLqn8.css`.
It contains PD001–PD091 and the touch controls. No assets, original installations, saves or recovered code changed.

- **Node.** 1,582 tests pass with no failures.
- **Chromium, PD077–PD086 cases** (`PD091-browser-results-20261028-a.json`, tag `20261028-pd091b`). All ten pass.
  - In the first run (tag `20261028-pd091`) PD085 failed. Its single sample at 130.236 units was the last approach position before contact; every contact sample was held at 130.000.
  - The case classified anything under 130.5 as "in contact". It now checks the span from the first to the last on-cylinder sample.
- **Chromium, touch cases.** All three pass (tag `20261028-pd091-dbg`).
  - The first run (`touch-controls-results-20261028-pd091.json`) failed on the one-pixel letterbox fixed above.
- **Chromium, `tests/browser/platform.spec.js`.** In the first run four of five passed (`PD091-platform-results-20261028-a.json`; evidence `platform-20261028-pd091/`).
  - **Stale case found, now updated.** "phone portrait…" still used the removed `[data-action=forward]` button. It now checks the Jump button and the stick, including touch cancel.
  - **Stale case found, then updated (2026-10-28, at the user's request).** "world-map audio…" still expected the map-menu pause to suspend the AudioContext. That has been untrue since the 2026-10-25 native pause-audio work (`docs/native-pause-audio32.md`): only gameplay pause `44bdd0` stops buffers and music, and the map-backed menu keeps running.
    - **Change.** The manual-pause half now asserts what the port does: the context stays `running`, and the idle audio clock follows wall time without catching up. The stall half is unchanged.
    - **Result.** It passes on `index-Dj0k12ET.js` (`PD091-platform-results-20261028-b.json`, run from a scratch working directory). During the 700 ms map pause the audio clock advanced 704 ms over 708.8 ms of wall time. The 650 ms stall held it at 360 ms and paused, which also covers PD087.
    - **Evidence.** `platform-20261028-pd091/world-map-audio-stall-20261028-pd091b.json`. The historical `world-map-audio-stall.json` is untouched.
    - All five platform cases now pass on this build.
- **Evidence incident, restored.** The first platform run in this pass wrote its fixed-name outputs over four historical files: `menu-1280x960.png`, `level01-paused.png`, `output-formats.json` and `paused-hero-load.json`. The run was stopped before it reached `world-map-audio-stall.json`.
  - All four were restored from `evidence/browser/build-DSZTXMt6/` with their original timestamps, and match that index's recorded SHA-256 values.
  - The rerun wrote into a scratch working directory; its outputs are in `evidence/browser/platform-20261028-pd091/`. `portrait-390x844.png` now carries the run tag.
- **Archive.** `evidence/browser/build-Dj0k12ET/` (718 files after the PD084 follow-up, hash-verified), indexed by `evidence/browser/Dj0k12ET-validation-index.json`.
  - All 2,944 non-code runtime assets are identical to the PD035 build.
  - `dist/index.html` and the CSS (`index-BpsmLqn8.css`) differ because of the touch-control markup and styles added before this pass.
- **Not run.** Physical Android device, campaign traversal, Wine reference.

## PD084 follow-up — native background-split frames obtained (2026-10-28)

**Request.** The user asked for the PD084 native frame capture to be retried, now that the Wine reference starts again (run i). This supersedes the PD084 "frame capture not obtained" result above and the matching line under "Area tracking after PD077–PD085". No product code changed.

**Native run j** (`evidence/reference/pass4-native32-20261028-j`, `tools/native/capture_pass4_32.py --section split`).
- **Route.** New Game (Normal) → Back To Map → AllLevels cheat → level.25 (sky.type 3, no fog). Look was held and the view turned through 16 yaws at pitch 0, then pitched to −2048, +2048, +8192 and −8192.
- **Capture.** 20 frames at 640×480×32, presented 1:1 (`d7vk.resolution = unforced`), each with the camera position and angles read from memory. The camera stayed at (−5172.3, 46.1, −9587.2).
- **Safety.** It completed with no cleanup errors. The clone's `current.sav`, `kao.ini` and `kao.set` and its drive links were restored, and all protected original files are unchanged. `look-yaw-00` is still inside the level-entry mask and is excluded.

**Port frames.**
- **Setup.** `.local/pd084-browser/split.spec.js` followed the same route in Chromium (SwiftShader) with the 640×480 render preset and Look held. A diagnostic build (`index-vaypFuF4.js`, not shipped) exposed `player` and `followCamera`; the source edit was reverted right after the build.
- **Camera match.** For each native frame the player yaw was set from the port's own relation (`currentAngle − playerYaw − 32768`) and the look pitch was set directly, then the test waited until the port's camera angles equalled the native ones. All 19 frames matched angles and position exactly.
- **Read-back.** The WebGL buffer was read back before presentation, so the HUD canvas is absent.
- **Runs.** Run b gives the frames. Run c repeats them and adds five frames with the sky dome hidden. A first attempt (tag a) derived the yaw incorrectly; it was discarded and deleted.

**Comparison** (`tools/native/compare_pd084_split.py`; `evidence/browser/PD084-comparison-20261028-b/`). Tolerance is ±2 per channel; HUD corners are masked.
- **Colour 1 (233,253,253).** In all 17 frames where it is visible, the native and port regions overlap at IoU 0.959–0.982 (run c: 0.959–0.983). The mean RGB difference over a whole frame is 4.6–7.1 levels; the residue is cloud scroll and filtering.
- **It is the clear.** With the port's dome hidden, 98–100 % of the native colour-1 pixels fall in the port's clear-colour-1 region, above the pitch row. The port's split row is at y=240 for pitch 0 and y=300 for pitch 2048. The visible colour 1 is therefore the background clear, not the dome texture.
- **Colour 2 (28,125,228) is never visible.** It does not appear in any native or port frame: in level.25 the sea and terrain cover the whole region below the split at every captured view, including the steep downward views. The lower half of the rule therefore rests on the `004a3190` emulation (327,680 cases), as before.

**Result.** PD053 and PD084 are confirmed against native frames for the part of the split that level.25 shows: the area, extent and colour of colour 1 above the pitch row. No change is needed.

## PD092–PD095 — Per-tick CPU cost on constrained devices

**2026-10-29 — Proposals recorded before edits.** The user asked for further performance work on CPU-constrained devices.

**Why per-tick work.** On a slow device each rendered frame runs several 8 ms ticks: about 10 per frame at 10 fps, against about 2 at 60 fps. Per-tick work therefore dominates there.

**Baseline.** On `index-CdTKjQdz.js` (the sampling profile `sm3-default`, level.01 in the Android emulator), the simulation ticks take 2.72 s of a 12.35 s profile:
- the `scene-events` update, 1.03 s: display posing of the 109 proxy actors 0.48 s, the query-bounds refresh 0.28 s, the object-state apply 0.22 s;
- `updateCollisionWorld`, 0.98 s: collider world posing 0.39 s, the full-scene matrix refresh 0.27 s.

Every proposal must leave simulation and rendering results unchanged, value for value.

| Record | Item | Evidence | Proposed action |
| --- | --- | --- | --- |
| PD092 | Collider world pose every tick | `NativeProxyCollision.update` runs `poseNativeProxyWorld` (`4136d0`/`413360` arithmetic) for every changed proxy on every tick. Since PD088 the resulting triangles are only read when a query overlaps the owner box, and for canonical poses that box comes from the cached query bounds, not the vertices. | When the pose is canonical and query bounds exist, run the pose's validity checks at update time (so a failure still happens there) and capture the pose inputs (selection, motions, owner matrix). The bucket computes the vertices on first read, into its own buffer, with the same function. Other callers (explosion particles) keep the immediate path. |
| PD093 | Display pose every tick | `scene-events.render` calls `ModelAnimation.poseFrames` for every proxy actor on every tick. The quarter-tick weight changes each tick, so the existing pair cache rarely helps. Only the last pose before a draw is shown. In-tick readers are the collider's non-canonical path and explosion particles, both through `animation.vertices`; render-time readers (lighting, dynamic lights, shadows, object explosions, three.js upload) all run inside `scene.render`. | `poseFrames` records the pose and bumps the geometry version immediately, so change detection is unchanged. The vertices are computed when `vertices` is read, or for all pending animations at the start of `scene.render`. `apply`, `blend` and `set` discard a pending pose they overwrite. The collider receives a deferred vertex source and reads it only on its non-canonical path. |
| PD094 | Query-bounds copies | `NativeProxyQueryBounds.set` deep-copies changed bounds with `structuredClone` on every change, and `refresh` builds a new union object each tick. | Copy the six numbers directly and reuse the union. Capture and restore keep `structuredClone`. |
| PD095 | Object-state mesh lists | `NativeObjectStates.apply` runs every tick and, for each record, filters the scene's name list twice (`getMeshes`, `onApply`). | Cache each record's filtered list, rebuilding it when the scene's list for that name is replaced or changes length. |

Not proposed: limiting the per-tick full-scene `updateMatrixWorld(true)` to the proxy meshes (2.2 %). In-tick readers of other meshes' world matrices depend on it.

**2026-10-29 — PD096 proposed after the PD092–PD095 measurement (before its edit).** With PD092–PD095 in place, that full-scene refresh is the largest remaining per-tick item: 0.28 s of 1.67 s of tick work in `sm4-default`. An audit of every `matrixWorld` reader shows the earlier concern does not hold:
- **In-tick readers.** Only proxy actor meshes are read: `updateCollisionWorld`, `proxy-sound` frame bounds and explosion particles. The last two refresh their own matrix first. Every proxy actor has a collider entry (`scene.js` sets both together).
- **Render-time readers.** `dynamic-lights`, `proxy-display`, `model-lighting`, `model-draw`, `object-explosion` and character shadows refresh their mesh first. three.js's own render-time `updateMatrixWorld()` cascades from the auto-updating scene root through every descendant.
- **Bounds.** `Box3.setFromObject(mesh, true)` refreshes each object from its parent.
- **Camera.** The camera is not in the scene graph; its in-tick users refresh it themselves.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD096 | Per-tick full-scene matrix refresh | Replace `this.scene.updateMatrixWorld(true)` in `updateCollisionWorld` with `updateWorldMatrix(true, false)` on each proxy collider actor's mesh. Those meshes' world matrices are computed by the same products. |


### PD092–PD096 outcomes

All five are implemented. No original behaviour changed; each is a change in when or how a value is computed, not in the value.

- **PD092 — deferred collider pose.**
  - **Mechanism.** `NativeProxyCollision.update(…, {defer:true})` validates the pose with `nativeProxyWorldPoseValid` (the same null result and RangeError as `poseNativeProxyWorld`) and captures its inputs. The collision bucket poses into its own buffer on first read.
  - **Exact reads.** `part.positions` and `part.bounds` are getters that resolve the pose, so every other reader sees exact values.
  - **Unchanged paths.** Explosion particles keep the immediate path. The display vertices are passed as a function and read only on the non-canonical path.
  - **Error timing.** A malformed pose now throws before any vertex is written instead of part-way through. Shipped data never throws here.
  - **Test.** `proxy-world-pose` "PD092: …" compares all 21 original pose cases (606 vertices): positions, bounds and every bucket triangle equal the immediate path.
- **PD093 — deferred display pose.**
  - **Mechanism.** `ModelAnimation.poseFrames` records the pose and bumps the position-attribute version at once. `vertices` became a getter that computes it. `flushPendingPoses()` runs after each frame's tick batch and at the start of `scene.render`, before every render-time reader.
  - **Overwrites.** `apply` and `blend` discard a pose they overwrite; `set` keeps it, as before.
  - **Test.** `animation-deferred-pose`: vertices, geometry and version count equal the immediate pose.
- **PD094 — query-bounds copies.** Plain bounds are copied directly; other shapes still use `structuredClone`. The union object is reused. Test: `tick-cost-caches` "PD094" (copies are independent).
- **PD095 — cached object-state meshes.** `scene.stateMeshes` caches each record's filtered meshes. Test: `tick-cost-caches` "PD095" (rebuilt on list replacement or growth).
- **PD096 — per-tick matrix refresh.** Only proxy actor meshes are refreshed per tick. A follow-up check found that every mesh with `matrixAutoUpdate = false` sets `matrixWorldNeedsUpdate` itself whenever it changes its matrix (player idle props, player hurt shell, reflections, billboards, electric hurt), so three.js's render cascade is unaffected.

**Browser equivalence.** Idle level.01 traces, sampled by tick, were compared between `index-Dj0k12ET.js` and the new builds.
- The player position and yaw, all actors, the camera and the vehicle are identical at every common tick (198–307 ticks per pair).
- Only the clock-seeded random idle animation and the draw-call count differ, exactly as they do between two runs of the previous build.
- Details: `evidence/browser/perf-tick-20261029/`.

**Measured result** (Android emulator, Chrome 153, CPU throttling, interleaved against `Dj0k12ET`):

| Throttle | Before | After |
| --- | --- | --- |
| 1× | 5.9 ms per frame | 4.5–4.9 ms per frame |
| 4× | 12–16 fps standing, 11–14 running | 30–34 fps standing, 23–27 running, at full 125 ticks/s |
| 6× | 7.6–8.5 fps at 0.62–0.70× game speed | 14–15 fps at 0.99× standing; 11–12 fps at 0.87–0.92× running |

The figures are from `evidence/browser/perf-tick-20261029/README.md`. No physical phone has been tested.

**Remaining costs.** In the `sm4` profile, per-frame rendering (`scene.render`) is now the largest item at 24 %: three.js 1.4 s, `model-draw` view synchronisation 0.47 s, proxy display posing 0.31 s and model lighting 0.21 s. They are not changed in this pass.

### PD092–PD096 build and validation

Build `index-CTFn3oTV.js`, 1,234,774 bytes, SHA-256
`0088fa158b4621deec3171aa79d3de69e34b8c4070169cc684be1cc829655024`, CSS `index-BpsmLqn8.css`.

- **Node.** 1,587 tests pass.
- **Chromium.** The ten PD077–PD086 cases, the three touch cases and all five platform cases pass on both builds. The platform cases were run from a scratch working directory.
  - `index-DQChRtAp.js` (PD092–PD095): `PD095-browser-results-20261029-a.json`, `touch-controls-results-20261029-pd095.json`, `PD095-platform-results-20261029-a.json`.
  - `index-CTFn3oTV.js` (final): `PD096-browser-results-20261029-a.json`, `touch-controls-results-20261029-pd096.json`, `PD096-platform-results-20261029-a.json`; platform evidence is in `platform-20261029-pd096/`.
- **Archive.** `evidence/browser/build-CTFn3oTV/` (616 files, hash-verified; all 2,944 non-code runtime assets identical to the PD035 build), indexed by `evidence/browser/CTFn3oTV-validation-index.json`.
- **Not run.** Physical device, campaign, Wine reference.

## PD097 — Camera-relative ("Dreamcast-style") controls by default, with tank controls as an option

**2026-10-29 — Proposal recorded before edits.**

**Request.** The user recalled a launch setting that replaces tank controls with Dreamcast-style controls. They asked for it to be found and made the port's default for keyboard, touch and controller, marked as an intentional improvement towards modern controls. They also asked for a browser setting that restores the original tank controls.

**The setting.** `kao.exe` reads `CameraRelativeControll` from `kao.ini` (`0044d90d`, `atoi`) into `0055a0d8`. Its default is 0, and the supplied INI does not set it, so the PC release ships with tank controls. When it is nonzero:

- **Player tick `46a7b0`.**
  - At the start of every tick it copies the flag to `5669e4`, unless ice inertia `565a6c` is latched or the movement mode `5661c0` is 1 or 2 (ice/snowboard or ride).
  - It calls the adapter `46ba60` on every tick, with the last sampled input bits.
  - On the four-tick input sample, after `45d6f0`, the adapter's result replaces the bits used by the direction latches, the state graph `464b90` and the displacement routine `465740`.
  - `578d5c` counts consecutive samples without direction (`0x66`) or jump (`0x800`) bits.
- **Adapter `46ba60`.**
  - **Inputs.** It forms x from TRNR/TRNL (±1000) or the joystick X axis (`55a7c8`), and y from FORW/BACK (±1000) or the negated joystick Y axis (`55a7cc`). InvertY (`578d64`) negates y.
  - **Bypass.** It returns the bits unchanged, with magnitude 0, while Look (action 6) is held or when x and y are both 0.
  - **Strong sideways.** `578d60` is set when |x| > 333.
  - **Ledge hang and push** (`EdgeHangAni`, `PushAni`). Kao's yaw is not changed. A heading within 0x2000 of his yaw gives FORW. From 0x2000 to 0x6000 all direction bits are cleared. Beyond 0x6000 the result is BACK.
  - **All speeds zero.** In any other animation where forward, backward and turn speed are all zero, the bits pass unchanged with magnitude 0.
  - **Steering.** Otherwise the heading is `0x8000 − trunc(atan2(−x, y)·65536/2π) − cameraYaw`. Each call moves Kao's yaw by `trunc(yaw + int16(heading − yaw)·0.1f)`, or sets it exactly when the difference is 0. The bits become FORW only, and the FORW latch is set while BACK, TRNL and TRNR are cleared.
  - **Magnitude.** `578e0c` is `min(1, sqrt(x² + 0.001·y²))`. With x and y in ±1000 this is 1.0 for practically every input. That is an original quirk and is reproduced: an analog stick steers the direction but does not scale speed.
- **Displacement `465740`.** It sets turn and strafe to 0 and forward to `forwardScalar · 578e0c`.
- **Camera `426eb0`.** The ordinary follow search uses the desired (behind-Kao) yaw only when `578d5c > 20`, the mode is off, camera follow is off, or `578d60` is set. Otherwise the camera keeps its smoothed yaw.
- **Script verbs.** `vCameraInvertY` and `vCameraInvertInvertY` act only in this mode. `vCameraFollow` already stores follow without compensation in both modes.
- **Resets.** `460600` clears `578d5c`, `578e0c`, `5669e4` and InvertY; `vCameraOriginPos` (`429f50`) clears `578d5c`.
- **Joystick setup.** The original configures the joystick axes with range ±1000 and a 50 % dead zone (`0044e770`). Any axis beyond ±2 also counts as the digital action (`004a5600`).

| Record | Item | Proposed action |
| --- | --- | --- |
| PD097 | Camera-relative control mode | Implement `46ba60`, the camera-relative branch of `465740`, the `578d5c`/`578d60` camera follow gate and InvertInvertY exactly, verified against a Unicorn run of the original `46ba60`. Enable the mode by default in the browser, as if `CameraRelativeControll=1`. Feed the original axes: keyboard and D-pad as ±1000 bits; a controller's left stick and the touch stick as ±1000 axes, after the port's dead zone (DirectInput-style per-axis scaling). Add a browser setting **Movement: Camera-relative (default) / Tank (original PC)**. Record the mode in `docs/intentional-differences.md` as a requested improvement. The one per-tick latch difference (ledge/push class changes within a four-tick sample) is to be documented if it is not reproduced. |


### PD097 outcome — camera-relative controls: implemented as the default, with the tank option

**Code.**
- **`src/game/camera-relative-controls.js`.** Ports `0046ba60` (PC24 arithmetic, `__ftol` truncation), the camera-relative branch of `00465740`, the `46a7e4` activation rule and the `426eb0` follow gate. It also provides DirectInput-style axis scaling.
- **`NativePlayer`.**
  - Activates the mode at the start of each tick (`46a7e4`) and calls the adapter after the Turn180 rotation on every tick between samples (`46b52e`).
  - On each four-tick sample it counts idle samples (`46b031`) and applies the adapter's bits before the direction-delay counters and the graph.
  - Uses forward speed × magnitude for displacement.
  - Player reset clears the mode state, as `460600` does.
- **Camera.** Receives the follow gate. `vCameraInvertInvertY` was added; both InvertY verbs now read the live setting, and `vCameraOriginPos` clears the idle count.
- **Input.** `ActionInput` publishes the strongest analog axes from the controller's left stick and the touch stick.
- **Settings.** `controls` defaults to `camera`. Options has a **Movement controls** select: *Camera-relative (Dreamcast-style)* / *Tank controls (original PC)*.

**Verification.**
- **Original.** `tools/native/emulate_camera_relative_controls.py` ran the unchanged `0046ba60` from `kao.exe` under Unicorn (FPCW 007f): 1,213 cases and 2,149 calls, including 24 forty-tick steering sequences and the `465740` branch. They cover keyboard bits, stick axes, InvertY, Look, the push and hang anchors, zero speeds and the disabled mode. The port matches every call exactly in bits, yaw, magnitude, the sideways flag and the latches (`tests/camera-relative-controls.test.js`; `evidence/native/camera-relative-adapter-emulated.json`).
- **Integration.** `tests/camera-relative-player.test.js` uses the real player and checks:
  - Up runs away from the camera;
  - Right or a right stick runs to camera-right, with no turn or strafe in the cached controls;
  - tank mode still turns in place;
  - Look bypasses the adapter;
  - reset, ice inertia and the idle counter behave as in the original.
- **Node.** All 1,592 tests pass.
- **Chromium** (`index-rQ5M1qAP.js`, `.local/pd097-browser/controls.spec.js`, `PD097-controls-20261029-b.json`). All four cases pass:
  - with the default setting, keyboard Right and Up;
  - Options → Tank, saved, then turning in place;
  - a virtual controller's left stick, right and up-left;
  - a touch-stick drag to the right.

  In each camera-relative case Kao ran 125–196 units. His heading trailed the moving camera-relative target by 0–2,326 units (0 for Up, which needed no turn): the camera keeps re-aiming at Kao while he runs, and the adapter turns 10 % of the remaining angle per tick. The first attempt used a 1,500-unit tolerance, failed on that trailing and was rerun with 4,096.
- **Original-parity suites.** They now start with tank controls through `storageState` in `playwright.config.js`, because they compare against the PC game.
  - The ten PD077–PD086 cases pass, including PD085's keyboard-steered boss push (`PD097-pass4-results-20261029-a.json`).
  - All five platform cases pass (`PD097-platform-results-20261029-a.json`).
  - The touch cases passed 3/3 on rerun (`touch-controls-results-20261029-pd097b.json`). The first run had two intermittent phone-layout failures (`touch-controls-results-20261029-pd097.json`), which then passed alone and together.
- **Browser setup.** The host's Chromium was updated to 156, so the scratch launch wrapper now runs it from a folder holding a copy of the host loader and symlinks to Chromium's data files. No project files changed for this.

**Limits.**
- **Latch changes between samples.** Between samples the port applies only the adapter's yaw, magnitude and sideways flag. The original also rewrites the FORW/BACK/TRNL/TRNR latches on every tick, which only matters when, during a push or ledge hang, the stick's angle class changes within one four-tick sample.
- **Dead zone.** The controller dead zone is the port's setting, not the original's fixed 50 %.
- **Unverified.** No physical controller or phone was tested. The Dreamcast release was not available to compare its own controls.


## PD098 — Keyed sprites drawn as black squares on an Adreno GPU (port defect)

**2026-10-29.** The user reported black borders around coins in a mobile browser and connected a Fairphone 5 (Chrome 156, Adreno 643).

**Investigation.** In the phone's Chrome, through remote debugging and a diagnostic build that was not shipped:
- **Symptom.** Every coin was drawn as a black square.
- **Texture and material are correct.** The decoded image and the texture three.js uploaded, read back on the phone, have exact 0/255 alpha. The keyed uniforms are set (enabled 1, mode 0) and opacity is 1.
- **Neither discard works.** Turning the keyed path off, so three.js's `alphaTest` runs inside the hook's `else` branch, still leaves the squares. A plain three.js material without the hooks renders correctly.
- **The structure is the trigger.** Runtime shader variants on the phone show that moving the discard out of the `if/else` on the uniform fixes it, whether as one kill flag, the keyed test alone or three.js's test alone.
- **Not reproducible elsewhere.** SwiftShader and the Android emulator on a desktop GPU do not show the squares.

**Cause.** A port defect that only some mobile GPUs expose, not an original behaviour. `NATIVE_KEYED_ALPHA_FRAGMENT` discarded inside both branches of `if(kaoNativeKeyedEnabled>0.5){…}else{…}`, and the Adreno 643 did not honour those discards.

**Fix.**
- **Shader.** Both branches now only set `kaoKill`, and a single `if(kaoKill>0.5)discard;` follows them. The `else` branch inlines three.js r186's `alphatest_fragment`, with its discards turned into the flag. Results are unchanged on other GPUs. The cache key is now `kao-native-key-mask-v2`.
- **Tests.** `tests/native-keyed-discard.test.js` pins the structure and the inlined conditions. `tests/native-fog.test.js` now ignores the inlined alpha-to-coverage `smoothstep` when checking that fog uses none. All 1,593 tests pass.

**Verification on the phone.** The shipped build `index-yt-JXwaw.js` draws clean coins at the same level.01 view. Evidence is in `evidence/browser/coins-adreno-20261029/`. Other keyed sprites go through the same fragment and are covered by the same change; only the coins were checked on the phone.

**Same session.** The touch 180° button moved from above the stick to the right-hand utility row, between ◀ Step and Step ▶ (`index.html`, `src/touch-controls.css`). The touch layout cases pass (`touch-controls-*-20261029-turn180.*`).


## PD099 — Portrait main menu showed geometry below the original frame (browser adaptation)

**2026-10-29.**

**Report.** The user saw a border across the lower third of the main menu in portrait. They read it as a darkening filter on the camera that stops partway down the screen.

**Finding.** It is not a filter. The menu's water is made of meshes at sea level:
- Translucent, darker water patches (blend mode 2, pass 1) cover the area the 4:3 camera sees.
- Opaque, lighter patches lie nearer the camera, beyond them.

The port's portrait projection keeps the horizontal coverage by widening the vertical field of view, from the authored 45° (`cma.fov`) to about 80°. That shows the seam between the two, at about 23.7° below the view centre, just outside the original frame's 22.5° half-height. Evidence: `evidence/browser/menu-portrait-20261029/desktop-portrait-before.png` and `phone-before.png` (Fairphone 5).

**Tried and rejected.** Keeping the original bottom edge and using the extra height above it removed the seam, but looked past the top of the menu's sky band, leaving flat background colour across the upper half.

**Change.**
- `applyNativeProjection(…, {fill})` and `filledProjection` keep the reference vertical scale at every aspect; a portrait view crops the sides instead.
- `OriginalScene.fillPortrait` turns this on for the menu scene, which also serves the credits.
- Widescreen and 4:3 are bit-identical to before. Gameplay and other scenes keep the existing portrait expansion.

**Tests.** `tests/projection.test.js` checks that the filled portrait keeps the reference top and bottom edges, crops the sides and keeps square pixels, that the ordinary portrait projection still shows beyond the frame, and that widescreen is unchanged. All 1,594 tests pass.

**Verification.** In desktop Chromium the portrait menu shows the dark water to the bottom edge with no seam, and the 4:3 and landscape frames are unchanged. On the Fairphone 5 with the shipped build `index-TNmNvgys.js`, the lighter band is gone (`phone-after.png`).

**Not checked.** The intro films and other authored camera scenes still use the expanding portrait projection and may show similar areas outside the original frame.


## PD100 — Touch screens skip films with a single press (browser adaptation)

**2026-10-29 — user request.** On touch screens, hide the Skip button and let intro films and cut-scenes be skipped immediately with a press on the screen.

**How it works.**
- **Tap mode.** `MovieSkipControl` gains a tap mode (`isTapMode`, `canTap`). The button root stays hidden, and a capture-phase `pointerdown` on the document calls the current skip callback at once. The `pointerup`, `click` and `contextmenu` that follow are swallowed for 700 ms (only one click).
- **When tap mode applies** (`main.js`): touch-controls detection, or a touch pointer while the Touch setting is not Off.
- **Excluded presses:** buttons, links, form controls, summaries, labels, open dialogs, the footer and the pause menu, and a paused video, which a press resumes.
- **Outro.** `syncIntroSkip` now also offers the outro in tap mode. It was previously skippable only with Escape and has no hold control on desktop.
- **Unchanged.** The keyboard and mouse hold and Escape.

**Tests.**
- `tests/movie-skip.test.js`: tap mode, exclusions, a fresh press per group, and the swallowed pointerup and click.
- `tests/intro-skip-lifecycle.test.js`: a tap skips the intro and the outro.
- The touch case of `tests/browser/movie-skip.spec.js` was rewritten for the new behaviour. With a portrait touch screen and no visible button, a press during Titus skips all logos without requesting X-Ray or Tate. The same press does not skip the intro. A press during the intro reaches the menu without activating NEW GAME.
- All 1,596 Node tests and both cases of the spec pass on `index-DeBn_U0R.js` (`tap-skip-results-20261029-b.json`).

**On the Fairphone 5** (`index-ByctH3Fj.js`, before the outro addition; `evidence/browser/tap-skip-20261029/`):
- the Skip button is hidden;
- one press reaches the intro, which took 3.9 s to load;
- a second press reaches the menu in 1.5 s, without opening the difficulty dialog.

## PD101–PD105 — 30 FPS target on constrained phones (level.01)

**2026-10-31 — Proposals recorded before edits.** The user asked to apply the applicable mobile-performance fixes from the RedCat Spookkasteel port (`docs/mobile-performance.md` there, commit `8535adf6d`) with a goal of 30 FPS at 800×360, DPR 2, 8× CPU throttle, verified on level.01 only, and approved going on until the goal is reached.

**Measurement.** `tools/mobile-performance.mjs`: Chrome 145 headless, emulated phone, CDP CPU throttling, SwiftShader. It compares builds; it does not predict a phone's frame rate. Another program was using about 16 cores during these runs.

**Baseline** on `index-DeBn_U0R.js`: 3.1–4.2 fps at 31–42 ticks/s (1431×644 with MSAA, 229 ms of callback per frame). At 50 % render scale: about 7.5 fps, 90 ms of callback, with no further gain at 25 %. A trace of that 50 % run shows 46 ms per frame in compositor commit, 36 ms of it in `CanvasResourceProviderSharedImage::ProduceCanvasResource`, the 2D HUD canvas. The profile shows simulation 30 %, `scene.render` 22 %.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD101 | MSAA and pixel budget on touch devices | Browser adaptation, from Spookkasteel: touch devices create the context without MSAA, Auto stops at a 960×540 pixel budget instead of 1280×720, and a new "Full screen resolution" option (touch devices only) uses every screen pixel. |
| PD102 | HUD canvas redrawn every frame | `InventoryHUD.draw` clears and redraws the full-DPR canvas each frame, with a `filter` on the heart and an `aria-label` write. Redraw only when something drawn changed (same pixels, value for value); pre-render the dimmed heart. |
| PD103 | sRGB output curve | Browser adaptation, from Spookkasteel: on touch devices replace three's `pow()` output curve with its sqrt-based form, within 0.39 of a byte. |
| PD104 | 90/120 Hz phones | Browser adaptation, from Spookkasteel: touch devices render at most 60 frames per second. Simulation still follows elapsed time. |
| PD105 | Repeated scene traversal | `renderNativeScenePasses` renders four layers, and each `renderer.render` refreshes every world matrix. Refresh once, in the first pass; nothing moves between passes. |

Not applicable from Spookkasteel: its world-lighting shader, BSP sweeps, PVS and room queries, and anisotropy (this port has none of them).

**2026-10-31 — Proposed after the first measurement (before their edits).** With PD101–PD105 in place: 9.6 fps standing, 8.1 fps running. A draw census at the level.01 start found 362 draws: 71 empty (control meshes whose range is suppressed), and 145 outside the view frustum (84 pickups, 18 pickup shadows, 35 proxies, 8 billboards). None of the removals below changes a drawn pixel.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD106 | Empty control-mesh draws | While a control mesh draws nothing, take it out of the render list for the frame (layer mask 0, restored after the passes). |
| PD107 | Work for objects outside the view | Skip pose, lighting, draw-view sync and upload, and the draws themselves, for pickups and ordinary proxies whose conservative bounds are outside the frustum. Proxy bounds come from the query bounds with a margin; vehicles, exploded owners and anything without canonical bounds are never skipped. |
| PD108 | Per-frame scene walk and sync | The world-order walk skips draw-view groups, which hold no owners. Unchanged pickup shadows are not re-uploaded. `model-draw` reads the control's keys once per update instead of once per view. |

**2026-10-31 — Proposed after the PD106–PD108 measurement (before their edits).** 10.2 fps standing, 12.4 fps running. A batch of ticks is now the largest item at 42 % of main-thread time, about 4.2 ms per tick at 8× throttle, spread over many items. At 30 fps each frame runs about 4.2 ticks, so tick work has to fall by about half. Each proposal keeps every query result value for value.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD109 | `TriangleWorld.nearby` | Replace the per-call `Set`, string cell keys, array copies and closures with stamps and numeric keys, keeping the result order. Static triangles whose source polygon cannot pass the caller's own first rejection test (sphere query axis test; floor containment; segment containment) are dropped before the sort. |
| PD110 | Moving-object triangles every tick | `setMotionTransforms` recalculates all triangles of every mover each tick. Capture each mover's matrix and compute its triangles when a query first overlaps the mover's transformed box. Enabling, owner-box selection and values are unchanged. |
| PD111 | Proxy bookkeeping per tick | Reuse a proxy's world matrix unless its placement changed; look up cached frame bounds first; no closures in the bounds comparison and pose change test. |
| PD112 | Object-state apply every tick | `objectStates.apply()` only writes mesh visibility and material fields, read at render time. Run it once per presented frame, at the start of `scene.render`. Effect: a state change after the last tick's apply appears in the frame it happens, not the next one. |

**2026-10-31 — Proposed after the PD109–PD112 measurement (before their edits).** On a quiet machine: 12.9 fps standing, 14.7 fps running, at 114–122 ticks/s, with a 76 ms frame. Per frame there are 155 `bufferSubData` calls, and the 15 Hz coin animation redraws the full HUD canvas.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD113 | Local pose of world-displayed proxies | A proxy drawn through `kaoProxyWorldPosition` never reads its local `position` attribute, yet it is posed and uploaded every frame. Pose it only when something reads it: `poseFrames` no longer bumps the attribute version; the flush does. Readers of the local geometry flush first. |
| PD114 | Spinning HUD coin | Draw the coin on its own small canvas, so its animation no longer redraws and re-uploads the whole HUD. |
| PD115 | Hidden enemies | `renderEnemies` poses every enemy each frame, 13 of 16 of them hidden. Pose only visible ones. |

**2026-10-31 — Proposed after the PD113–PD115 measurement (before their edits).** 13–15 fps at 121–124 ticks/s: `renderMs` 24, about 4 ms per tick, about 15 ms of commit. Proxy upkeep is about 9 % of the thread, and rebuilding proxy triangles for overlapping queries about 4.5 %.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD116 | Proxy upkeep with no reader | An ordinary proxy's query bounds, pose selection and collision capture are read only by a query overlapping its owner box. Precompute each proxy's box over all its frames at load (this also moves the per-frame bounds cache out of play). Per tick, keep only the inputs; apply them when a query overlaps that box or the state is read or saved. The inputs are captured at their usual points, so the applied values are those an immediate update would produce. |
| PD117 | Triangles rebuilt for a whole proxy | Split the rebuild: corners and boxes first, and normal, plane and polygon only for triangles a query's region overlaps. Sphere queries skip a proxy whose owner box fails their first rejection test. |
| PD118 | Remaining per-frame walks | Fog and additive preparation visit visible objects only. World draw state is reapplied only when an owner's alpha or material changed. Identity groups, draw views, static meshes, placed proxies and the scene root stop recomposing their matrices. Allocation-free model lighting. Offscreen pickup sprites skip their billboard calculation when the scene has no reflections. |

**2026-10-31 — Proposed after the PD116–PD118 measurement (before their edits).** 18 fps standing and 14–20 fps running at full game speed, with a 54 ms frame.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD119 | Coin canvas upload | The coin canvas still re-uploads at 15 Hz, about 4 ms of commit per frame. Draw all coin frames once on one strip and move it with a CSS transform, which needs no canvas upload. |
| PD120 | Model draw sync | Skip a draw's per-view sync and world-state pass when its control material, policy, layers and mirroring are unchanged since the last frame. |
| PD121 | Dynamic-light flush | Local proxy vertices are flushed only when a light actually passes the visibility test, not whenever a light exists. |
| PD122 | Static floor candidates | `floorAt` looks at a point. A finer grid of static triangles (by source polygon) replaces testing every triangle in the 256-unit cell. A triangle stays a candidate only under the existing cell rule, so results and their order are unchanged. |
| PD123 | Small per-tick allocations | Plain-object copy instead of `structuredClone` for particle attachment descriptors; no temporary vectors in mover matrices. |

**2026-10-31 — Proposed after the PD119–PD123 measurement (before their edits).** 20.7 fps standing, 14.8 fps running. There are now about 126 draws and 43 uploads per frame, but 9.5 `nearby` calls per tick, each testing 216 mover triangles and 109 proxies.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD124 | `nearby` over all proxies and movers | Index proxies by the grid cells of their all-frames box, keeping map order; test a mover's triangles only when its group is hit. |
| PD125 | Matrices recomposed every frame | The scene root, static meshes and pickups keep their matrix; `updateMatrixWorld` then skips about a thousand products per frame. Only movers and vehicles recompose. |
| PD126 | Program lookups for characters | `renderEnemies` and the hero presentation clear `transparent` while `scene.render` forces it back on for world owners, bumping four control materials and their views every frame. World-owned meshes keep it set; the state at draw time is the same. |
| PD127 | `snapshotDraw` and control keys | Plain copy instead of `structuredClone` for the per-tick draw snapshot. `Object.keys` on a control material only when its version changes. |

**2026-10-31 — Proposed after the PD124–PD127 measurement (before their edits).** 23 fps standing, 16–18 fps running, full game speed, with a 42 ms frame. The rest is spread thinly over per-frame work.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD128 | Model-draw input checks | Compare the material fields that change at run time on every frame and the full list on a staggered 30-frame cycle. Rebind view geometry only when the mesh's geometry or its position, colour, uv or index attribute changed, also rechecked on that cycle. |
| PD129 | Proxy display preparation | No per-frame `Map`, closures or attribute setters. Proxy poses for display are selected once per presented frame for proxies in view, not per tick for all. |
| PD130 | Model lighting | Recompute a model's colours only when its pose or its camera-relative matrix changed. |
| PD131 | Scene graph walks | Frozen proxies, static meshes and pickups leave `updateMatrixWorld` after their one computation. The sea, particle and shadow passes walk only the scene children that can hold those layers. |

**2026-10-31 — Correction and next proposals.** The figures after PD125 (23 fps) were too high: PD125 froze the scene root, so draw views of proxies were left at an identity matrix and some plants disappeared. A screenshot comparison caught it; PD131's `freezeMatrices` computes those matrices before freezing, and level.01 again matches the baseline. The real figure at that point is about 20 fps standing and 15 fps running, with 182 draws and 94 uploads per frame. The true running profile also shows dynamic lights: as soon as one is visible, every proxy in view is posed, uploaded and rescanned.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD132 | Pickups and their shadows | The 24 coin sprites and 24 shadows in view are separate draws with separate uploads, but share texture and state. Draw each set as one mesh with all its quads. Coins are alpha-tested with depth, shadows keep their source order, so the picture is unchanged. Scenes with reflections keep the separate meshes. |
| PD133 | Dynamic lights over all proxies | A proxy whose all-frames box (with margin) no visible light reaches keeps its deferred pose and skips the rescan. |

**2026-10-31 — Proposed after the PD132–PD133 measurement (before their edits).** About 20 fps standing and 16 fps running at full game speed. The budget is 125 × tick + fps × (render + commit) ≤ 1000 ms at this throttle; a tick costs about 3 ms and render plus commit about 31 ms, of which the software GPU's wait scales with pixels. Render scale 80 % alone gives 25.6 fps standing.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD134 | Pixel budget | Browser adaptation: lower the touch Auto budget to the first value that reaches the goal. The Full screen resolution option and presets stay available. |
| PD135 | Proxy boxes | Inline the corner and box arithmetic of the first rebuild stage. |
| PD136 | Tighter proxy culling | Test the expanded all-frames box against the frustum instead of the sphere around it. |
| PD137 | Repeated camera tests | Dropped before implementation: object-state changes also change the answer, so reuse could not be shown to be exact, and it would only help while standing. |
| PD138 | Fog and additive walks | One walk per frame instead of two. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD139 | Character model shadows | A draw census on the running path found about 70 draws for model shadows of nearby characters, one per source command. Consecutive commands with one material become one draw of the same triangles in the same order. |

**2026-10-31 — Proposed after the PD134–PD139 measurement (before its edit).** Median of three: 24 fps standing, 19.5 fps running, at full game speed. Lower resolution now helps little (716×322 gives 26 and 22 fps), so the budget stays at 854×480. A draw census shows that 54 proxy draws have only 8 different states, none of them blended, and each makes its own upload.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD140 | Proxy draws | Proxies drawn from their world positions with no blending already hold world-space vertices. Draw each state's proxies as one mesh with those vertices, uvs and colours and one upload, with the source vertex, face and order data unchanged. Blended, mirrored, repeated, exploded and local-geometry draws stay separate. |

**2026-10-31 — Measurement note.** PD140 cuts draws from 182 to 86 and uploads from 94 to 33 at the level start, but the median frame rate barely changes on this software-GPU benchmark (23 fps standing, 18 fps running): GL calls cost little here, and the frame rate is quantized to display intervals. It is kept because on a real phone draw calls and uploads cost more. Remaining time is script work and the software GPU's wait.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD141 | Pixel budget (PD134 continued) | Touch Auto stops at 640×480 worth of pixels, the original game's own count. |
| PD142 | Walks over hidden draws | A proxy with all views batched hides its view group for the frame, so three's walks and the material walk skip it. Batched pickup sprites and shadows stop updating their unused matrices. |
| PD143 | `nearby` closures | Numeric bounds in place of per-call filter closures for sphere and floor queries. |

**2026-10-31 — Proposed after the PD141–PD143 measurement (before their edits).** Median of three: 29.2 fps standing, 20.3 fps running, at 826×372. Standing has essentially reached the goal; running has not. Running costs more in queries near proxies and in particle groups.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD144 | Sphere and segment candidates | Use the 64-unit static grid for these queries too, under the same cell rule. Their callers sort or only test for a hit, so the result is unchanged. |
| PD145 | Per-particle allocations | No `Object.assign` with new arrays per particle where the fields can be written in place, in the group steps that run in level.01. Values and order are unchanged. |

**2026-10-31 — Found by hiding overlay layers (before the edit).** Hiding `#inventory-hud` raises standing from about 24 to about 30 fps and removes the 3.4 ms `ProduceCanvasResource` per frame, although the canvas is not drawn to. Chrome re-produces a visible full-DPR 2D canvas each frame in this mode.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD146 | HUD presentation | Draw the HUD on an `OffscreenCanvas` and present it through an `ImageBitmapRenderingContext` only when it changed; browsers without one keep the direct 2D canvas. The same pixels reach the screen. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD147 | Touch overlay compositing | Hiding `#touch` raises standing by several fps because the overlay is composited over the view each frame. Give each control its own small layer so only their areas are blended. The look is unchanged. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD148 | Repeated proxy poses | `poseNativeProxyWorld` is a pure function of a proxy's placement, its two motions and frames, and a weight of 0, ¼, ½ or ¾. Animations loop, so keep each result for reuse, up to 32 MB in total. Display and collision read identical values, without the three SLERPs and the vertex loop. |
| PD149 | Idle particle visuals | Skip a particle visual's update while it has no entries and its manager has no groups. There is nothing for it to do. |

**2026-10-31 — Proposed after the PD146–PD149 measurement (before their edits).** On a quiet machine, four runs: 30.7–36.3 fps standing (goal reached), 22.6–27.2 fps running at full game speed, with a 37 ms running frame. The remaining gap is about 4 ms.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD150 | Hidden menu views | Do not lay out the main and difficulty menu views while they are hidden. |
| PD151 | Batched proxies' draw registry | A proxy whose views are all batched has no view draw that needs the world-position registry; register only otherwise. |
| PD152 | Remaining walks | A flat list for the world-state pass; batched sources leave the matrix walk; a live `dialog` collection replaces two `querySelector` calls per frame. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD153 | HUD quad covers the whole view | The HUD canvas is one full-screen blended layer, a real fill cost on phones too. Present it as a top strip and a bottom strip (plus a middle strip for the pause text) inside the `#inventory-hud` element, which keeps its label and hidden state. The drawing and the pixels are unchanged. |
| PD154 | Allocations in frequent queries | No closures or temporary vectors in `nativeSphereIntersectsPolygon`, and `nearby` without per-call closures, same arithmetic. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD155 | Pose cache warm-up | Fill the PD148 cache for each proxy's forward poses at level load, within its 32 MB limit, so a proxy coming into view for the first time costs a copy rather than a computed pose during play. |

### PD101–PD155 outcomes

**Goal reached on level.01 in this benchmark.** 800×360, DPR 2, 8× CPU throttle, `tools/mobile-performance.mjs`, Chrome 145 headless with SwiftShader, on a quiet machine:

| Build | Render size | Standing | Running | Game speed |
| --- | --- | --- | --- | --- |
| `index-DeBn_U0R.js` (before) | 1431×644 with MSAA | 6.9–7.0 fps | 6.5–6.6 fps | 65–70 ticks/s of 125 |
| `index-DpiFT5TT.js`, five runs | 954×429 | 42.5–44.7 fps | 32.1–33.2 fps | 125 ticks/s, no auto-pauses |
| `index-C5H87eci.js` (final), three runs | 954×429 | 41.5–45.1 fps | 31.3–34.4 fps | 125 ticks/s, no auto-pauses |

The final build differs from `index-DpiFT5TT.js` only by the HUD's fallback path for browsers without `OffscreenCanvas`.

**Limits.**
- This is an emulated phone with a software GPU on a desktop CPU. The numbers compare builds; they do not predict a phone's frame rate.
- Only level.01 was measured. The running sample covers about 1,400 units from the start.
- Another program on the machine lowers results a lot: with one using 16 cores, the same builds gave about 20 fps running. Many intermediate figures above were taken under that load, so only the medians on a quiet machine should be compared.
- No physical phone or real Safari was tested.

Other budgets on the same quiet machine: 826×372 (`640 × 480`) gave 30.9–51.3 fps standing and 24.0–38.7 running; 1074×484 (`960 × 540`) gave 38.5–40.7 and 27.0–31.6.

**Records that changed from their proposal.**
- **PD103.** Measured with a sweep, the curve stays within 0.41 of a byte, not the 0.39 stated by the Spookkasteel notes.
- **PD125.** Introduced a real defect: freezing the scene root left proxy draw views at an identity matrix, so some plants vanished, and the 23 fps measured there was too high. Caught by comparing screenshots. PD131's `freezeMatrices` computes the subtree first; repeated draws added later compute their own matrix.
- **PD134/PD141.** The budget went 960×540 → 854×480 → 640×480 → back to 854×480. PD141's 640×480 is not kept: it turned thin branches into dotted lines without MSAA, and once PD148/PD155 worked it was not needed.
- **PD137.** Dropped before implementation.
- **PD140, PD151.** Kept although they barely move this benchmark, which spends little on GL calls; on a real phone draws and uploads cost more. Draws at the level start fell from 362 to about 86, uploads from 155 to about 33.
- **PD148.** The first version's 32 MB limit counted scenes already unloaded, so the intro and menu used it up before level.01 and nearly every pose was recomputed. The limit now applies per loaded scene (level.01 needs 15.3 MB). This fix and PD155 gave the largest late gain.

**What was not taken from Spookkasteel.** Its world lighting shader, BSP sweeps, PVS and room queries, corona rays and anisotropy have no counterpart here.

**Picture.** Touch devices now render without MSAA at a lower resolution, so edges are softer and thin branches can break up slightly. That is the intended trade-off (PD101, PD134) and "Full screen resolution" or a preset raises the resolution again; MSAA stays off on touch devices. Desktop keeps MSAA and its resolution. Screenshots of level.01 (menu, start, path, water) on desktop and touch were compared by eye with the baseline, which is not a pixel comparison. The HUD's empty heart now also dims in browsers without a canvas `filter`, such as Safari, where it did not before (PD102).

**Gameplay.** Traces of `index-CShey3Vm.js`/`index-DpiFT5TT.js` against `index-DeBn_U0R.js` with the same input tick (611, tank controls, desktop, ticks up to 2,000) show no difference at any common tick (159–224 ticks per pair) in player position, yaw, animation, health, coins, camera and all enemy actors. Evidence: `trace-final.json`, `trace-baseline.json`, `cmp.cjs`.

**Tests and checks.**
- **Node.** 1,602 tests pass. New: `tests/nearby-equivalence.test.js` (floor, sphere, segment and camera queries on level.01 against the plain scan they replaced, 1,500 sample points), `tests/render-quality.test.js`, and cases for PD102 and PD148. Adjusted to the new behaviour, with the reason noted: `animation-deferred-pose`, `proxy-animation-selection`, `moving-owner-boxes`, `bonus-visuals`, `hud-boss`, `hud-health`, `proxy-display`, `proxy-query-bounds`, `vehicle-snowboard`.
- **Chromium.** The three touch cases pass on `index-DpiFT5TT.js`.
- **Playwright WebKit (desktop and iPhone 13 emulation).** Startup to level.01 on `index-C5H87eci.js`: no console or page errors, no failed requests, 125 ticks/s, forward movement.
- **Not run, as instructed.** Other levels, the campaign, full browser suites, an independent review, the Wine reference, a physical device.

**Risk outside level.01.** PD107, PD113, PD116, PD120, PD128, PD129, PD132, PD140 and PD142 change when work happens in every scene. They were verified only on level.01. Levels with reflections, vehicles, exploding proxies and dynamic lights exercise paths this pass did not run in play.

**Build.** `index-C5H87eci.js`, 1,267,436 bytes, SHA-256 `b8dd45e23de3df88534fa2aa342712ebc42ae7b93bb498e1ebed288cba30023a`, CSS `index-7IjWmZM6.css`. Evidence: `evidence/browser/mobile-perf-20261031/`. Not deployed.

## PD156 — Interrupted music start stopped the game (port defect)

**2026-10-31 — Proposal recorded before the edit.** In the user's Firefox profile, the 3D intro failed with "Unable to start the game" and Firefox's message "The fetching process for the media resource was aborted by the user agent at the user's request." Private windows and new profiles worked.

**Evidence.** On `index-C5H87eci.js` in isolated Firefox 158 profiles against the live site, with every media call logged: with only the Plasma Integration add-on (`plasma-browser-integration@kde.org` 2.1), both starts reached the error. With no add-ons, both starts worked. Three runs with uBlock Origin 1.75.0 at default settings worked; a fourth was still on a logo video at the 70-second limit. In the failing runs the music's `play()` is rejected with `AbortError` about 2 ms after the call, with no `pause()` or `load()` from the page's own code, and the game's next `play()` succeeds. The add-on's page script replaces `window.Audio` and briefly adds the element to the DOM.

**Defect.** `GameAudio.playCurrentMusic` tolerates `AbortError` only when the game itself cancelled the play. The film path awaits it (`await audio.playMusic`), so an interruption from outside the game became a startup failure. Native music has no such failure mode.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD156 | Music `AbortError` | An `AbortError` never fails the caller. If the game still wants this music and the element is paused, try once more. Other errors, such as an unsupported file, stay visible. |

### PD156 outcome — interrupted music start: corrected

`playCurrentMusic` no longer fails its caller on `AbortError`. If the same music is still wanted and the element is paused, it tries once more; a second interruption gives up quietly and a later resume starts the music. `NotAllowedError` and other errors behave as before.

**Result** (`evidence/browser/pd156-firefox-20261031/`, Firefox 158 headless, isolated profiles):

| Build | Add-ons | Result |
| --- | --- | --- |
| `index-C5H87eci.js` (live) | Plasma Integration | The startup error, 3 of 3 starts |
| `index-C2fzQa7R.js` | Plasma Integration | 3D intro reached, 2 of 2; rejected once, retried, played |
| `index-C2fzQa7R.js` | Plasma Integration, uBlock Origin, Multi-Account Containers | 3D intro reached, 2 of 2 |
| `index-C2fzQa7R.js` | None | 3D intro reached, 2 of 2; no rejection |

**Tests.** 1,604 Node tests pass. `audio-cancellation` "uncancelled music playback errors remain visible" asserted the defect, so it now uses another error; two PD156 cases cover the retry and the cases that must not retry.

**Limits.** The check ends when the intro starts, in headless Firefox: playing audio was confirmed from the `play()` results, not by listening. The add-on's copies had default settings. The exact way the add-on interrupts the play was not traced. `StartupVideoPlayback` has a similar rule for `AbortError` and is unchanged, as no failure was observed there. Nothing else was re-measured for this one-function change.

**Build.** `index-C2fzQa7R.js`, 1,267,492 bytes, SHA-256 `3dfea1d3c120d942ae3b694addf2884e3e6426082da2db3ac94173f4f602f653`, CSS `index-7IjWmZM6.css`. Not committed or deployed at the time of this entry.

## PD157 — The game's icon was missing (port omission)

**2026-11-03 — Proposal recorded before the edit.** The builds and the website use an empty favicon (`<link rel="icon" href="data:,">`), so browsers show no game icon. The original ships no separate `.ico`: the installation has none, and the disc's `AUTORUN.INF` sets its drive icon from `autorun.exe`. The game's own icon is the `RT_GROUP_ICON` resource 114 in `kao.exe` (SHA-256 `cd6b1434…4754`). It holds two 32×32 images, 16 colours (resource 1, 744 bytes) and 256 colours (resource 2, 2,216 bytes), and Windows shows it for the executable and its shortcuts.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD157 | Game icon and favicon | `tools/native/export_icon.py` rebuilds a standard `.ico` from that group. Both images are copied byte for byte; only the directory entries change their resource id to a file offset. `tools/prepare_assets.py` writes it as `public/assets/kao.ico` with the other `kao.exe` exports, and the page links it as the icon. |

### PD157 outcome — game icon: restored

`public/assets/kao.ico` is 2,998 bytes, SHA-256 `c410c66e2171b3a9524c6e8aa652a4b6726d75a6e784bdb536310c71ad576782`. Both images equal, byte for byte, the `RT_ICON` resources 1 and 2 that 7-Zip extracts from `kao.exe`. The page links it with `<link rel="icon" href="./assets/kao.ico" type="image/x-icon">`; the bundle is unchanged (`index-C2fzQa7R.js`).

**Checks.**
- **Node.** `tests/game-icon.test.js` checks the page link and the icon's structure (two 32×32 images, 4 and 8 bits, laid out back to back), and that the exporter reproduces the file from the original `kao.exe` when the installation is present. 1,607 tests pass.
- **Firefox 158**, isolated profile, local build: the icon is served as `image/x-icon` and decodes at 32×32.
- **Not run.** Chromium and WebKit were not checked: Playwright's browser downloads are no longer on this machine.

## PD158–PD159 — Startup logos once, fullscreen on first click (browser adaptations)

**2026-11-03 — Proposals recorded before the edits.** At the user's request.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD158 | Startup logos every launch | The original shows the Titus splash and the X-Ray and Tate movies on every launch. Show them only until they have finished or been skipped once in this browser, remembered in its storage (`kao-port-v1:startupLogos`). Later launches go straight to the in-engine 3D intro, which is unchanged. If storage is unavailable, the logos keep showing. |
| PD159 | Fullscreen | The game enters fullscreen on the first click or tap of each page load, from a trusted pointer release outside the Fullscreen button. A user who leaves fullscreen is not forced back in; the button still toggles it. Browsers without element fullscreen (iPhone Safari) are unaffected. |

| Record | Item | Proposed action |
| --- | --- | --- |
| PD160 | Skip hold indicator | At the user's request, the hold-to-skip control matches the RedCat Spookkasteel port: no panel, a white "Skip" label beside a 44-pixel ring that fills clockwise from the top over 2 seconds, with the key (E) in its centre. The hold becomes 2 seconds instead of 1.5 (PD numbers from the 2026-10-27 request). The control stays a button, so a mouse or pen can still hold it; touch screens keep PD100's tap-anywhere skip. |

### PD158–PD160 outcomes

All three are implemented: `src/platform/startup-once.js` (PD158, PD159), and the ring markup, styles and 2-second default in `index.html`, `src/style.css` and `src/platform/movie-skip.js` (PD160).

**Firefox 158, isolated profiles** (`evidence/browser/pd158-pd160-20261103/`):
- **PD158.** The first launch runs splash, X-Ray and Tate, then the intro (24 s) and stores `{"seen":true}`. The second launch goes from boot straight to the intro in 2 s. A 2-second hold during the splash skips the group and is also remembered.
- **PD160.** At 1 s the ring is half filled (51 %); 2 seconds skip; a 1.5-second hold no longer skips the 3D intro. Screenshot: `skip-ring-mid-hold.png`.
- **PD159, not verified in a browser.** The click handler runs and requests fullscreen, but headless Firefox rejects every fullscreen request, even from a plain test page. Chromium and WebKit could not be run here.

**Tests.** 1,611 Node tests pass. New: `tests/startup-once.test.js` and a PD160 case in `tests/movie-skip.test.js`. The existing movie-skip logic tests now pass `duration:1500` explicitly, so they still test the hold logic at the timings they were written for. `tests/browser/movie-skip.spec.js` was updated to the 2-second hold but not run, since its browser is not installed. `launch-retry-lifecycle` gained the two new helpers in its fixture.

**Build.** `index-CpEa66dg.js`, 1,268,266 bytes, SHA-256 `b88507a8254f0020e700891b53abdf7daa693320e8257950cd8f9cecb85eb61a`, CSS `index-CmCRPLf3.css`. Not committed or deployed at the time of this entry.

## PD161 — Export a save game to a file (browser addition)

**2026-11-03 — Recorded with the edit.** At the user's request, Browser settings gains "Export save game": choose the current game or a numbered slot and download it as the original `.sav` file (`current.sav`, `kao1.sav` … `kao9.sav`). The download holds exactly the bytes the port stores, the original v4 save layout, so the PC game should be able to read it; that was not tested. Only valid stored saves are listed. As the user asked, no checks were run beyond building.

## PD162–PD166 — Recompiled port: gamma, controller, touch, 1.x saves (2026-12-09)

**Recorded before the edits.** At the user's request ("Do the aforementioned work now"), for the recompiled port (`docs/recomp.md`), where the original `kao.exe` and `rdx6f.dll` run as WebAssembly. The host corrections made while bringing it up are listed in `docs/recomp.md`; none changes the game.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD162 | Brightness | The game sets the primary surface's gamma ramp (`IDirectDrawGammaControl::SetGammaRamp`, three times at start and at each step of Options → Brightness); the host stored it but the picture ignored it. Apply the ramp in the renderer's present pass, as the display does on the original. Original behaviour restored. |
| PD163 | Gamepad | kao.exe lists DirectInput joysticks and uses the first (0x44df60, 0x44ea20, 0x44e0b0 → 0x44e770: X/Y range −1000..1000, dead zone 5000), polls it and reads `DIJOYSTATE` every frame (0x44e140: lX/lY into 0x55a7c8/0x55a7cc, buttons as joy1–joy16). The host lists one joystick and feeds it from the browser Gamepad API. Adaptation: the shipped `kao.set` binds only keys, so the standard buttons also press the default keys in the 1.x controller layout; the menus take only Enter and Escape (0x4588f0, 0x458a60) and Enter is KeyDROP in play, so while the menu flag 0x557d40 is set (headless trace: 1 in the main, difficulty and pause menus, 0 in films and play) button A also gives DIK_RETURN and the stick the arrow keys. |
| PD164 | Touch controls | A stick and buttons laid out as the 1.x touch overlay, acting as a second gamepad (same paths as PD163). Shown on touch screens or after the first touch. Adaptation. |
| PD165 | 1.x saves | Once, take the 1.x port's saves (same origin, localStorage `kao-port-v1:campaign:0..9`, original v4 bytes) into this port's files `current.sav`, `kao1..9.sav` where it has none; the 1.x records stay. Adaptation for the switch of `/kao/`. |
| PD166 | Fullscreen | Fullscreen from the click on Play, as the 1.x port's PD159. Adaptation. |

### PD162–PD166 outcomes

Implemented in `recomp/render/gl-renderer.js` (PD162), `recomp/host/dinput.js` and `recomp/web/gamepad.js` (PD163), `recomp/web/touch.js` and `recomp.html` (PD164), `recomp/web/main.js` (PD165, PD166), `recomp/web/shared.js` (input words per source).

Checks, Chromium (built-in pane, hidden; dev server), and the headless runner:
- **PD162.** Options → Brightness: the game sent a new ramp at each of 6 steps right; the same pixel was (180,141,0) in the frame and (218,193,24) on the canvas. Six steps left gave back the identity ramp, and the present pass returned to the plain copy.
- **PD163.** Headless: the game creates the joystick (`EnumDevices` 1, `CreateDevice` with test and use, `SetProperty` 8, `QueryInterface`), then `Poll` every frame. Browser, with a scripted standard gamepad: Start skipped the intro, D-pad down and A chose New game and Normal, the stick ran Kao forward in level 1, and A jumped. Menu flag 0x557d40 (headless, Esc at frame 1000, Enter at 1150 and 1250, Esc at 2000 and 2200): 1 from frame 1003 to 1251, 0 from 1252, 1 from 2002, 0 from 2202.
- **PD164.** Browser with `?touch` and scripted pointer events: Pause skipped the intro, the stick moved down the main menu, Jump confirmed twice, and level 1 started at 60 fps. Button positions at 1024×768 do not overlap. Not checked on a real touch device.
- **PD165.** The 1.x-earned `evidence/browser/earned-level10-crp-slot0.sav` (SHA-256 `27f6b518…c357`) was stored as 1.x stores it; on the next start the recomp took it as `current.sav`, and Continue opened the world map with that progress. So the original code accepts the 1.x save bytes for this save; other slots and states were not tried.
- **PD166.** Not verified: the hidden pane cannot show fullscreen.
- **Longer play (no change).** Headless, 14,400 frames (4 minutes at 60 fps) in level 1 with the stick forward, turns and a jump every 1.5 s: no failure and no missing host function. Texture uploads keep coming (about 260 per 20 s), each replacing its id; the browser count stayed about 51.

## PD167–PD178 — Recompiled port: the 1.x port's improvements (2026-12-09)

**Recorded before the edits** (PD167 with its edit, the first one done). At the user's request ("Make the same improvements of the old port available to the [new] port. For instance: Skipping cutscenes. Don't stop until all are implemented."): what the 1.x port (`javascript-port` branch, `docs/intentional-differences.md`) adds to the original, carried over to the recompiled port. The original code is not changed for an adaptation unless the record says so.

| Record | Item | Proposed action |
| --- | --- | --- |
| PD167 | Skip logos and films | 1.x PD035, PD100, PD158, PD160. The startup runs the Titus splash (fades `0x44bbb0`, hold `0x44bc40`) and the films (`0x44c120`) through the loop runner `0x4a78f0`, all on the game's clock; the original cannot skip them. Escape ends a film scene (`0x44bdd0`: key code `0x55a6b0` = 1 ends the intro; the outro goes on to the credits). A wrap of `0x4a78f0` (`recomp/host/skip.js`) reports the phase; a hold of E or the Skip ring for 2 s (one press anywhere on a touch screen) makes the browser's clock run 100 times faster until the intro's loop starts, so the original code plays the logos out by itself, with picture and sound held back. In a film the hold gives the game Escape. The logos are skipped by themselves once seen or skipped in this browser. |
| PD168 | Camera-relative controls | 1.x PD097. `kao.ini` `CameraRelativeControll` (read at `0x44d90d` into `0x55a0d8`) switches on the original camera-relative mode; the launcher never writes it. Write it as 1 by default; Options → Movement controls offers the original tank controls (0), taking effect at the next start. |
| PD169 | Full colour | 1.x: no 16-bit display or texture limit. The launcher's `BPP=16` and the 16-bit texture formats rdx6 picks quantize the original 8-bit-per-channel art. Headless (900 frames, 1,114,112 texels): with the host's usual list the uploads hold 46 distinct red values at 16 and at 32 bpp; with only `ARGB8888` and `RGB888X` offered by `EnumTextureFormats`, 240. Write `BPP=32` and offer only the 32-bit texture formats. |
| PD170 | Focus loss | 1.x: focus loss pauses play; suspended time is not simulated. Now a hidden page stops the game thread, but the game's clock is real time and `0x44aad0` runs every elapsed 8 ms tick, so on return the game would run the whole absence at once. Stop the game's clock while the page is hidden; when the window loses focus during play (no menu, no film), give the game Escape, its own pause menu. |
| PD171 | Catch-up limit | 1.x PD087: at most 10 ticks (80 ms) per rendered frame, the excess dropped, so a slow device runs slower instead of falling further behind. Here: when more than 80 ms of real time pass between two presents, the game's clock takes only 80 ms of it. |
| PD172 | Sound rate | 1.x: audio not limited to the launcher's 22,050 Hz. Write `Rate=44100`; whether the effect loader's 22,050 Hz cap shows here is to be checked first (1.x: "intentionally omits the original effect loader's 22,050 Hz cap"). |
| PD173 | Widescreen | 1.x: widescreen keeps the original vertical view, the 2D screens keep 4:3. The game picks the nearest display mode the host lists (headless: 854×480 asked → 800×600, 1280×720 → 1024×768). To be investigated in the projection code before deciding. |
| PD174 | Browser options | 1.x Browser options: master volume, render scale, touch controls Auto/On/Off, movement controls (PD168), controller dead zone, a fullscreen button, export of a save as its `.sav` file (PD161). A dialog on the page, opened from a button in the menus; stored in localStorage. |
| PD175 | Lost graphics context | 1.x PD091: re-upload and continue after the browser restores a lost WebGL context. The renderer keeps each texture's last upload and rebuilds its GL objects on restore. |
| PD176 | Exit | 1.x: Exit is unavailable (a page cannot close its tab). Here the original Exit ends the program; show a screen that says so, with a button that starts the game again. |
| PD177 | Pointer in menus and map | 1.x: the menus and the world map take mouse and touch clicks. To be investigated (menu rows and map regions in the original's data) before deciding. |
| PD178 | Original defects | 1.x corrections of original defects (shared light slots PD006, keyed fade PD009, class11 ring PD008, sky UV corner, enemy particle class4 lifetime, class35, class28 and class45 uninitialized fields, character reflection RGB, proxy reflection buffer, straight glove path). Each: check whether it shows in the recompiled code, and correct it there with a narrow patch where it does. |

### PD167–PD177 outcomes (2026-12-09)

Source: branch `recomp`, commits `2826c714` (PD167), `34e3461f` (PD168–PD172, PD174), `bf0950e1` (PD175, PD176),
`9193a8ce` (PD173), `d2ecf85f` (PD177); the game module rebuilt with `npm run recomp:build` at each hook change. Checks
on the dev server (`npx vite`, port 5174) in the app's browser pane and with `tools/recomp/run-headless.mjs`; no real
device, no production build yet. Where the implementation differs from the proposal, it says so.

- **PD167 (`recomp/host/skip.js`, `recomp/web/skip.js`).** Browser: holding E filled half the ring at 1 s; the intro
  started about 2.2 s after the hold began. A fresh hold in the intro reached the main menu; after a reload the logos
  were skipped by themselves; a touch press in the intro reached the menu within 100 ms, the menu clean afterwards.
  Headless: the intro starts at present 801 (24.6 s) without a skip and at present 52 with one.
- **PD168.** Headless: with the ini line `0x55a0d8` = 1, without it 0. Browser: after 1.2 s of Right in level 1 Kao faced
  the screen's right and the camera had turned after him. Not compared side by side with tank controls.
- **PD169 — differs from the proposal.** Offering only the 32-bit texture formats left the menu logo and labels
  invisible: the three alpha textures of the menu (one ARGB4444, two ARGB1555) arrived with alpha 0. The host now
  offers RGB888X, ARGB1555, ARGB4444 (`dx6.js`, `host.textures32`), so opaque textures are 32-bit (237 distinct red
  values at the menu against 46) and alpha textures stay 16-bit as the art needs; `BPP=32`. Browser: the menu renders
  correctly.
- **PD170.** Browser: with the page held (`CTRL.PAUSED`) for 3 s the game drew 1 frame, then went on at 60 fps; the
  held time is taken off the game's and the sound clocks (`worker.js`). A window blur in level 1 opened the game's own
  pause menu (flag `0x557d40` 1; level flag `0x55b07c` = 1 is the "in a level" test). The Escape is held until the
  game has drawn three more frames, so a held game thread still sees it.
- **PD171.** More than 80 ms between presents: the rest goes to `clock.offsetUs` (game time only; `rdtsc` now reads
  `gameUs()` like `timeGetTime`). Not measured on a slow device.
- **PD172 — differs from the proposal.** `Rate` stays 22,050; the loader cap is real here (`0x49d800`), so a wrap of
  the converter `0x4a64e0` (`recomp/host/effect-rate.js`) asks for the file's own rate and marks the buffer with the
  ratio (`dsound.js` scale), so the game's frequencies keep their meaning. Headless: three level-1 buffers at 44,100
  instead of 22,050. Not listened to.
- **PD173 — investigated, then implemented as an option.** `0x495230` sets focal lengths width·0.5 and height·0.625
  (or both from a FOV), the clip slopes `0x5b45c0/c4` and, through `0x472040`, the view planes `0x57d6a8..` that
  `0x4a5800` culls with; a wide mode therefore stretches the 4:3 view. A wrap (`recomp/host/widescreen.js`) divides
  the x focal length and clip slope by e = 3w/4h and turns the two side planes to e times their slope; the host lists
  one more mode, the window's shape at 480 lines. Headless at 854×480: focal 320/300, clip 0.749, side plane
  (0.600, −0.800); at 640×480 unchanged (320/300, 1, 0.707). Browser at 854×480: the menu scene and level 1 show more
  at the sides with the original vertical view. The 2D stays as the game lays it out: 37 functions scale it to the
  mode's width (`0x632c88`), so menu text is drawn 1.33 times wider. Hence opt-in, Options → Widescreen, next start.
- **PD174 (`recomp/web/options.js`, `settings.js`).** Browser: the ⚙ button shows in menus only; the dialog opened;
  picture scale 1 applied at once and back to auto (2); volume stored; the save export lists `current.sav`. Fullscreen
  and the dead zone with a real controller not checked.
- **PD175.** Browser, `WEBGL_lose_context`: the page said the graphics were reset; after `restoreContext` 15 of 15
  textures were back and the menu drew correctly. (A first run restored 1 of 15: the re-upload ran while still marked
  lost; fixed before the commit.)
- **PD176.** Browser: Exit from the main menu shows the end screen with Play again. On the way the game had raised
  "Couldnt release DirectSound object !" (`0x49c8a0` requires `IDirectSound::Release` to return 0): the host's
  `DirectSoundCreate` added a second reference to an object that already starts at one. Host correction: one reference
  per creation, as Windows; Exit is then clean.
- **PD177 (`recomp/host/menu-pointer.js`).** The menu page is the 0x34-byte row table at `*0x55ac40` with the
  selection at `0x55ac3c`; `0x4594f0` draws the rows through `0x457bf0` at their y; `0x458a90` moves on newly pressed
  Up/Down and activates on Enter, polling key state. A wrap of the two draw functions keeps the rows' y; the pointer
  presses Up/Down (two frames each) until the row is selected, and a click presses Enter, so sounds, callbacks and
  skipped rows stay the original's. World map: pictures at `0x645250 + 0x110·i` (screen x, y, w, h; +0x14 unlocked),
  neighbour table `0x4dfe44` used by `0x4aea00`; a click on an unlocked level presses the shortest key path, then
  Enter. Browser: hover selected Options and Exit; a click on New game opened the difficulty page, Normal started
  level 1, Back to map in the pause menu opened the map, a click on a locked level did nothing, a click on level 1
  started it. With the 1.x-earned level-10 save (`evidence/browser/earned-level10-crp-slot0.sav`, as `current.sav` in the
  test profile) a click on level 4 from level 8 moved the selection over the map's links (frames show 10, 12, 5) and
  started level 4 (its tree-tunnel start, `docs/level04-playthrough.md`).

### PD178 outcome (2026-12-09)

Each 1.x correction was checked against the original code (attempt-0005 C and assembly); all of them can show in the
recompiled game, class11 only with a degenerate descriptor (none known in the shipped data). Implemented as wraps of
the functions concerned (`recomp/host/defects.js`, `GAME_HOOKS` in `tools/recomp/build.py`) and one renderer rule.
Each changes only the defective value. The original code, addresses and offsets are in the module's comments.

| Defect (1.x) | Shows here | Correction |
| --- | --- | --- |
| Sky sprite corner 3 UV (`0x4a2190`) | every sun, moon, nebula | after the body, corner 3 = (0, 255) |
| Character reflection RGB (`0x43c040` → `0x494f00` at `0x43c275`) | reflections on reflective floors (black from fresh pages, heap bytes after reuse) | the mirror's vertices take the lit RGB of the projected buffer |
| Proxy reflection buffer (`0x4aa480` → `0x46d8f0` at `0x4aa669`, `0x4aa6c7`) | missing reflection of deformed or exploding vehicle proxies | `0x46d8f0` gets the mirror at +0x3c for those calls; its cull state 2 ↔ 3 through a thunk in `*0x5ccda8` during the call |
| Light slots (`0x499eb0`, PD006) | freed slots keep lighting | a freed slot is off with radius 0 |
| Keyed fade (PD009) | keyed textures (rdx6 mode 1, ARGB1555) fading with SRCALPHA show nothing | renderer: key test on the texture alone, blend on diffuse alpha, only for that state combination |
| Class4 lifetime (`0x4764e0`, `0x477a10`, `0x47b500` → `0x4794d0`) | always: removed on the first update | lifetime 100 after `0x4794d0` |
| Class28 anvil (`0x41de70` descriptor +0x38..+0x40) | stack bytes as the first pose | fields 0; billboards with a non-finite pose not drawn until the original update rebuilds it |
| Class45 stars (`0x48e7d0`) | heap bytes as age and index | both 0 for the init during `0x4794d0` |
| Class35 snowboard (`0x48a170`) | a stack leftover for marks, sound and ribbon after detachment | with no vehicle only the first step (`0x474910`) until removal |
| Class11 ring (`0x47e730`) | degenerate descriptor only | a mesh with a non-finite scale not drawn |
| Glove path (`0x465cb0`) | at a = 0, b = 0, b/a below ~1e-8: 5 ticks (the recomp's 53-bit x87 is exact elsewhere) | those cases only: the finite limit or the asinh form, original quantization and minimum |

Checks (module rebuilt, all ten wraps bound per the build log):
- Headless, level 1, 7,000 and 14,000 frames with forward, jumps, turns and punches: no failure; of the counters
  (`host.defectStats`) only the sky correction fired (once). The other corrections need events these runs did not
  reach (enemy effects, lights being freed, reflective floors, the glove, the snowboard); they are not exercised yet.
- Browser: the main menu and level 1 (from the map, by click) render as before.
- Not checked: any image of a corrected effect; the keyed-fade rule on the butterflies (`motyl1/2`); the cull thunk
  re-entering `m.call` (exercised only when a deformed proxy is reflected). The glove arithmetic was checked by the
  research against 300,000 Python double-precision cases, not in the game.

## PD179–PD183 — Recompiled port: defects found in testing after 2.1.0 (2026-12-09)

**Recorded after the PD179–PD181 edits, before the PD182–PD183 edits.** At the user's report ("Skip does not work with
a controller, and the intro and menu music keep repeating. Do more bug testing to reveal other bugs that weren't caught
yet like these."). Build under test: branch `recomp` at `adc778d2` (v2.1.0) plus these edits, dev server.

| Record | Defect | Evidence | Proposed action |
| --- | --- | --- | --- |
| PD179 | Music repeats (port defect, since the recompiled port's first music) | The music is two mono rings of 80,000 bytes at 44,100 Hz (`0x4065d0` creates both with `0x49ca50`; `0x406b00` pans them -10000 and +10000). The thread `0x406d70` refills both every 20,000 bytes, but only the first ring has notify positions. `dsound.js` streamed only buffers with notify positions; the second ring was played as a plain looping buffer and re-uploaded whole (a `data` message every ~450 ms, 119 in 40 s), so the right channel repeated its first 0.9 s while the left played on. The streamed left ring itself had no repeats (2 KB windows at every lag up to 1.2 MB, 137 s captured). | A looping buffer the game writes again (Unlock) while it plays becomes a stream like the notified ring; streams carry their pan. |
| PD180 | Skip with a controller (port omission, PD167) | The skip control (`src/platform/movie-skip.js`) listens to keys and pointers only; a gamepad's buttons reach only the game. | Holding A or Start for 2 s skips as E does (`recomp/web/skip.js`); a button already down when a group begins counts after it is let go. |
| PD181 | Music overlapped after a logo skip (port defect) | While the logos are skipped the clock runs 100× and the stream sends far more than real time; the page queues it up to 0.5 s ahead and restarts, so ~1.1 s of music was queued over itself (2 restarts at the skip in the capture). | While the page holds the sound back (muted) stream pieces are dropped. |
| PD182 | A held A activates the first menu row by itself (port defect, PD163) | Headless with the browser profile's save and joystick button 0 held across the film skip: at present 953 the film ends and the main menu is built in the same frame (`0x557d40` 0 → 1); `dinput.js` turns button 0 into Enter as soon as the menu flag is set, so Enter is newly pressed in the menu's first frame and "Continue" (`0x449b50`) runs, which then freezes (PD183). Also without the freeze a held button should not choose a row the player has not seen. | The A → Enter mapping in menus takes only a press made while a menu is up: a button held from before counts after it is let go. |
| PD183 | Enter in a menu's first frame freezes the game (original defect) | `0x44aad0`: while `0x632cb4` is 0 it runs, on the first frame after a reset (`0x557d3c` = 0), the menu input `0x4485b0`, then waits for the next 8 ms tick: `do t = 0x4a4cb0() - [0x557d3c] while t < 1` (`0x44b2b1`). "Continue" (`0x449b50` at `0x449ca1`..`0x449ca7`) sets `0x632cb4` and stops the timer (`0x4a4d50`: `0x628bd0` = 1), after which `0x4a4cb0` returns the stopped value forever, so the wait never ends (traced: the loop calls only `0x4a4cb0`, no API, no rdtsc). In the original this needs Enter newly pressed in exactly that frame (e.g. pressed right as a skipped film gives way to the menu); `0x632cb4` makes later frames skip the block. | Wrap `0x4a4cb0`: called from that wait (return address `0x44b2b6`) with the timer stopped (`0x628bd0` or `0x628bd4` set) and no tick left in the stopped value (it would never change), it returns `[0x557d3c] + 1` (one tick) instead. Nothing else changes; the original never leaves that state otherwise. |

**Added during the edits (recorded after them):**

| Record | Defect | Evidence | Action taken |
| --- | --- | --- | --- |
| PD184 | A does not start a level on the world map (port omission, PD163) | The map (`0x4aea00`, `0x6473cc` set, no menu flag) reads only the arrows and Enter (`0x4588f0`: key `0x1c` down and newest key `0x55a6b0` = `0x1c`), so the A → Enter mapping, made for the menu flag only, did nothing there. Headless on the map with the profile's save: Enter, button 0, Enter + button 0 each start the level; any of them with Space (the pad's A also pressed KeyJUMP) does not. | `dinput.js`: the A → Enter and stick → arrows mappings apply on the map too (PD182's fresh-press rule included); `gamepad.js`: in a menu or on the map A is not also Space. |
| PD185 | Stale music at each music start (port defect, PD179's streams and the notified ring) | `0x406b00` restarts the music with Stop, SetCurrentPosition(0), refill, Play in one frame; the stream's read position and the last notify position kept the old cursor, so the next frame read the ring from there to the new cursor. Headless through film, menu, map and level start: reads of 18,554, 70,212 and 61,936 bytes (0.2–0.8 s of old ring data) at the three music starts. | Play and SetCurrentPosition set both to the new position (no notification for positions jumped over, as a sound card's cursor passes none); SetCurrentPosition no longer starts a plain sink play for a stream. With it: no read above 6,000 bytes in the same run. |

### PD179–PD185 outcomes (2026-12-09)

Source: branch `recomp` after `adc778d2`, uncommitted edits at the time of these checks; the game module rebuilt with
`npm run recomp:build` for PD183 (wrap `0x4a4cb0` bound per the build log). Checks: dev server in the app's browser
pane (a scripted gamepad through `navigator.getGamepads`, the browser profile's save from level 10) and
`tools/recomp/run-headless.mjs` with hook modules (the same save in the VFS, a stub sound sink). No real controller,
no real device, nothing heard: the audio checks read the messages the page's sound code receives.

- **PD179.** Browser, 5 s on the world map: buffers 14 and 15 each streamed 441,002 bytes (5.0 s at 88,200 B/s), pans
  -10000 and +10000; no `data` message. Earlier, 40 s of menu: 119 re-uploads of buffer 15 and no stream for it.
  Not done: avoiding the right ring's first ~0.45 s as a plain loop before its first refill makes it a stream.
- **PD180.** Browser: A held 2.3 s in the logos set the skip (ring filled at 1 s); A held 2.4 s in the intro reached
  the menu; 0.8 s in the intro did nothing.
- **PD181.** Code only (the page drops stream pieces while muted); not measured again after the edit.
- **PD182.** Headless (button 0 held from 60 to 200 frames after the intro starts, Escape at 150): the menu stays up,
  no row chosen, no freeze; before, a freeze at present 953. Browser: A held through the intro skip, menu up and
  unchanged 1.2 s later; a fresh A then opened the map, 60 frames per second.
- **PD183.** Headless, keyboard only (Enter down the moment the menu exists), with the same save: without the wrap the
  game spins at present 953 (the traced build counted 50 million function entries in that frame); with it the wrap
  fires once and the map comes up (`0x6473cc` = 2) and runs on. A normal "Continue" 100 frames later: no wrap call,
  the same states as the unpatched module.
- **PD184.** Headless on the map: Enter, button 0, Enter + button 0 start the level; with Space added none does.
  Browser: A on the map started the level (`CTRL.PLAY` 1, `CTRL.MAP` 0); with A held through the level start the
  Space word stayed 0; a fresh A in the level set it (source PAD).
- **PD185.** Headless through intro, menu, map and level start: without the change three ring reads of 18,554, 70,212
  and 61,936 bytes at the music starts; with it none above 6,000 bytes. Browser: no stream piece above 6,000 bytes
  from the intro to 3 s into level 1; music at real time through the level load.
- Tests: `tests/movie-skip.test.js`, `tests/intro-skip-lifecycle.test.js` 34/34 pass. The full `npm test` cannot run in
  this worktree: 187 of 1,313 fail on the 1.x port's generated assets (`public/assets`, `extracted/`), which only the
  main checkout has.

## PD186 — Silent game when the browser held the sound back (port defect, 2026-12-09)

**Recorded with the edit.** The user reported that 2.1.1 played no audio at all in their Chromium window. Not
reproduced: in the app's browser pane the live 2.1.1 plays (AudioContext `running`, output RMS 0.16, both music
halves streaming at real time), but that pane lets pages start sound without a click, so it cannot show Chromium's
autoplay rule. The user's window could not be inspected (Claude in Chrome not connected). **The cause in the user's
window is not established.**

Found in the code: the page creates and resumes its AudioContext only in the Play click (`play()`) and when a hidden
tab becomes visible. With `?autostart` (no click) or any start the browser does not count as a user activation, a
Chromium context stays `suspended`, and nothing resumes it: the game is silent for the whole visit.

Correction (`recomp/web/main.js`, `audio.js` `contextState()`): after the start, the next click, tap or key press
resumes a suspended context, and while it is suspended (page visible, not after Exit) the status line says "Click or
press a key to turn on the sound". Check (dev server, pane): context suspended by hand → the hint within 1 s; a Shift
press → `running`, hint gone. Not checked in a standard Chromium or in the user's window.


## PD187 — The picture's shape follows the screen (browser adaptation, 2026-12-09)

**Recorded before the edit.** At the user's request ("Make the game work on every screen aspect ratio automatically.
Test widescreen, ultrawide and phone portrait at minimum."). Builds on PD173 (widescreen, opt-in until now).

What there is: the game's display mode is chosen at its start (kao.ini width and height); PD173 adds a mode of the
window's shape, 480 lines, between 4:3 and 21:9, with the original vertical view; `gl-renderer.js` `show()` fits the
mode's picture into the canvas with black bars. The game's own 2D (menus, counters) is scaled by the mode's width/640
across 37 functions: from 4:3 it is stretched sideways (at 21:9 by 1.75; seen in a 1120×480 capture of the main menu).
The canvas is `100vw` × `100vh`; on phones `100vh` is the tallest viewport, taller than the visible area while the
browser's bars show.

Proposed:
- A new setting `aspect`: `auto` (default) picks the wide mode from the window's shape at the start; `4:3` keeps the
  original mode. A stored `wide` of earlier versions is read once: `true` stays auto, `false` (the old default, not a
  choice) also becomes auto.
- Shapes wider than 21:9 (32:9 and beyond) get the 21:9 mode with bars at the sides, so the game's sideways 2D
  stretch stays at most 1.75. Shapes narrower than 4:3 (phones held upright) get the 4:3 mode across the full width,
  bars above and below, where the touch controls sit.
- The canvas fills the visible viewport (`100dvh`/`100dvw`, with the old units as fallback).
- The mode is fixed for a run (the original picks it once); a window turned or resized later is fitted with bars.
- Not proposed here: correcting the game's sideways 2D stretch (a correction in the 2D drawing code, to be
  investigated separately).

### PD187 outcome

Implemented as proposed (`recomp/web/settings.js` `aspect`, `options.js`, `recomp.html` Options select and canvas
`100dvw`/`100dvh`, `main.js` measures the canvas for the mode). Mode per screen (source check of `wideMode`):
1280×720 → 854×480; 2560×1080 and 3440×1440 → 1120×480; 5120×1440 (32:9) → 1120×480; 812×375 → 1040×480;
375×812 and 1024×768 → 640×480.

Browser checks (dev server, app pane, emulated viewports; pane screenshots unavailable, so frames were saved from the
renderer and the fit taken from `show()`'s formula):
- 16:9 (1280×720): mode 854×480, fills the window; main menu correct, 3D wider, vertical view unchanged. A stored
  `wide:false` of an earlier version gave the automatic mode.
- 21:9 (1680×720): mode 1120×480, fills the window; main menu, and a level (Continue → map → level) with the counters
  in the corners and the sides of the scene drawn (no culling at the edges).
- 32:9 (1920×540): mode 1120×480, picture 1260×540 at x 330, bars at the sides.
- Phone upright (375×812, mobile emulation, touch on): mode 640×480, picture 375×281 at y 265; touch buttons
  (y 10–94) and stick/pad (y 600–790) in the bars, off the picture; a level started and ran.
- Phone sideways (812×375): mode 1040×480, fills the screen.
- Options → 4:3 (original): mode 640×480 at 812×375.

Not checked: a real phone, real ultrawide monitor, or a window turned or resized during a run beyond the fit with bars
(the mode stays the one of the start, as the original's). Remaining (unchanged, not part of PD187): the game's 2D is
stretched sideways by mode width/640 (1.75 at 21:9); on narrow touch screens the ⚙ (menus only) covers the last
button of the touch row.


## PD188 — The game's 2D keeps its 4:3 shape in a wide mode (browser adaptation, 2026-12-09)

**Recorded before the edit.** The user: "The hud seems stretched at 16:9 after this change. Fix that, and learn from the
previous Kao port and the other ports where we made the same changes."

What the original does (read: kao.exe; survey of every call at 640×480, scratch build with wraps on the primitives):
- The game's 2D goes through two primitives on the 640×480 layout: `0x4938b0`(x, y, w, h: int, colour, texture, u0,
  v0, u1, v1) and `0x493ab0` (the same as floats). Both multiply x and w by width/640 and y and h by height/480. A
  third, `0x493c70` (an untextured rectangle), has no caller. So in a wide mode every bitmap is width/640 times wider
  and no higher (1.33 at 16:9, 1.75 at 21:9), and its place is stretched the same way.
- Text is `0x457bf0`(text, x, y, sx, sy, align 0 centred / 1 left / 2 right, …): one `0x493ab0` per letter from
  `0x457f0e`, so letters and their spacing are stretched too.
- Callers (return address → what): `0x41abfe` lives icon (0,10); `0x41ac7a` glove (300,410), `0x41ad07` coin
  (400,426), `0x41ad92` flag (520,410); `0x4540c5`/`0x45413e` heart backdrop and fill (582,8); `0x493e84` a row of
  40×40 icons from x 590 leftward at y 430; `0x40f389` the boss icons, centred; `0x45a070` and `0x4588c5` the menu logo
  290×290 at (175,−60); `0x45945c`/`0x45949a` and `0x459b2d`/`0x459b6e` a menu slider's bar and knob; `0x449209`,
  `0x449303`, `0x4493fa`, `0x44a4da`, `0x453ec5` untextured 640×480 dims and fades. HUD numbers: `0x457bf0` from
  `0x41ac42` (lives) and `0x41acc3`, `0x41ad52`, `0x41addc` (gloves, coins, flags).
- Full-screen pictures are resampled to width × height by `0x4479d0`: the loading picture (`0x451fad`, from
  `0x451ed0`, its texts at x 600 right-aligned from `0x4520aa`, `0x4520e2`) and the splash pictures (`0x453980`, from
  `0x4538e0`); `0x44bbb0` then copies that buffer to the screen. The startup logos (`0x4539d0`) are copied 1:1 and
  centred already.

What the earlier ports did: the 1.x port draws the HUD at 640×480 proportions on a wider layout with edge anchors
(lives left; heart, glove, coin, flag right; boss icons, timers, PAUSE centred). RedCat Spookkasteel's recomp
(`hudShape`, its research 11b) changes only the driver's copy of a bitmap's corners, by the caller's return address,
with x' = round(P s) + (x/s − P) u around a fixed point P per caller (an edge, the middle, or the bitmap's own middle),
leaves fades and backgrounds full-screen, and keeps the loading picture around the middle; A2 Racer 4 / Autobahn
move groups at draw time and restore the game's values afterwards.

Proposed (`recomp/host/hud-shape.js`, wraps on `0x4938b0`, `0x493ab0`, `0x457bf0`, `0x4479d0`; build.py hooks):
- With s = (width/640)/(height/480) > 1, a quad's x and w as passed are replaced by P + (x − P)/s and w/s for the
  call and restored after it: on screen it is its 4:3 size, as far from its fixed point as at 4:3. P per caller: 0 for
  the lives icon and number; 640 for the heart, glove, coin, flag and their numbers and the icon row (the 1.x port's
  anchors); 320 for the boss icons and the loading texts; the quad's own middle for the menu logo; the bar's middle
  for a slider's bar and knob; for every other text its own x (the point it is aligned to). Untextured full-screen
  quads (dims, fades) and callers not in the list are left as drawn and counted.
- The loading and splash pictures: resampled at 640×480 into the middle of the buffer, black at the sides.
- Not proposed: the world map (`0x4ad790` resamples its three pictures to the mode and cuts each level's pieces at
  screen-pixel rectangles; `0x4addf0` draws them; the pointer reads those rectangles), and the 3D screen positions
  `0x4a1900` / `0x4a2f80` compute from the width. Both stay as they are, recorded as open.

### PD188 outcome

Implemented as proposed (`recomp/host/hud-shape.js`; hooks `quad2di` 0x4938b0, `quad2df` 0x493ab0, `picture2d`
0x4479d0 in build.py, `menutext` existing; host flag `hudShape`, page `?hudshape=0` and headless `--no-hud-shape` to
compare). The picture's sides are written as the picture's own black (0, alpha 0 like its pixels).

Checks:
- Headless at 854×480 (save, film skip, menu, Continue, map, a level, pause; 3,600 frames): no caller left unlisted
  (`strangers` empty), 57,520 quads and 12,689 texts reshaped, both pictures; no error.
- Headless picture buffer at 854×480, row 240: the splash (0x453980) and loading (0x451fad) pictures from x 107 to 746
  (640 wide), black at both sides; the world map's three pictures (0x4ad8b2, 0x4ad968, 0x4ada1d) still the full width.
- Browser (dev server, app pane, frames saved from the renderer) at 16:9 (854×480) and 21:9 (1120×480): the HUD's
  icons and heart round, lives at the left edge, heart and the glove/coin/flag group at the right edge, numbers next to
  their icons; the main menu's and the pause menu's logo and text at their 4:3 shape around the middle; the map's
  counters at their 4:3 shape. The loading screen passed too fast to be captured in the browser.
- 4:3 and upright phones (640×480 mode): s = 1, nothing is changed (source).

Not changed (open): the world map's picture is still stretched to the mode (0x4ad790/0x4addf0, see the proposal); the
3D screen positions of 0x4a1900/0x4a2f80; a boss level, the options' slider and the race/ride timers were not on
screen in these runs (their anchors are from the code only).

## PD189 — The music stream heard twice in short stretches (port defect, 2026-12-09)

**Recorded before the edit.** The user: "Investigate if there's still sound issues, especially with the menu on all
browsers you can test" and "Fix all issues you notice".

Found (dev server, Playwright driving Chromium 145 (Playwright's), Google Chrome 158 and Chromium 158 (the host's),
a real click on Play, the film skipped, 25 s in the main menu, every `AudioBufferSourceNode.start` logged):
- The music's two rings (dsound.js pumpStreams, one piece per ring per frame) are scheduled by the sink each on its
  own `b.next`. In the menu their lead over the context's clock settles at 300–470 ms with frame jitter, just below
  the sink's "more than 0.5 s ahead: start again at +0.12 s" rule; when it passes it, the ring is rescheduled *earlier*,
  over the ~0.35 s already queued: that stretch of music plays twice at once. Counted as chains of pieces that follow
  on each other: 8–10 per 27 s in each Chromium (2 would be none), so 3–4 such restarts per ring.
- A ring is restarted on its own, so after one the left and right halves can be out of step.
- A ring first played as an ordinary looping buffer (its effect graph to the effects tap) keeps that graph when it
  becomes a stream, so the music is measured as an effect (`effectsRms` equal to `musicRms` throughout).
- Context `running` after the click in all three; the menu's Up/Down sounds play; no console error but two 404s.

Proposed (`recomp/web/audio.js`, `recomp/host/dsound.js`, `recomp/web/worker.js`): pumpStreams numbers each pump;
the sink keeps one clock for all streams, and the pieces of one pump start together. The clock is started again only
when it ran dry (a gap, as before); when it is more than 1 s ahead a pump's pieces are dropped (a skip) instead of
being played over queued sound. A stream gets a graph of its own to the music tap. Firefox and WebKit to be checked as
far as they can be run here.

### PD189 outcome

Implemented as proposed, with one addition found while checking: the lead a restarted clock gets is the lead the
first pieces after it give, so a stall before a restart (the game's, or a page that receives the worker's messages
late) left the music up to 0.9 s behind. At a restart (where the sound breaks anyway) the sink now keeps only the
newest 0.35 s of what that batch brings, cutting from its start (`start(when, offset)`). The restart lead is 0.2 s
(0.12 s left Firefox at 31 ms from running dry).

Checks: the same route in each browser (a real click on Play, hold E through the film, 25 s in the main menu, then
Down, Down, Up held 100 ms each); every `AudioBufferSourceNode.start` logged; "chains" are runs of pieces that follow
on each other exactly (2 = each ring unbroken):

| Browser (driver) | context | chains | breaks | pumps L+R together | lead in the menu | menu sounds |
|---|---|---|---|---|---|---|
| Chromium 145 (Playwright's) | running | 4 | 1, 0.19 s, 0.5 s after the menu shows | all 507 | 0.35–0.39 s | yes |
| Google Chrome 158 (host, Playwright) | running | 4 | 1, 0.24 s, idem | all 502 | 0.42–0.47 s | 3 of 3 |
| Firefox 161 (host, WebDriver BiDi) | running | 2 | none | all 1,505 | 0.12–0.13 s | 3 of 3 |
| WebKitGTK 2.51.4 MiniBrowser (Playwright's, WebDriver) | running | 2 | none | all 1,505 | 0.14 s | 3 of 3 |
| The app's pane (Electron, Chrome 156; window hidden) | running | 2 | none | all 1,200 | 0.70–0.76 s | 3 of 3 |

Before the change the three Chromium builds had 8–10 chains in 27 s with leads to 0.5 s (restarts over queued
sound), and the music was measured on the effects tap. After it the music is on the music tap and the effects tap is
silent in the menu. Not established: listening (all of it is schedule and level data); Safari on macOS/iOS (WebKitGTK
is the same engine, not the same audio backend); Chrome's autoplay rule in a visible window of the user (the
harness's click is a real input event; the app's pane allows sound without one).

Observed and not changed: in the two headless Chromium runs the game's worker stops for about 0.28 s once, half a
second after the main menu appears (a 5 ms piece, then nothing, then one piece of 0.3 s: the play cursor's catch-up),
which empties the queue: one break of about 0.2 s in the menu music's first second. Firefox, WebKit and the pane had
none there.

## PD190 — The page's icon, and the touch row under the ⚙ (browser adaptation, 2026-12-09)

**Recorded with the edit** (found in the PD187/PD189 checks):
- Every browser asked for `/favicon.ico`, which is not on the site (404 on the dev server and live). The 1.x port's
  page used the game's own icon (kao.exe RT_GROUP_ICON, `tools/native/export_icon.py`). `tools/recomp/package.mjs` now
  writes it as `kao.ico` next to the page, and the page links it.
- On a narrow touch screen (375 px) the ⚙ (shown in the game's menus) lay over the touch row's last button. While
  the ⚙ is shown the row now keeps 54 px clear on the right. Check (pane, 375×812 mobile emulation, main menu): no
  touch button overlaps the ⚙.

## PD191 — The world map keeps its 4:3 shape in a wide mode (browser adaptation, 2026-12-09)

**Recorded with the edit** (the part PD188 left open). Read: 0x4ad790 resamples three 768×576 pictures to the mode
through 0x4479d0 (calls at 0x4ad8b2: the map, kept at 0x6473c8; 0x4ad968 and 0x4ada1d: two other looks of it). For
each of 0x6473c0 levels it keeps a rectangle in screen pixels at 0x645250 + 0x110 i (x, y, w, h) and copies the
three pictures' part there to +0x1c, +0x18 and +0x20. 0x4addf0 copies a level's part back into the map (pitch: the
mode's width, 0x632c88); 0x4ae130 copies the map to the screen and writes its numbers through 0x457bf0.

Change (`recomp/host/hud-shape.js`, hooks `mapbuild` 0x4ad790 and `mapdraw` 0x4ae130 in `tools/recomp/build.py`):
the three map pictures go through the PD188 picture path (4:3 in the middle, black at the sides); after 0x4ad790
each level's rectangle is moved to the same place in the 4:3 picture and its three parts are taken again from the
4:3 pictures; text written while 0x4ae130 runs keeps its shape around the middle. In 4:3 nothing changes.

Check (the app's pane, 1280×720 → mode 854×480, main menu → Continue → map, then Right): the map at x 107..746 with
black sides, the parts and the selected level's frame on their pictures before and after the move, the numbers
unstretched. The pointer reads the same rectangles (menu-pointer.js), so its hit areas follow; a click on a level
was not tried. Not checked: 21:9, and a mode change while the map is up.

## PD192 — No coloured line along the picture's edges at a picture scale above 1 (renderer, 2026-12-10)

**Proposed** (reported: a blue border around the picture in a level). Found: the renderer draws into a framebuffer of
the mode times `scale` (Options → picture, `auto` = ceil(window height / 480), 2–4 on usual screens). The 3D vertex
shader maps Direct3D's pixel centres (integer coordinates) to GL's with a shift of +0.5 *game* pixel
(`recomp/render/gl-renderer.js` VS3D). At scale 1 that is exact; at scale s the game's full-screen geometry
(0..width) then starts 0.5·s texels in, so the first 1 (scale 2, 3) or 2 (scale 4) texel rows at the top and columns
at the left keep the clear colour (a level's sky/fog: blue in the ice levels; measured at scale 3 in the first level:
framebuffer row 0 = (200,200,200), canvas column 0 a 50/50 mix of it). The present pass samples the framebuffer with
the texture's default REPEAT wrap, so where the picture is magnified the line also reaches the opposite edges.
Change: the shift becomes half a framebuffer texel, 0.5/scale game pixel (unchanged at scale 1: the original
rasterisation), and the framebuffer texture gets CLAMP_TO_EDGE. The game's 2D path (rect edges) is not affected.

### PD192 outcome

Implemented with two additions found while checking:
- Row 0 stayed (200,200,200) with the shift at half a texel. The frame's ops show the game filling the whole screen
  0xFFC8C8C8 each frame (`fill` 0..854 × 0..480), then drawing its 3D from y = 0. With texel centres on the
  game's integer edges, GL's tie-break (under the y flip) left the top row out where Direct3D's top-left rule takes
  it in. This tie also existed at scale 1 (row 0 never covered by the 3D before this change). The shift is now
  (0.5 − 1/16) texel: a centre on an edge is inside on the left/top, outside on the right/bottom, as in Direct3D.
- The game clips its 3D to x ≤ width − 0.25 and y ≤ 479.75 (measured: largest vertex x 853.75, y 479.75 at
  854×480; smallest 0). At scale 4 no shift covers both the first and the last texel, so above scale 1 the mapping
  is also stretched by half a texel over the width and height (`uStretch`); scale 1 stays a pure shift.

Check (the app's pane, 1280×720 → mode 854×480, first ice level, the framebuffer read back at full resolution after
`setScale` 4, 3, 2, 1): no edge pixel of the fill colour on any of the four edges at any scale (before: top row and
left column at scales 2–3; at scale 4 also the right column and bottom row after the first step); the outer row or
column differs from the 4th one in by the same amount as rows inside do. Not checked: other levels, a 4:3 mode,
other browsers (the shader change is plain GLSL ES 3.0).

## PD193 — 3D resolution, render scale and MSAA settings (browser adaptation, 2026-12-10)

**Proposed** (requested: MSAA and a resolution slider as in the A2 Racer 4 port). Model: A2 Racer 4
(`source/settings.js`, `source/ui/settings-panel.js`): a 3D resolution select (`auto` = the screen's own pixels, or a
preset height) and a render scale slider 25–200 % in steps of 5 that multiplies it, with the effective size and a
GPU-limit note shown; A2 left out the MSAA of its reference, RedCat SuperKarts, whose recomp
(`source/render/gl-renderer.js`, `source/menu/settings.js`) has it: off by default, 2×/4×/8×, the largest count both
the colour and the depth buffer support up to the request (`chooseMultisampleCount`), said in the dialog when it
falls back.

Here (all page-side; the game and its 640×480 layout are not touched): the Options' "Picture" select (`scale`:
auto = ceil(canvas height / 480), or 1–4 × the mode) becomes
- `resolution`: `auto` (the picture's height in screen pixels, as shown: the canvas height, or less with bars above
  and below) or 480 (original), 720, 960, 1080, 1440, 1920, 2160 lines; an old `scale` n is taken over as 480·n;
- `renderScale`: 25–200 %, default 100;
- `msaa`: 0 (off, default), 2, 4, 8.
The framebuffer is the game's mode (W×480) times height/480, any fraction, within the GPU's largest texture and
renderbuffer side. With MSAA the game draws into multisampled colour and depth renderbuffers (they keep their content
between frames, as the back buffer the game draws into does: nothing reads it within a frame), resolved into the
framebuffer texture once per frame before it is shown or read. The 3D vertex mapping of PD192 is kept, per axis
(half a texel, the half-texel stretch above the original size). `?scale=` stays for checks.

### PD193 outcome

Implemented as proposed (`recomp/render/gl-renderer.js` plan/target/resolve/info, `recomp/web/settings.js`,
`recomp/web/options.js`, `recomp.html`, `recomp/web/main.js`), with two changes found while checking:
- PD192's half-texel stretch made up for the game's clip (width − 0.25) only up to about 5.7 times the mode: at 2160p
  × 200 % (7686×4320) 12,008 edge pixels kept the fill colour. And MSAA samples lie off the texel centres, so a
  shift that leaves the first centre just inside still leaves samples out: one fill-colour pixel at (0,0) at 1080p
  with 2× MSAA. Now only at the mode's own size without MSAA is the original mapping used (centres at integer
  coordinates, top-left rule, PD192); at every other size and with MSAA the game's clip 0..width−0.25 ×
  0..height−0.25 is mapped exactly onto the whole buffer.
- The Options dialog was wider than its box (a horizontal scrollbar, the Export button cut off) before this change:
  the export row's select took the width of its longest save name. Selects in a row may now shrink (`min-width: 0`).

Checks (the app's pane, Electron Chromium 156, 1280×720 → mode 854×480, first ice level, settings changed through the
Options form as a player would; GPU offers 2, 4, 8 samples):
- size: auto 100 % → 1280×719 (the picture's height as shown, one row of letterbox rounding), auto 50 % → 640×360,
  auto 150 % → 1920×1079, 480p → 854×480, 1080p → 1922×1080, 1080p 200 % → 3843×2160, 2160p 200 % → 7686×4320
  (not limited: the GPU's side limit is larger), 720p 25 % → 320×180; the dialog's line names the size and samples;
  `gl.getError()` 0 after each;
- edges, after the change: framebuffer read at full size for 10 combinations (480p with 0/4/8×, auto with 0/2×,
  1080p 2×, 1080p 125 % 8×, 2160p 200 % 8×, 720p 25 % with 0/4×): no pixel of the fill colour on any edge, and the
  outer row/column is not nearer to it than the third one in;
- MSAA: on a paused frame (two grabs 0.5 s apart differ in 0 pixels) 4× changes 2,744 of 920,320 pixels, on polygon
  edges (Kao's outline: the stair steps are smoothed; the 2D pause text is unchanged);
- settings: an old `scale` 3 / 1 / 'auto' loads as 1440 / 480 / auto; out-of-range values fall back or are clamped
  to steps of 5; a saved set reloads into the form.
Not checked: Firefox and WebKit (the WebGL2 calls used — `renderbufferStorageMultisample`, `blitFramebuffer`,
`getInternalformatParameter` — are standard WebGL2), a GPU without MSAA (its note is in the dialog code, not seen),
a real phone, frame rate at large sizes.

## PD194 — The game's heap reuses freed memory of any size (host, 2026-12-10)

**Proposed** (requested: is the heap enough to finish the game, and does it fill up over time). Found: the host's
`Heap` (`recomp/host/win32.js`, behind HeapAlloc/LocalAlloc/GlobalAlloc and their Free/ReAlloc) takes new blocks
from a bump pointer above 0x01800000 and keeps freed blocks in lists by exact size, reused only for that same size;
neighbours are never merged and the top never comes down. VirtualAlloc takes 64 KB-rounded blocks down from the 192 MB
limit (`MEM_PAGES` 3072) and VirtualFree gives nothing back. Measured (headless, `scratchpad/memcheck.mjs`: the
check save, Continue, then each of the map's 31 levels entered in turn from the map, 600 frames in it, pause → back
to the map): the game's own use stays at 26–30 MB, but the bump top climbs 5–17 MB per level (49 MB at the map, 66
after the first level, 163 after the 21st), with 133 MB lying in free lists of the wrong sizes; entering the 22nd
(index 21) fails with "out of game memory". So the campaign cannot be finished in one session (Win32's heap reuses
and merges freed memory; the original never had this limit).
Change: the heap becomes a boundary-tag allocator: blocks split to the size asked for, freed blocks merge with free
neighbours, a free block at the top lowers the top, free blocks are found by size class (best of the first class
that fits). Same header (capacity at p−16, requested size at p−12, HeapSize), same 16-byte alignment, same
contents rule (zeroed only when asked: freed memory is handed out again with what it held, as Win32 does).
VirtualFree with MEM_RELEASE returns the block for reuse by a later VirtualAlloc of a size it holds.

### PD194 outcome

Implemented as proposed (`recomp/host/win32.js` `Heap`, `VirtualFree` MEM_RELEASE); `tools/recomp/check-heap.mjs`
added (40 rounds × 3,000 mixed allocations with zeroing and realloc, 97 % freed per round: no misalignment, overlap,
lost or unzeroed data; the top stays at 13.6–13.8 MB over the rounds; freeing everything empties the heap).

Checks:
- headless, the same route as the proposal's measurement, all 31 map levels twice in one session (62 entries,
  60,447 frames): no failure; the top 25 MB at the map and 27.6–33.2 MB in the levels, flat from the first round to
  the second (before: 163 MB at level 21, then out of memory); room left at least 131.8 MB of the 168 MB between
  the heap base and the VirtualAlloc blocks (3 MB, one block, no growth); the game's own use per level the same in
  both rounds (for example level 21: 28.4 MB both times, level 25: 31.0 MB), so the game itself does not leak;
- headless, page side (31 levels twice, 300 frames each): live textures back on the map at most 69 (2.0 MB of
  pixels) and sound buffers 103–140 (6.0–7.1 MB), flat over both rounds; these are the upload/free and
  data/free messages the page's renderer (with its kept copies for a lost context) and sound sink act on;
- browser (the app's pane): Continue → map → first level, 917 frames while running, no errors.
Not established: a played-through campaign (the route enters each map level from the map and leaves it through the
pause menu after 10–20 s; full campaign validation stays stopped); memory inside each level's later parts; the
browser's own JavaScript heap over hours.

## PD195 — Android Chrome: visible skip, touch controls beside the picture (browser adaptation, 2026-12-12)

**Proposal (at the user's request: "Test the port on Android browser and fix all bugs you come across"; the user
reported that no skip button showed in Chrome on Android).** Found on the Android emulator (AVD Medium_Phone_API_36.1,
x86_64, Chrome 158, 1080×2400 at 420 dpi, adb/CDP touch events) with build `9c76570a` plus this work:
1. No skip control on a touch screen: the 1.x control (`src/platform/movie-skip.js`) hides its button in tap mode and
   only a tap on the picture skips, so a phone showed nothing to press. Show it there as "Tap to skip" (ring without the
   E); a tap on it or anywhere on the picture skips at once, as before.
2. The touch buttons (stick, Jump, Pause, …) were shown over the start screen, the logos and the films, and the skip
   control lay under Jump. Hide them while the start screen, the logos or a film is up (`body.cutscene`, set from the
   worker's phase).
3. Landscape: the top row of buttons ran across the full width and covered the picture's top (the lives counter, the
   heart, menu text); started sideways, the wide mode filled all but ~100 px. With the touch controls on and a screen
   wider than 16:10, put the row into two columns of two rows in the side bars, Flag beside the ⚙, stick and pad 85 %
   and 82 %, and choose the picture's shape for the width between those columns (360 px less).
4. The Options dialog was taller than a sideways phone's view and its top was clipped: cap it at the view's height (it
   scrolls).
Unchanged: which parts one skip covers. One hold or tap skips the Titus splash and the X-Ray and Tate films together
(PD167, the 1.x port's PD035); the 3D intro (a film scene of the game) has its own skip, as in the 1.x port.

### PD195 outcome

Implemented in `recomp/web/skip.js`, `recomp/web/main.js` and `recomp.html`. Checks on the emulator (Chrome 158):
- first start with no logos stored: "Tap to skip" shown during the logos at bottom right with no touch buttons; one tap
  on the picture went to the intro (the seen flag stored); on the intro a tap on "Tap to skip" opened the main menu with
  the touch buttons back;
- portrait: menu → New game → Normal with the Jump button, first level; stick moves Kao, 60 fps, sound context running;
  Pause opens the game's pause menu; Home and back to Chrome: the game's pause menu (PD170), 60 fps, sound running;
- landscape (914×307 CSS px with Chrome's bars; 914×411 and 800×360 by emulated metrics): no button over the 4:3 picture
  or another button (800×360: Look 1 px); started sideways the mode is 1108×614 (picture 554 px wide) with all buttons
  in the bars; Options fits and its Close button is reachable;
- desktop (built-in pane): the intro shows "Skip E" as before; touch buttons hidden during it.
Not established: a real phone (GPU, fill rate, browser bars, notch insets), iPhone Safari, Firefox for Android;
fullscreen on the emulator (the request is granted but Chrome's bars stayed in this run).

## PD196 — kao.pak fetched ahead in parallel (browser adaptation, 2026-12-13)

**Proposal (at the user's request: "The game 3d intro cutscene renders and loads extremely slowly on mobile Android
chrome for me after skipping the other intros. Fix this", then "Same goes for starting a new game").** Measured on the
Android emulator (AVD Medium_Phone_API_36.1, Chrome 158) against the live 2.1.2 build (`0b21a9b2049d`), with the
browser cache cleared and the network throttled by CDP on the page and the game worker (100 ms latency, 20 Mbit/s),
logos marked as seen:
- the worker read `kao.pak` in 256 KB ranges with one synchronous request per missing range, one after another: 135
  requests of about 215 ms each; the intro scene alone touches 364 members (16.2 MB) in 62 pages over 32 separate
  runs, level 1 189 members (10.3 MB) in 79 pages over 45 runs (headless counts);
- the logos began at 17.6 s, the intro at 35.3 s, then ran at 0.1 fps with freezes of about 13 s;
- New game after the intro (left with Escape): no play within 120 s, a frame every ~6 s (see PD197);
- unthrottled with a warm cache the intro started 1.4 s after the logos at 57 fps, and with the CPU 4× throttled still
  56.7 fps: the cause is the round trips, not the CPU.
Change: the worker keeps the archive in 64 KB pages in shared memory (1,024 pages, 64 MB); the page fetches them, up
to 6 requests of up to 16 adjacent pages at a time. Read-ahead lists, recorded headless by a new tool
(`tools/recomp/pak-scenes.mjs`: start, intro, menu, New game on Normal, then every map level; a scene begins at the
first read of a member in another scene folder), are fetched at the start (start, intro, menu) and when the game
begins reading a scene's first member. A page the game waits for goes to the front of its list; a page not listed is
read at once by a synchronous request with the next 3. The game reads the same bytes; only when they arrive changes.

### PD196 outcome

Implemented in `recomp/web/pak.js` (new), `recomp/web/pak-scenes.json` (generated: 432 pages at the start, the
level New game enters 344 pages, 64 scenes), `tools/recomp/pak-scenes.mjs` (new), `recomp/web/worker.js` and
`recomp/web/main.js`. Changes made while measuring:
- pages up to 4 apart are joined into one run (fewer round trips: the start's list 19 runs instead of several hundred);
- the level New game enters (recorded: level.01, the first scene begun after Normal) is fetched when the intro film
  begins, not at the start: fetched at the start it competed with the start and the logo films (logos 18.2 s instead
  of 12.9 s);
- a page the game waits for moves only its own list forward, and pages fetched ahead are evicted after pages already
  read (no such eviction happened in the runs below: 0 dropped);
- a list was cut at 256 pages (the cap counted two numbers per page); fixed, so the start's 432 and level 1's 344
  pages are all fetched.
Checks (emulator, same throttle and cleared cache, `dist/site/` of this work served locally through `adb reverse`):
- intro: logos at 16.3 s, intro at 20.4–20.7 s, 59.8–60 fps through it, no freeze over 1 s (with PD197); the menu
  after it in 80 ms (live: 2.1 s); 110 requests, 821 pages (51.3 MB), none failed, all done 32 s after the start;
- New game after watching the intro: the level running 1.8 s after the first Enter (the probe's own 1.5 s between its
  two presses), no page waited for;
- New game with the intro left at once (Escape when it begins, so level 1 has only just started loading): play after
  3.8 s, a steady 60 fps from 5.8 s, one gap of 2.0 s;
- worker reader (Node, 3,000 random reads against the file, with and without failing requests): same bytes;
- desktop (built-in pane, unthrottled): logos, intro at 60 fps, 821 pages fetched, no console errors;
- headless `run-headless.mjs --frames 300`: unchanged (it reads the file directly).
Cost: the start fetches about 27 MB of the archive and the intro about 21.5 MB more for level 1, whether or not New
game follows (before: about 60 MB of 256 KB ranges for the same route, read one at a time). Not established: a real
phone and a real mobile network; scenes other than the start, intro, menu and level 1 in the browser (their lists are
recorded headless from 300 frames in each map level, not from play through them).

## PD197 — Loading time stays on the game's clock (host, 2026-12-13)

**Proposal (same request, found while measuring PD196).** With pages fetched ahead the intro still froze: 24 freezes
of 1.3–2.7 s after it began (44 s in total), each about 65–80 ms shorter than the one before, with the worker not
ahead of the page (frames sent − drawn = 0) and no page outstanding. A CPU profile of the worker during them: 3,086 of
about 5,600 samples in the clock's `query` and 1,214 in `performance.now`, i.e. the game reading its clock. Not the
skip clock (PD167): capping its 100× gain over long gaps changed nothing, and the freezes also came with the logos not
skipped. Cause: PD171 cuts the time between two presents to 80 ms on the game's clock (`clock.offsetUs`, read by
timeGetTime, the counters and rdtsc), but the sound clock (`clock.us`, `dsound.js`) keeps real time. Seconds spent
loading over the network between two presents put the game's clock that far behind; the intro then waited on its
clock for seconds per frame, and each wait was again cut to 80 ms, so the gap closed by only about 80 ms per frame.
The live 2.1.2 New game shows the same pattern (a frame every ~6 s). Which routine compares the two clocks is not
established. Change: time the game thread spends waiting for files (synchronous requests, pages on their way) is not
counted as running time by the PD171 limit; the game's clock keeps it, as a slow disk's time on Windows.

### PD197 outcome

Implemented in `recomp/web/worker.js` (`ioMs`) and `recomp/web/pak.js` (`onWait`). Tried first: credit the waits only
outside a level (hero not loaded, `0x55b07c` = 0), so that a stall in play would not run the game ahead in one step.
That brought the same freezes into New game (level 1 loading after the hero is loaded: 0.4 fps, gaps from 4.0 s down
by ~70 ms per frame), so waits count everywhere. A stall in play now runs its ticks in one frame, as on Windows.
Checks: those of PD196 (intro 60 fps with no freeze; New game in 1.8 s and 3.8 s). Not established: the routine that
waits on the clock; a long stall in the middle of play in the browser (the runs above had none).

## PD198 — Levels fetched before they are entered (browser adaptation, 2026-12-13)

**Proposal (at the user's request: "Further lower loading time of levels").** Measured on the Android emulator
(Chrome 158, cache cleared, page and worker throttled to 100 ms / 20 Mbit/s) against the live build `67cb31f790ee`
(PD196/PD197), with a copy of the recorded save `evidence/browser/earned-level10-crp-slot0.sav` in the test profile:
Continue → map: no freeze; map → level (index 10, after 3 s on the map): a 3.3 s freeze, 2.7 s of it waiting for
6.4 MB of `kao.pak`. Unthrottled with a warm cache the same entry shows no gap over 300 ms, and headless the load is
one 48 ms frame of game work: the time is the download. Found while measuring:
- the world map's selection (`0x6473c4`, valid while `0x6473cc` is set and no menu) is known seconds before Enter;
- a player spends minutes in a level, with the connection idle;
- the recorded lists miss what a level reads when it is entered first: on the route the game keeps sounds and models
  that earlier levels loaded (entered from a new start, level 11 read 36 members, 1.46 MB, mostly
  `waves.win\charact` sounds and `labirynt.wav`, that its route list lacked; in the browser three synchronous
  requests, 640 ms);
- no bonus stage (`world\bonus.NN`) is in any list: the route enters none. Each folder is 0.07–1.0 MB, numbered like
  its level and stored just before `world\level.NN` in the archive.
Change: once the map's selection rests 20 frames, fetch that level's scene; 10 s into a level (New game: map index 0)
fetch the map's next index; a new selection drops what the previous one has not yet requested. The tool records each
map index's scene (`map` in `pak-scenes.json`), enters every map level from a new start with the save (fresh mode, all
levels opened in memory for the test only) and merges those reads in, and ends each level's list with its bonus
folder (`tools/recomp/pak-scenes-all.mjs` runs it all, about 2 minutes).

### PD198 outcome

Implemented in `recomp/web/pak.js` (`mapSelected`, kind `map`, a freed slot list), `recomp/web/worker.js`,
`tools/recomp/pak-scenes.mjs`, the new `tools/recomp/pak-scenes-all.mjs` and `tools/recomp/check-pak.mjs`, and the
regenerated `recomp/web/pak-scenes.json` (947 members from the fresh entries and 237 bonus-stage members added; map
levels 249–389 pages, 16–25 MB). A first attempt took the reads between Enter and the level's first member from the
route: there are none (the level's folder is read first), so it changed nothing and was replaced by the fresh entries.
Checks (emulator, same throttle, cleared cache, this build served locally):
- map → level after 3 s on the map: 1.8 s (before 3.3 s); after 1.5 s: 3.3 s; after 0.5 s: 4.2 s, with 8–12 MB still
  to come (the level needs that much before it starts; with this connection that is about 4 s);
- the campaign step: index 9 entered, 35 s played, Pause → Back to map, Left to index 10, Enter: no gap over 100 ms,
  no page waited for, no request (before: as any map entry);
- New game: level running 1.8 s after the first Enter, no wait; intro 59.8 fps, no freeze over 1 s (no change);
- `node tools/recomp/check-pak.mjs`: 1,500 random reads equal to the file, with read-ahead lists and map selections
  between them (389 queued map pages dropped), and with a tenth of the requests failing;
- desktop (built-in pane): logos, intro at 60 fps, no console errors; headless 300 frames unchanged.
Cost: about 16–25 MB more per level played, fetched while the previous one is played; nothing more when nobody plays.
Not established: the bonus stages' other reads (no route enters one); levels after the save's last open one on the
emulator (the next-level step was measured on indices 9 → 10 only); a real phone and network.

## PD199 — kao.pak downloaded compressed (browser adaptation, 2026-12-13)

**Proposal (at the user's request, after PD198: "Configure this now", on serving the archive compressed).** After
PD198 a level entered within ~3 s of reaching the map still waits for its download (emulator, 100 ms / 20 Mbit/s:
4.2 s after 0.5 s on the map, 3.3 s after 1.5 s). The archive's data compresses: deflate saves about a third.
First attempt, as proposed in PD198's report: `kao.pak` in gzip'd pieces of 1 MB, the read-ahead widened to whole
pieces. Measured from `pak-scenes.json` before keeping it: a level's pages lie spread over the archive (sounds and
models shared with other levels), so whole pieces carry much the level never reads: map index 10 19.8 MB as ranges,
27.2 MB as pieces; all lists together 696 → 924 MB. The 63 % of PD198's report counted only the level's own pages and
was wrong. That attempt also exposed a fault in `fetchNow` (PD196): it filled each page right after placing it, so
with the cache full of pages on their way or not yet read, placing the next page could take the slot of the one
before; the game then read other bytes (`world/movies/intro/order.def(1): fov parse error` at the intro; found by
comparing every read with a direct range read, page 1023, cache 1024 of 1024 slots in use).
Change: `kao.pakz`, every 64 KB page of `kao.pak` raw-deflated (level 9) on its own, or stored as it is when that
saves less than a twentieth; `files.json` gets the end of each page in it. The page requests the same runs of pages
as before from `kao.pakz` and inflates each (`DecompressionStream('deflate-raw')`). Computed from the lists: the
archive 249.9 → 171.7 MB, the read-ahead lists 696 → 474 MB (68 %; map levels 69 %, start and menu 56 %). The
worker's synchronous reads stay ranges of `kao.pak` (the game thread cannot wait for an asynchronous inflate); a
`kao.pakz` that answers 404 switches the page back to `kao.pak`. `fetchNow` places all its pages, each pending, before
filling any. The server needs no new configuration: `kao.pakz` is a static file under `kao-data/` read by ranges like
`kao.pak`.

### PD199 outcome

Implemented in `recomp/web/pak.js`, `recomp/web/worker.js` (passes `files.json`'s `pak`), `tools/recomp/package.mjs`
(`kao-data/pak/kao.pakz`, kept in `dist/kao-pakz/` while `kao.pak` is unchanged; `dist/site/` 250 → 414 MB) and
`tools/recomp/check-pak.mjs` (now compares every byte, and runs with `kao.pakz` when it is there, `PACKED=0` without).
Checks:
- `node tools/recomp/check-pak.mjs`: 1,500 random reads equal to the file with `kao.pakz` (1,692 packed pages), with
  `kao.pak` only, and with a tenth of the requests failing;
- desktop (built-in pane, local server, no throttle): intro at 60 fps, 824 pages in 32.7 MB (before 54 MB), no
  console errors;
- Android emulator (100 ms / 20 Mbit/s, cache cleared, this build served locally):

| | PD198 | PD199 |
|---|---|---|
| map → level (index 10) after 0.5 s on the map | 4.2 s | 1.8 s (4.8 MB) |
| after 1.5 s | 3.3 s | 0.8 s |
| after 3 s | 1.8 s | no gap, no request |
| map index 9 after 3 s | 2.4 s (live) | 1.0 s |
| next level after playing (9 → 10) | no wait | no wait |
| intro begins / fps | 20.8 s / 59.8 | 15.1 s / 59.8, no freeze over 1 s |
| New game → level 1 | 1.8 s, no wait | 1.8 s, no wait |

Not established: a real phone and network; browsers other than Chrome (`deflate-raw` needs Chrome 103, Firefox 113,
Safari 16.4); the bonus stages (as PD198).

## PD200 — The picture fills every screen shape, portrait included (browser adaptation, 2026-12-13)

**Recorded before the edit.** The user: "Make the game run in full screen no matter the device aspect ratio without
stretching the HUD. Make the game fill the screen in mobile portrait mode. See the earlier JS port of this game for
examples". Builds on PD173/PD187 (wide modes, 4:3 to 21:9), PD188/PD191 (the 2D at its 4:3 shape in wide modes).

What there is: wider than 21:9 the 21:9 mode with bars at the sides; narrower than 4:3 (phones upright) the 4:3 mode
across the width with bars above and below. The 21:9 cap kept the game's sideways 2D stretch at most 1.75 (PD187);
PD188 has since removed that stretch.

Read (kao.exe):
- 0x495230(width, height, bpp, fov) (callers: the scene loader 0x45b770 at 0x45c0a8, 0x45c630, 0x45c740, 0x44c1e0):
  fov 0: focal x = width·0.5 (0x5b45a0), focal y = height·0.625 (0x5b45a4), clip slopes 1.0 (0x5b45c0) and 1.25
  (0x5b45c4); a fov: both focal lengths width / (2 tan(fov/2)), both slopes tan(fov/2). It ends with 0x472040, which
  sets four view planes (x, y, z, d) from constants: 0x57d6a8 and 0x57d6b8 (0, ±300, −240)/384.2 (y/z = ±0.8),
  0x57d6c8 and 0x57d6d8 (±300, 0, −300)/424.3 (x/z = ±1). The near clip 0x494f00 marks a point outside when
  |x · slope x| or |y · slope y| exceeds z.
- In a mode taller than 4:3 (headless, kao.ini 640×1386): the game starts, loads its scenes and runs; with fov 0 the
  focal y becomes 866 (the 4:3 vertical view drawn 2.9 times taller: stretched).
- The scene loader 0x45b0b0(name) (cdecl, from 0x451ada) formats `world/%s/misc.def`; the scenes set the projection
  with fov 0, 45° or 60°.
- The 1.x port (src/projection.js): wide views widen; portrait views show more above and below; the menu (PD099)
  keeps the original vertical view and crops the sides instead, since showing more there exposed the unfinished
  edge of the menu's water. Its HUD keeps 640×480 proportions at the width, top row at the top, bottom row at the
  bottom; the later cross-port rule for portrait puts the bottom group just above the touch controls.

Proposed:
- Mode for the screen's shape a = width/height (setting `aspect: auto`): wider than 4:3 a mode of 480 lines and that
  shape, no 21:9 cap (up to 4:1); narrower than 4:3 a mode 640 wide and as tall as the shape asks (down to 0.375:1).
  The page's picture then fills the screen; the mode stays fixed for a run (as before).
- Projection (recomp/host/widescreen.js): a tall mode (e = 3·width/(4·height) < 1) shows more above and below:
  fov 0 focal y × e, slope y × e, the two y planes widened to 1/e times their slope; with a fov the focal lengths
  already follow the width. The menu scene (scene name from a new wrap on 0x45b0b0) crops the sides instead: the
  same change as a wide mode (PD173) with e < 1. The intro scene is checked and treated the same way if it shows
  more than was built.
- The game's 2D (recomp/host/hud-shape.js) in a tall mode: y and h are reshaped as x and w are in a wide mode, around
  a vertical fixed point per caller: the top for the lives, heart and boss icons; the bottom group (glove, coin, flag,
  their numbers, the icon row) at a line the page gives (just above the touch controls when they are shown, else the
  picture's bottom); the middle for menus, texts, the logo, sliders and the loading texts. The loading, splash and
  world-map pictures are 4:3 in the middle, black above and below; the map's level rectangles follow (as PD191).
  Fades stay full-screen.
- Not proposed: a mode change when the screen turns during a run (the mode stays; the picture is fitted with bars).

### PD200 outcome

Implemented as proposed: `recomp/web/settings.js` (`wideMode`: 4:1 to 0.375:1), `recomp/host/widescreen.js` (tall
modes; the menu cropped), `tools/recomp/build.py` (hook `sceneload` 0x45b0b0), `recomp/host/hud-shape.js` (vertical
reshaping, pictures and map in tall modes), `recomp/host/menu-pointer.js` (a pointer on a menu in a tall mode is
taken back to the menu's own layout), `recomp/web/main.js` and `recomp/web/shared.js` (the page's two lines,
`CTRL.HUDTOP`/`HUDBOTTOM`, from the touch controls), `recomp/web/worker.js`. The intro scene
(`movies/intro/intro-1a`) was looked at in portrait and shows nothing unbuilt; it keeps the taller view.

Checks:
- Headless, mode 640×1386 (film skipped, menu, New game, level 1, pause; 1,500 frames): the scenes and their
  projections `movies/intro/intro-1a` fov 0 and 60° (focal 320/300 and 554; y slope 0.433 and 0.200), `menu` 45°
  (cropped: focal 2230.7 = 772.5 / e), `level.01` fov 0 (320/300; the y planes at y/z = 2.31 = 0.8 / e); 19,571 quads,
  3,720 texts and 5 pictures reshaped, no caller left unlisted; no message box. 4:3 headless 300 frames unchanged.
- Android emulator (Chrome 158, 1080×2400, 411×914 CSS px, touch on), mode 640×1386 from the screen:
  - level 1 fills the screen, more of the scene above and below; lives and heart just below the touch buttons' row,
    glove/coin/flag group just above the stick and pad, all at their 4:3 size; 60 fps after New game (1.8 s, as
    before);
  - pause menu: logo and rows at their 4:3 shape in the middle over the level;
  - world map: 4:3 across the width in the middle, black above and below, its numbers with it;
  - intro cutscene: fills the screen, nothing unbuilt in view; main menu: fills the screen cropped at the sides, the
    water without a seam, logo and rows at their 4:3 shape in the middle;
  - turned sideways (914×411): the PD195 layout as before (touch columns beside the picture).
- Built-in pane, 1920×540 (32:9): mode 1706×480 fills the window (before: 21:9 with bars); main menu and level 1
  (frames read from the renderer): menu rows and logo, the HUD at the edges, all unstretched.

Not checked: a real phone; the loading picture in a tall mode (it passes too quickly; the code path is the one of the
map's pictures, which was seen); the boss icons and the options' slider in a tall mode (anchors from the code); a
pointer click on a menu row in a tall mode (the mapping is from the code); turning the screen during a run (the mode
stays; the picture is fitted with bars, as before).

## PD201 — Step and Camera within reach on an upright touch screen (browser adaptation, 2026-12-13)

**Recorded with the edit.** The user: "Add the step left and step right buttons + camera button on the bottom left
too on touch screens in portrait mode. I'm pretty sure this was the case with the previous port too. Now they are
unreachable on touch screens in portrait mode". The 1.x port (index.html `.touch-utility`, src/touch-controls.css)
kept ◀ Step, 180°, Step ▶, Look, Camera and Flag in a cluster at the bottom right, above the action buttons; this
port puts them in the row at the top of the screen.

Change (`recomp/web/touch.js`, `recomp.html` `.tc-near`): while the screen is upright, ◀ Step, Step ▶ and Camera move
into a row at the bottom left, above the stick and the pad's top (so a narrow screen has room beside the action
buttons); turned sideways they go back to the row (the PD195 layout keeps its order). The HUD's bottom group keeps
above that row (PD200's line). Check (emulator, upright, level 1): the three buttons in a row above the stick, clear
of Glove; a touch on Step ▶ holds it (`held`); the bottom group above the row; turned sideways the three are back in
the row (7 buttons) and the new row is empty.

## PD202 — the mode follows the window and the screen's turn (browser adaptation, proposed 2026-12-13)

**Recorded before the edit; not implemented yet.** The user: "Make the game have responsive design and react
appropriately to window changes or when a mobile device change from portrait to landscape or vice versa by filling
the screen". Until now the mode is chosen once at start (PD173/PD200); a later change of shape is fitted with bars.

Reading (kao.exe attempt-0005, rdx6f.dll attempt-0001):
- The game's size globals 0x632c88 (width), 0x628c74 (height), 0x632c98 (bits), 0x632c8c are written only by the
  projection 0x495230 (w, h, bpp, fov; fov kept as a word at 0x4de830). Every other user (0x4938b0, 0x493ab0,
  0x4464a0, 0x449690, 0x4a1900, 0x4a2f80, 0x4ad790, 0x4addf0, 0x4ae130, 0x44a450, 0x4a3190, 0x44bbb0) reads them
  when drawing. Every caller of 0x495230 passes the renderer's getters (slots 0x5ccd58 width → rdx6f 0x10025cc0,
  0x5ccd5c height → 0x10025cc8, 0x5ccd64 bits → 0x10025ccc); the screenshot 0x49bfc0 reads them when used.
- One buffer is sized once: 0x418fa0 allocates the loading picture 0x522d70 at width × height × 4 (freed by
  0x418fe0 at exit); 0x451ed0 resamples into it and 0x44bbb0 copies it to the screen with the current size.
- rdx6f sizes its Z buffer (0x10004b20) and its viewport (0x10004dc0, D3DVIEWPORT2) once, from 0x10025cc0/cc8;
  in the recomp both are host objects (dx6.js surfaces, `viewports`).

Proposal: the page sends the mode of the new shape (`wideMode`, as at start) through two new CTRL words; the worker
applies it at a present when no picture is up (not on the world map, no logo/film phase, no loading picture since the
last 3D frame): rdx6f 0x10025cc0/0x10025cc8 (relocated) and host.screen; the primary, back and Z surfaces get new
memory of the new size; viewports of the old full size take the new one; 0x418fe0 then 0x418fa0 (the loading
buffer at the new size); 0x495230 again with the new size, the current bits and fov 0x4de830 (the PD173/PD200 wrap
reshapes it). widescreen.js is then installed whenever the picture shape is automatic, also from a 4:3 start.

### PD202 outcome

Implemented as proposed, with one addition found in testing: after the change the picture stayed cut off at the old
size (vertices at most at x = 853.75 in a 1706 mode, headless). The polygon clipper's bounds 0x5265b8.. (the size less
0.25) are set by 0x439440(value kept at 0x52863c), which the start routine 0x44c1e0 calls once after 0x495230 and
before 0x418fa0; the change now calls it as well, after the projection. The routines are called through their jump
thunks (0x402766, 0x401564, 0x4027ca), the entries the recompiled module has; 0x495230 directly.

Files: `recomp/web/main.js` (sendMode on resize, a change of the touch layout and of the Options; `CTRL.MODE` in
`recomp/web/shared.js`), `recomp/web/worker.js` (the change once the ask has stood 10 frames, not on the world map,
not in a logo/film phase, not while a loading or splash picture is shown: `host.pictureUp`, set in
`recomp/host/hud-shape.js`), `recomp/host/dx6.js` (`resizeScreen`), `recomp/host/widescreen.js` (`changeMode`,
installed whenever the shape is automatic), `recomp.html` and `recomp/web/settings.js` (the picture shape takes effect
at once). The game module is unchanged (`game/cb8949b2e6f0/`).

Checks:
- Headless 854×480: changes in level 1 to 1706×480, 640×1386, 640×480 and 854×480 (frames 1150-1450) without an
  error; the largest vertex x 853.75 before, 1705.75 after the change to 1706×480; a change in the main menu, then
  New game: 5 pictures (the loading picture into the buffer made again) and level 1, no error. 4:3 300 frames as
  before.
- Built-in pane (frames read from the renderer), started at 1280×720 (854×480): New game, world map at 854×480
  (baseline); level 1, window 1920×540 → 1706×480 filled, HUD at the edges; 500×900 → 640×1152 filled, HUD at its
  lines, pause menu in the middle; 1280×720 → 854×480; back to the world map: its pictures intact; level 1 again.
  Options picture shape 4:3 → 640×480 at once, Fit the screen → 854×480.
- Android emulator (411×914, touch on), level 1 after New game (1.8 s, 60 fps): upright 640×1424; turned sideways
  640×480 between the touch columns (PD195), ◀ Step / Step ▶ / Camera back in the row; turned upright again
  640×1424 with the three above the stick; 60 fps.

Not checked: a real phone; a change during a boss level, a film or the credits; the screenshot key after a change.


## PD203 — the page's language list names files the game cannot open (port defect, found 2026-12-19)

Found by the functional parity job (`H-LANG-GER`, docs/functional-parity.md). kao.exe reads
`text/localize.win/denis.<Language>` from kao.pak, with `Language` from kao.ini as the extension. kao.pak holds
`denis.eng`, `denis.nee`, `denis.ita`, `denis.de`, `denis.fr`, `denis.es`, `denis.pl` and `denis.cz`, each with the same 74 keys. The disc launcher
`autorun.exe` lists ENG, ITA and NEE.

Since ff4bc75b (2026-12-09) the page has offered English, Deutsch (`GER`) and Polski (`POL`). With GER or POL the game stops before
its first frame: message box `TextFileReader.cpp(10): Cannot open file "text/localize.win/denis.GER"`, exit 1.
Reproduction: `node tools/recomp/run-headless.mjs --ini '{"language":"GER"}'`, or Deutsch and Play on the page.

Correction: the list offers seven of the disc's languages under the extensions the game reads: ENG, NEE, ITA, DE, FR,
ES and PL. English, Dutch and Italian are the launcher's choices. German, French, Spanish and Polish are text the disc
carries but its launcher does not offer, an intentional addition. Czech (CZ) is left out: its menu draws without Č, Ž,
Ě, Ř and Š ("POKRAOVANI" for "Pokračování", "MONOSTI" for "Možnosti"). `misc/fontstga/char_mappings.def` maps these
letters to glyphs that exist (`cz_cptak` and others). Whether the original under Windows draws them is not established:
open. `?autostart&lang=GER` and `POL` (old links)
are read as DE and PL. The game module is unchanged.

Files: `recomp.html`, `recomp/web/main.js`.

### PD203 outcome

Headless, before the change: ENG, ITA, NEE, DE, PL, FR, ES and CZ all reach the main menu (4,500 frames). GER and POL
exit at once. Regression cases `H-LANG-*` (logos, menu, New game, pause menu, Back to Map, save) pass for all eight in
the parity job (2026-12-19). Chromium on the packaged site (`?autostart&lang=PL`, frame read from the renderer): the
Polish main menu draws Ł and Ś correctly. `lang=CZ`: the letters above are missing, so CZ is not offered.

## PD204 — 3D settings to the project rule, server refusals, checks' state words (port changes, found 2026-12-19)

Found by the browser lane of the functional parity job (docs/functional-parity.md, `B-*`), against the rule "In-game
settings for 3D play" in AGENTS.md and the brief's request-limit checks. None of this is original behaviour: the page
and its settings are the port's own (PD174, PD193), and kao.exe never fetched files over a network.

1. **Render scale.** 2.1.3 offered 25–200 % in steps of 5 (36 stops). The rule asks for 0.25×–5× in 0.25× steps
   (20 stops, including 0.75×). The slider now has those stops; the stored value is the factor. A 2.1.3-era percentage
   (above 5) is read as that / 100 to the nearest stop (150 → 1.5×), so a returning player keeps the choice.
2. **Auto at 1×.** The canvas was capped at device pixel ratio 2, so Auto on a DPR 3 phone drew two thirds of the
   screen's lines. It is now the viewport times the device pixel ratio.
3. **F9 and the ⚙ button.** There was no F9. F9 now hides or shows the button once per press (key repeat ignored),
   is consumed before the game's keyboard (VK 0x78 and DIK 0x43 stay up), and is remembered (`gear` in
   `kao-recomp:settings`). A hidden button is `display: none`, so it takes no input. Without a keyboard, a
   controller's Select + Start, or a three-finger tap, shows it again and opens the Options. In the Options the D-pad
   or stick moves between the fields, left/right changes a value, A presses a button, B or Start closes. Select +
   Start reach the game as neither Enter nor Escape. While the Options are open no controller input reaches the game.
   Opening them in play (F10, the button, a controller) first opens the game's own pause menu.
4. **Allocation failure.** A framebuffer the GPU could not make (out of memory, incomplete) failed silently. The
   renderer now drops to fewer MSAA samples, then halves the size, until one is made; the Options say what could not be
   allocated and what is used. The settings stay as chosen and are tried again when they change.
5. **Server refusals.** The game thread read files with one synchronous request each; a 429, a 503, a lost connection
   or a body cut short stopped the game ("The game stopped: …kao.pak: 429"). Measured with the local refusing server
   (`B-LIMIT-429`, before the change: the game stopped at the first refusal). Now such a request is tried again after
   the server's Retry-After (at most 30 s) or 0.5, 1, 2, 4, 8 s…, for up to two minutes, and the page says "Waiting for
   the server (429), trying again in 2 s…". A ranged answer of the wrong length counts as cut short. The start's
   files (build.json, files.json, the game module) get the same waits; a build.json that fails is no longer read as
   "the dev server" (that sent the page to `game/`, which a production site does not have). The page's archive
   fetcher holds new requests for the Retry-After, or a growing pause, after a refusal instead of sending the next.
6. **State words for checks.** The worker also writes the map selection (0x6473c4), the menu row (0x55ac3c) and the
   scene name's first 8 bytes (0x55a888) into the shared control words (`CTRL.MAPSEL`, `ROW`, `SCENE`), so the browser
   checks can follow the game as the headless lane does. Nothing reads them in play.

7. **A tab opened before an upload.** The page read `build.json` when Play was pressed and loaded the module it
   named. A tab left on its start screen across an upload therefore ran its own (old) worker with the new build's
   module (`B-UPGRADE-<v>-IDLE`: 2.0.0, 2.1.0, 2.1.1 and 2.1.2 pages loaded `game/cb8949b2e6f0/`). The upload also
   deleted the old `assets/` and `game/` folders. Now the page carries its own module folder (`__KAO_GAME__`, set by
   `tools/recomp/package.mjs` through `vite.recomp.config.js`); `build.json` names it as `module`, while its `game`
   stays `game/cb8949b2e6f0/`, the module 2.1.3 pages expect, since only pages of 2.1.3 and earlier read it. The
   upload in recomp.md keeps `assets/` and `game/` of earlier builds (`--filter='P /assets/***'`, `'P /game/***'`).
   Pages of 2.0.0–2.1.2 cannot be changed: an idle tab of those still loads 2.1.3's module (open in
   docs/functional-parity.md; the live site has served 2.1.3 since 2026-12-14).

Files: `recomp.html`, `recomp/web/settings.js`, `options.js`, `gamepad.js`, `main.js`, `worker.js`, `pak.js`,
`shared.js`, the new `recomp/web/net.js`, `recomp/render/gl-renderer.js`, `tools/recomp/package.mjs`,
`vite.recomp.config.js`, `tools/package-release.mjs`, `docs/recomp.md` (upload). The game module is unchanged.

### PD204 outcome

Browser lane of the parity job (Chromium 159 headless with ANGLE on Vulkan, local HTTPS; Android Chrome 158 in the
emulator), 2026-12-19: see docs/functional-parity.md for the per-case results. Before the change, `B-LIMIT-429`
stopped the game at the first refusal; after it, the page waited 2 s per Retry-After and the game reached level 1.
`B-SETTINGS`: 20 stops measured (270…5,400 lines on a 1,080-line canvas), an injected framebuffer failure fell back
to 4× MSAA with the message, F9 held 700 ms toggled once and the game's F9 stayed up. `B-ANDROID-PERF` (800×360,
DPR 2, 8× CPU throttle, 100 ms / 20 Mbit/s): 32 fps.

## PD205 — The display's frame rate over the original's 8 ms ticks (2026-12-23)

**Original.** The game loop `0x44aad0` advances the world in fixed ticks of 8 ms by the clock (`0x4a4cb0`) and then draws once; a frame covers the ticks that have passed, at least one. Movement, physics and timers count ticks, so the world's speed does not depend on the frame rate. One thing counts drawn frames: the flash of a chosen menu row, `0x55ac30`, goes down by one per frame (`0x459e40`) and the row's action runs at zero.
**Port until 2.2.0.** Every Flip waited for a sixtieth of a second: 60 fps at most, on any display.
**Now.** A Flip waits for the display's next refresh, which the page counts for the game thread (`CTRL.VSYNC`, `CTRL.HZ`; `recomp/web/worker.js` `pace()`). `recomp/host/pacing.js` holds the menu flash at its length at 60 fps. No level code changed.
**Remaining limit.** 125 different pictures a second is the most the program can make (one tick each); a faster display repeats some. Interpolating between ticks would draw states the original never has and is not done.
**Checks.** `tools/recomp/check-framerate.mjs`: the same timed route in level.01 at 30, 50, 60, 75, 90, 100, 120, 125 fps and at uneven frame times, compared with the 60 fps run in distance, jump height and elapsed ticks: 10 of 10 pass; the menu flash in `check-host-features.mjs` (60, 125 and 240 Hz). Headless Chromium shows at most 60 pictures a second, so rates above it are measured on the headless clock, not on a fast display.

## PD206 — Controller vibration after the Dreamcast release (2026-12-23)

**Original.** The Windows program has the texts and the flag of a vibration pack (`#UseVibPack#`, `0x4d8a0c`) and no code that drives one. The Dreamcast release has it (library `pdVib Ver 2.01`). Every call, its values and the matching Windows routine: [evidence/dreamcast-vibration.md](../evidence/dreamcast-vibration.md).
**Now.** Read-only hooks around the matching routines (`tools/recomp/build.py`, `recomp/host/rumble.js`) decide from the routine's own state whether its event happened. At most one pulse goes out per drawn frame, the last one asked for, as on the Dreamcast. `recomp/web/vibration.js` plays it on the controller that plays. The setting is on by default, with the Dreamcast menu's test pulse when switched on. Pause, the settings, loss of focus, a hidden page, a disconnect and the end of the game stop it, and nothing is made up afterwards.
**Adaptation.** The pack has one motor with a frequency (15–50 Hz); a browser pad has a strong and a weak motor of fixed frequency. The strong motor gets the strength, the weak one a share that grows with the frequency.
**Checks.** Simulated controllers and logged commands only: `check-host-features.mjs` (all levels) and `check-page.mjs`. No physical controller was felt.

## PD207 — The language can change while the game runs (2026-12-23)

**Original.** `0x4516b0` reads `text/localize.win/denis.<language>` once at the start; the menu font `0x458080` has 44 fixed letters and 12 places for accented ones, filled once.
**Now.** `recomp/host/language.js` calls both again at a present, with emptied places; each language's table and font pages are kept for a later change back. The choice of the settings reaches the game in the next frame, in a level as well.
**Checks.** `check-host-features.mjs` (all seven languages in a row, headless), `check-page.mjs` (in a level).

## PD208 — Corrected Polish texts (2026-12-23)

The 2006 Polish release and the GOG release carry a corrected `denis.pl` with the same keys ([evidence/editions.md](../evidence/editions.md)). `recomp/host/language.js` puts those strings into the table after it is read. `kao.pak` is unchanged.

## PD209 — Language chooser in the game's own art (2026-12-23)

**Before.** A plain start card with a select box.
**Now.** The first screen is the original disc launcher's picture (`original-game/disc/data/eng_normal.jpg`, cut out with `mask.bmp`): a language on each of its seven ovals in the letters of the game's menu, Kao's glove as the pointer, which punches the chosen oval with the game's own sounds. One press starts the game in that language. Mouse, touch, keyboard and controller work; the last choice has the focus, else the browser's language. An upright screen has its own layout. The pictures come from `tools/recomp/build-chooser-art.py`; nothing in them is generated. The page's own texts follow the language (`recomp/web/text.js`).
**Checks.** `tools/recomp/check-chooser.mjs`: Chromium all seven languages by each kind of input, Firefox and WebKit three, five screen shapes; the game's texts afterwards are those of the choice.

## PD210 — One-press skip, F9, one gate for refused requests, fewer requests (2026-12-23)

- **Skip.** One press of E, Square / X, the Skip button or a tap skips the logos or a film at once; before, E had to be held. The press is used up until it is let go. The button is a setting (Show skip button).
- **F9** hides and shows everything the port lays over the picture (⚙, settings, Skip, FPS counter, touch controls, messages); it was the ⚙ only. Three fingers or Select + Start bring it back without a keyboard. A setting that is off stays off.
- **Refusals.** All downloads of the page and the game thread go through one gate (`recomp/web/net.js`): after a 429, 503, a failed or a cut-off request nobody asks again until Retry-After or 1, 2, 4, 8, 16, 30 s are over; then the page offers a new try. The worker's script goes through it too. An answer counts only with the status, range and length asked for.
- **Requests.** `kao-data/pak/kao-<hash>.pakz` holds the pages in the order the game first reads them, requests are up to 2 MB, and a cut-off one asks only for the rest. A cold start to level 1 makes 49 requests (2.2.0: 124). Tabs of 2.2.0 keep reading `kao.pakz`, which an upload leaves in place.
- **Checks.** `check-page.mjs`, `check-rate-limit.mjs`, `check-pak.mjs`, `tests/recomp-net.test.js`; counts in [hosting.md](hosting.md#request-limits).

## PD211 — FPS counter (2026-12-23)

Show FPS counter in the settings, off by default and remembered: the pictures drawn in the last half second, at the left edge clear of the HUD and the touch controls (`recomp/web/fps.js`).

## PD212 — Desktop app (2026-12-23)

The same site in an Electron window for Windows, Linux and macOS (`electron/`, `electron-builder.json`): served by the app itself under `kao://game` with the isolation headers and byte ranges, without network access. The game's own Exit closes the app. It reads `kao.pak` from the disk, so the packages leave out `kao.pakz`. Saves live in `<appData>/KAO the Kangaroo`, apart from a browser's. Under Wine only, ANGLE uses Vulkan. Build and checks: [building.md](building.md).

## PD213 — Short presses on a slow machine (2026-12-24)

- **Original.** `kao.exe` reads the keyboard once per pass of its loop, so a press that comes and goes within one frame is not seen. The port did the same, for keys, touch buttons and controller buttons.
- **Found.** The macOS Intel package under Rosetta on GitHub's machines: the menu's first frames took about 3 seconds each, and Enter (0.12 s) on New Game did nothing.
- **Port.** A new press carries a mark (`SRC.FRESH`, `recomp/web/shared.js`) that keeps the key down until the game has had one whole frame to read it; the worker removes it (`agePresses`). A tap on a touch button between two readings of the pad counts too (`virtualPad.tapped`). A key held longer than two frames behaves as before; a shorter one lasts two frames at most.
- **Checks.** `tests/recomp-input.test.js`; `check-host-features.mjs` cases `tap8`, `tap60` (one frame is enough for a menu row); `check-page.mjs --cases short` in Chromium, Firefox and WebKit: keyboard, controller and touch while the game thread is held. It fails with the mark taken out.

## PD214 — A new picture shape no longer overwrites the game's memory (2026-12-24)

A defect of the port's own PD202 (2.1.3 and 2.2.0), not of the original, whose mode never changes while it runs.

- **Found.** The packaged Linux app of the first 2.3.0 build crashed at Exit ("Cannot read properties of undefined (reading 'add')", HeapFree). A window made larger, full screen or a turned phone could write past two of the game's blocks; the crash came later, or never.
- **The loading picture.** `changeMode` made the buffer 0x522d70 again before 0x495230 had stored the new size, so it always got the previous one; the next splash or loading picture (0x4538e0, 0x451ed0) then wrote past its end. The buffer is now made last.
- **The world map.** 0x4ad790 makes the map (0x6473c8) and three pictures for each of 31 levels once, at the start's size; 0x4ae130 and 0x4addf0 use the current size. The map was skewed and level pictures were written past it. `recomp/host/widescreen.js` has the pictures made again when the map is drawn at another size; each level's progress in the table 0x645250 is kept.
- **Checks.** `tools/recomp/check-modes.mjs`: all blocks of the heap walked after every frame while the shape changes at random, from the first frame through menu, New game, level, map and Exit. Before: 30 of 48 runs failed, one with the same crash; after: 96 of 96 pass with 370 changes. The rebuilt map's rectangles, pictures and level data equal those of a game started at that size (854x480, 640x1386, 640x480). Every start size the page can ask for leaves the heap intact.

## PD215 — The music's queue holds 0.4 s instead of 0.2 s (2027-01-01)

A defect of the port's own PD189, not of the original, where the sound card plays the music's rings by itself.

- **Found.** `tools/recomp/check-slow.mjs`, a whole route from an empty cache on simulated lines. 2.3.1 alone on the machine, normal line: one hole of 229 ms as level 1 begins. Its first pictures take about 0.3 s each, and the page started the music with 0.2 s in hand. Four browsers at once on a busy machine: one to four holes of about 0.2 s per line, 4G and 3G no worse than the normal line.
- **Not the downloads.** Headless, over the intro, the menu and all 31 levels, the game reads no file while the music plays: it stops the music, loads, and starts it again. So the synchronous reads stay as they are.
- **Port.** `LEAD` 0.4 s and `KEEP` 0.55 s in `recomp/web/audio.js`. The music follows the game 0.2 s later than before; effects are not delayed. Music that starts after a stop gets the whole lead as well: behind the last 71 ms of the music before it, level 1 in Firefox still had a hole of 525 ms.
- **Checks.** `tests/recomp-audio.test.js`: a slow picture right after the music starts, and one after new music starts behind the old, leave no hole; each fails without its part of the change. `check-slow.mjs`: 0 ms lost in Chromium (4G, 3G), Firefox and WebKit (4G), [functional-parity.md](functional-parity.md#music-while-files-load-1-january-2027-released-in-232).
