# KAO the Kangaroo — recompilation worktree

This is the `recomp` development checkout of the KAO the Kangaroo (2000) browser port. Check `git worktree list` for the sibling main checkout. Use [docs/recomp.md](docs/recomp.md) for the architecture and dated deployment checks. [CHANGELOG.md](CHANGELOG.md) includes work beyond the numbered release. The classic Three.js implementation in `src/` has a separate entry point and assets. The release page for this checkout's implementation is `/kao/` and the classic game is under `/kao/classic/`.

## Follow one frame

1. [tools/recomp/build.py](tools/recomp/build.py) consumes the original Windows `kao.exe`, `rdx6f.dll` and native analysis from [recovered-source/](recovered-source/README.md). It emits `public/game/kao.wasm`, metadata and a native-address map. [original-game/README.md](original-game/README.md) identifies the exact inputs. The game opens the original files, including its large `kao.pak`.
2. [recomp.html](recomp.html) and [recomp/web/main.js](recomp/web/main.js) start the page and [recomp/web/worker.js](recomp/web/worker.js). The worker executes the native game loop through [recomp/host/kao.js](recomp/host/kao.js). `machine.js`, `vfs.js`, `dx6.js`, `dsound.js` and `recorder.js` under `recomp/host/` handle memory, file reads, DirectX calls, audio and recorded frame operations.
3. [recomp/render/gl-renderer.js](recomp/render/gl-renderer.js) replays the renderer's commands in WebGL2. The browser-side `recomp/web/` modules handle audio, keyboard, touch, controller, presentation and settings. The original Wasm runs gameplay. `tools/recomp/package.mjs` assembles the generated website in `dist/site/` with the worker, game module and disc assets.

When changing original behavior, look up the native address and consult [docs/post-decompilation-changes.md](docs/post-decompilation-changes.md). Each PD record states the correction or intentional difference and its evidence. For allocator work, start with [recomp/host/win32.js](recomp/host/win32.js). The local development checkout also records PD194 and a long headless memory route. Check whether PD194 is present in your revision before applying that result. The public-site record for the change covers a separate, shorter check.

## Local build and verification

Use Node.js 22.12+ and Python 3 with Capstone and pefile. From this checkout:

```sh
npm ci
npm run recomp:build
npm run recomp:package
npm run recomp:serve
```

`npm ci` restores the verified `kao.pak` from `large-files/`. The npm recompilation script names the workstation's analysis interpreter. On another host use a Python environment containing those dependencies to run `python3 tools/recomp/build.py --out public/game`. The production-style local page is `http://127.0.0.1:4180/kao-recomp/`. This server handles the cross-origin isolation headers required for shared memory and HTTP byte ranges for the original archive.

With a module built, use `node tools/recomp/run-headless.mjs --frames 300` for a scripted boot. Check real rendering, inputs and audio through the local browser page. Keep measured frame counts, heap headroom and browser observations specific to the route actually run. See [docs/releasing.md](docs/releasing.md) for release packaging and [docs/recomp.md](docs/recomp.md) for what was verified on the public mount. Edit source and scripts, then regenerate `public/game/` and `dist/site/`. Keep this guide current when runtime entry points or commands change.
