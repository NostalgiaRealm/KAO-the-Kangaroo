# Startup, menu and loading presentation

Updated 2026-10-25. This is the current priority before resuming the earned
Level11 campaign. The complete port and complete front-end parity are not yet
finished.

## Corrections

- Restored the supplied Titus bitmap before X-Ray → Tate → the in-engine intro.
  `44c1e0` requests 240-tick fade-in, a timer strictly greater than120, and
  240-tick fade-out. `44bbb0`, `44bc40`, `453dd0` and the125Hz timer establish
  byte alpha and4.808seconds. Hidden browser documents retain the splash;
  there is still one initial browser sound-enabling gesture.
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

Implementation: `src/startup-ui.js`, `src/main.js`, `src/style.css`, `index.html`.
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

## Remaining front-end work

1. Bring options and named save/load dialogs to the original visual layout,
   while retaining the requested modern display/audio/control settings and
   readable portrait presentation. Verify original submenu transition/sound
   behavior; main↔difficulty currently switches immediately.
2. Resolve the existing browser movie-skip deviation. Repeated Escape in the
   new native capture did not shorten either AVI; `44c120 → 418810` advances
   by video time without a skip-key predicate. Browser Escape/click skipping
   is still supported by the current implementation/test helpers. It must not
   be called verified original skip behavior. Intro Escape works in both.
3. Compare the complete unskipped intro visually and audibly against a timed
   native32 recording. Browser shot order, logical timing and soundtrack
   continuity pass; exact event/audio synchronization remains unverified.
   Browser cuts still have short asynchronous load pauses; the original loads
   the collection up front. These are not part of the authored56.896seconds.
4. Continue physical controller/mobile/Safari and other requested platform
   coverage when available. Current checks are Linux Chromium and earlier
   retained Firefox evidence, not a new device-matrix pass.

The earned Level11 profile remains paused at tick151 on immutableCRP/port4179,
with100health/544coins/0gloves/0reserve lives and no errors. The newer front-end
build is separate and has not replaced or migrated that campaign runtime.
