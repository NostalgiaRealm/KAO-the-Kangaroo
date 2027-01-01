# Building from a clone

Everything a build needs is in the repository: the source, the original game files, the few files of the decompile the recompiler reads, the lock file and the packaging configuration. No CD, account, signing key or earlier download. The [source archive](releasing.md#assets) of a release works the same way.

**Needed:** Node.js 24 (22.12 or later works), git, Python 3 with `capstone` and `pefile`, about 3 GB free. Linux or macOS; on Windows use WSL.

```bash
git clone --branch v2.3.2 --depth 1 https://github.com/NostalgiaRealm/KAO-the-Kangaroo.git
```
```bash
cd KAO-the-Kangaroo && npm ci
```
```bash
python3 -m venv .venv && .venv/bin/pip install -r tools/recomp/requirements.txt
```
```bash
KAO_PYTHON=.venv/bin/python npm run recomp:build
```
```bash
npm run recomp:package
```

GitLab has the same tag: `https://gitlab.com/Nostalgia_Realm/KAO-the-Kangaroo.git`.

| Step | Does |
|---|---|
| `npm ci` | installs the locked dependencies; joins `kao.pak` from `large-files/` and checks its SHA-256 |
| `recomp:build` | translates `kao.exe` and `rdx6f.dll` to `public/game/kao.wasm`, a few seconds; the same input gives the same bytes |
| `recomp:package` | `dist/site/`: the whole browser game, about 420 MB |

Play it with `npm run recomp:serve` at `http://127.0.0.1:4180/kao-recomp/`. Host it yourself: [hosting.md](hosting.md).

## Desktop packages

After `recomp:package`:

| Target | Command | On | Result in `release/<version>/` |
|---|---|---|---|
| Linux x64 | `npm run dist:linux` | Linux | AppImage, tar.gz |
| Windows x64 | `npm run dist:win` | Linux with Wine | installer (`.exe`), zip |
| macOS x64 and arm64 | `npm run dist:mac-on-linux` | Linux x64 | zip; the released ones since 2.3.2 |
| macOS x64 and arm64 | `npm run dist:mac` | macOS | dmg, zip |

`npm run desktop` opens the checkout's `dist/site` in Electron without packaging (first `node node_modules/electron/install.js` when Electron's own program is missing).

Nothing is signed with a certificate, neither a personal build nor the published files: Windows SmartScreen and macOS Gatekeeper ask once (macOS: System Settings, Privacy & Security, Open Anyway; older versions: right-click, Open). The macOS app is signed ad hoc and not notarized.

### How they are made

- `electron/main.mjs`, `runtime.mjs`, `game-protocol.mjs`: the shell. It serves `resources/site` as `kao://game` with the isolation headers, types and byte ranges, refuses everything else and needs no network. F11 is full screen; one instance per profile; the game's Exit closes it.
- Saves: `~/.config/KAO the Kangaroo`, `%APPDATA%\KAO the Kangaroo`, `~/Library/Application Support/KAO the Kangaroo`. `KAO_USER_DATA=/absolute/folder` picks another.
- `electron-builder.json`: `dist/site` goes in without the `.gz` copies and `kao-data/pak/`, which only a web server uses.
- `tools/verify-desktop-package.mjs` runs before anything is archived: the packaged site must equal `dist/site` byte for byte and `app.asar` hold only the shell. It writes `integrity-<platform>-<arch>.json`; `gameTreeSha256` in it is equal on every platform.
- `tools/kit/dist-mac.mjs`: signs the macOS apps ad hoc on Linux with `rcodesign` (downloaded once to `work/native-tools/`, checked by SHA-256), then reads the signatures and the sealed files back. That does not start the app; only a Mac can.
- `tools/dist-win.mjs`: electron-builder needs Wine for the uninstaller; it gets a prefix of its own (`~/.cache/kao-the-kangaroo/build-wineprefix`), never `~/.wine`.

### Checks

```bash
node tools/desktop-check.mjs
```

starts `release/<version>/linux-unpacked` under Xvfb with a fresh profile: chooser, films skipped, level 1 with sound, save, Exit, a restart with the save; the shell's headers, ranges, refusals, F11, second start; nothing from outside. `--exe FILE` takes another program, `--exe source` the checkout.

```bash
tools/wine/check-wine.sh release/2.3.2 /absolute/output/folder 2.3.2
```

installs the Windows installer and unpacks the zip, each in a fresh Wine prefix on its own virtual display, photographs the desktop during cold starts and restarts before any input, and then plays the same route. Results per release: [functional-parity.md](functional-parity.md#desktop-packages).

### macOS on GitHub's Mac

Optional since 2.3.2: releases make the Mac apps on Linux. This one also starts them.

`.github/workflows/macos-release.yml` builds the module and the site from the tag, compares `gameTreeSha256` with the Linux build's, plays level 1 in the packaged app and uploads to the draft release:

```bash
gh workflow run macos-release.yml -f tag=v2.3.2 -f game_tree_sha256=$(node -p "require('./release/2.3.2/integrity-linux-x64.json').gameTreeSha256")
```

A push to a branch named `macos-check` does the same without a release or an upload.

## Clean build record

See [functional-parity.md](functional-parity.md#public-source-and-self-hosting) for the last build from a fresh clone.
