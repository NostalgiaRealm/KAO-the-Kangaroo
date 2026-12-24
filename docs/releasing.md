# Releasing

What a release contains, what stays out, and how to make one. Run this only when a release is requested. Do not retag or overwrite a published release: make a new version.

## What is published

The repository holds the port, its tests and evidence, the decompile (`recovered-source/`) and the original game files (`original-game/`). `.gitignore` decides what stays out:

| Left out | Why |
|---|---|
| `public/assets/`, `extracted/`, `decoded/`, `dist/` | Generated from `original-game/installed/` by `npm run prepare:assets` and `npm run build` |
| `original-game/installed/kao.pak` | Over GitHub's 100 MB limit per file. Git holds it in four pieces in `large-files/`; `npm ci` restores it and checks the SHA-256 |
| `install/DATA1.CAB` and `Laserlok/` from the disc | The compressed installer payload (its files are in `installed/`) and copy-protection filler: [`original-game/README.md`](../original-game/README.md) |
| `.local/` except the probe configs and specs | The cloned Wine reference prefix with saves, scratch builds, the deploy stage |
| Bulk evidence (`evidence/**/*.png`, videos, `.cpuprofile`, Ghidra databases under `evidence/`, `evidence/browser/build-*/`) | Regenerable or too large; the reports, traces and fixtures are tracked |

## Assets

| Asset | Content |
|---|---|
| `KAO-the-Kangaroo-<version>-linux-x86_64.AppImage`, `-linux-x64.tar.gz`, `-win-x64.exe` (installer), `-win-x64.zip`, `-mac-x64` and `-mac-arm64` `.dmg` and `.zip` | The desktop app, complete and offline ([building.md](building.md)) |
| `integrity-<platform>-<arch>.json` | The packaged-file check of each; `gameTreeSha256` is equal everywhere |
| `KAO-the-Kangaroo-<version>-web.zip` | The static site, folder `kao/`: `dist/site`. [hosting.md](hosting.md) |
| `KAO-the-Kangaroo-<version>-source.tar.gz` | The commit without `evidence/`, `.local/` and the decompile, except the seven files of it the recompiler reads; with `original-game/` and `large-files/`. It builds everything as [building.md](building.md) says. The whole decompile is `recovered-source/` in the tagged repository; it is no separate download (up to 2.1.3 it was) |
| `CHANGELOG-<version>.md`, `BUILD-INFO-<version>.json` | The changelog section; commit, bundle name, dist tree hash, `kao.pak` and installed-file hashes |
| `SHA256SUMS.txt` | Over all of the above |

`npm run release:archives` makes the web, source, changelog and build-info files in `release/<version>/` (ignored) from the committed tree; it refuses to run with uncommitted changes and leaves desktop packages there alone. `tools/publish-release.sh <version>` checks that every platform's package is there, writes `SHA256SUMS.txt`, publishes the GitHub release with the files, uploads them to GitLab's generic package registry (`packages/generic/kao-the-kangaroo/v<version>/<file>`) and creates the GitLab release linking them. Both use `docs/releases/<version>.md` as notes, with relative links made absolute for each host.

## Steps

1. Set the version in `package.json` and `package-lock.json`. Write the section in `CHANGELOG.md` and `docs/releases/<version>.md`. Update the version line in `README.md`. If the project's state changes (a new target, paused, finished), update `.recomp.json` too: [recomp.board](https://recomp.fyi/spec) and other lists read it as the project's own word.
2. Commit on `recomp`; merge into `main` with `git merge --no-ff` (the tree must equal `recomp`). Tag `v<version>`. Push `main`, `recomp` and the tag to `origin` (GitHub) and `gitlab`. Same commit on both.
3. From the tagged commit: `npm run recomp:build`, `npm run release:archives`, `npm run dist:linux`, `npm run dist:win`.
4. Check the packages: `node tools/desktop-check.mjs`, `tools/wine/check-wine.sh release/<version> <folder> <version>` ([building.md](building.md#checks)).
5. `gh release create v<version> --draft --verify-tag --title "KAO the Kangaroo v<version>" --notes-file docs/releases/<version>.md`, then the macOS workflow ([building.md](building.md#macos-on-githubs-mac)); download its files into `release/<version>/` (`gh release download v<version> -p '*mac*' -p 'integrity-darwin-*' -D release/<version>`).
6. `tools/publish-release.sh <version>`; with `--without-mac` when the macOS files follow later. Those then: put them in `release/<version>/`, adapt the notes, `tools/publish-release.sh <version> --add 'darwin-arm64|mac-arm64'` (or `x64`).
7. Prepare `node tools/parity/live-switch.mjs` (an open tab and a returning player on the old version), deploy the same `dist/site` with the rsync in [recomp.md](recomp.md#production-build), finish that check, and run `tools/recomp/check-game-cache.py` signed out ([hosting.md](hosting.md#checks)). (`tools/deploy-website.sh` deploys the 1.x port to `/kao/classic/`.)
8. Check each host on its own: a fresh clone at the tag that builds the site and a desktop package, the commit, every asset downloaded without being signed in and compared with `SHA256SUMS.txt`.
9. The card on [Ready to Play](https://www.nostalgiarealm.com/ready-to-play/): picture of play, text and Play link still right.

The tag is the release. Later commits on `main`, such as this document's, do not move it.

## Kinds of check

Keep these apart in the notes. A later one does not stand in for an earlier one.

| Kind | What it says |
|---|---|
| Source | The tree's tests pass (`npm test`) |
| Archive | The source archive unpacks, installs and builds the same site as the `-web.zip`. Compare file by file: a fresh `prepare:assets` is not byte-identical (PNG and video encoder versions, the added `parentIndex` field), so `distTreeSha256` in BUILD-INFO identifies the published build rather than a reproducible one |
| Gameplay | Someone or something played that part in a browser: [validation.md](validation.md) |
| Live site | The published URL serves this build |
| Real device | It works on that device. Only the Fairphone 5 coin fix (PD098) so far |
