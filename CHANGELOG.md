# Changelog

## 2.3.2 — 2027-01-01

- **Fixed:** the music could drop out for a moment when a level began or the device was busy (PD215).

[Release notes](docs/releases/2.3.2.md).

## 2.3.1 — 2026-12-27

- **Fixed:** when a download ended early or the connection broke, loading could stop or ask you to try again. In Firefox it could stay on the loading screen. The game now waits and asks again by itself.

[Release notes](docs/releases/2.3.1.md).

## 2.3.0 — 2026-12-24

A language chooser in the game's own art, the display's full frame rate, controller vibration, and desktop apps for Windows and Linux. [Release notes](docs/releases/2.3.0.md).

### Added

- Language chooser: the original launcher's picture with English, Nederlands, Deutsch, Français, Español, Italiano and Polski on its ovals. Kao's glove punches the one you choose. Mouse, touch, keyboard and controller (PD209).
- The language can also be changed in the settings while playing (PD207).
- Desktop apps for Windows (installer, zip), Linux (AppImage, tar.gz) and macOS (dmg, zip for Apple silicon and Intel; added later the same day): complete, offline, with their own saves (PD212).
- Controller vibration, after the Dreamcast version: getting hurt, hitting enemies, beams, the hovercraft, the water vehicle, the snowboard and being stunned. Can be switched off (PD206).
- FPS counter and Show skip button in the settings (PD211, PD210).
- Guides for [building](docs/building.md) every version from a clone and for [hosting](docs/hosting.md) the game on your own website.

### Changed

- The game draws at the display's own rate, up to 125 pictures a second; it was 60 on every display. Its speed stays the same (PD205).
- One press of E or Square / X, or one tap, skips the logos or a film; E no longer has to be held (PD210).
- F9 hides and shows everything the port adds to the picture, not only the ⚙ (PD210).
- A start needs 49 requests to the server instead of 124, and all downloads wait together when a server refuses one (PD210).
- The settings and messages follow the game's language (PD209).

### Fixed

- Resizing the window, going full screen or turning a phone could damage the game's memory: a skewed world map, or a crash later on, for example at Exit (PD214).
- The game did not start at all on a server that limits requests strictly; it now waits its turn (PD210).
- Spelling and line breaks in the Polish texts, after the later Polish releases (PD208).
- A short press of a key, touch button or controller button was lost when the game was busy with a slow frame (PD213).

## 2.2.0 — 2026-12-20

German and Polish start again, the game rides out server refusals and dropped downloads, the 3D options meet the project rule, and open tabs survive a website update. [Release notes](docs/releases/2.2.0.md).

### Fixed

- The language list: Deutsch and Polski stopped the game before its first frame, because the game has no `GER` or `POL` text. The page now offers English, Nederlands and Italiano, the disc launcher's three, plus Deutsch, Français, Español and Polski from the disc's text. Old `lang=GER` and `lang=POL` links still work (PD203).
- A server that refuses a request (429, 503), a dropped connection or a download cut short no longer stops the game: it waits (the server's Retry-After, or a growing pause, up to two minutes), says so on the page and tries again (PD204).
- Render scale now runs from 0.25× to 5× in 20 steps; a choice saved by 2.1.3 carries over. Auto at 1× uses the screen's full pixel density, on phones above 2× too (PD204).
- A picture size or edge smoothing the graphics card cannot provide falls back to one it can, and the Options say so (PD204).
- A tab opened before a website update and played after it loads the game module of its own build (PD204; tabs of 2.1.3 and earlier read the newest).

### Added

- F9 hides or shows the ⚙ Options button. Without a keyboard, Select + Start on a controller, or a three-finger tap, shows it again and opens the Options, which a controller can now operate (PD204).
- Testing of the recompiled game: `docs/functional-parity.md`, the headless and browser cases in `tools/parity/` and `evidence/parity/results.csv`. Every level and boss is entered and played on all three difficulties; levels 1 and 2 are earned from a new game. Since 2026-12-20 the project tests a representative level plus the browsers and Android instead of every level on every difficulty ([AGENTS.md](AGENTS.md#testing-scope)).
- Route tools for that testing: `?record` on the page records the keys of a played level for an exact headless replay (`recomp/web/record.js`, off unless asked for); `tools/parity/goexplore.mjs` searches routes with save states, `chain.mjs` earns them level by level, `deathprobe.mjs` adds a checkpoint, death and retry.
- `.recomp.json`: what the project is, from which release and how far along, in the format of [recomp.fyi](https://recomp.fyi/spec), so lists such as recomp.board show it as the project describes itself.

## 2.1.3 — 2026-12-14

Faster loading on phones and slow connections, and a picture that fills every screen shape and follows the window after 2.1.2. [Release notes](docs/releases/2.1.3.md).

### Fixed

- Phones and slow connections: the 3D intro no longer crawls or freezes after the logos, and New game no longer hangs on loading level 1. The game's archive is now fetched ahead, several parts at a time (the intro and level 1 while the logos and the intro play), and time spent loading no longer puts the game's clock behind its sound (PD196, PD197).
- Levels load sooner on slow connections: the level selected on the world map is fetched before Enter, the next level while the current one is played, and a level's list now includes everything it reads when entered first (sounds shared with earlier levels, its bonus stage) (PD198).
- `kao.pak` is downloaded compressed: the read-ahead reads `kao.pakz`, the archive's 64 KB pages deflated one by one, about 68 % of the bytes; levels and the intro start sooner on slow connections. A synchronous read could take the slot of the page it had just placed when the cache was full of pages still on their way (PD199).
- The picture fills every screen shape: wider than 21:9 without side bars, and on phones held upright the whole screen (more of the scene above and below; the menu cropped at the sides), with the HUD and menus at their original shape: in portrait the HUD's top row below the touch buttons and its bottom group above the stick and pad (PD200).
- Touch screens held upright: ◀ Step, Step ▶ and Camera sit above the stick, in reach of the thumb, instead of in the top row (PD201).
- The picture follows the window: making it wider or narrower, entering or leaving fullscreen, or turning a phone changes the game's mode while it runs, so the picture keeps filling the screen; the Options' picture shape also takes effect at once (PD202).

## 2.1.2 — 2026-12-12

Screen shapes, picture settings, memory and phone fixes after 2.1.1. [Release notes](docs/releases/2.1.2.md).

### Changed

- Options: the Picture select is replaced by 3D resolution (Auto: the screen's own pixels, or 480p–2160p), a render scale slider (25–200 %) and edge smoothing (MSAA off, 2×, 4×, 8×), as in the A2 Racer 4 port; the dialog shows the size and samples in use. An earlier Picture choice is taken over (PD193).
- The picture fits every screen shape on its own: the game starts in a mode of the window's shape (4:3 to 21:9) with the original vertical view; wider screens get 21:9 with bars at the sides, phones held upright the original 4:3 across the full width. Options → Picture shape → 4:3 (original) keeps the original mode (PD187).
- In a wide mode the HUD, texts, menu logos, loading and splash pictures and the world map keep their 4:3 shape instead of being stretched (PD188, PD191).

### Fixed

- When the browser holds the sound back (a start without a click), the next click or key press turns it on, and the page says so meanwhile (PD186).
- Menu music no longer restarts over itself or drifts between its left and right halves; both run on one clock and go through the music volume (PD189).
- The page has the game's icon (no more favicon 404), and on narrow touch screens the touch buttons no longer sit under the ⚙ (PD190).
- No more coloured line (blue in the ice levels) along the picture's edges in a level when the picture is drawn above its original size (PD192).
- The game no longer runs out of memory after about 21 levels in one session: freed memory is now reused whatever its size (PD194).
- Phones: a "Tap to skip" control shows during the logos and films, the touch buttons no longer cover the start screen, logos and films, and held sideways they sit beside the picture instead of over it; Options fits a sideways phone (PD195).

## 2.1.1 — 2026-12-09

Fixes found in testing after 2.1.0. [Release notes](docs/releases/2.1.1.md).

### Fixed

- The menu and level music no longer repeats its first second on the right channel; the music's two halves both play through, panned as in the original (PD179).
- Skip works with a controller: hold A or Start for 2 seconds (PD180).
- No overlapped music after skipping the logos, and no burst of old music when a track starts (PD181, PD185).
- Holding A through a skipped film no longer chooses the first menu row by itself (PD182).
- The game no longer freezes when Enter is pressed in the very frame a menu appears (an original defect, PD183).
- A on a controller starts the selected level on the world map, and an A held from there is not a jump at the level's start (PD184).

## 2.1.0 — 2026-12-09

The 1.x port's improvements, carried into the recompiled game. [Release notes](docs/releases/2.1.0.md).

### Added

- Skip the startup logos and films: hold E or the Skip button for 2 seconds (one press on a touch screen). The logos are skipped by themselves once seen in this browser (PD167).
- Options dialog (⚙ in the game's menus, or F10): master volume, picture scale, touch controls, movement controls, widescreen, controller dead zone, save export, fullscreen (PD174).
- Widescreen, as an option: a display mode of the window's shape with the original vertical view; the game's own menus and counters are drawn wider (PD173).
- Mouse and touch in the game's menus and on the world map, through the game's own key handling (PD177).
- An end screen with Play again after Exit (PD176).
- Recovery after the browser resets the graphics (lost WebGL context) (PD175).

### Changed

- Camera-relative movement by default (the original's hidden `CameraRelativeControll` mode); tank controls in Options (PD168).
- Full colour: 32-bit display and opaque textures; textures with transparency stay 16-bit as the art needs (PD169).
- The game's clock stops while the page is hidden, and losing focus in play opens the game's pause menu (PD170).
- At most 80 ms of game time per frame on a slow device (PD171).
- Sound effects play at their own sample rate instead of the loader's 22,050 Hz cap (PD172).

### Fixed

- Original defects the 1.x port corrected, now corrected in the original code's own run as narrow wraps: sky sprite texture corner, character and vehicle reflections, freed dynamic lights, fading keyed textures, enemy, anvil, stun-star, snowboard and ring particles, and the straight glove path (PD178).
- Exit raised "Couldnt release DirectSound object !": the host gave the DirectSound object one reference too many.

### Known limits

- Of the PD178 corrections only the sky one was seen to act in test runs; the others need situations those runs did not reach.
- Fullscreen, the dead zone with a physical controller and the catch-up limit on a slow device were not checked.

## 2.0.0 — 2026-12-09

The game is now recompiled: the original `kao.exe` and its renderer `rdx6f.dll` run in the browser as WebAssembly, translated from their x86 code, on a new Windows/DirectX host. The 1.x JavaScript reimplementation stays on the `javascript-port` branch and at <https://games.nostalgiarealm.com/kao/classic/>. [Release notes](docs/releases/2.0.0.md).

### Added

- The recompiler (`tools/recomp/`): kao.exe and rdx6f.dll lifted to one Wasm module from the decompile in `recovered-source/`, reproducibly (`npm run recomp:build`). The LaserLock-protected calls are bound to their real imports.
- The host (`recomp/host/`): Win32, DirectDraw/Direct3D (DX6), DirectSound with the music thread, DirectInput keyboard and joystick, AVI films with a Cinepak decoder, GDI, files with byte-range reads of `kao.pak`.
- The page (`recomp.html`, `recomp/web/`): a WebGL2 renderer for the game's Direct3D frames, Web Audio, saves in IndexedDB, keyboard, gamepad (the game's own joystick support plus the 1.x layout) and touch controls, the game's brightness setting.
- Saves of the 1.x port are taken over once at the first start (same site).
- The production build (`npm run recomp:package`, `dist/site`), a local check server (`npm run recomp:serve`) and the nginx configuration (`docs/nginx-kao.conf`).
- The decompile's remaining gaps closed in every module (`recovered-source/COVERAGE_REPORT.md`).
- Register entries PD162–PD166; the host's own corrections in `docs/recomp.md`.

### Changed

- <https://games.nostalgiarealm.com/kao/> serves the recompiled game; the 1.x port moved to `/kao/classic/`.
- `KAO-the-Kangaroo-<version>-web.zip` holds the recompiled game's site.

### Known limits

- Played in a browser from the start into Level 1 (Chromium); a 4-minute Level 1 run with the joystick in the headless runner. The campaign beyond that has not been played on this build.
- Gamepad and touch were checked with scripted input only, not with a physical controller or a phone. Firefox and Safari were not tried.
- The game needs a cross-origin isolated page (`SharedArrayBuffer`): served with the COOP/COEP headers, not from `file://`.

## 1.0.0 — 2026-12-08

First release: the browser port of KAO the Kangaroo (Titus/X-Ray Interactive, 2000, Windows disc edition), the decompilation it is checked against, and the original game files it is built from. [Release notes](docs/releases/1.0.0.md).

### Added

- The port: a Three.js runtime with a 125 Hz fixed simulation that loads the original levels, models, textures, animations, scripts, music, sound and videos, converted from `kao.pak` and `kao.exe` by `tools/prepare_assets.py`.
- The campaign: startup logos, the in-engine intro, menus, the world map, levels, bonus stages and bosses, with the original v4 save layout in browser storage (current game and nine named slots).
- Keyboard, controller and touch controls. Camera-relative movement by default, the original tank controls in Options.
- Browser settings: resolution, render scale, aspect ratio, and export of any save as the original `.sav` file.
- The decompilation of the game in `recovered-source/`: 9,338 function records and 9,337 C outputs, with assembly, input hashes and verification.
- The original game files in `original-game/`: the installed game (`kao.pak` in pieces under `large-files/`) and the disc's launcher and setup.
- Every correction made after the decompile, with its proposal and outcome, in `docs/post-decompilation-changes.md` (PD001–PD161).
- The website deploy script (`tools/deploy-website.sh`) and the release tools (`tools/package-release.mjs`, `tools/publish-release.sh`).

### Known limits

- Normal progression has been played through Levels 1–6, Boss 1 and Levels 8–10. The full campaign, every optional stage and whole-game audiovisual parity are unverified.
- The phone performance work (PD101–PD155) was measured on Level 1 only, in an emulated phone with a software GPU.
- Fullscreen on first click (PD159) and `.sav` export compatibility with the PC game (PD161) have not been tested in a real browser or with the original game.
