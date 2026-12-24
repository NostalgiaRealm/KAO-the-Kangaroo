#!/usr/bin/env node
// The browser build on a server of its own (docs/hosting.md): the content of dist/site alone, copied out of the project,
// behind nginx with docs/nginx-selfhost.conf (its folder and port replaced, no TLS) on 127.0.0.1, below /kao/.
//   answers   redirect, isolation, types, cache rules, .gz and identity with the same content, exact ranges, 404 and 416
//             with one no-store
//   browser   a clean profile: chooser, New game, level 1 with sound, the map, the save after the page is opened again;
//             every request went to this server
//   plain     the same start on a server that knows no gzip and no ranges (whole files)
// Usage: node tools/recomp/check-selfhost.mjs [--json out]    NGINX_HEADERS_MORE: the module's .so when nginx does not
// load it itself
import { spawn, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { constants, cpSync, createReadStream, existsSync, mkdirSync, mkdtempSync, openSync, readFileSync, readSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { createServer, get as httpGet } from 'node:http';
import { homedir } from 'node:os';
import { extname, join } from 'node:path';
import { gunzipSync } from 'node:zlib';
import { ROOT, key, launchBrowser, newGame, pick, sleep, state, toMenu, until } from './browser-kit.mjs';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const must = (c, s) => { if (!c) throw new Error(typeof s === 'string' ? s : JSON.stringify(s)); };
mkdirSync(join(homedir(), '.cache'), { recursive: true });
const dir = mkdtempSync(join(homedir(), '.cache', 'kao-selfhost-')), site = join(dir, 'www'), port = 21000 + Math.floor(Math.random() * 9000);
cpSync(join(ROOT, 'dist/site'), site, { recursive: true, mode: constants.COPYFILE_FICLONE });
const pak = 'kao-data/game/kao.pak', packed = 'kao-data/pak/' + JSON.parse(readFileSync(join(site, 'kao-data/files.json'))).pack.file;
const module = JSON.parse(readFileSync(join(site, 'build.json'))).module, page = readFileSync(join(site, 'index.html'), 'utf8');
const script = /assets\/index-[\w-]+\.js/.exec(page)[0];

let conf = readFileSync(join(ROOT, 'docs/nginx-selfhost.conf'), 'utf8').replaceAll('/srv/kao/', site + '/')
  .replace('listen 443 ssl http2;', `listen 127.0.0.1:${port};`).replace(/^\s*ssl_certificate.*$/gm, '').replace('example.org;', 'localhost;');
writeFileSync(join(dir, 'site.conf'), conf);
for (const d of ['body', 'proxy', 'fcgi', 'uwsgi', 'scgi']) mkdirSync(join(dir, d));
const so = process.env.NGINX_HEADERS_MORE;
writeFileSync(join(dir, 'nginx.conf'), `${so ? `load_module ${so};\n` : ''}daemon off; pid ${dir}/pid; error_log ${dir}/error.log; worker_processes 2;
events {} http { access_log ${dir}/access.log; sendfile on; client_body_temp_path ${dir}/body; proxy_temp_path ${dir}/proxy; fastcgi_temp_path ${dir}/fcgi; uwsgi_temp_path ${dir}/uwsgi; scgi_temp_path ${dir}/scgi; include ${dir}/site.conf; }\n`);
const bin = process.env.NGINX || 'nginx';
const nginx = spawn(bin, ['-p', dir, '-e', join(dir, 'error.log'), '-c', join(dir, 'nginx.conf')], { stdio: ['ignore', 'ignore', 'inherit'] });
process.on('exit', () => { nginx.kill(); rmSync(dir, { recursive: true, force: true }); });
await sleep(800); must(nginx.exitCode === null, 'nginx did not start');

const base = `http://127.0.0.1:${port}/kao/`;
const ask = (path, headers = {}) => new Promise((ok, no) => httpGet(new URL(path, base), { headers }, (r) => { const b = []; r.on('data', (c) => b.push(c)); r.on('end', () => ok({ status: r.statusCode, h: r.headers, raw: r.rawHeaders.filter((_, i) => i % 2 === 0).map((s) => s.toLowerCase()), body: Buffer.concat(b) })); }).on('error', no));
const cut = (f, a, n) => { const b = Buffer.alloc(n), fd = openSync(join(site, f)); readSync(fd, b, 0, n, a); return b; };
const results = [];
async function run(name, f) { let r; try { r = { check: name, ok: true, ...(await f()) }; } catch (e) { r = { check: name, ok: false, error: String(e.message || e).split('\n')[0] }; process.exitCode = 1; } results.push(r); console.log(r.ok ? 'pass' : 'FAIL', name, JSON.stringify({ ...r, check: undefined, ok: undefined })); }

const answers = () => run('answers', async () => {
  must((await ask('/kao')).status === 301, 'no redirect');
  const types = { '': 'text/html', [script]: 'javascript', [module + 'kao.wasm']: 'application/wasm', 'kao-data/files.json': 'application/json', [module + 'kao.codemap.bin']: 'application/octet-stream' }, sizes = {};
  for (const [f, type] of Object.entries(types)) {
    const file = readFileSync(join(site, f || 'index.html')), plain = await ask(f, { 'Accept-Encoding': 'identity' }), z = await ask(f, { 'Accept-Encoding': 'gzip' });
    for (const r of [plain, z]) {
      must(r.status === 200 && r.h['content-type'].includes(type), [f, r.status, r.h['content-type']]);
      must(r.h['cross-origin-opener-policy'] === 'same-origin' && r.h['cross-origin-embedder-policy'] === 'require-corp' && r.h['cross-origin-resource-policy'] === 'same-origin', f + ': not isolated');
      must(r.h['cache-control'] === (/^(assets|game)/.test(f) ? 'public, max-age=31536000, immutable' : 'no-cache'), [f, r.h['cache-control']]);
    }
    must(!plain.h['content-encoding'] && plain.body.equals(file), f + ': identity differs');
    if (existsSync(join(site, (f || 'index.html') + '.gz'))) { must(z.h['content-encoding'] === 'gzip' && /accept-encoding/i.test(z.h.vary) && gunzipSync(z.body).equals(file), f + ': gzip differs'); sizes[f || 'index.html'] = [plain.body.length, z.body.length]; }
    else must(!z.h['content-encoding'], f + ': unexpected encoding');
  }
  for (const f of [pak, packed, module + 'kao.wasm']) {
    const size = statSync(join(site, f)).size;
    for (const enc of ['identity', 'gzip']) {
      const r = await ask(f, { Range: 'bytes=1000-66535', 'Accept-Encoding': enc });
      must(r.status === 206 && r.h['content-range'] === `bytes 1000-66535/${size}` && !r.h['content-encoding'] && r.body.equals(cut(f, 1000, 65536)), [f, enc, r.status, r.h['content-range']]);
      const end = await ask(f, { Range: 'bytes=-16', 'Accept-Encoding': enc }); must(end.status === 206 && end.body.equals(cut(f, size - 16, 16)), f + ': the end');
      const past = await ask(f, { Range: `bytes=${size}-`, 'Accept-Encoding': enc });
      must(past.status === 416 && past.h['content-range'] === `bytes */${size}`, [f, past.status, past.h['content-range']]); errorOf(past);
    }
  }
  for (const f of ['assets/none.js', 'kao-data/game/none.pak', '.git/config']) { const r = await ask(f, { 'Accept-Encoding': 'gzip' }); must(r.status === 404, f); errorOf(r); }
  function errorOf(r) { must(r.raw.filter((h) => h === 'cache-control').length === 1 && r.h['cache-control'] === 'no-store' && !r.h.expires && !r.h['content-encoding'], ['error headers', r.h]); }
  return { gzip: sizes };
});

const browser = await launchBrowser();
async function played(url, outside) {
  const c = await browser.newContext({ viewport: { width: 1280, height: 720 } }), p = await c.newPage(), errors = [];
  p.on('pageerror', (e) => errors.push(e.message)); p.on('request', (r) => { if (!r.url().startsWith(new URL(url).origin) && !/^(blob|data):/.test(r.url())) outside.push(r.url()); });
  await p.goto(url); must(await p.evaluate(() => crossOriginIsolated), 'not isolated');
  await toMenu(p, 'FR'); await newGame(p);
  await p.keyboard.down('ArrowUp'); let rms = 0; for (let k = 0; k < 8; k++) { await sleep(250); rms = Math.max(rms, await p.evaluate(() => window.__kao.sink.state().rms)); } await p.keyboard.up('ArrowUp');
  must(rms > 0.001, 'no sound');
  const frames = (await state(p)).frames; await sleep(1000); must((await state(p)).frames > frames + 10, 'it stands still');
  return { c, p, errors, rms: +rms.toFixed(3) };
}
const nginxPlay = () => run('browser', async () => {
  const outside = [], { c, p, errors, rms } = await played(base, outside);
  if (await p.evaluate(() => document.fullscreenElement && document.exitFullscreen().then(() => true))) await sleep(300);
  await key(p, 'Escape', 120, 900); await pick(p, 1); await until(p, (s) => s.map === 1 && s.menu === 0, 60000, 'the map'); await sleep(1500);
  await p.close(); const q = await c.newPage(); await q.goto(base); await q.waitForSelector('#start.art');
  must(await q.evaluate(() => document.activeElement.dataset.lang) === 'FR', 'the language was not kept');
  await toMenu(q, 'FR'); await sleep(500); must((await state(q)).row === 0, 'no Continue');
  await key(q, 'Enter', 120, 900); await until(q, (s) => s.map === 1 && s.menu === 0, 60000, 'the map after Continue');
  must(!errors.length && !outside.length, { errors, outside }); await c.close();
  const log = readFileSync(join(dir, 'access.log'), 'utf8').split('\n'), n = (re) => log.filter((l) => re.test(l)).length;
  must(n(/\.pakz? HTTP\S+ 206/) > 20 && !n(/ (4\d\d|5\d\d) \d+ "[^"]*" "Mozilla/), 'the archive did not come from here');
  return { rms, archiveRanges: n(/\.pakz? HTTP\S+ 206/) };
});
const plainPlay = () => run('plain', async () => {
  // the smallest static host that can run it: the isolation headers, no gzip, no ranges (every answer the whole file)
  const T = { '.html': 'text/html', '.js': 'text/javascript', '.css': 'text/css', '.wasm': 'application/wasm', '.json': 'application/json', '.webp': 'image/webp' };
  const s = createServer((req, res) => { const f = join(site, decodeURIComponent(req.url.split('?')[0]).replace(/^\/$/, '/index.html')); const ok = f.startsWith(site) && existsSync(f) && statSync(f).isFile(); res.writeHead(ok ? 200 : 404, { 'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp', 'Content-Type': T[extname(f)] || 'application/octet-stream', ...(ok ? { 'Content-Length': statSync(f).size } : {}) }); if (ok) createReadStream(f).pipe(res).on('error', () => {}); else res.end(); });
  await new Promise((r) => s.listen(0, '127.0.0.1', r));
  try { const outside = [], { c, errors, rms } = await played(`http://127.0.0.1:${s.address().port}/`, outside); must(!errors.length && !outside.length, { errors, outside }); await c.close(); return { rms }; } finally { s.close(); s.closeAllConnections(); }
});
await Promise.all([answers(), nginxPlay(), plainPlay()]);
await browser.close();
const out = arg('json');
if (out) writeFileSync(out, JSON.stringify({ nginx: spawnSync(bin, ['-v'], { encoding: 'utf8' }).stderr.trim(), build: JSON.parse(readFileSync(join(site, 'build.json'))), pageSha256: createHash('sha256').update(page).digest('hex'), results }, null, 1));
process.exit();
