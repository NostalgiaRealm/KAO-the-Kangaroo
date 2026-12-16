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
| `KAO-the-Kangaroo-<version>-web.zip` | The static site, folder `kao/`: since 2.0 the recompiled game (`dist/site`, [recomp.md](recomp.md)). Serve it over HTTP with the COOP/COEP headers and byte ranges; it does not run from `file://` |
| `KAO-the-Kangaroo-<version>-source.tar.gz` | The commit without `recovered-source/`, `evidence/` and `.local/`; with `original-game/` and `large-files/`. `npm ci`, `npm run prepare:assets`, `npm run build` |
| `KAO-the-Kangaroo-<version>-recovered-source.tar.gz`, `.manifest.json`, `.sha256` | Everything committed under `recovered-source/`. Only in a release where it changed; other releases link to the last one that has it |
| `CHANGELOG-<version>.md`, `BUILD-INFO-<version>.json` | The changelog section; commit, bundle name, dist tree hash, `kao.pak` and installed-file hashes |
| `SHA256SUMS.txt` | Over all of the above |

`npm run release:archives` makes everything except `SHA256SUMS.txt` in `release/<version>/` (ignored) from the committed tree; it refuses to run with uncommitted changes. When `recovered-source/` did not change, delete its three files from `release/<version>/` before publishing. `tools/publish-release.sh <version>` writes `SHA256SUMS.txt`, creates the GitHub release with the files, uploads them to GitLab's generic package registry (`packages/generic/kao-the-kangaroo/v<version>/<file>`) and creates the GitLab release linking them. Both use `docs/releases/<version>.md` as notes, with relative links made absolute for each host.

## Steps

1. Set the version in `package.json` and `package-lock.json`. Write the section in `CHANGELOG.md` and `docs/releases/<version>.md`. Update the version line in `README.md`. If the project's state changes (a new target, paused, finished), update `.recomp.json` too: [recomp.board](https://recomp.fyi/spec) and other lists read it as the project's own word.
2. Commit. Tag `v<version>`. Push the branch and tag to `origin` (GitHub) and `gitlab`. Same commit on both.
3. From that commit, with the game module built (`npm run recomp:build`): `npm run release:archives`.
4. `tools/publish-release.sh <version>`.
5. Deploy the same build to the website: the rsync of `dist/site` in [recomp.md](recomp.md) (`tools/deploy-website.sh` deploys the 1.x port to `/kao/classic/`).
6. Check each host on its own: a fresh clone at the tag, the commit, every asset downloaded without being signed in and compared with `SHA256SUMS.txt`.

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
