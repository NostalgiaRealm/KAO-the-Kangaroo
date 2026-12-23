#!/usr/bin/env node
// Production build of the recompiled port: dist/site, a folder any web server can serve (with the headers in
// docs/nginx-kao.conf). Usage: node tools/recomp/package.mjs
//
//   index.html, assets/        the page, its scripts and the game worker (hashed names, vite.recomp.config.js)
//   build.json                 what was built; names game/<revision>/ for the page
//   game/<revision>/           kao.wasm, kao.meta.json, kao.codemap.bin (public/game, tools/recomp/build.py)
//   kao-data/files.json        the original files below, with their sizes, and pack: the packed archive's index
//   kao-data/game/<name>       the installation's data files (kao.pak, the two films, LLload.bmp): no program
//   kao-data/disc/kao.dat      the one file the game reads from the disc (kao.exe's only disc path is %sDATA\kao.dat)
//   kao-data/pak/kao-<hash>.pakz   kao.pak packed page by page (PD199, PD210; recomp/web/pak.js): each 64 KB page deflated
//                              (raw deflate) or, when that saves less than a twentieth, as it is; files.json's pack is
//                              { file, size, page, order: [the page at each place], ends: [where each place ends] }.
//                              Read by byte ranges like kao.pak. Kept in dist/kao-pakz/ between runs while its inputs are
//                              the same. (2.2.0 had kao.pakz in page order and `pak`; its pages, without `pak`, read kao.pak.)
//   kao.ico                    the page's icon: kao.exe's own (RT_GROUP_ICON, tools/native/export_icon.py), as the 1.x port
//
// Next to every file of the page and the module that gzip makes at least a tenth smaller lies <file>.gz (nginx
// gzip_static). The original files get none: kao.pak and kao.pakz are read by byte ranges.
import { spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { constants, copyFileSync, existsSync, mkdirSync, readdirSync, readFileSync, renameSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { dirname, join, relative, resolve } from 'node:path';
import { deflateRawSync, gzipSync } from 'node:zlib';
import { fileURLToPath } from 'node:url';

import { bootRuns } from '../../recomp/web/pak.js';

const ROOT = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
const SITE = join(ROOT, 'dist/site');
const BUILT = join(ROOT, 'dist/recomp-build');
const MODULE = join(ROOT, 'public/game');
const INSTALLED = join(ROOT, 'original-game/installed');
const DISC = join(ROOT, 'original-game/disc/data');
const GAME_FILES = ['kao.pak', 'x-ray.avi', 'tate.avi', 'LLload.bmp'];
const DISC_FILES = ['kao.dat'];
const MODULE_FILES = ['kao.wasm', 'kao.meta.json', 'kao.codemap.bin'];

const fail = (s) => { console.error(s); process.exit(1); };
const copy = (from, to) => { mkdirSync(dirname(to), { recursive: true }); copyFileSync(from, to, constants.COPYFILE_FICLONE); };
for (const f of MODULE_FILES) if (!existsSync(join(MODULE, f))) fail(`Missing public/game/${f}: run tools/recomp/build.py --out public/game (docs/recomp.md)`);
for (const f of GAME_FILES) if (!existsSync(join(INSTALLED, f))) fail(`Missing original-game/installed/${f} (kao.pak: npm ci restores it from large-files/)`);

// the module's folder is named after its content: a page never pairs one build's code map with another's module
const hash = createHash('sha256');
for (const f of MODULE_FILES) hash.update(readFileSync(join(MODULE, f)));
const revision = hash.digest('hex').slice(0, 12);

// PD204: the page carries its own module's folder (KAO_GAME, vite.recomp.config.js), so a page opened before an upload
// and played after it still loads the module its worker was built for (kept by the upload, docs/recomp.md)
console.log('== vite build (vite.recomp.config.js)');
const v = spawnSync(process.execPath, [join(ROOT, 'node_modules/vite/bin/vite.js'), 'build', '--config', 'vite.recomp.config.js', '--logLevel', 'warn'], { cwd: ROOT, stdio: 'inherit', env: { ...process.env, KAO_GAME: `game/${revision}/` } });
if (v.status !== 0) fail('vite build failed');

rmSync(join(ROOT, 'dist/site'), { recursive: true, force: true });
mkdirSync(SITE, { recursive: true });
const walk = (dir) => readdirSync(dir, { withFileTypes: true }).flatMap((e) => (e.isDirectory() ? walk(join(dir, e.name)) : [join(dir, e.name)]));
for (const f of walk(BUILT)) copy(f, join(SITE, relative(BUILT, f)));
renameSync(join(SITE, 'recomp.html'), join(SITE, 'index.html'));

for (const f of MODULE_FILES) copy(join(MODULE, f), join(SITE, 'game', revision, f));

const files = { game: {}, disc: {} };
for (const f of GAME_FILES) { copy(join(INSTALLED, f), join(SITE, 'kao-data/game', f)); files.game[f] = statSync(join(INSTALLED, f)).size; }
for (const f of DISC_FILES) { copy(join(DISC, f), join(SITE, 'kao-data/disc', f)); files.disc[f] = statSync(join(DISC, f)).size; }
{
  // PD210: the pages in the order the game first reads them (recomp/web/pak-scenes.json: the start, the intro, level 1,
  // the map, the levels), so that a scene's scattered pages lie side by side and take few requests. The name holds the
  // content's hash: a page of an earlier version never reads this file with its own list (2.2.0: kao.pakz, `pak`).
  const PAGE = 64 * 1024, CACHE = join(ROOT, 'dist/kao-pakz'), pak = join(INSTALLED, 'kao.pak'), scenesFile = join(ROOT, 'recomp/web/pak-scenes.json');
  const st = statSync(pak), stamp = `3 ${st.size} ${st.mtimeMs} ${createHash('sha256').update(readFileSync(scenesFile)).digest('hex')}`, stampFile = join(CACHE, 'stamp');
  if (!existsSync(stampFile) || readFileSync(stampFile, 'utf8') !== stamp) {
    rmSync(CACHE, { recursive: true, force: true });
    mkdirSync(CACHE, { recursive: true });
    const data = readFileSync(pak), count = Math.ceil(data.length / PAGE), scenes = JSON.parse(readFileSync(scenesFile, 'utf8')), order = new Set();
    const add = (runs) => { for (const [first, n] of runs || []) for (let p = first; p < first + n && p < count; p++) order.add(p); };
    const byTrigger = new Map(scenes.scenes.map((x) => [x.trigger, x.runs]));
    add(bootRuns(scenes)); add(byTrigger.get(scenes.newGame.after)); add(scenes.newGame.runs);
    for (const t of scenes.map) add(byTrigger.get(t));
    for (const x of scenes.scenes) add(x.runs);
    for (let p = 0; p < count; p++) order.add(p);
    const parts = [], ends = [];
    let at = 0;
    for (const p of order) {
      const raw = data.subarray(p * PAGE, Math.min(data.length, (p + 1) * PAGE)), z = deflateRawSync(raw, { level: 9 });
      const part = z.length < raw.length * 0.95 ? z : raw;   // shorter than the page: deflated; as long: as it is
      parts.push(part); ends.push(at += part.length);
    }
    const all = Buffer.concat(parts);
    writeFileSync(join(CACHE, 'kao.pakz'), all);
    writeFileSync(join(CACHE, 'index.json'), JSON.stringify({ file: `kao-${createHash('sha256').update(all).digest('hex').slice(0, 12)}.pakz`, size: data.length, page: PAGE, order: [...order], ends }));
    writeFileSync(stampFile, stamp);
  }
  files.pack = JSON.parse(readFileSync(join(CACHE, 'index.json'), 'utf8'));
  copy(join(CACHE, 'kao.pakz'), join(SITE, 'kao-data/pak', files.pack.file));
}
writeFileSync(join(SITE, 'kao-data/files.json'), JSON.stringify(files));
const ico = spawnSync('python3', ['-I', join(ROOT, 'tools/native/export_icon.py'), join(INSTALLED, 'kao.exe'), '--output', join(SITE, 'kao.ico')], { stdio: 'inherit' });
if (ico.status !== 0) throw new Error('export_icon.py failed');

const git = (...a) => spawnSync('git', a, { cwd: ROOT, encoding: 'utf8' }).stdout.trim();
const pkg = JSON.parse(readFileSync(join(ROOT, 'package.json'), 'utf8'));
writeFileSync(join(SITE, 'build.json'), JSON.stringify({
  name: 'KAO the Kangaroo (recompiled)', version: pkg.version, commit: git('rev-parse', '--short=12', 'HEAD'),
  dirty: git('status', '--porcelain', '--untracked-files=no') !== '', built: git('log', '-1', '--format=%cI', 'HEAD') || null,   // the commit's time: one commit, one site
  // PD204: pages from now on carry their own module folder (module); `game` is read only by pages of 2.1.3 and earlier
  // (at Play), and stays 2.1.3's module so that a 2.1.3 tab opened before an upload keeps its own. The upload keeps
  // game/ (docs/recomp.md), so that folder stays on the server.
  module: `game/${revision}/`,
  game: 'game/cb8949b2e6f0/',
}, null, 1));

let gz = 0;
for (const f of walk(SITE)) {
  if (f.includes('/kao-data/') || !/\.(html|js|css|json|wasm|bin)$/.test(f)) continue;
  const data = readFileSync(f), z = gzipSync(data, { level: 9 });
  if (z.length <= data.length * 0.9) { writeFileSync(f + '.gz', z); gz++; }
}
for (const f of ['nginx-kao.conf', 'nginx-kao-recomp-cache.conf', 'nginx-selfhost.conf']) copy(join(ROOT, 'docs', f), join(ROOT, 'dist', f));

const size = walk(SITE).reduce((n, f) => n + statSync(f).size, 0);
console.log(`== dist/site: module game/${revision}/, ${walk(SITE).length} files (${gz} .gz), ${(size / 1048576).toFixed(1)} MB`);
