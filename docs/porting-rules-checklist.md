# Porting rules: checklist

Goal (Rick, 2026-12-23): a fun language chooser as the porting rules say, and every other new rule in `/home/rick/Documents/Work/Ports/` applied to this port. Done when every line is ticked.

## Rules

- [x] **Language chooser in the game's art** (`game-languages.md`): PD209; `check-chooser.mjs` in three engines, Android, Linux app, Wine
- [x] **All editions and languages**: [evidence/editions.md](../evidence/editions.md); seven languages, one shared archive; Czech closed by Rick
- [x] **Settings, F9, Show skip button, FPS counter** (`mobile-display-loading-and-skipping.md`): PD210, PD211; `check-page.mjs`, B-SETTINGS
- [x] **One action skips one film**: PD210; `check-page.mjs`
- [x] **Unlocked frame rate**: PD205; `check-framerate.mjs`; remaining limit 125 fps recorded
- [x] **Controller vibration**: PD206; [evidence](../evidence/dreamcast-vibration.md); simulated only
- [x] **3D: 20 scale stops, MSAA, fallback, responsive**: B-SETTINGS, B-RESIZE
- [x] **Gzip, ranges, 404 and 416**: `check-selfhost.mjs`; live 2.2.0 with `check-game-cache.py`, 2026-12-23: ok
- [x] **Request limits** (`web-host-request-limits.md`): PD210; [counts](hosting.md#request-limits)
- [x] **Slow Android**: B-ANDROID-LOAD, B-ANDROID-PERF ([results](functional-parity.md#release-230-2026-12-23))
- [x] **Upgrade from 2.2.0, staged** (`website-updates.md`): B-UPGRADE-*, B-VALIDATORS
- [x] **Self-hosting** (`source-builds-and-self-hosting.md`): [hosting.md](hosting.md), [nginx-selfhost.conf](nginx-selfhost.conf), `check-selfhost.mjs`
- [x] **Building from a clone**: [building.md](building.md); the check on the tag is below
- [x] **Decompile tracked in the repository**, no separate download; the source archive carries what the recompiler reads
- [x] **Printing**: the original has no print command ([editions.md](../evidence/editions.md))
- [x] **Tool archive** (`archiving-tools.md`): Dreamcast scripts added, run from the archive, manifest restores
- [x] **AGENTS.md, README, testing record**: updated
- [ ] **Desktop packages** for Windows, Linux, macOS (`game-releases.md`, `wine-startup.md`): built and checked on the final files, see below

## Release 2.3.0: steps left

Rick asked for the release right after his usage reset, 2026-12-23 15:40. The commands are in [releasing.md](releasing.md); the constraints: the main checkout's folder stays untouched, no bare `git stash`, no token printed, no limit provoked on a live host, sudo only through a script Rick runs.

1. [ ] Trial of the macOS workflow, state of 2026-12-23 17:17:
   - Apple silicon: every check passes (Metal, 59.5 fps, sound, save, restart, Exit). The packaged site equals the Linux build's.
   - Intel package under Rosetta (`macos-latest`): chooser and main menu work, Enter on New Game has no effect in two runs. Cause unknown. A low frame rate alone is not it (`check-host-features.mjs` flash8 and flash15 pass).
   - Intel runner (`macos-15-intel`): "WebGL2 is not available", so it cannot play the game.
   - The branch `macos-check` on GitHub holds a temporary debug commit that logs the menu (`DBG` lines). Run 51376068138 never got a machine: `gh run rerun 51376068138`, then read the trace. Never merge that commit; delete the branch afterwards.
   - The matrix on `recomp` still names `macos-15-intel` for x64, where the play step cannot pass: change it once the cause is known.
2. [x] (macOS result still to add) Fill `@@CHECKS@@` in `docs/releases/2.3.0.md` and `@@DESKTOP@@`, `@@CLONE@@` in `docs/functional-parity.md` from the candidate runs (`dist/desktop-linux.log`, `dist/wine.log`, screenshots in `~/.cache/kao-wine/cand`). Commit.
3. [ ] `git switch --detach origin/main`, `git merge --no-ff refs/heads/recomp`; the tree equals `recomp`. Tag `v2.3.0`; push `HEAD:main`, `recomp` and the tag to `origin` and `gitlab`; `git switch recomp`.
4. [ ] From the tag: `KAO_PYTHON=… npm run recomp:build`, `npm run release:archives`, `dist:linux`, `dist:win`; Linux and Wine checks on these files (installer and zip).
5. [ ] Draft GitHub release, macOS workflow with the Linux `gameTreeSha256`, download its files into `release/2.3.0/`.
6. [ ] `tools/publish-release.sh 2.3.0`; both releases compared signed out with `SHA256SUMS.txt`.
7. [ ] `tools/parity/live-switch.mjs` with an open tab and a returning player on 2.2.0; deploy with the rsync in [recomp.md](recomp.md#production-build) (keeps `assets/`, `game/`, `kao-data/pak/`); finish the check; `check-game-cache.py` signed out.
8. [ ] Fresh clone of the GitHub tag: `npm ci`, module, site, Linux and Windows packages; the same site from the GitLab tag.
9. [ ] (script is on the server, not run: `/opt/nostalgiarealm-wp/import/maintenance/kao-2.3.0/apply.sh`, only after the deploy) Ready to Play card: it says "English only!" and "no installation needed"; a root script for Rick (backup first, as `/opt/nostalgiarealm-wp/import/maintenance/learning-land-1.1.6/`) for seven languages and the downloads.
10. [ ] Upload record in `docs/recomp.md`, results in `docs/functional-parity.md`, merged into `main` on both hosts; the private copies in `/home/rick/Documents/Work/Ports/` (`projects/KAO the Kangaroo Recomp/`, `sources.tsv`, the KAO line of `public-build-audit.md`); Rick's memory files.
11. [ ] No server, browser, emulator or Wine process of these runs left.
