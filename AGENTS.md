# KAO the Kangaroo — main checkout

This repository preserves the Windows disc edition of KAO the Kangaroo (2000) and contains two browser implementations. The 2.x game at `/kao/` recompiles `kao.exe` and its Direct3D renderer `rdx6f.dll` to WebAssembly. The 1.x game at `/kao/classic/` reconstructs the game in JavaScript and Three.js. This directory is the main checkout. The neighboring KAO the Kangaroo Recomp checkout ([guide on the recomp branch](https://github.com/NostalgiaRealm/KAO-the-Kangaroo/blob/recomp/AGENTS.md)) is a linked Git worktree for ongoing recompilation work. Run `git worktree list` to identify the checkout and branch before choosing an implementation.

## Where a change belongs

| Work | Entry points and data flow |
| --- | --- |
| The recompiled game | [docs/recomp.md](docs/recomp.md) traces the game from x86 through the worker to WebGL2. [tools/recomp/build.py](tools/recomp/build.py) produces the Wasm and native-address map, [recomp/host/kao.js](recomp/host/kao.js) hosts the original program, and [recomp/web/main.js](recomp/web/main.js) connects the browser. The page is `recomp.html`. |
| The classic runtime | [src/main.js](src/main.js) boots from `index.html`. The engine and gameplay modules live in `src/` and `src/game/`. [tools/prepare_assets.py](tools/prepare_assets.py) converts the original installation into `public/assets/`. The classic renderer uses these converted assets. |
| Original behavior or file formats | [original-game/README.md](original-game/README.md) identifies the disc, installed files and hashes. [recovered-source/README.md](recovered-source/README.md) indexes the static disassembly and reconstructed code. `evidence/` holds observations. [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md) connects changes to original routines and their checks. |
| Validation or distribution | [docs/validation.md](docs/validation.md) and `tests/` describe the classic checks. [docs/recomp.md](docs/recomp.md) documents the recomp checks. [CHANGELOG.md](CHANGELOG.md) and [docs/releasing.md](docs/releasing.md) identify published changes and release contents. `dist/` and `release/` are outputs. |

## Build and check

Run commands from this checkout using Node.js 22.12+ and `npm ci`. The install step restores the large original `kao.pak` from its tracked pieces. Follow the build instructions for the chosen runtime:

- **Recompiled:** Run `npm run recomp:build`, `npm run recomp:package`, then `npm run recomp:serve`. Open `http://127.0.0.1:4180/kao-recomp/`. The build script requires Python with Capstone and pefile and names the local analysis interpreter in [package.json](package.json). It emits `public/game/`. Packaging assembles `dist/site/`. The supplied server provides byte ranges and the isolation headers needed by the worker.
- **Classic:** Run `npm run prepare:assets`, then `npm run dev`. Use the Vite address printed in the terminal (default `http://127.0.0.1:5173/`). Asset preparation requires Python with Pillow, FFmpeg/ffprobe and a C compiler. `npm run build` generates the Vite output.

For a classic HUD change, an example focused check is `node --test tests/hud-health.test.js`. For the recompiled program, `node tools/recomp/run-headless.mjs --frames 300` exercises the generated module without a browser. Use browser checks for rendering, input and sound. Keep recorded player saves and campaign evidence intact. [README.md](README.md) and [the change register](docs/post-decompilation-changes.md) explain the last genuine classic save and the scope of its verification. Update this guide if the branch layout, run commands or evidence paths change.
