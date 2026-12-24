# KAO the Kangaroo

This repository preserves the Windows disc edition of KAO the Kangaroo (2000) and contains two browser implementations. The 2.x game at `/kao/` recompiles `kao.exe` and its Direct3D renderer `rdx6f.dll` to WebAssembly. The 1.x game at `/kao/classic/` reconstructs the game in JavaScript and Three.js.

The work happens in two checkouts of one repository. The main checkout (`KAO the Kangaroo`, branch `main`) holds the released state. The KAO the Kangaroo Recomp checkout (branch `recomp`) is a linked Git worktree for ongoing recompilation work; a release merges `recomp` into `main`. Run `git worktree list` to identify the checkout and branch before choosing an implementation. [CHANGELOG.md](CHANGELOG.md) on `recomp` may include work beyond the numbered release.

## Public source builds and independent hosting

The guides are [docs/building.md](docs/building.md) and [docs/hosting.md](docs/hosting.md).

For each release, verify a fresh clone of the public GitHub tag can build a playable browser export and personal Windows, Linux and macOS packages using its documented public inputs. Keep the GitLab mirror equivalent. Include the required runtime assets, dependency locks, packaging configuration and restoration steps. Check large inputs by hash. Document any missing public inputs or unverified platforms. Keep personal packaging independent of maintainer credentials, signing and upload steps.

Document how to serve the complete browser export on a separate website. Record the output directory, base path and required MIME types, HTTPS, ranges, headers and cache settings. Test the export from a separate origin with a clean profile through a real gameplay action with sound and save/reopen where supported. Verify the same files are served without depending on the maintainer’s site or original CD. Link the build commands, hosting steps and evidence from README.md and the release notes.

Record the Classic and Recomp builds separately using their respective entry points and published refs. [Shared porting rule](/home/rick/Documents/Work/Ports/preferences/source-builds-and-self-hosting.md)

## Standing rules for port changes

Fix every bug you find in the port, including defects inherited from the original game. Correct behavior takes priority over reproducing a native bug. Cover visual glitches, audio, video and synchronization problems, input, gameplay, saves, crashes, deadlocks and softlocks. Preserve intended mechanics and keep the original files unchanged.

Record every difference you find between the original and the port in the parity report, even outside planned tests. Describe both behaviors, the affected edition and platform, the player impact and the reason if known. Include intentional changes, additions, omissions, fixes to original bugs and unresolved discrepancies. Link existing evidence, flag uncertain comparisons and update the status after fixes and retests. For each bug, include reproduction steps, the intended outcome and the verified fix. Add a regression check and replay the failing path through the next milestone, including save and reload where applicable. Verify that play can continue. Keep unresolved defects open even when the original has the same problem.

### In-game settings for 3D play

- Put all applicable gameplay and graphics settings added by the port in one in-game cogwheel menu. Press **F9** to hide or show the cogwheel once per press. Ignore key repeat and consume the key so gameplay gets no stray action. A hidden cogwheel must stop intercepting input. Let players open settings and restore the cogwheel with touch or a controller without a keyboard.
- Offer Auto/native and preset rendering resolutions, a **0.25× to 5× render-scale slider in 0.25× steps** (20 stops including 0.75×), and independent **MSAA Off, 2×, 4× and 8×**. At the default 1×, use the viewport size times device pixel ratio for Auto, or the selected preset at the current aspect ratio. Scale both internal 3D dimensions. Render above native and downsample to the viewport while keeping the HUD, text and input coordinates aligned.
- Apply and remember choices without losing progress. Show the effective resolution, scale and sample count. Explain unsupported combinations and keep a working configuration if allocation fails. Test a representative set of stops (0.25×, 1×, 2×, 5×), each MSAA level, F9 visibility, touch and controller access, live resize, rotation, fullscreen and relaunch.

### Website upgrades for returning players and open tabs

Before publication, rehearse the upgrade from the previous release on the same HTTPS origin and release URLs. Simulate an update locally for a first release. Use separate disposable persistent browser profiles with real HTTP and disk caching. Protect real saves. Test three paths on staging and again across the authorized live switch. Prepare the returning profiles and open tabs before switching. Keep local-only tasks on staging.

1. Launch the new build in a clean profile as a control.
2. Play the old build, create a guest where supported, change settings, earn progress and save. Partially cache media through gameplay. Close the browser before the switch and reopen the same profile and URL afterwards.
3. Repeat the setup in another profile. Leave the old tab and its workers running through the switch. Continue without reloading. Clearing or disabling caches, injecting saves or mocking responses alone cannot prove an upgrade.

Enter previously unvisited content, read new ranges of partially cached archives where applicable, play media, advance, save, exit and restart on the new version. Verify settings and progress. Use the Classic JavaScript entry point. Leave the world map open and enter an unvisited level, then reach a checkpoint and verify the player’s progress after relaunch. Use the recompiled entry point. Enter an unvisited level in the original worker, inspect fresh PAK reads and verify a newly earned checkpoint after restarting.

In staging, change validators on byte-identical media. Record `Range`, `If-Range`, `ETag`, `Last-Modified`, status, `Content-Range` and actual transferred bytes. Verify exact `206` ranges and lengths on range hosts. Handle legitimate full `200` responses safely without mixing versions. Fail stale or mixed code or media, worker crashes, stalls, lost state and unnecessary full downloads even when play continues.

Use versioned URLs or equivalent and retain assets needed by old tabs. Preserve validators only for verified byte-identical media on independent staging copies when needed. Never reuse validators for changed bytes. Record reproducible per-version evidence, gaps, fixes and retests in `docs/functional-parity.md`. Distinguish staged results from live verification.

### Testing scope

Follow the shared rule in `/home/rick/Documents/Work/Ports/preferences/functional-parity.md` (2026-12-20): playing every level, difficulty, bonus map and the finale is not required. A change or release is tested enough when these pass and no known crash, hang, softlock or progression blocker is open:

- the shared-layer checks: `node tools/recomp/run-headless.mjs`, `check-heap.mjs`, `check-pak.mjs`, `check-framerate.mjs`, `check-modes.mjs`, `check-host-features.mjs` and the automated cases in `tools/parity/cases.mjs` (`./parity-job` runs them; `node tools/parity/report.mjs` writes the counts);
- level.01 played for real from a new game through completion, the save, the unlock of level.02, a checkpoint, a lost life and the retry, then a relaunch (`M-EARN-N-LEVEL.01`, route in `evidence/parity/routes/`);
- a smoke load of the other levels where cheap (AllLevels cheat: the level loads, renders, plays sound and takes input);
- Chromium, Firefox and WebKit through Playwright, Android Chrome (touch, both orientations, resize), fullscreen and resize, and the cogwheel stops above;
- `tools/recomp/check-chooser.mjs` and `check-page.mjs` in Playwright's Chromium, Firefox and WebKit (options in their first lines);
- the desktop packages' first screen, level 1, save and restart: `tools/desktop-check.mjs`, `tools/wine/check-wine.sh`, the macOS workflow;
- for website releases the upgrade and request-limit checks, `check-selfhost.mjs`, `check-game-cache.py` signed out, and heap headroom on a late level.

The results and the record of differences are in [docs/functional-parity.md](docs/functional-parity.md) and [evidence/parity/results.csv](evidence/parity/results.csv). Its untested earned-campaign rows (M-EARN, M-BONUS, M-FINALE, M-EXTRA) are not open work. The route tools (`goexplore.mjs`, `chain.mjs`, `deathprobe.mjs`) stay for deeper testing Rick asks for. Long runs go through `./parity-job`; that script and `.local/parity/` stay out of commits. State in README.md what was tested; never claim every level or full parity verified.

## What the port adds, and its rules

The shared rules live in `/home/rick/Documents/Work/Ports/preferences/`; [docs/porting-rules-checklist.md](docs/porting-rules-checklist.md) is this port's goal list: each rule, its state and its evidence. Keep it up to date.

- **Language chooser** (`recomp/web/chooser.js`, PD209): the first screen, in the original launcher's art, all seven languages directly selectable by mouse, touch, keyboard and controller. Rebuild the pictures with `tools/recomp/build-chooser-art.py`; never replace them with generated art. New page text goes into all seven languages in `recomp/web/text.js`.
- **Skip** (PD210): one press of E, Square / X or a tap skips one film, also with the button hidden by its setting or F9.
- **F9** hides every element the port adds and nothing of the original; a second press restores what the settings allow. Three fingers or Select + Start restore without a keyboard. **Show FPS counter** starts off.
- **Frame rate** (PD205): the display's, no added limit; the world runs on the original's 8 ms ticks. Anything new that counts drawn frames needs `recomp/host/pacing.js`.
- **Vibration** (PD206): only events of the Dreamcast release, [evidence/dreamcast-vibration.md](evidence/dreamcast-vibration.md). Simulated controllers prove requests and timing, not feeling.
- **Downloads** go through the gate in `recomp/web/net.js`, never a bare `fetch`. Count requests with `tools/recomp/check-rate-limit.mjs` and update [docs/hosting.md](docs/hosting.md). Never provoke a limit on a live or third-party host.
- **Nginx**: gzip for page and module files, never for `kao-data/`; 404 and 416 with one `Cache-Control: no-store`, no `Expires` and the right `Content-Range`. A local `error_page` in the live configuration would break the shared handlers.
- **Desktop packages** ([docs/building.md](docs/building.md)): Windows, Linux and macOS carry the same site. Wine workarounds stay behind the Wine test in `electron/main.mjs`; Wine results are not Windows results.
- **Working here**: check the load and other chats' jobs before heavy runs ([shared rule](/home/rick/Documents/Work/Ports/preferences/test-coordination.md)). Long jobs must be pausable and resumable. Wait for a finished job instead of polling it. Stop servers, emulators and Wine when a check ends.

### Tool archive

Reusable scripts for this game's files are kept in `/mnt/Storage/Cloud/YouTube/Games/Kao the Kangaroo (2000, PC)/Tools/` (`manifest.json`, `README.md`): the PAK, ADP, model and texture readers and the Dreamcast scripts. Look there, and in the other ports, before writing a new one; add a new one with its hash and a tested example.

## Where a change belongs

| Work | Entry points and data flow |
| --- | --- |
| The recompiled game | See [Follow one frame](#follow-one-frame) below and [docs/recomp.md](docs/recomp.md), which traces the game from x86 through the worker to WebGL2 and records dated deployment checks. The page is `recomp.html`. |
| The classic runtime | [src/main.js](src/main.js) boots from `index.html`. The engine and gameplay modules live in `src/` and `src/game/`. [tools/prepare_assets.py](tools/prepare_assets.py) converts the original installation into `public/assets/`. The classic renderer uses these converted assets. |
| Original behavior or file formats | [original-game/README.md](original-game/README.md) identifies the disc, installed files and hashes. [recovered-source/README.md](recovered-source/README.md) indexes the static disassembly and reconstructed code. `evidence/` holds observations. [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md) connects changes to original routines and their checks. |
| Validation or distribution | [docs/validation.md](docs/validation.md) records the classic checks (their tools are in the tag `v2.3.0`). [docs/recomp.md](docs/recomp.md) documents the recomp checks. [CHANGELOG.md](CHANGELOG.md) and [docs/releasing.md](docs/releasing.md) identify published changes and release contents. `dist/` and `release/` are outputs. |

## Follow one frame

1. [tools/recomp/build.py](tools/recomp/build.py) consumes the original Windows `kao.exe`, `rdx6f.dll` and native analysis from [recovered-source/](recovered-source/README.md). It emits `public/game/kao.wasm`, metadata and a native-address map. [original-game/README.md](original-game/README.md) identifies the exact inputs. The game opens the original files, including its large `kao.pak`.
2. [recomp.html](recomp.html) and [recomp/web/main.js](recomp/web/main.js) start the page and [recomp/web/worker.js](recomp/web/worker.js). The worker executes the native game loop through [recomp/host/kao.js](recomp/host/kao.js). `machine.js`, `vfs.js`, `dx6.js`, `dsound.js` and `recorder.js` under `recomp/host/` handle memory, file reads, DirectX calls, audio and recorded frame operations.
3. [recomp/render/gl-renderer.js](recomp/render/gl-renderer.js) replays the renderer's commands in WebGL2. The browser-side `recomp/web/` modules handle audio, keyboard, touch, controller, presentation and settings. The original Wasm runs gameplay. `tools/recomp/package.mjs` assembles the generated website in `dist/site/` with the worker, game module and disc assets.

When changing original behavior, look up the native address and consult [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md). Each PD record states the correction or intentional difference and its evidence. For allocator work, start with [recomp/host/win32.js](recomp/host/win32.js) (PD194) and check it with `node tools/recomp/check-heap.mjs`. For archive loading, start with [recomp/web/pak.js](recomp/web/pak.js) (PD196, PD198), check it with `node tools/recomp/check-pak.mjs` and regenerate its read-ahead lists with `node tools/recomp/pak-scenes-all.mjs`.

## Build and check

Run commands from the checkout using Node.js 22.12+ and `npm ci`. The install step restores the verified original `kao.pak` from its tracked pieces in `large-files/`. Follow the build instructions for the chosen runtime:

- **Recompiled:** Run `npm run recomp:build`, `npm run recomp:package`, then `npm run recomp:serve`. Open `http://127.0.0.1:4180/kao-recomp/`. The build script needs Python 3 with [Capstone and pefile](tools/recomp/requirements.txt); `KAO_PYTHON` names the interpreter (on this workstation `$HOME/.local/share/reverse-engineering/python-analysis/bin/python`). It emits `public/game/`. Packaging assembles `dist/site/`. The supplied server provides byte ranges for the original archive and the cross-origin isolation headers needed for the worker's shared memory.
- **Classic:** Run `npm run prepare:assets`, then `npm run dev`. Use the Vite address printed in the terminal (default `http://127.0.0.1:5173/`). Asset preparation requires Python with Pillow, FFmpeg/ffprobe and a C compiler. `npm run build` generates the Vite output. The Recomp worktree has no `public/assets/`. The 1.x test suites, route planners, comparison tools and browser evidence were removed on 2026-12-25; documents that name them refer to the tag `v2.3.0`.

`npm test` runs the unit tests of the recompiled port. For the recompiled program, `node tools/recomp/run-headless.mjs --frames 300` exercises the generated module without a browser. Use browser checks for rendering, input and sound. Keep measured frame counts, heap headroom and browser observations specific to the route actually run. Keep recorded player saves and campaign evidence intact. [README.md](README.md) and [the change register](docs/post-decompilation-changes.md) explain the last genuine classic save and the scope of its verification. Edit source and scripts, then regenerate `public/game/` and `dist/site/`. See [docs/releasing.md](docs/releasing.md) for release packaging. Update this guide if the branch layout, run commands or evidence paths change.
