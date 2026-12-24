# KAO the Kangaroo in the browser

**Play it: <https://games.nostalgiarealm.com/kao/>** or download it for Windows, Linux or a Mac with Apple silicon (Intel Macs follow): [GitHub](https://github.com/NostalgiaRealm/KAO-the-Kangaroo/releases/latest), [GitLab](https://gitlab.com/Nostalgia_Realm/KAO-the-Kangaroo/-/releases).

KAO the Kangaroo (2000), the Windows disc edition, in English, Dutch, German, French, Spanish, Italian and Polish. The game that runs is the original code: `kao.exe` and `rdx6f.dll` recompiled to WebAssembly from the [decompilation](recovered-source/README.md), on a Windows/DirectX 6 host with a WebGL2 renderer. Developed through AI-assisted reverse engineering with Claude.

Version 2.3.0. [Changelog](CHANGELOG.md), [release notes](docs/releases/2.3.0.md). Repositories: [GitHub](https://github.com/NostalgiaRealm/KAO-the-Kangaroo), [GitLab](https://gitlab.com/Nostalgia_Realm/KAO-the-Kangaroo).

## Playing

| | |
|---|---|
| Move, jump, punch, tail | arrows, Space, left Ctrl, left Alt; a controller; on-screen buttons on a touch screen |
| Skip logos or a film | E, Square / X, the Skip button or a tap |
| Settings | the ⚙ or F10: language, volume, 3D resolution, render scale 0.25×–5×, MSAA, touch controls, vibration, Skip button, FPS counter |
| Hide or show everything the port adds | F9; without a keyboard, three fingers or Select + Start |
| Full screen | F11 |

The downloads hold the whole game and need no internet. They are not signed, so Windows asks once. Saves stay on your own device: in the browser, or in the app's own folder.

## Build it, host it

From a clone, without the disc: [docs/building.md](docs/building.md) (browser, Windows, Linux, macOS). On your own website: [docs/hosting.md](docs/hosting.md). How it works: [docs/recomp.md](docs/recomp.md). Releases: [docs/releasing.md](docs/releasing.md). The original files: [original-game/](original-game/README.md).

```bash
npm ci
npm run recomp:build
npm run recomp:package
npm run recomp:serve
```

## What was tested

**Level 1 was played for real** (2.3.0, 2026-12-23): from a new game through completion, the save, the unlock of level 2, a checkpoint, a lost life and the retry. The other levels were only loaded and played for a short while by a script. **Not every level and difficulty was played to the end.** Browsers: Chromium, Firefox and WebKit, and Chrome on an emulated Android phone. The desktop apps: see the [release notes](docs/releases/2.3.0.md). Vibration was tested with simulated controllers only. Rick played 2.2.0 on a Fairphone 5 without problems. No crash, hang or progression blocker is known. Everything in detail, and every known difference from the original: [docs/functional-parity.md](docs/functional-parity.md).

# The 1.x port (Classic)

The rest of this README describes the 1.x port, a Three.js reimplementation, which is still in this tree (`src/`, `index.html`), on the `javascript-port` branch, and at <https://games.nostalgiarealm.com/kao/classic/>.

This is a browser port of the supplied Windows disc edition of KAO the Kangaroo (2000). The project contains reproducible original-asset conversion, a Three.js browser runtime, and native behavior analysis. Normal progression has been played through Levels1–6, Boss1 and Levels08–10. Full campaign traversal is stopped under the user's latest instruction; the closed Level11 session is historical, and the latest genuine durable save remains completed Level10. The current work compares and corrects the port against the [recovered original-code corpus](recovered-source/README.md), with proposed and implemented changes in a [separate register](docs/post-decompilation-changes.md). Complete campaign, optional-content and whole-game audiovisual parity remain unverified. See [PLAN.md](PLAN.md) and [feature parity](docs/feature-parity.md) for outstanding work.

## Prepare and run

Run commands from this project directory:

```bash
npm ci                    # also joins original-game/installed/kao.pak from large-files/
npm run prepare:assets    # converts original-game/installed/ into public/assets/
npm run dev
```

Open `http://127.0.0.1:5173/`. The splash, logo videos and intro start automatically. If the browser blocks autoplay with sound, playback begins muted and sound becomes available on the first interaction. During the Titus splash or either logo movie, hold **E** or the bottom-right **Skip** ring for **2 seconds** to skip all remaining startup logos together (they show only on the first launch in a browser) (on touch screens a single press anywhere skips instead). The 3D intro is skipped separately with a fresh hold. Releasing early cancels. Escape also skips the in-engine intro. Original font/logo/menu geometry are loaded from converted assets. New Game starts the ordinary campaign. Movement is camera-relative by default; Options → Movement controls restores the original tank controls. Click an unlocked level on the map to enter it immediately; keyboard and gamepad selection and confirmation remain available.

Requirements: Node.js22.12+ (tested24.13.1), npm, Python3 with Pillow, FFmpeg/ffprobe, and a C compiler for the original ADPCM converter. System packages were already available on the local machine. `npm run prepare:assets` reads the original installation in [`original-game/installed/`](original-game/README.md); to convert another copy, run `python3 tools/prepare_assets.py --source <game folder>`. It reads original files and writes only to this project. Prepared assets currently take approximately700MB; extracted sources, analysis evidence, cloned reference prefix and build output require additional space. Runtime asset URLs are relative to the deployment and contain no `/home/rick` dependency.

The original assets remain the original rights holders' content. Runtime code and asset converters are kept separate from generated original-game media. Format research provenance is documented in [asset formats](docs/asset-formats.md).

## Production build

```bash
npm run build
npm run preview
```

Open `http://127.0.0.1:4173/`. Deploy the entire `dist/` directory to a static HTTP host to run independently of Wine, D7VK, mounted media or the original executable. Vite uses a relative base for subdirectory hosting. Opening `index.html` directly with `file://` is not supported because assets are fetched as modules/JSON. The published copy is at https://games.nostalgiarealm.com/kao/ (see below).

### Publish to the website

`tools/deploy-website.sh` builds, stages `dist/` in `.local/web-deploy/kao` (ignored) and mirrors it over SSH with rsync to `/var/www/games.nostalgiarealm.com/kao` for **https://games.nostalgiarealm.com/kao/**:

```bash
tools/deploy-website.sh --dry-run   # list what would change on the server
tools/deploy-website.sh             # build, stage, upload and check the live site
```

Only changed files are sent; they are all put in place at the end, and files that no longer exist are removed afterwards, inside the destination folder only. The stage rewrites only files whose content changed, so a rebuild does not resend the ~740 MB of unchanged assets. Nginx keeps running; the hashed bundle names in `index.html` make browsers load the new code. Afterwards the script checks that the public address serves the new `index.html` and that the bundle has a JavaScript `Content-Type`. It refuses any destination that is not an absolute path ending in `/kao`.

One-time setup:

1. SSH key login to the server (default target is the `Debian` alias from `~/.ssh/config`): `ssh-copy-id Debian`.
2. Make the folder writable for your account so no `sudo` is needed; Nginx only needs to read it:

   ```bash
   sudo install -d -o rick -g www-data -m 755 /var/www/games.nostalgiarealm.com/kao
   ```

3. Nginx must serve the folder as static files and redirect `/kao` to `/kao/`, because asset URLs are relative to the page. No special headers are required. Do not add a catch-all that returns `index.html` for missing `.js`, `.json` or binary files.
4. Different target or folder: set `KAO_DEPLOY_HOST`, `KAO_DEPLOY_PATH` or `KAO_DEPLOY_URL` in `~/.config/kao-the-kangaroo/deploy.env`.

## Controls and settings

The Titus splash and logo movies show only on the first launch in a browser (PD158); later launches start with the in-engine intro. The first click or tap makes the game fullscreen (PD159).
The logo group and the in-engine intro show a Skip ring that fills while held (PD160).
Hold E or press and hold Skip for 2 seconds to skip the complete logo group;
release and hold again to skip the separate 3D intro. Keyboard users can also focus Skip and hold Enter or Space.
Moving a touch outside the button or losing focus cancels progress. Intro shot
changes keep the same hold; pausing requires a new hold after resuming. The
control also works when replaying the intro and is absent from the campaign
outro. A paused video resumes when selected. This requested convenience differs
from the original unskippable startup AVIs; intro Escape remains available.

The original keyboard defaults are preserved: arrows run/backward/turn, Z/X strafe, Space jump, left Ctrl punch, left Alt tail, right Shift glove, left Shift turn180°, Enter place checkpoint, Numpad0 look, Home hold camera close/reset. Escape pauses. Action availability in the input layer does **not** mean every corresponding mechanic has been completed. The parity inventory records remaining gameplay validation.

Options exposes every action's keyboard binding and implemented standard-controller mapping. Controllers can adjust options, open the binding list and navigate menus; physical-controller validation remains outstanding. Resolution chooses the exact base3D dimensions; Auto uses viewport dimensions×DPR once. Render scale25–200% scales both dimensions. UI remains at display resolution; explicit aspect ratios are fitted without stretching. Settings are stored in local browser storage and failures are reported visibly. The world map supports current-save Continue and nine named browser save slots with the original v4 data fields. Browser settings → Export save game downloads any of them as the original `.sav` file (PD161). Save is available from the map; selecting an occupied slot overwrites it immediately, as observed in the supplied Windows edition. Back to map discards unfinished level pickup/inventory changes. Full campaign reachability and every special stage are still unverified.

## Validation

For iteration, select only checks affected by the change. For example, an
ordinary-player movement change can use the relevant source and browser files:

```bash
node --test tests/native-trig.test.js tests/player-turnaround.test.js
npm run build
npx playwright test tests/browser/player-jump.spec.js tests/browser/player-turnaround.spec.js
```

Keep existing reports for unaffected systems. Repeat or broaden checks only
when new changes, a failure, or an unresolved concern warrants it. The following
are available full-suite/reference commands, not a checklist for every edit:

```bash
npm test
python3 -m unittest discover -s tests -p 'test_*.py'
npm run test:browser
node tools/validate_timing.mjs
node tools/compare_native_enemies.mjs
```

Browser automation uses installed Linux Chromium (`/usr/bin/chromium-browser`); override with `CHROMIUM_PATH` where needed. Its headless tests explicitly use SwiftShader. Some browser specs write fixed-name evidence files under `evidence/browser/`; to avoid overwriting historical evidence, run them from a scratch working directory with an absolute `-c` config path. Installed Linux Firefox is checked separately after building, with an explicit bundle and unused report tag: `FIREFOX_EXPECTED_BUNDLE=index-xkOLjxtO.js FIREFOX_TEST_TAG=firefox-local-check-1 node tools/validate_firefox.mjs`. Update the bundle argument if the build changes, and use a new tag for each run; the tool refuses mismatches and existing reports. Neither check establishes physical-device, Safari, Windows/macOS, controller or high-refresh hardware coverage. The desktop in-app Chromium preview is inspected separately. Native captures, decompilation and data tables are under `evidence/`; reports distinguish observed, static and unresolved behavior.

Version 1.0.0 includes PD001–PD161; its build identity (bundle name, dist tree hash, input hashes) is in the release's `BUILD-INFO-1.0.0.json`. Later changes are in [the register](docs/post-decompilation-changes.md) and [CHANGELOG.md](CHANGELOG.md). Highlights since PD097:

- **Phone performance (PD101–PD155).** Level 1 runs at 30+ fps at 800×360, DPR 2, with 8× CPU throttling (emulated, software GPU).
- **Startup and skip (PD156–PD160).** An interrupted music start (Firefox with Plasma Integration) no longer stops the game; the original icon is the favicon; the logos show once per browser; the first click goes fullscreen; the skip hold is a 2-second ring.
- **Save export (PD161).** Browser settings → Export save game downloads a save as the original `.sav` file.
- **Touch skipping (PD100).** On touch screens the Skip button is hidden; one press anywhere skips the logos, the intro or the outro.
- **Portrait main menu (PD099).** In portrait the main menu keeps its original 4:3 vertical framing and crops the sides, instead of showing the edge of the water below the original frame.
- **Coins on phones (PD098).** Coins and other keyed sprites drew as black squares on a Fairphone 5 (Adreno 643). The fix moves the keyed shader's discard out of uniform branches, verified on the phone.
- **Touch layout.** The touch 180° button now sits in the right-hand row between ◀ Step and Step ▶.

The previous build was `index-rQ5M1qAP.js` (2026-10-29), including PD001–PD097 and the touch controls.
- **Camera-relative movement (PD097).** By default the port uses the original game's hidden camera-relative control mode (`kao.ini` `CameraRelativeControll`), for keyboard, controller and touch: up runs away from the camera, right runs to its right. Options → **Movement controls** switches back to *Tank controls (original PC)*.
- **Verification.** The mode is the original's routine `0046ba60`, matched against 2,149 original calls under Unicorn.
- **Browser tests.** Browser specs that compare against the PC game start in tank mode, through `storageState` in `playwright.config.js`.

The previous build was `index-CTFn3oTV.js` (2026-10-29), including PD001–PD096 and the touch controls.
- **What changed.** PD092–PD096 cut per-tick CPU work on slow devices without changing results: deferred collider and display poses, direct query-bounds copies, cached object-state meshes, and a matrix refresh limited to proxy meshes.
- **Measured.** In the Android emulator at 4× CPU throttling, level.01 runs at 23–34 fps at full game speed (previously 11–16).
- **Evidence.** `evidence/browser/perf-tick-20261029/README.md`.

The previous build was `index-Dj0k12ET.js` (2026-10-28), including PD001–PD091 and the touch controls.
- **Touch controls.** Detected touch devices get a full-screen game with an overlaid movement stick (the RedCat Spookkasteel graphic), using KAO's digital tank directions, plus action, camera and checkpoint buttons. These were tested with Chromium phone emulation only.
- **Phone performance (PD101–PD155, 2026-10-31).** Level 1 reaches 41–45 fps standing and 31–34 fps running at 800×360, DPR 2, 8× CPU throttle, at full game speed (previously about 7 fps at half speed), measured with `tools/mobile-performance.mjs` on a software GPU on a quiet machine. Touch devices render without MSAA at an 854×480 pixel budget; Options → Resolution → Full screen resolution raises it. Only level 1 was verified, and no physical phone. Details: `docs/post-decompilation-changes.md`.
- **Android performance (PD087–PD091).** Catch-up is capped at 10 ticks per frame, so slow devices run in slow motion instead of pausing themselves. Off-screen proxy collision triangles are rebuilt only when queried. Needless per-draw shader lookups are removed. On touch devices Auto resolution keeps a 1280×720 pixel budget. A lost WebGL context is recovered.
- **Measured.** In the Android emulator with CPU throttling, level.01 runs at 54–59 fps at 2× (previously 20–27), and at 4× it no longer pauses itself (previously it did after every resume). No physical phone has been tested. See `evidence/browser/android-perf-20261028/README.md` and the probe in `.local/android-perf/probe.mjs`.
- **Checks.** 1,582 Node tests, the ten PD077–PD086 Chromium cases, three touch cases and all five `tests/browser/platform.spec.js` cases pass.

The previous build was `index-CxQVqZPW.js`, including PD001–PD085 (2026-10-28). The fourth pass checks the remaining items against the original: Restore Keys on the map, the countdown, strict depth, the original image resize for full-screen pictures, and native confirmation of the fuse sound, entry 42, the split rule and the push. PD086 then corrected boss2 starting its chase late; its opening now matches the original exactly (build `index-DLTvJT6x.js`). The full suite (1,574 tests) and ten Chromium cases pass.

The previous build was `index-VqKDi08k.js`, including PD001–PD076 (2026-10-28). The third pass covers saves, options, pushables, hurt and attacks, water, the ride timer, particles, camera boxes and the formerly failing tests; 1,117 affected tests and seven Chromium cases pass.

The previous build was `index-X19rR9e1.js`, including PD001–PD060 and the PD053 two-colour background (2026-10-28). It adds the second comparison pass: music, enemy push, sounds, vehicles, archives, cheats, the P pause and the sky.type 3/4 background. Focused Node checks and six Chromium cases pass; see the area tracking at the end of the change document. No full campaign, Wine capture or full suite was run.

The PD035 combined build was `index-5kSWNAqO.js`, including PD001–PD035 in the [separate change document](docs/post-decompilation-changes.md). One hold skips the entire Titus/X-Ray/Tate group; the 3D intro requires a separate hold. All 36 affected source checks and three focused Chromium cases pass, covering natural autoplay, grouped keyboard skipping and portrait touch skipping. Earlier direct map entry, audio and native comparisons retain their original validation scope. No unrelated suite or full campaign was repeated. See [the PD035 receipt](evidence/browser/PD035-final-validation-20261027.json).

The historical audio correction build is `CcNev4b6`. It adds native music-slider gain, automatic ambient zones, character/scenery sound ranges and animated origins, plus overlapping animation sound tails. Actual original32/browser recordings cover the menu, randomly selected Levels17/18/29/28 and Bosses2/3. All12 isolated menu level comparisons pass; the final Level28 conveyor comparison matches native voice counts and positions. Retained CUE/B9 recordings keep their actual build identities; overlapping mixtures and unmatched action timing have explicit limits. See [audio results](docs/audio-parity-sample.md), [validation](docs/validation.md), and [the exact source/runtime archive](evidence/browser/CcNev4b6-validation-index.json). That campaign later stopped with its Level11 session closed; the genuine completed-Level10 save and Level11 observations are preserved separately. Full-game completion and audiovisual parity remain unverified.

The prior `DjH1NqmF` build uses native float32 trig coefficients for ordinary player movement. All80 Turn180 positions now match the original exactly;10 relevant source checks, two timing schedules and only the two affected Chromium jump/turnaround cases pass. No full suite or vehicle batch was repeated.

The previous `CUJ2D9ww` build corrects cached controls and both vehicle boarding boundaries. The follow-up adds126 exact original floor comparisons,51 relevant source checks and matching60Hz/irregular timing hashes. All six affected vehicle browser checks now pass on that build; the first batch passed five, and only Level27 was repeated after a feedback-observation guard stopped its run. The earlier mixed `CKzThVmZ` result and failures remain archived. The prior `DCRAtiXF` build corrects turnaround movement/collision order;18 focused source checks and one trusted-key browser test pass. The previous `0uLME36y` build adds filtered vehicle input and the original quarter-sampled airborne counter. Its32 focused source tests and six affected Chromium vehicle checks pass; unrelated suites were not repeated. The `DSZTXMt6` controller snapshot previously passed1,034 source/evidence tests and25 Chromium checks, including a fresh ordinary jump/release/pause/landing run. Exact source/runtime/report snapshots are indexed separately under `evidence/browser/`. The earlier `Bq65D7IE` snapshot includes original ice inertia and speed power-up behavior, with1014 source/evidence tests,19 Chromium checks,23 trusted Firefox actions and a fresh ordinary checkpoint/death route. Earned Level6 completed on frozen7F and Boss1 on Bq65D7IE; both durable saves passed clean-restart Continue and named Load. Five new32-bit Wine jump captures include275 exact observed forward-scalar comparisons, with bounded sampling and branch assumptions. Controller/touch tests use synthetic input APIs; physical devices remain unverified. Source changes and earned routes retain their own evidence scopes in [validation](docs/validation.md).

Browser tests serve the static production output on4173; they do not use the
live Vite server. `npm run test:browser` builds first; a direct
`playwright test` invocation uses the existing `dist`, so rebuild after product
changes and record its bundle. The dev watcher excludes the cloned Wine
environment and does not follow its filesystem links.

Committed coin requirements can be audited from an already exported storage
snapshot without opening a browser profile or changing a save:

```bash
node tools/audit_earned_coin_backlog.mjs evidence/browser/earned-boss01-completed-storage.json evidence/browser/new-coin-audit.json
```

The output path must be new. The optional final argument selects save slot0–9
(default0/current). This records the EXTRA coin deficit and the source/save
hashes; it does not infer completed routes or bonus visits from save flags.

## Reference investigation

See [reference environment](docs/reference-environment.md) for isolated prefix creation and launch commands, source hashes, disc mappings, D7VK version, original640×4804:3 vs wrapper2560×1440, and captures. The original installation, configuration and saves must remain untouched. Native testing uses `.local/reference/`, never the original prefix. See [original behavior](docs/original-behavior.md), [validation](docs/validation.md), and [intentional differences](docs/intentional-differences.md).

The current intro/menu/loading work and remaining front-end gaps are documented in [docs/startup-menu-loading.md](docs/startup-menu-loading.md). Startup now includes the original Titus splash before both videos; the in-engine intro retains its music across all eight shots. Main/difficulty menus and loading screens use the recovered original artwork/layout. Run only the focused checks relevant to a change (for example `node --test tests/startup-ui.test.js` and `npx playwright test tests/browser/startup-ui.spec.js` after building); do not rerun the full suite at every step.
