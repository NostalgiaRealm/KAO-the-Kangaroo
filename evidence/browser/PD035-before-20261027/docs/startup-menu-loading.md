# Startup, menu and loading presentation

Updated 2026-10-26. This document records the startup, menu and loading changes
and their verification scope. Full campaign validation remains stopped. PD034
adds automatic startup and immediate entry when clicking an unlocked map level.

## Corrections

- Restored the supplied Titus bitmap before X-Ray → Tate → the in-engine intro.
  `44c1e0` requests 240-tick fade-in, a timer strictly greater than120, and
  240-tick fade-out. `44bbb0`, `44bc40`, `453dd0` and the125Hz timer establish
  byte alpha and4.808seconds. Hidden browser documents retain the splash;
  startup proceeds automatically. Where browser policy blocks sound, movies
  begin muted and the first trusted interaction enables sound.
- Main/difficulty labels now use the original cropped font widths, row scales,
  selection tint/enlargement, center320/330 and logo rectangle175/-60/290/290.
  The old square glyph images and viewport-dependent flex layout were removed.
  Real buttons retain accessible names and keyboard/gamepad/pointer navigation.
  A stationary pointer cannot steal the default selection as a menu opens.
- A valid Current save selects Continue. A fresh profile selects New Game.
  Difficulty starts on Normal, over the original animated shore. Dialogs in
  the menu no longer freeze that scene. Browser settings remain accessible.
- Loading uses a full fitted4:3 original bitmap, half-bright even logical rows,
  and original-font LOADING right-aligned at600/400 with scale0.6. Bonus areas
  use the shared `misc/bonus.bmp`; scenes without artwork use black. Internal
  scene IDs are no longer shown. Simulation remains blocked until assets and
  hero initialization are ready; no cosmetic delay or fake progress bar.
- The intro soundtrack previously stopped after the first shot: only that
  shot supplies `sound_track=80`. Later film cuts now retain the track instead
  of clearing it. Intermediate cuts retain the previous displayed frame during
  asynchronous loading instead of flashing a level-loading card. The native
  `45c740` loads the film collection once; `45c630` swaps its shots.
- Credits collapse the main labels around the native330px menu center.
  Media state/handlers are cleaned on both successful playback and failure;
  the paused flag cannot leak into the next movie.

Implementation: `src/startup-ui.js`, `src/platform/movie-skip.js`, `src/main.js`,
`src/style.css`, `index.html`.
`tools/native/export_startup_ui.py` validates the disc PE SHA256 and extracts
main/difficulty rows and localized labels into `public/assets/startup-ui.json`.
The normal asset-preparation workflow invokes it. No Linux/Wine paths are
needed by the resulting browser build.

## Native32 evidence

`evidence/reference/startup-ui32-20261025-c/report.json` records the bounded
640×480×32 D7VK XP clone, ordinary keys and read-only memory. Captures include
Titus/X-Ray/Tate, the main/difficulty menus, loading, Level1 and pause. It is
not an earned campaign run. Screenshots are of the owned window only; sampled
memory and the last displayed frame are not an atomic presentation capture.

All41 captured active Titus fade samples match the source byte-alpha formula
exactly. The native loading image is `loading-000.png`. Against the isolated
browser's640×480 loading screenshot, mean absolute RGB byte error is
1.583/1.470/1.115 over the entire image. This is a bounded image comparison,
not pixel-identical parity: browser bitmap/font sampling differs. The selected
menu/difficulty text sizes and positions were also inspected visually.

AttemptA found the old `/run/media/rick/KAO` mount absent. AttemptB restored
disc access but its short menu wait expired while Tate was still playing.
AttemptC used a longer bounded observation. Their evidence remains retained.
The reference helper temporarily maps only the clone's e:/f: directories to a
workspace copy of the supplied unpacked disc; raw e::/f:: use the suppliedISO.
It restores the clone's exact Current save, INI, SET and directory mappings
after closing its owned process. All21 protected original-file hashes pass.

## Focused browser evidence

- `tests/browser/startup-ui.spec.js`: Titus/order, fresh default, animated
  difficulty, intentionally delayed scene request, no hidden player advance,
  loading at640×480/1280×720/390×844, ordinary New Game and return-menu Continue,
  options access, natural completion of both converted movies and focus resume.
- `tests/browser/intro.spec.js`: all eight unskipped intro shots, source timing
  and final-only mask; track80 continues with increasing time in every shot.
  `intro-playthrough.json` records57.967seconds wall time, including browser
  loading, versus56.896seconds of authored simulation. No page/asset errors.
- Existing focused loading-time blur and credits navigation/music checks pass.
- Two source checks cover Titus alpha boundaries and main/shared-bonus artwork
  selection. The broad source/gameplay/scene suites were not rerun.

Reports and screenshots use the `evidence/browser/startup-ui-*` prefix.
Build-specific scope and the final retained sources are listed in
`evidence/browser/startup-ui-validation-index.json`.

## Continued front-end implementation, 2026-10-25

The original AVIs are unskippable. The 2026-10-25 port implementation matched
that behavior while retaining browser focus-loss pause and click-to-resume.
Its focused natural-media test passed, including an attempted Escape/click
during X-Ray. The later requested port adaptation below supersedes the
unskippable port behavior; the in-engine intro remains separately skippable.

### Requested startup-movie skipping, 2026-10-26

At the user's explicit request, both startup videos and the complete in-engine
intro can be skipped by holding E or the bottom-right Skip button for 1.5 seconds,
including touch. This is an intentional port adaptation, not a newly observed
native behavior. The hold uses elapsed wall time and displays progress. Each
video and the intro require a fresh hold; internal intro cuts keep that hold.
Release, cancellation, pause or focus loss resets progress. Resume requires a
new hold. Intro replay has the same control, while loading, menu and campaign
outro hide it. Escape remains available for the in-engine intro; a tap or
ordinary Escape/click does not skip either video. Video pause/resume remains.
Film completion ends the control and pauses immediately, before asynchronous
menu loading, so natural completion, Escape and a completed hold cannot finish
the same collection twice.

The earlier two-video stage `index-BVhGgTMA.js` passed three focused Chromium
checks in 53.898 seconds: keyboard (15.558 seconds), browser-emulated touch
(12.807 seconds), and natural playback/focus (24.834 seconds). Its historical
records remain `evidence/browser/movie-skip-BVhGgTMA-20261026-results.json` and
`evidence/browser/startup-hold-skip-BVhGgTMA-20261026-validation.json`.

The complete-startup stage `index-Ct-EOBnV.js` passes the updated keyboard path
to menu (21.203 seconds), portrait emulated-touch path to menu (36.001 seconds),
and existing natural-video playback/focus plus intro Escape case (25.348
seconds). All three passed once in 83.576 seconds overall, with no page errors
or flaky results. The touch hold began in intro shot1 at tick2676 and crossed
to shot2 tick6 with 1004ms of progress before reaching the menu. The intro
portrait screenshot shows the bottom-right button, hint and progress clearly.
Nine new lifecycle cases cover loading, held-key boundaries, cuts, replay,
focus/pause, simultaneous completion, errors and later outro completion; the
relevant pause/resume case also passes. The unchanged hold-control module
retains the earlier 17-case baseline and was not unnecessarily retested.
Evidence: `evidence/browser/movie-skip-Ct-EOBnV-20261026-results.json` and
`evidence/browser/startup-hold-skip-Ct-EOBnV-20261026-validation.json`.
Physical touchscreen behavior remains untested. These control checks are
separate from native audiovisual synchronization and campaign verification.

`PreparedFilmCollection` prepares all shots and audio assets before playback.
Scene activation, sounds and events remain deferred until selection; unused
and cancelled resources are disposed. The first shot's configuration is
retained across the collection, as the original45c740/45c630 loader requires.
This restores first-shot fog, sky and sun; the soundtrack remains continuous.
Six collection tests include cancellation followed by late resource creation.
See `native-film-loading.md` and `film-cut-bootstrap.json` for source evidence.
The latter establishes new-shot tick0 dispatch before another timer wait.

`FrontendMenuView` now draws options, controls, named save/load and native
level/map pause menus using the original fonts and metadata. Native pages
collapse through the32/63tick switch/finish boundaries; navigation is bounded.
Controls include original key names, duplicate removal, explicit unbinding,
and native entry focus. Exact-black slider backgrounds are transparent.
Brightness uses the recovered inverse-gamma display curve in sRGB; the browser
keeps full-range endpoints instead of copying the old256-step hardware ramp.
Browser settings remain separately available. Read-only slot previews show
the selected map without replacing the campaign or writing Current.
See `frontend-menu-integration.md` for native addresses and helper contracts.

BHP2tYz4 passed two focused browser checks: the complete unskipped eight-shot
intro with running audio at the menu, and original submenu/rebinding/brightness/
ordinary save and read-only preview integration. Its bundle is retained under
`evidence/browser/frontend-BHP2tYz4/`. Before it, D12DEEVQ reached all eight shots
with no browser/asset errors, but exposed a menu/audio-resume ordering race;
that failure is recorded, not counted as a pass. Natural media and loading
presentation checks passed on D12. Its initial bundle was hashed during
capture but was not archived before rebuilding; do not claim retained bytes.

The full original unskipped32-bit startup/intro recording and preservation
checks are in `native-intro-complete32.md`. A separate browser capture at
`evidence/browser/intro-comparison-D12DEEVQ-a/` confirms continuous track80:
whole-track correlation0.98851 with supplied audio, same capture offset in six
windows, no paused intro samples. Direct screenshot/read-only-tick pairs show
closely aligned camera/actor geometry. Video timestamps alone were unsuitable
for precise matching. Texture sampling and sky cloud phase differ. A first
cumulative-time-only correction on v-bqjlfh made cloud residuals worse, so it
is **not** marked visually verified. Source analysis now identifies a separate
U-versus-V scrolling-axis defect. The corrected DJv4uqi0 capture reduces the
shot4 sky-region RGB mean absolute errors from42.95/21.12/13.39 to
9.07/3.13/5.56; this is bounded shot coverage, not pixel-identical full-intro
parity. See `intro-audiovisual-comparison.md`.

## Current front-end checkpoint

The integrated CWgeBF2G submenu check passes: original options/controls,
rebind/unbind, bounded focus, held slider changes, gamma, portrait390×844,
difficulty cache, fresh Normal entry, pause, Back To Map, named save and
non-mutating load preview, plus access to browser settings. No page errors or
missing assets occurred. The pause screenshot was inspected with the actual
inventory pixels restored, and save uses the full fitted4:3 map. The final of-cUQJ6 build also hides browser utilities during pause to keep
them clear of inventory; its integrated check passed in38.0seconds.

Native32 settled comparisons are indexed in `frontend-native-capture.md`.
Original options/controls/default focus/difficulty cache, level/map pause,
save/load layout and transparent slider backgrounds are captured. Audio
continuity is bounded; mixed sound-test correlation is insufficient for exact
perceptual audio parity. Captures retain their synchronization/input failures
and all original/clone restoration outcomes. The source-backed pause gate is
now implemented, with browser safety suspension retained during fades/masks.

The delayed-film-focus regression passed on v-bqjlfh. The sky-axis comparison
passed its bounded improvement criterion on DJv4uqi0. Complete intro timing
and music coverage belongs to the separately identified earlier builds, not a
new full-suite rerun. Remaining texture/filtering/audio comparison limits and
physical controller/mobile/Safari coverage are explicit; they do not block
resuming the ordinary campaign investigation.

The earned Level11 profile was rechecked at paused151 on immutableCRP/port4179,
with100health/544coins/0gloves/0reserve lives and no recorded errors. Front-end
builds are isolated and have not replaced that campaign runtime.
