# KAO the Kangaroo

This repository preserves the Windows disc edition of KAO the Kangaroo (2000) and contains two browser implementations. The 2.x game at `/kao/` recompiles `kao.exe` and its Direct3D renderer `rdx6f.dll` to WebAssembly. The 1.x game at `/kao/classic/` reconstructs the game in JavaScript and Three.js.

The work happens in two checkouts of one repository. The main checkout (`KAO the Kangaroo`, branch `main`) holds the released state. The KAO the Kangaroo Recomp checkout (branch `recomp`) is a linked Git worktree for ongoing recompilation work; a release merges `recomp` into `main`. Run `git worktree list` to identify the checkout and branch before choosing an implementation. [CHANGELOG.md](CHANGELOG.md) on `recomp` may include work beyond the numbered release.

## Where a change belongs

| Work | Entry points and data flow |
| --- | --- |
| The recompiled game | See [Follow one frame](#follow-one-frame) below and [docs/recomp.md](docs/recomp.md), which traces the game from x86 through the worker to WebGL2 and records dated deployment checks. The page is `recomp.html`. |
| The classic runtime | [src/main.js](src/main.js) boots from `index.html`. The engine and gameplay modules live in `src/` and `src/game/`. [tools/prepare_assets.py](tools/prepare_assets.py) converts the original installation into `public/assets/`. The classic renderer uses these converted assets. |
| Original behavior or file formats | [original-game/README.md](original-game/README.md) identifies the disc, installed files and hashes. [recovered-source/README.md](recovered-source/README.md) indexes the static disassembly and reconstructed code. `evidence/` holds observations. [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md) connects changes to original routines and their checks. |
| Validation or distribution | [docs/validation.md](docs/validation.md) and `tests/` describe the classic checks. [docs/recomp.md](docs/recomp.md) documents the recomp checks. [CHANGELOG.md](CHANGELOG.md) and [docs/releasing.md](docs/releasing.md) identify published changes and release contents. `dist/` and `release/` are outputs. |

## Follow one frame

1. [tools/recomp/build.py](tools/recomp/build.py) consumes the original Windows `kao.exe`, `rdx6f.dll` and native analysis from [recovered-source/](recovered-source/README.md). It emits `public/game/kao.wasm`, metadata and a native-address map. [original-game/README.md](original-game/README.md) identifies the exact inputs. The game opens the original files, including its large `kao.pak`.
2. [recomp.html](recomp.html) and [recomp/web/main.js](recomp/web/main.js) start the page and [recomp/web/worker.js](recomp/web/worker.js). The worker executes the native game loop through [recomp/host/kao.js](recomp/host/kao.js). `machine.js`, `vfs.js`, `dx6.js`, `dsound.js` and `recorder.js` under `recomp/host/` handle memory, file reads, DirectX calls, audio and recorded frame operations.
3. [recomp/render/gl-renderer.js](recomp/render/gl-renderer.js) replays the renderer's commands in WebGL2. The browser-side `recomp/web/` modules handle audio, keyboard, touch, controller, presentation and settings. The original Wasm runs gameplay. `tools/recomp/package.mjs` assembles the generated website in `dist/site/` with the worker, game module and disc assets.

When changing original behavior, look up the native address and consult [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md). Each PD record states the correction or intentional difference and its evidence. For allocator work, start with [recomp/host/win32.js](recomp/host/win32.js) (PD194) and check it with `node tools/recomp/check-heap.mjs`. For archive loading, start with [recomp/web/pak.js](recomp/web/pak.js) (PD196, PD198), check it with `node tools/recomp/check-pak.mjs` and regenerate its read-ahead lists with `node tools/recomp/pak-scenes-all.mjs`.

## Build and check

Run commands from the checkout using Node.js 22.12+ and `npm ci`. The install step restores the verified original `kao.pak` from its tracked pieces in `large-files/`. Follow the build instructions for the chosen runtime:

- **Recompiled:** Run `npm run recomp:build`, `npm run recomp:package`, then `npm run recomp:serve`. Open `http://127.0.0.1:4180/kao-recomp/`. The build script requires Python 3 with Capstone and pefile and names the workstation's analysis interpreter in [package.json](package.json); on another host run `python3 tools/recomp/build.py --out public/game` from a Python environment with those dependencies. It emits `public/game/`. Packaging assembles `dist/site/`. The supplied server provides byte ranges for the original archive and the cross-origin isolation headers needed for the worker's shared memory.
- **Classic:** Run `npm run prepare:assets`, then `npm run dev`. Use the Vite address printed in the terminal (default `http://127.0.0.1:5173/`). Asset preparation requires Python with Pillow, FFmpeg/ffprobe and a C compiler. `npm run build` generates the Vite output. The Recomp worktree has no `public/assets/`, `extracted/` or `decoded/`; for `npm test` there, link them from the main checkout and remove the links before `npm run release:archives`.

For a classic HUD change, an example focused check is `node --test tests/hud-health.test.js`. For the recompiled program, `node tools/recomp/run-headless.mjs --frames 300` exercises the generated module without a browser. Use browser checks for rendering, input and sound. Keep measured frame counts, heap headroom and browser observations specific to the route actually run. Keep recorded player saves and campaign evidence intact. [README.md](README.md) and [the change register](docs/post-decompilation-changes.md) explain the last genuine classic save and the scope of its verification. Edit source and scripts, then regenerate `public/game/` and `dist/site/`. See [docs/releasing.md](docs/releasing.md) for release packaging. Update this guide if the branch layout, run commands or evidence paths change.
