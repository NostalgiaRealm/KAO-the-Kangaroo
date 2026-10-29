# Changes following complete original-game decompilation

Requested on 2026-10-26. This is the separate change record for corrections made
after the original game's complete decompilation inventory and exports are ready.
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
| PD025 | Original world-position input for ordinary animated scenery draws | Prospective proposal and independent review sealed; scoped implementation follows |
| PD026 | Preserve each model draw material's transparency callback | Prospective correction registered; independent review pending; no product edit |

The latest validated combined build is `index-SJSFouPn.js`, containing
PD001–PD024 and the earlier portal correction (SHA-256
`ee76d67e0018549da18ac3ecefe7fd4fa8a168a3f87761d1bc57488c0eb7bbf3`).
The latest correction passes focused source checks, independent review and a
read-only floor query in the normally loaded production menu. Prior audio-cache,
Level1 loader/bridge and intro/resource observations remain at CeLAj1VN,
BjW5GLyA and DcwY-OKG respectively; they were not repeated. Each detailed entry
retains its proposal followed by outcomes.
Component and isolated browser checks do not establish complete-game parity.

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

Build `index-SJSFouPn.js` has the hash stated above. Only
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
