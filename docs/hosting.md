# Hosting the browser game

`dist/site/` ([building.md](building.md)), or the folder `kao/` in a release's `-web.zip`, is the complete game: page, worker, WebAssembly, `kao.pak`, films. Upload all of it to any folder of an HTTPS site. All addresses in it are relative, so a domain's root and a subfolder both work without a setting. It calls no other server; saves stay in the visitor's browser under your origin.

## What the server must do

| | |
|---|---|
| HTTPS | browsers give a page shared memory only there (or on `localhost`) |
| `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` | on every answer; without them the page says it cannot start |
| Address with a slash at the end | redirect `/kao` to `/kao/` |
| Types | `.js` `text/javascript`, `.wasm` `application/wasm`, `.json` `application/json`, `.css`, `.webp` |
| Missing files | 404, never `index.html` |

And should:

| | |
|---|---|
| Byte ranges | `kao.pak` (250 MB) and `kao.pakz` (172 MB) are read in parts. Without ranges the game still runs, after downloading an archive whole |
| Gzip | send the `.gz` copies beside the page, script, style and module files (nginx `gzip_static`): 0.6 instead of 2.9 MB for the module. Never compress `kao-data/`: it is read by ranges and `kao.pakz` is deflated already |
| Cache | `assets/` and `game/`: a year, immutable (their names change with their content). `kao-data/`: a day. `index.html`, `build.json`, `kao-data/files.json`: `no-cache` |
| Errors | 404 and 416 with one `Cache-Control: no-store`, no `Expires`, and 416 with `Content-Range: bytes */<size>`, so that no error is kept |

[nginx-selfhost.conf](nginx-selfhost.conf) is a complete server block that does all of this. It needs the headers-more module, because nginx cannot give the range filter's 416 other headers by itself.

`file://` does not work. For playing without a server there are the [desktop packages](building.md#desktop-packages).

## Updating

Upload the new build over the old one, `index.html` last (rsync `--delay-updates`), and keep the old `assets/`, `game/` and `kao-data/pak/`: a tab opened before the update goes on reading them. Their names carry a hash, so nothing is overwritten. Remove those of builds older than the previous one now and then. Keep the modification times of unchanged files (`rsync -t`, or `-c` so that they are not sent), or returning players fetch the archive again.

## Request limits

For hosts that refuse visitors after a number of requests. Counted on a local server that simulates a limit of 12 requests in 5 seconds (`node tools/recomp/check-rate-limit.mjs`, Chromium, 2026-12-23, build 2.3.0); no live server was pushed to a limit.

| | 2.2.0 | 2.3.0 |
|---|---:|---:|
| Requests from an empty cache to level 1 | 124 | 49 |
| Requests the game itself had to wait for, under the limit | 143 | 1 |
| Requests for the next level | — | 0 (fetched ahead) |
| Start under the limit | never | 25–30 s (7 s without it) |

After a 429 or 503 every download waits together: as long as `Retry-After` says (seconds or a date, at most two minutes), else 1, 2, 4, 8, 16, 30 s. The page says so. After the last wait it offers "Try again"; the game stands still meanwhile and loses nothing, also in the middle of a level. The pages read under a limit were compared with `kao.pak` byte by byte.

**What cannot wait by itself:** `index.html`, its script and its style sheet, which the browser asks for before any code of the game runs. If the server refuses one of those, the visitor has to reload. A limit should allow at least 10 requests at once.

## Checks

```bash
node tools/recomp/check-selfhost.mjs
```

copies `dist/site` alone to a temporary folder and serves it with a local nginx and [nginx-selfhost.conf](nginx-selfhost.conf) below `/kao/` (`NGINX_HEADERS_MORE` names the module's `.so` when nginx does not load it): headers, types, gzip against identity, exact ranges, 404 and 416; then level 1 with sound, a save and a reopened page in a clean profile, with every request going to that server; and the same start on a server without gzip or ranges.

A public server: [`check-game-cache.py`](../tools/recomp/check-game-cache.py) compares one file and one missing address, with and without gzip:

```bash
python3 tools/recomp/check-game-cache.py --asset https://example.org/kao/game/<revision>/kao.wasm --missing https://example.org/kao/game/none.wasm --file dist/site/game/<revision>/kao.wasm
```

The official site's configuration is [nginx-kao.conf](nginx-kao.conf); its upload steps are in [recomp.md](recomp.md#production-build).
