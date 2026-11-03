# Intentional differences and provisional behavior

## Requested platform adaptations

- Startup begins automatically in the order Titus splash, X-Ray, Tate, then the in-engine intro. Browsers that require interaction for sound play the videos muted until the first trusted interaction; audio preparation and intro progression continue without a Start screen. That ordering corrects the prompt's reported sequence based on executable and runtime evidence; it is not an intentional departure from the original.
- Per the user's updated 2026-10-27 request, a single E or bottom-right Skip-button hold (1.5 seconds then; 2 seconds since PD160, 2026-11-03) skips the complete remaining Titus → X-Ray → Tate startup group, including touch. A partial hold survives natural boundaries within this group. The 3D intro is separate and needs a fresh hold after releasing the prior input. The focusable button also accepts held Enter/Space. Release, pointer cancellation/leave and focus loss reset progress. Internal intro cuts preserve the intro hold; pause/resume requires a fresh hold. Replay has the same intro control; the campaign outro has none. This deliberately differs from the original unskippable AVIs; in-engine intro Escape remains available. PD035 records the grouped-logo validation. The earlier `BVhGgTMA` stage covered only the two videos, passing three browser checks and 17 control-unit cases. The complete startup control in `Ct-EOBnV` passes three focused Chromium cases (full E path, full emulated-touch path across a natural intro cut, and natural videos plus Escape), nine new intro lifecycle cases, and the affected pause/resume check. The unchanged control module retains its 17-case baseline without a repeat run. See [the complete-startup validation record](../evidence/browser/startup-hold-skip-Ct-EOBnV-20261026-validation.json) and [the earlier two-video record](../evidence/browser/startup-hold-skip-BVhGgTMA-20261026-validation.json). Physical touch hardware and native audiovisual synchronization are not established by these checks.
- **Startup logos only once (PD158, 2026-11-03 request).** The original shows the Titus splash and the X-Ray and Tate movies on every launch. The port shows them until they have finished or been skipped once in this browser (`kao-port-v1:startupLogos` in local storage); later launches start with the in-engine 3D intro, which is unchanged. Clearing the site's data shows them again. Without usable storage they keep showing.
- **Fullscreen on the first click (PD159, 2026-11-03 request).** The first click or tap of each page load, outside the Fullscreen button, puts the game in fullscreen. Leaving fullscreen is respected: later clicks do not force it back, and the Fullscreen button still toggles it. iPhone Safari, which has no element fullscreen, is unaffected.
- **Skip ring (PD160, 2026-11-03 request).** The hold-to-skip control looks like the RedCat Spookkasteel port's: a "Skip" label beside a ring that fills clockwise from the top, with E in its centre, and no panel. The hold takes 2 seconds.
- **Touch screens skip with a single press (PD100, 2026-10-29 request).**
  - **When it applies.** Touch mode means the same detection as the touch controls, or any touch press while that setting is Auto.
  - **What changes.** The Skip button and its hint are hidden. One fresh press anywhere on the screen immediately skips the Titus/X-Ray/Tate group or the 3D intro, and also the campaign outro, which Escape already skips.
  - **What a press does not do.** It does not skip the next film by itself: a new film needs a new press. Its release and click are swallowed for 0.7 s, so they cannot select anything on the menu that appears.
  - **What is excluded.** Presses on buttons, form controls, open dialogs and the footer are ignored, as is a press that resumes a paused video.
  - **Desktop.** Mouse and keyboard keep the hold (2 seconds since PD160) and Escape.
  - **Verified.** Chromium touch emulation, and a Fairphone 5.
- Rendering uses requestAnimationFrame without an artificial frame limit. The ordinary simulation is fixed at the original intended125Hz, with data-driven animation state updates every fourth tick. Interpolated visual vertex positions smooth presentation; native quaternion/morph blending still needs pixel/motion comparison.
- Widescreen retains reference vertical field of view; portrait retains at least the reference horizontal coverage by expanding vertical field of view. Exception (PD099, 2026-10-29): the main menu (and the credits, which use the same scene) fills a portrait view by keeping the reference vertical framing and cropping the sides. The expanded portrait view showed the menu water's edge just below the original 4:3 frame, as a lighter band across the lower third, which the original never shows. Explicit resolution presets preserve their aspect ratio using fitted presentation. The native default uses separate focal scalesX=1,Y=1.25; explicitFOV is horizontal and16-bit quantized. Both were confirmed in live memory (default level and45-degree menu). The same axis expansion is applied to each; the original default anisotropy is preserved at4:3.
- Resolution,25–200% render scale, persistent controls/audio settings, touch buttons, standard-controller digital intent, responsive UI and safe-area layout are browser adaptations.
- Touch screens (2026-10-28 request): touch controls appear automatically on detected touch devices (mobile user agents, iPadOS, coarse-pointer touch screens) and after the first real touch on any device; the Touch controls setting still forces them on or off. The game fills the whole screen and the controls overlay it. A movement stick with the RedCat Spookkasteel stick graphic steers camera-relative movement through the original joystick axes by default (PD097). With the tank-controls option it gives KAO's digital tank directions in eight sectors (up runs, down walks back, left/right turn, diagonals combine). It aims the camera while Look is held. Buttons: Punch, Tail, Glove and Jump bottom-right; ◀ Step, Turn 180° and Step ▶, then Look, Camera and Flag (drop checkpoint) above them (180° moved from the left side on 2026-10-29); and the existing pause button top centre. The right-hand cluster sits above the original bottom inventory row. Validated in Chromium with phone touch emulation (`evidence/browser/touch-controls-*-20261028-b.*`), not on physical devices.
- In scenes with the original boss-head HUD, the browser pause button sits below the scaled inventory row with a44×44 CSS-pixel target. The head row retains its source count/spacing and fixed starting edge after hits; its center follows the existing responsive HUD framing. See `boss-hud-port.md`.
- Explicit UI/focus input clears require release of held controller actions and suppress keyboard repeat; ordinary gameplay and checkpoint retry retain held input. Controller Options navigation and touch-capture cleanup are browser adaptations validated by the bounded CPU checks in `input-coverage.md`, not physical-device testing.
- Per the user's explicit 2026-10-23 instruction, audio is not limited to the reference install's22,050Hz setting. Original WAV files are copied unchanged, ADP music is decoded at its source44,100Hz rate, and Web Audio uses the browser/device output rate without a requested sampleRate. Native integer-frequency calculations preserve pitch ratios; they do not downsample the port's assets or output. This intentionally omits the original effect loader's22,050Hz cap.
- Per the user's explicit2026-10-23 instruction, the browser renderer must not reproduce the original configured16-bit display/framebuffer limit. The port uses full-color WebGL output and does not add RGB565/555 quantization, display dithering or banding. Original artwork, texture content and source lighting remain the reference. Framebuffer-depth differences in Wine captures are excluded from pixel-parity targets rather than lowering browser output quality to match them.
- Focus loss and long rendering interruptions pause active gameplay/intro and clear inputs. Resumption is explicit; elapsed suspended time is not simulated. Video pauses independently and resumes by selecting it.
- **Camera-relative movement by default (PD097, 2026-10-29, requested improvement).**
  - **The original setting.** The PC release has a hidden `kao.ini` switch, `CameraRelativeControll`. It defaults to 0, and the supplied INI leaves it off, so the PC game ships with tank controls (up runs, left/right turn).
  - **What the port does.** It enables that switch by default for keyboard, controller and touch, to bring the controls closer to modern third-person games. The directions are relative to the camera: up runs away from the camera, right runs to its right. The original routine `0046ba60` steers Kao, applying 10 % of the remaining turn each tick.
  - **Original behaviour kept exactly.** The mode is the original's, not invented: adapter `0046ba60` matches 2,149 original calls under Unicorn. The following are reproduced as the original has them:
    - the camera holds its angle until 20 idle input samples pass or the stick is pushed hard sideways;
    - ledge hang and push accept only a forward intent;
    - Look, ice inertia and vehicles fall back to the ordinary controls;
    - the analog magnitude saturates, so a stick steers the direction but does not change speed.
  - **Inputs.** The controller's left stick and the touch stick feed the original ±1000 joystick axes. The controller's left stick uses the configurable dead zone, scaled per axis as DirectInput does; the original's own dead zone is 50 %.
  - **Options.** Browser Options → **Movement controls** offers *Camera-relative (Dreamcast-style)*, the default, and *Tank controls (original PC)*, which restores the PC release's behaviour exactly.
  - **Tests.** Browser specs that compare against the original PC game start in tank mode.
  - **Unverified.** The name "Dreamcast-style" follows the user's recollection. The Dreamcast release's own controls were not available for comparison.
- Catch-up limit (PD087, 2026-10-28): the original `0044aad0` runs every elapsed 8 ms tick before the next render, without a maximum. The port runs at most 10 ticks (80 ms) per rendered frame and discards the excess owed time. A device that cannot simulate in real time (slow phone CPUs) therefore runs in slow motion instead of falling further behind each frame until the 0.5 s interruption guard pauses it. Tick order and per-tick behaviour are unchanged, and no time is discarded while every frame takes 80 ms or less (12.5 fps or more).
- Touch-device Auto resolution (PD090, 2026-10-28; budget since lowered, see the touch-device rendering entry): on detected touch devices, Auto limits its effective pixel ratio to a 1280×720 (921,600-pixel) budget, never below ratio 1. On a 411×834 CSS phone at ratio 2.625 that is 674×1367 instead of 1079×2189. Explicit resolution presets and the render-scale slider are unaffected, and the options panel says when the budget applies.
- Touch-device rendering (PD101, PD103, PD104, PD134, 2026-10-31): on detected touch devices the context has no MSAA, Auto stops at an 854×480 (409,920-pixel) budget instead of PD090's 1280×720, the sRGB output uses a sqrt-based curve within 0.41 of a byte, and at most 60 frames per second are rendered. A new "Full screen resolution" option, shown only on these devices, uses every screen pixel. Edges are softer and thin geometry can break up slightly. Desktop is unchanged.
- HUD presentation (PD102, PD114, PD119, PD146, PD153, 2026-10-31): the inventory is drawn off screen when something in it changes and shown as top and bottom strips, with the spinning coin on its own strip. The native engine redraws it each frame. The empty-heart backdrop is pre-dimmed, which also makes it dim in browsers whose canvas has no `filter`.
- Graphics-context recovery (PD091, 2026-10-28): when the browser restores a lost WebGL context, the port resizes, re-uploads its resources through three.js and asks the player to continue. It previously asked for a page reload. Rendering stays paused until then.
- Original audio49f880 runs once before each outer physics/render batch. The port runs its source allocator and mix metadata once per8ms prephysics tick so admission, fade and loop restart do not depend on display rate. Unpaused world-map audio uses the same fixed clock. During ordinary gameplay pause, existing physical buffers retain their playheads while new menu/preview cues use the same bounded pool; Music-row preview is a separately observed original exception. Focus loss still suspends all output. See `pause-audio-port.md`. Device end callbacks do not govern gameplay state. Timestamped Web Audio delivery retains short cues completed within one catch-up batch, preserving their intervals while allowing delivery latency when a frame/decode arrives late. Source WAV duration is retained instead of reproducing the original loader's downsampled integral sample count. See [native-scene-audio.md](native-scene-audio.md).
- Original heart depletion00454010 subtracts cumulative damage elapsed time once per rendered frame. The port samples the same arithmetic on the established four-tick visual clock, keeping its depletion speed independent of browser refresh. Controlled source100→20 damage settles after120ticks at that cadence versus66ticks when sampled everytick. The original per-call state/rectangle/UV arithmetic remains exact; no unverified low-health blink timer is added. See [native-hud.md](native-hud.md).
- Original mask/fade completion clears state during rendering, and death/retry admission reads those flags. The port samples the original transition kernels once after every125Hz dispatcher tick, making retry timing independent of display cadence. SVG draws the exact original opaque silhouette triangles above the HUD; its edge rasterization is a browser adaptation. Only opaque bands beyond the source rectangular outer boundary are extended for wider/taller viewports; the authored aperture and native4:3 projection are unchanged. See [native-transition-mask.md](native-transition-mask.md).
- Native particle manager00477270 executes at most one effect batch per render when its accumulated tick count reaches4, retaining only the remainder. The port executes every four logical ticks so electricity jitter/contact and the boss health-draining beam remain consistent across rendering rates. Native30FPS sampling confirms occasional five-tick gaps; this normalization is a requested frame-independence adaptation, not exact low-FPS native scheduling.
- Exit is unavailable because ordinary pages cannot close an independently opened browser tab. Its tooltip tells the player to close the tab. Fresh Continue/Load entries are unavailable when there is no browser save, matching the observed native empty-save menu state; current/named saves now persist the recovered v4 fields, including immediate occupied-slot overwrite. Clicking an unlocked map level selects and starts it immediately. Keyboard and gamepad directional selection and confirmation remain available; there is no separate Start level button.

- World-map entry (PD055, 2026-10-28): by user decision the port now matches the original. Return (the checkpoint action) and pointer clicks enter the selected level; a held JUMP only starts a cheat sequence. The earlier jump confirm, removed here, was a port convenience.

## Provisional implementation, not fidelity claims

- Historical startup gap, corrected2026-10-25: earlier browser builds allowed immediate Escape/click skips of the native unskippable AVIs. Those immediate shortcuts remain disabled; selecting a focus-paused video resumes it. The separate 2026-10-26 hold-to-skip control above is an explicitly requested adaptation. In-engine intro remains separately skippable. `PreparedFilmCollection` prepares all film shots before playback and retains soundtrack/configuration across shots. See `startup-menu-loading.md` and `native-film-loading.md` for the scoped natural-playback and collection evidence; complete audiovisual synchronization remains a separate verification question.

- Ordinary body collision now uses the recovered original polygon clipping/cylinder/cone solver and floor-query order (+50 probe, +10 grounded classification, +1 snap). Original x86 emulation fixtures and flat/jump traces cover bounded cases. Contact side effects, pushing, ledge grabs and special slope/vehicle branches still require broader integration and native gameplay evidence.
- Follow-camera arithmetic/Home/Look, original polygon/sphere queries and the all-candidates-failed recovery are source-backed. Recorded Home/Look samples and geometry boundary tests pass; full time-aligned obstruction gameplay and visual comparison remain open. The sky uses its recovered fixed projection.
- Menu/film geometry, original object tracks, script queues, model sounds, and15.625Hz cinematic timing are integrated. Complete audio output synchronization and every effect/visibility path remain under validation.
- Ordinary enemy patrol/chase/contact and melee/glove logic are integrated with native checkpoint/world archives. Native replay matches discrete states for the sampled first-level actors; some positional residuals remain. Bosses, vehicles, complete event/hazard behavior, effects and full campaign validation remain open requirements in feature-parity.md.
- The internal F2 asset inspection panel directly loads scenes and uses an orbit camera. Its visible Inspect assets button has been removed. It is not gameplay, a debug unlock, or a normal-progression test.

## Corrections to original defects

- Shared dynamic-light slots: original `00499eb0` clears allocation but leaves
  the enabled descriptor behind, so a freed slot can keep lighting geometry or
  emit stale light on reuse. PD006 clears released descriptors and requires a
  new owner to provide valid light data. Allocation capacity/order remain
  source-defined. Original and corrected cases are retained separately in
  [native-light-pool.md](native-light-pool.md).
- Keyed distance fades: the original mode1 inverse alpha is0 inside an opaque
  texel, so combining it with blend2 SRCALPHA makes the interior disappear until
  the character switches back to opaque drawing. PD009 preserves the original
  opaque key shape but blends its interior with diffuse opacity, allowing a
  continuous fade. The affected butterfly path is established by original code
  and captured renderer state; no live native butterfly fade image is claimed.
  See [native-keyed-owner-review.md](native-keyed-owner-review.md).
- Class11 ring degenerate input: equal minimum/maximum heights make the original
  `0047e730` scale non-finite. PD008 retains that diagnostic state but suppresses
  its invalid draw. No authored shipped class11 occurrence was found; this is a
  controlled degenerate-input guard. Regular ring behavior follows the original
  instruction fixtures in [native-ring-particles.md](native-ring-particles.md).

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


### Browser display gamma

The original brightness slider maps to gamma0.5..3.0, applied with exponent
1/gamma by rdx6f.dll's output ramp. The browser applies the same transfer in
sRGB to game presentation with neutral gamma1 at slider0.2. It preserves the
full0..1 endpoints rather than the original256-entry ramp's i/256 quantization
and65279 maximum at neutral. This avoids introducing a legacy output-range
limit. Prepared assets and WebGL/WebAudio formats remain unrestricted by the
current original configuration. Source evidence: `frontend-gamma-reference.json`.

Original held volume/brightness adjustment depends on rendered menu polls.
The browser repeats each4 measured simulation ticks (31.25Hz) while held,
keeping slider speed independent of high-refresh rendering. Arrow navigation
remains edge-triggered. Portrait controls retain the original glyphs but use
larger text, at least44CSS-pixel row targets, and scrolling where needed; the
original640x480 controls layout is retained in landscape.

The original rejects ordinary pause while its screen fade or transition mask
is active. The browser preserves that user-input restriction but still pauses
on focus loss, a rendering interruption or graphics-context loss during these
transitions. This prevents hidden advancement and resumes the same transition
instead of forcing the user to wait for an unfocused page to finish it.
