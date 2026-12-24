# Recompiled port (2.0 line)

The original `kao.exe` and `rdx6f.dll` (Tate Interactive, 2000) run in the browser as WebAssembly, statically
recompiled from their x86 code. The game logic, physics, menus, saves, the renderer DLL's Direct3D calls and the
film playback are the original code. Only the operating system and DirectX underneath are new (the host). This is the
model of the RedCat Superkarts and RedCat Spookkasteel recompiled ports. The 1.x line, a Three.js reimplementation,
stays on the `javascript-port` branch.

## Pipeline

1. **Decompile and coverage** (`recovered-source/COVERAGE_REPORT.md`, `tools/native/full_game/`): every function of
   every shipped module is in a Ghidra export. kao.exe has 4,042 functions (attempt-0005) and rdx6f.dll 563
   (attempt-0004). The gap adjudication accounts for every computed jump.
2. **Recompile** (`tools/recomp/build.py`, `lift.py`, `wasmgen.py`): x86 → Wasm, one Wasm function per x86 function,
   with the signature `(esp, eax, ecx, edx) -> (esp, eax)`. Indirect calls go through a code map. Imports are host
   functions.
   - **Modules:** kao.exe at 0x400000; rdx6f.dll relocated to 0x660000.
   - **Lifted:** 2,189 functions, of which 2,125 lifted. The 64 that fail are x87 CRT helpers and are replaced by host
     math.
   - **Ghidra coverage:** `recovered-source/verification/recomp-coverage.tsv`.
   - **Build:** `~/.local/share/reverse-engineering/python-analysis/bin/python -I tools/recomp/build.py --out public/game`
     writes `kao.wasm`, `kao.meta.json` and `kao.codemap.bin`.
3. **LaserLock**: the 331 protected call sites (`FF15 [0x64B088]`) are patched back to their real imports from
   `recovered-source/analysis/protected-import-bindings.tsv`. `Kaodll32.dll` does not run; its `CallDLL` stays unbound
   and is never reached.

## Host (`recomp/host/`)

| File | What |
|---|---|
| `kao.js` | `Game`: instantiates the module, installs the host, runs the original entry |
| `machine.js`, `win32.js`, `vfs.js`, `winmm.js` | memory, Win32 basics, files, timers (from the Superkarts recomp) |
| `kao-win32.js` | module handles, `LoadLibraryA` of rdx6f, registry, events and the music thread, message loop |
| `dx6.js` | DirectDraw 4 / Direct3D 3 (DX6): surfaces, flip chain, Z buffer, textures, viewports, Device3 draws |
| `recorder.js` | each frame's draws and state as plain ops for the renderer |
| `dsound.js` | DirectSound buffers, `IDirectSoundNotify`, the music ring streamed as the play cursor passes it |
| `dinput.js` | DirectInput keyboard (DIK scancodes) and mouse |
| `avi.js` | AVIFIL32: RIFF/AVI parsing and a Cinepak decoder for `x-ray.avi` and `tate.avi` |
| `gdi.js` | DIB bitmaps, memory DCs, `StretchBlt` onto a surface DC (the film frames, `LLload.bmp`) |
| `config.js` | the `kao.ini` the original launcher writes (640×480×16, rdx6, sound on 22 kHz); the page writes BPP 32 and CameraRelativeControll |

The whole program runs in one worker (`recomp/web/worker.js`) and blocks where the original blocks:
- **Flip** waits for the next 60 Hz frame (the original waits for the vertical blank).
- **Sleep** sleeps.
- **Clock:** the game's clock is real time; it times its frames with `timeGetTime` and `rdtsc`.
- **Music thread:** the thread kao.exe starts (0x406d70) runs cooperatively. Each signal of its event lets it make
  one pass of its wait loop.

## Page (`recomp.html`, `recomp/web/`, `recomp/render/gl-renderer.js`)

- **Renderer:** replays each frame's ops in WebGL2 into a framebuffer of 640×480 × `scale` (default 2), then scales
  it to the canvas at 4:3.
  - All the game's vertices are pre-transformed (`XYZRHW`).
  - Stage 0 colour/alpha ops, alpha test, blending, cull mode, Z function, vertex fog, Z bias.
- **Keyboard:** written to shared memory by virtual-key code and by DirectInput scancode.
- **Sound:** Web Audio (`audio.js`).
- **Saves:** `current.sav`, `kao1.sav`–`kao9.sav` and `kao.set` are kept in IndexedDB (`kao-recomp`) and handed back to
  the game folder at the next start.
- **Files:**
  - `kao.pak` (250 MB) is read through 64 KB pages in shared memory (`pak.js`, PD196): the page fetches them, up to six
    requests at a time; at the start the pages of the start, intro and menu, when the intro begins those of the level
    New game enters, when the game begins a scene those of that scene, on the world map those of the selected level
    (PD198), and 10 s into a level those of the map's next level (`pak-scenes.json`, made headless by
    `node tools/recomp/pak-scenes-all.mjs`). Those pages come from `kao.pakz`, the same pages each deflated, and are
    inflated in the page (PD199: about 68 % of the bytes). A page that is not there is read from `kao.pak` by a
    synchronous request from the worker. Check: `node tools/recomp/check-pak.mjs`.
  - The disc's `DATA` folder is drive `D:`. The CD check (0x495f40) finds `D:\DATA\kao.dat` (666 bytes).

Run it locally:

```bash
npx vite --host 127.0.0.1 --port 5174
```

Then open `http://127.0.0.1:5174/recomp.html`.
- **Dev server:** sets the COOP/COEP headers and serves `original-game/installed` and `original-game/disc/data`
  under `/kao-data/` (`vite.config.js`).
- **`?dev`** adds check helpers (`__press`, `__shot`). With `KAO_SNAP_DIR` set, `__shot` saves PNGs there.

## Input, brightness, saves of the 1.x port

| What | How | Record |
|---|---|---|
| Keyboard | DirectInput keyboard state and `GetAsyncKeyState`, by scancode and virtual key | — |
| Gamepad | the game's own DirectInput joystick (stick, joy1–16); the buttons also press the `kao.set` default keys (1.x layout: A jump, B tail, X punch, Y turn around, LB/RB strafe, RT glove, View flag, Start pause, LS camera, RS look, D-pad arrows); in menus A is Enter and the stick the arrows | PD163 |
| Touch | stick and buttons as a second gamepad, on touch screens or with `?touch`; held upright ◀ Step, Step ▶ and Camera above the stick | PD164, PD201 |
| Brightness | the game's gamma ramp applied when the picture is shown | PD162 |
| 1.x saves | taken over once from `kao-port-v1:campaign:0..9` (same origin) into `current.sav`, `kao1..9.sav` | PD165 |

A key rebound in Options → Customize is not followed by the gamepad and touch buttons, which press the default keys;
joy1–joy16 can be bound there directly.

## Improvements of the 1.x port (PD167–PD178)

| What | How | Record |
|---|---|---|
| Skip logos and films | hold E or the Skip ring 2 s (a press on touch); the logos run out at 100× clock speed, films get Escape; logos skipped by themselves once seen (`host/skip.js`, `web/skip.js`) | PD167 |
| Camera-relative controls | `kao.ini CameraRelativeControll = 1`; Options → Movement controls: tank | PD168 |
| Full colour | `BPP=32`; opaque textures RGB888X, alpha textures ARGB1555/4444 | PD169 |
| Focus loss | the game's clock stands while the page is hidden; blur in play opens the game's pause menu | PD170 |
| Catch-up limit | at most 80 ms of game time per frame | PD171 |
| Effects at their own rate | wrap of the WAV converter `0x4a64e0` (`host/effect-rate.js`) | PD172 |
| Picture shape (automatic) | a mode of the window's shape, 4:1 to 0.375:1, filling the screen; wrap of the projection `0x495230` (`host/widescreen.js`): wide shows more at the sides, tall (phones upright) more above and below, the menu cropped; the game's 2D keeps its 4:3 shape at the edges or in the middle (`host/hud-shape.js`); the mode follows the window and a turned screen while the game runs (`changeMode`); Options can keep 4:3 | PD173, PD187, PD188, PD200, PD202 |
| Page options | ⚙ in menus or F10: volume, 3D resolution, render scale, MSAA, touch, movement, picture shape, dead zone, save export, fullscreen (`web/options.js`) | PD174, PD193 |
| Lost WebGL context | textures kept and uploaded again on restore | PD175 |
| Exit | an end screen with Play again | PD176 |
| Pointer and touch in menus and on the map | rows and map pictures read from the game; drives its own Up/Down/arrows/Enter (`host/menu-pointer.js`) | PD177 |
| Original defects the 1.x port corrected | sky UV, reflections, light slots, keyed fade, particles class 4/11/28/35/45, glove path (`host/defects.js`, one renderer rule) | PD178 |

## Production build

```bash
npm run recomp:package
```

`tools/recomp/package.mjs` builds the page with `vite.recomp.config.js` (page only, no `public/`) and writes
`dist/site/`, about 420 MB, almost all of it `kao.pak` and `kao.pakz`:

| Path | What |
|---|---|
| `index.html`, `assets/` | the page and the game worker (hashed names) |
| `build.json` | version, commit, build time, and the module folder the page loads (`game/<revision>/`) |
| `game/<revision>/` | `kao.wasm`, `kao.meta.json`, `kao.codemap.bin`; the revision is the first 12 hex digits of their SHA-256, so a page never pairs one build's code map with another build's module |
| `kao-data/game/` | `kao.pak`, `x-ray.avi`, `tate.avi`, `LLload.bmp`: no program file |
| `kao-data/disc/kao.dat` | the only disc file the game reads (`%sDATA\kao.dat` is kao.exe's only disc path) |
| `kao-data/pak/kao-<hash>.pakz` | `kao.pak` page by page (64 KB), each raw-deflated, or as it is when that saves less than a twentieth (172 MB, PD199), in the order the game first reads them (PD210; made once and kept in `dist/kao-pakz/` while its input is unchanged) |
| `kao-data/files.json` | those files with their sizes, and `pack`: the archive's name, the page at each place and where it ends |
| `*.gz` | gzip copies of the page and module files; none for `kao-data/`, since `kao.pak` and `kao.pakz` are read by byte ranges |

The web server must send `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp`
on every answer, answer byte ranges, and must not answer missing files with `index.html`. For a server of your own:
[hosting.md](hosting.md) and `docs/nginx-selfhost.conf`. The official site uses `docs/nginx-kao.conf`
(`/etc/nginx/snippets/kao.conf`); `docs/nginx-kao-recomp.conf` is the test address of 2026-12-09, now a redirect.

Check a build locally:

```bash
npm run recomp:serve
```

Then open `http://127.0.0.1:4180/kao-recomp/`. `tools/recomp/serve-site.mjs` serves `dist/site` as the nginx snippet
does (headers, ranges, `.gz`, no fallback).

Checked on 2026-12-09, build `game/218c9699b724/` from commit 016a06a4 plus the packaging changes, in Chromium (the
built-in pane) through `serve-site.mjs` at `/kao-recomp/`:
- the page is cross-origin isolated;
- byte ranges of `kao.pak` are answered with 206;
- `kao.exe` gives 404;
- films, cutscene, menu, a new game to level 1 at about 60 fps;
- the music stream plays (RMS levels checked, not listened to);
- `current.sav` is stored.

Deployed on 2026-12-09 to https://games.nostalgiarealm.com/kao-recomp/ (folder
`/var/www/games.nostalgiarealm.com/kao-recomp/`, rsync of `dist/site`). Server set-up: `docs/nginx-kao-recomp.conf` as
`/etc/nginx/snippets/kao-recomp.conf`, included after the 1.x `/kao/` locations, and `docs/nginx-kao-recomp-cache.conf`
as `/etc/nginx/conf.d/kao-recomp-cache.conf`; `nginx -t` passed. Checked on the live address:
- isolation and security headers on the page;
- `kao.wasm` served as its `.gz` with `application/wasm`, immutable;
- a `kao.pak` range answered 206;
- `kao.exe` gives 404;
- `/kao/` (1.x) still 200;
- in Chromium (built-in pane), a new game reached level 1 at 61 fps (draw and texture counts as in the local check),
  with the music stream playing (RMS level only).

Upload a new build (PD204, PD210: `assets/`, `game/` and `kao-data/pak/` of earlier builds stay, for tabs opened before
the upload; their names are content hashes (2.2.0's is `kao.pakz`), so nothing is overwritten. Remove those of builds older than the previous release by hand
now and then):

```bash
rsync -rlc --delete --filter='P /assets/***' --filter='P /game/***' --filter='P /kao-data/pak/***' --delay-updates --chmod=D755,F644 dist/site/ Debian:/var/www/games.nostalgiarealm.com/kao-recomp/
```

Headless:

```bash
node tools/recomp/run-headless.mjs --frames 1500 --every 100
```

Options:
- `--keys frame:code,...` presses keys. The code is matched both as a virtual key and as a DIK scancode.
- `--hold N` sets how many frames a key stays down.
- `--hook module.mjs` adds instrumentation.
- `--trace-api` prints each API call.

## Host corrections found while bringing it up

These are host bugs. None of them is a change to the game.

| Symptom | Cause | Fix |
|---|---|---|
| Log file `D\kao.log` | Superkarts command line and environment | `C:\KAO\kao.exe`, `TEMP=C:\WINDOWS\TEMP` |
| Log file not created | `_sopen` probes `lseek(-1, SEEK_END)` | `SetFilePointer` returns error 131 for a negative position |
| "INSERT GAME CD" | no CD drive | disc mounted as `D:` |
| Only the sky drawn | rdx6f clears Z with `Blt(DDBLT_DEPTHFILL)` = 0x02000000; the host tested 0x800 | flag value corrected |
| Terrain missing | D3DCULL_CCW mapped to GL back faces | CCW (on screen) = GL front faces with `frontFace(CCW)` |
| No sound at all | `DirectSoundEnumerateA` never called the callback; kao.ini's `SDevice=1` picks the second device | Primary Sound Driver and one card enumerated |
| Fatal "Cannot open avi file x-ray.avi" | no AVIFIL32 | AVI parser and Cinepak decoder |

The Cinepak decoder matches ffmpeg bit for bit on every frame of both films (141 and 391 frames, max channel
difference 0).

## Validation so far (2026-12-09)

These checks are separate in kind. None of them is a claim of whole-game parity.

- **Headless boot:** the run reaches 3D frames. Over 1,500 frames:
  - boot, both films, the 3D intro cutscene;
  - rdx6f's own DirectDraw/Direct3D set-up (640×480×16, one back buffer, HAL device).
- **Browser (Chromium, built-in pane):**
  - films and cutscene;
  - main menu and difficulty menu by keyboard;
  - level 1 loads and plays at 60 fps;
  - the pause menu;
  - `current.sav` written and offered as CONTINUE after a reload;
  - sound buffers and the music stream play (RMS levels checked, not listened to).
  - Pictures are in `evidence/recomp/browser/`. `level01-native-vs-recomp.png` puts the native reference frame
    (`evidence/reference/visual-level01-native.png`, from the 1.x work) beside the recompiled port at the start of
    level 1.
- **Not yet done:**
  - a playthrough beyond the start of level 1;
  - gamepad and touch input;
  - the gamma ramp (`SetGammaRamp` is recorded, not applied);
  - Firefox and Safari.

## Live at /kao/ (2026-12-09)

`docs/nginx-kao.conf` is `/etc/nginx/snippets/kao.conf` on the server, in place of the 1.x `/kao/` locations:
- **`/kao/`:** this port, from `/var/www/games.nostalgiarealm.com/kao-recomp/`. The start page is served uncompressed so
  the social preview tags are added.
- **`/kao/classic/`:** the 1.x port, from its unchanged folder `kao/`. `tools/deploy-website.sh` now checks this address.
- **`/kao-recomp/`:** redirects to `/kao/`.

The site-config backup has the suffix `-kao-switch`. To go back, restore the old three locations and reload.

Checked after the switch:
- Headers and preview tags on `/kao/`.
- A `kao.pak` byte range answered 206.
- The `.gz` copy of `kao.wasm` served.
- In Chromium, `/kao/` from the intro to level 1 at 62 fps with music. The save import marker and `current.sav` were
  present in IndexedDB.
- `/kao/classic/` started the 1.x startup logos with no console errors and all assets answering 200.

Upload a new build with:

```bash
rsync -rlc --delete --filter='P /assets/***' --filter='P /game/***' --delay-updates --chmod=D755,F644 dist/site/ Debian:/var/www/games.nostalgiarealm.com/kao-recomp/
```

### Upload of 2026-12-09 (PD167–PD178)

Build `a0fe9155bf81` (`build.json`, clean tree, module `game/8aad4ccaeccb/`), still version 2.0.0 (no release).
Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` served gzip as `application/wasm`; a `kao.pak` range 206; `kao.exe` 404;
  `/kao/classic/` 200;
- in Chromium (built-in pane, fresh profile for the site): a hold of E skipped the logos and then the intro
  (`kao-recomp:logos-seen` stored), the main menu showed with the ⚙ button, and a mouse click on New Game opened the
  difficulty page.

### Upload of 2026-12-09 (2.1.1, PD179–PD185)

Release build `856597657e28` (tag `v2.1.1`, `build.json` 2.1.1, clean tree, module `game/129a7fb3528a/`). Checked on
the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the served `kao.wasm` has the
  SHA-256 in `BUILD-INFO-2.1.1.json`;
- isolation headers on `/kao/` and the module; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
- in Chromium (built-in pane): the Skip button names the controller (A or Start); Play started the game into the intro.
  No controller and no sound check on the live site.


### Upload of 2026-12-09 (PD186, PD187)

Build `93ea289db9d6` (`build.json`, clean tree, still version 2.1.1: no release), same game module `game/129a7fb3528a/`
(only the page changed). Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the page has the Options
  "Picture shape" select;
- isolation headers on `/kao/`; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
- in Chromium (built-in pane, no stored settings): at 1680×720 the game started in 1120×480; at 375×812 (mobile
  emulation) in 640×480 with touch controls on; both running the intro film. No sound check, no real phone.

### Upload of 2026-12-10 (PD188–PD191)

Build `917dbba7e3ab` (`build.json`, clean tree, still version 2.1.1: no release), game module `game/6984c961eabc/`
(new: the 2D and map hooks). Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200 `application/wasm`; a `kao.pak` range 206; `kao.exe` 404;
  `/kao/classic/` 200; `kao.ico` 200 `image/x-icon` and linked from the page (`/favicon.ico` itself stays 404);
- in Chromium (built-in pane, window hidden, start by script click): film skipped with E, main menu reached; over 15 s
  of menu music 900 of 900 pumps had both rings at the same time, no break, music on the music tap (level up to
  0.38), effects tap silent; no console errors. Not listened to; no other browser on the live site.

### Upload of 2026-12-10 (PD192)

Build `8026101fbc36` (`build.json`, clean tree, still version 2.1.1: no release), same game module
`game/6984c961eabc/` (only the page's renderer changed). Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the page's script has the
  new shader (`uStretch`);
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- in Chromium (built-in pane, 1280×720, `?scale=3`, the site's own profile): map → first level; the framebuffer read
  back at full resolution has no edge row or column apart from the picture (the outer lines differ from the 4th one
  in about as much as inner lines do; row 0 is picture, not the fill colour). Other scales were checked on the dev
  server only.

### Upload of 2026-12-10 (PD193)

Build `f051109693ac` (`build.json`, clean tree, still version 2.1.1: no release), same game module
`game/6984c961eabc/` (only the page changed). Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the page has the 3D
  resolution, render scale and MSAA controls;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- in Chromium (built-in pane, 1280×720, the site's profile without stored settings): the Options form loaded the
  defaults (auto, 100 %, off); edge smoothing set to 4× there, then map → first level: drawn at 1280×719 with 4
  samples, no fill-colour pixel on the edges, `gl.getError()` 0. The stored settings were removed again afterwards.

### Upload of 2026-12-10 (PD194)

Build `9c76570a738c` (`build.json`, clean tree, still version 2.1.1: no release), same game module
`game/6984c961eabc/` (the heap is host code in the worker bundle). Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the served
  `assets/worker-DXLffC23.js` has the new heap (`releasePages`), and the page loaded that worker;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- in Chromium (built-in pane): map → first level, 180 frames in 3 s, no error on the page. The 31-level memory
  route ran headless on the dev tree only.

### Upload of 2026-12-12 (PD195)

Build `a9b6b485c3b6` (`build.json`, clean tree, still version 2.1.1: no release), same game module
`game/6984c961eabc/`. Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference; the served page has the
  `cutscene` rule and `assets/index-CrTO82Sm.js` the "Tap to skip" text;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- Android emulator (Chrome 158, portrait), first start with no logos stored: "Tap to skip" shown during the logos;
  a tap on it, and in a second run a tap on the picture, each went to the intro (phase trace: logos → intro after
  about 0.5 s), the seen flag stored; a tap during the intro opened the main menu with the touch buttons back.
  Landscape was checked on the dev server only (PD195 outcome).

### Upload of 2.1.2 (2026-12-12)

Release `v2.1.2` (tag commit `0b21a9b2`, `main`; `recomp` at `22eb1b51` differs only in its `AGENTS.md`), build
`0b21a9b2049d`, version 2.1.2, same game module `game/6984c961eabc/`. Checked on the live address:
- `build.json` names version 2.1.2 and that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- in Chromium (built-in pane): Play → logos skipped by the stored flag → intro running, 121 frames in 2 s, no error.
Release hosts, each checked on its own without signing in: GitHub (latest = v2.1.2) and GitLab (release v2.1.2 at
`0b21a9b2`) each serve all 7 assets, which match `SHA256SUMS.txt`; a fresh clone at the tag from each is `0b21a9b2`
with version 2.1.2.

### Upload of 2026-12-13 (PD196, PD197)

Build `67cb31f790ee` (`build.json`, clean tree, still version 2.1.2: no release), same game module
`game/6984c961eabc/`. Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- Android emulator (Chrome 158), cache cleared, page and worker throttled by CDP to 100 ms / 20 Mbit/s, logos marked
  as seen: logos at 16.6 s, intro at 20.8 s and 59.8 fps through it with no freeze over 1 s, menu 80 ms after it;
  New game → Normal: level 1 running 1.8 s after the first Enter, 60 fps, no page waited for; 110 `kao.pak` requests,
  821 pages (51.3 MB), none failed. Before this upload (2.1.2, same throttle): intro at 35 s, 0.1 fps; New game did
  not reach play within 120 s.

### Upload of 2026-12-13 (PD198)

Build `992e6d5e24d3` (`build.json`, clean tree, still version 2.1.2: no release), same game module
`game/6984c961eabc/`. Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200;
- Android emulator, same throttle (100 ms / 20 Mbit/s), cache cleared, a copy of
  `evidence/browser/earned-level10-crp-slot0.sav`: map index 9 entered after 3 s on the map, 2.4 s (8.9 MB); played
  35 s, Pause → Back to map, index 10, Enter: no gap over 100 ms, no page waited for, no request.

### Upload of 2026-12-13 (PD199)

Build `0b9a1e64b5f4` (`build.json`, clean tree, still version 2.1.2: no release), same game module
`game/6984c961eabc/`; adds `kao-data/pak/kao.pakz` (172 MB) on the server. Checked on the live address:
- `build.json` names that commit; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200;
  `kao.ico` 200; a `kao.pakz` range 206 (`application/octet-stream`, no content encoding, `max-age=86400`);
  `files.json` carries the 3,813 page ends;
- Android emulator, 100 ms / 20 Mbit/s, cache cleared: intro begins at 14.9 s, 59.8 fps, no freeze over 1 s; New game
  → level 1 in 1.8 s, no wait (123 requests, 35.9 MB, none failed); with the save, map index 10 entered after 0.5 s
  on the map: 1.6 s (5.0 MB); after 3 s: no gap, no request.

### Upload of 2026-12-13 (PD200, PD201)

Build `31be259638dd` (`build.json`, clean tree, still version 2.1.2: no release), game module `game/cb8949b2e6f0/`
(the `sceneload` hook). Checked on the live address:
- `build.json` names that commit and module; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; `kao.pak` and `kao.pakz` ranges 206; `kao.exe` 404; `/kao/classic/`
  200; `kao.ico` 200;
- Android emulator (upright, 411×914 CSS px, touch on), cache cleared: mode 640×1424 from the screen; New game →
  level 1 in 1.8 s, 60 fps, no request failed; level 1 fills the screen, lives and heart below the touch row, the
  glove/coin/flag group above ◀ Step, Step ▶ and Camera, which sit above the stick.

### Upload of 2026-12-14 (PD202)

Build `be7bb341b507` (`build.json`, clean tree, still version 2.1.2: no release), game module `game/cb8949b2e6f0/`
(unchanged). Checked on the live address:
- `build.json` names that commit and module; an `rsync -n` against the server lists no difference;
- isolation headers on `/kao/`; `kao.wasm` 200; `kao.pak` and `kao.pakz` ranges 206; `kao.exe` 404; `/kao/classic/`
  200; `kao.ico` 200;
- Android emulator (411×914 CSS px, touch on), cache cleared: New game → level 1 in 1.8 s, 60 fps, no request failed;
  upright 640×1424; turned sideways 640×480 between the touch columns, the Step and Camera buttons back in the row;
  turned upright again 640×1424 (the log shows 640×1422 first, then 640×1424 as the page settled), 60 fps.

### Upload of 2026-12-14 (release 2.1.3)

Build `cea24b06836b` (`build.json` version 2.1.3, clean tree; the tag `v2.1.3`), game module `game/cb8949b2e6f0/`
(unchanged since PD200). Checked on the live address: `build.json` names that version, commit and module; an
`rsync -n` against the server lists no difference; isolation headers on `/kao/`; `kao.wasm` 200; `kao.pak` and
`kao.pakz` ranges 206; `kao.exe` 404; `/kao/classic/` 200; `kao.ico` 200; Chromium (built-in pane, 1024×768, cleared
storage): Play, menu, New game, level 1 at 60 fps in 640×480. The emulator checks of PD202's upload (`be7bb341`, the
same code) were not repeated.
Release assets: GitHub release v2.1.3 (latest, 8 assets) and GitLab release v2.1.3 (commit cea24b06, 8 links); every
file downloaded without signing in from each host matched `SHA256SUMS.txt` (the same file on both); a fresh clone at
`v2.1.3` from each host is commit cea24b06, version 2.1.3.


### Upload of 2026-12-20 (release 2.2.0)

Build `2895c366e06a` (`build.json` version 2.2.0, clean tree; the tag `v2.2.0`), game module `game/cb8949b2e6f0/`
(the same bytes as 2.1.3's; only the page and its worker scripts changed). Checked on the live address: `build.json`
names that version and commit; an `rsync -n` against the server lists no difference; isolation headers on `/kao/`;
`kao.wasm` 200 `application/wasm`; a `kao.pak` range 206; `kao.exe` 404; `/kao/classic/` 200.
Across the switch (`tools/parity/live-switch.mjs`, Chromium, disposable profiles): an open 2.1.3 tab on the world map
went on without a reload into the unvisited level 3 (34 archive reads, 206 and 200, none failed) and saved in slot 2;
a returning player who had saved in slot 1 on 2.1.3 with the browser closed reopened the same profile on 2.2.0: the
2.1.3 save kept, Continue to the map, the unvisited level 4, a save in slot 3, both saves after a relaunch. The
returning player's settings were not carried in this live run (the script set them with a `change` event the 2.1.3
page does not listen to); the same 2.1.3 files on local HTTPS staging carry 150 % render scale and 4× MSAA over
(`B-UPGRADE-2.1.3-RETURN`).
Release assets: GitHub release v2.2.0 (latest, 5 assets) and GitLab release v2.2.0 (commit 2895c366, 5 links); every
file downloaded without signing in from each host matched `SHA256SUMS.txt` (the same file on both); `v2.2.0` on each
host is commit 2895c366. The decompile archive is not in this release (unchanged since 2.1.3).

### Upload of 2026-12-24 (release 2.3.0)

Build `facf3cecd01e` (`build.json` version 2.3.0, clean tree; the tag `v2.3.0`), game module `game/42980f7446ff/`.
Checked on the live address: `build.json` names that version and commit; an `rsync -n` against the server lists no
difference; isolation headers on `/kao/`; `check-game-cache.py` on `kao.wasm` and a missing sibling ok; a range of
the archive 206 with the right `Content-Range`; `/kao/classic/` 200. The upload removed nothing.
Across the switch (`tools/parity/live-switch.mjs`, Chromium, disposable profiles): an open 2.2.0 tab on the world map
went on without a reload into the unvisited level 3 (34 archive reads, 206 and 200, none failed) and saved in slot 2;
a returning player who had saved in slot 1 on 2.2.0 with the browser closed reopened the same profile on 2.3.0: the
save, 150 % render scale and 4x MSAA kept, Continue to the map, the unvisited level 4, a save in slot 3, both saves
after a relaunch.
Fresh clones of the public tag from GitHub and GitLab (`npm ci`, `recomp:build`, `recomp:package`) give a `dist/site`
byte-identical to the uploaded one; the GitHub clone also builds the Linux and Windows packages with the same
`gameTreeSha256` (`db197ef6...`).
Release assets: GitHub release v2.3.0 (latest, 11 files) and GitLab release v2.3.0 (commit facf3cec, 11 links); every
file downloaded without signing in from each host matched `SHA256SUMS.txt` (the same file on both). The macOS
files for Apple silicon and Intel (dmg, zip, integrity) were added later that day with a new `SHA256SUMS.txt`: 17
files on each host, compared in the same way.
