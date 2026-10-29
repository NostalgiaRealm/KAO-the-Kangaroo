# Intentional differences and provisional behavior

## Requested platform adaptations

- A single Start gesture permits browser audio/video playback. Source order is Titus splash, X-Ray, Tate, then the in-engine intro. That ordering corrects the prompt's reported sequence based on executable and runtime evidence; it is not an intentional departure from the original.
- Rendering uses requestAnimationFrame without an artificial frame limit. The ordinary simulation is fixed at the original intended125Hz, with data-driven animation state updates every fourth tick. Interpolated visual vertex positions smooth presentation; native quaternion/morph blending still needs pixel/motion comparison.
- Widescreen retains reference vertical field of view; portrait retains at least the reference horizontal coverage by expanding vertical field of view. Explicit resolution presets preserve their aspect ratio using fitted presentation. The native default uses separate focal scalesX=1,Y=1.25; explicitFOV is horizontal and16-bit quantized. Both were confirmed in live memory (default level and45-degree menu). The same axis expansion is applied to each; the original default anisotropy is preserved at4:3.
- Resolution,25–200% render scale, persistent controls/audio settings, touch buttons, standard-controller digital intent, responsive UI and safe-area layout are browser adaptations.
- In scenes with the original boss-head HUD, the browser pause button sits below the scaled inventory row with a44×44 CSS-pixel target. The head row retains its source count/spacing and fixed starting edge after hits; its center follows the existing responsive HUD framing. See `boss-hud-port.md`.
- Explicit UI/focus input clears require release of held controller actions and suppress keyboard repeat; ordinary gameplay and checkpoint retry retain held input. Controller Options navigation and touch-capture cleanup are browser adaptations validated by the bounded CPU checks in `input-coverage.md`, not physical-device testing.
- Per the user's explicit 2026-10-23 instruction, audio is not limited to the reference install's22,050Hz setting. Original WAV files are copied unchanged, ADP music is decoded at its source44,100Hz rate, and Web Audio uses the browser/device output rate without a requested sampleRate. Native integer-frequency calculations preserve pitch ratios; they do not downsample the port's assets or output. This intentionally omits the original effect loader's22,050Hz cap.
- Per the user's explicit2026-10-23 instruction, the browser renderer must not reproduce the original configured16-bit display/framebuffer limit. The port uses full-color WebGL output and does not add RGB565/555 quantization, display dithering or banding. Original artwork, texture content and source lighting remain the reference. Framebuffer-depth differences in Wine captures are excluded from pixel-parity targets rather than lowering browser output quality to match them.
- Focus loss and long rendering interruptions pause active gameplay/intro and clear inputs. Resumption is explicit; elapsed suspended time is not simulated. Video pauses independently and resumes by selecting it.
- Original audio49f880 runs once before each outer physics/render batch. The port runs its source allocator and mix metadata once per8ms prephysics tick so admission, fade and loop restart do not depend on display rate. Unpaused world-map audio uses the same fixed clock; device end callbacks do not govern gameplay state. Timestamped Web Audio delivery retains short cues completed within one catch-up batch, preserving their intervals while allowing delivery latency when a frame/decode arrives late. Source WAV duration is retained instead of reproducing the original loader's downsampled integral sample count. See [native-scene-audio.md](native-scene-audio.md).
- Original heart depletion00454010 subtracts cumulative damage elapsed time once per rendered frame. The port samples the same arithmetic on the established four-tick visual clock, keeping its depletion speed independent of browser refresh. Controlled source100→20 damage settles after120ticks at that cadence versus66ticks when sampled everytick. The original per-call state/rectangle/UV arithmetic remains exact; no unverified low-health blink timer is added. See [native-hud.md](native-hud.md).
- Original mask/fade completion clears state during rendering, and death/retry admission reads those flags. The port samples the original transition kernels once after every125Hz dispatcher tick, making retry timing independent of display cadence. SVG draws the exact original opaque silhouette triangles above the HUD; its edge rasterization is a browser adaptation. Only opaque bands beyond the source rectangular outer boundary are extended for wider/taller viewports; the authored aperture and native4:3 projection are unchanged. See [native-transition-mask.md](native-transition-mask.md).
- Native particle manager00477270 executes at most one effect batch per render when its accumulated tick count reaches4, retaining only the remainder. The port executes every four logical ticks so electricity jitter/contact and the boss health-draining beam remain consistent across rendering rates. Native30FPS sampling confirms occasional five-tick gaps; this normalization is a requested frame-independence adaptation, not exact low-FPS native scheduling.
- Exit is unavailable because ordinary pages cannot close an independently opened browser tab. Its tooltip tells the player to close the tab. Fresh Continue/Load entries are unavailable when there is no browser save, matching the observed native empty-save menu state; current/named saves now persist the recovered v4 fields, including immediate occupied-slot overwrite. Pointer selection and a visible Start button supplement the original keyboard-only world map.

## Provisional implementation, not fidelity claims

- The existing browser Escape/click movie skip differs from the newly observed unskippable native AVIs. This is a remaining parity decision/implementation gap, not a verified native behavior or established original defect. Intro shot swaps still incur small asynchronous browser loading pauses; music now remains on the original track across all shots. See `startup-menu-loading.md` for exact evidence and remaining submenu work.

- Ordinary body collision now uses the recovered original polygon clipping/cylinder/cone solver and floor-query order (+50 probe, +10 grounded classification, +1 snap). Original x86 emulation fixtures and flat/jump traces cover bounded cases. Contact side effects, pushing, ledge grabs and special slope/vehicle branches still require broader integration and native gameplay evidence.
- Follow-camera arithmetic/Home/Look, original polygon/sphere queries and the all-candidates-failed recovery are source-backed. Recorded Home/Look samples and geometry boundary tests pass; full time-aligned obstruction gameplay and visual comparison remain open. The sky uses its recovered fixed projection.
- Menu/film geometry, original object tracks, script queues, model sounds, and15.625Hz cinematic timing are integrated. Complete audio output synchronization and every effect/visibility path remain under validation.
- Ordinary enemy patrol/chase/contact and melee/glove logic are integrated with native checkpoint/world archives. Native replay matches discrete states for the sampled first-level actors; some positional residuals remain. Bosses, vehicles, complete event/hazard behavior, effects and full campaign validation remain open requirements in feature-parity.md.
- The Asset inspection panel directly loads scenes and uses an orbit camera for developer inspection. It is not gameplay, a debug unlock, or a normal-progression test.

## Corrections to original defects

- Enemy particle class4: both original constructors4764e0/477a10 assign lifetime100 before generic4794d0 resets it to0, so the first update destroys the invisible effect. The port retains100 after allocation. Original and corrected fixtures remain separate; update arithmetic matches original code, but the visible sequence deliberately consumes additional RNG values. See [native-enemy-particles.md](native-enemy-particles.md) and its constructor regressions.
- Snowboard vehicle particle class35: after vehicle detachment, its fast update can run before the selector removes the effect and read an uninitialized local render flag. The port skips this narrow invalid update until removal rather than using stack garbage. The diagnostic is historical after the group is removed; ordinary attached updates retain their original-code fixtures. See [native-vehicle-effects.md](native-vehicle-effects.md).

- Anvil particle class28: its caller leaves three initial phase fields uninitialized, which can yield non-finite sprites. The port hides only non-finite initial draws until the original update reconstructs defined fields; no replacement first pose is invented. Controlled original fixtures preserve the defect separately from renderer-guard tests. See [native-anvil-particles.md](native-anvil-particles.md).

- Orbiting stun stars class45:48e7d0 reads newly allocated particle age/index before assigning them. The port initializes those fields to zero; original fixtures explicitly control zero heap bytes, while later update arithmetic is unchanged. See [native-stun-particles.md](native-stun-particles.md).

The cloned-prefix disc mapping repair is a reference-environment correction, not a game defect. Browser implementation fixes are not original defect corrections.

- Sky sun/moon/nebula texture mapping: original `004a2190` assigns corner3 the same UV as corner1. Executing `004a1fc0 → 004a1ea0 → 00439550` confirms both entries reach the renderer; the two triangles display the same half of the bitmap with opposite orientation. The port changes only corner3 from `(255,0)` to `(0,255)`, preserving the remaining source geometry, intensity, artwork and projection. Source-exact fixtures retain the original UVs, and separate regression checks require the corrected rectangle. Native pixel comparison is still pending and must treat this as an intentional difference. See [native-moon-sky.md](native-moon-sky.md).

## Random seed clock origin

Original `00499190` samples `WINMM!timeGetTime` and adds18 modulo2^32, confirmed from the decrypted live import call. The browser uses `performance.now()` through the same unsigned millisecond calculation. Windows uptime and browser monotonic time have different origins, so separately launched runs do not share a random sequence. Recorded milliseconds or a seed can be injected for deterministic replay. See [native-rng-seed.md](native-rng-seed.md).

The original particle visibility cache is refreshed by actual rendering (`00496e50`) and read by subsequent simulation/render-effect traversals. The port refreshes it after each normalized four-tick render batch. This preserves the prior-pass visibility gate while making offscreen effect simulation independent of display refresh rate. Native bounds, camera transforms and plane tests remain source-backed; see [native-particle-visibility.md](native-particle-visibility.md).

## Character reflection RGB correction

Original `43bac0` allocates an independent reflected projected-vertex buffer.
`43c040` writes its projected coordinates through `494f00`, which leaves the
RGB DWORD at +0x1c untouched, then `413f60` submits those uninitialized bytes.
Three different sentinel fixtures prove the arbitrary RGB survives into both
opaque and faded character reflection draws. The port copies the character's
current lit RGB into a separately owned mirror buffer. It retains original
reflection geometry, alpha, culling and owner-pass order. This deterministic
correction is intentionally not a claim of native heap-color/pixel parity.
See `docs/native-reflections.md`, `evidence/native/reflection-render-emulated.json`
and the character buffer-isolation regression in `tests/reflections.test.js`.

## Deformed and exploded proxy reflection correction

Original `4aa480` computes both normal and mirrored projected vertices for a
reflective deformed/activated proxy. Its subsequent `46d8f0` call ignores the
sixth reflection selector and always reads the normal buffer, so the attempted
reflection draws normal geometry twice. Sixty-four original execution cases
confirm the defect in both indexed and expanded-triangle branches; ordinary
cached proxies correctly submit their distinct mirrored buffer.

The port submits the computed mirror instead, retaining the same cached owner
height, opacity, pass, subdraw order and original expanded-face DoubleSide
state. Only vehicle proxies with the source-backed reflection cache receive
this correction. During explosion substitution, the mirror shares the active
clone's current positions and baked colors; the hidden ordinary source cannot
produce a second mirror. Reset retains the existing source cache, while faded
special proxies remain absent as in the original. Reflection resources are
disposed before their borrowed explosion geometry.

This is a narrowly scoped correction requested by Section8, not native pixel
parity. See [native-reflections.md](native-reflections.md),
`evidence/native/proxy-reflection-buffers-emulated.json`, and the original-buffer
and corrected shipped-glider regressions in `tests/proxy-reflection-buffers.test.js`,
`tests/reflections.test.js` and `tests/scene-reflections.test.js`.

## Straight glove-path duration correction

Complete original465cb0 execution confirms that its arc-length logarithms become
singular at a zero axis, or lose the small perpendicular component through
24-bit cancellation. The original then clamps the invalid result to5 ticks even
for1000-unit and5000-unit flights. The existing port uses the finite zero-axis
limit and an equivalent stable asinh formula, retaining original quantization
and minimum duration. The native fixture reports63 exact cases and six explicit
corrections; actual corrected flights finish with finite positions in both
coordinate conventions. This is an intentional arithmetic correction, not a
Wine artifact or a claim of full native trajectory equality. See
[native-glove-launch.md](native-glove-launch.md).
