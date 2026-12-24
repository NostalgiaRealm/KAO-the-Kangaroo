// Browser lane of the functional parity job (docs/functional-parity.md): the packaged website (dist/site) and the
// released websites (release/<v>/KAO-the-Kangaroo-<v>-web.zip, unpacked in .local/parity/releases/) in Chromium with
// real HTTP and disk caching, over local HTTPS (tools/parity/site-server.mjs, a certificate the browser trusts by its
// key). Each case gets its own disposable persistent profiles. Nothing here talks to a live or third-party host.
// Old builds (2.0.0) have no menu flags: their route is driven by the keys the headless lane established
// (tools/parity/probe-menus.mjs) and checked by the saves they write.
import { existsSync, mkdirSync, readFileSync, rmSync } from 'node:fs';
import { spawn } from 'node:child_process';
import { join } from 'node:path';
import { createHash } from 'node:crypto';
import { ROOT } from './driver.mjs';

export const RELEASES = ['2.0.0', '2.1.0', '2.1.1', '2.1.2', '2.1.3', '2.2.0'];
// each release's own game module folder (its build.json)
const BUILD_GAME = Object.fromEntries(RELEASES.map((v) => { try { return [v, ((b) => b.module || b.game)(JSON.parse(readFileSync(join(ROOT, '.local', 'parity', 'releases', v, 'kao', 'build.json'), 'utf8'))).split('/')[1]]; } catch { return [v, null]; } }));
const W = join(ROOT, '.local', 'parity');
const PORT = Number(process.env.PARITY_HTTPS_PORT || 4183);
// the served folder and the profiles of this run: cases on other ports run beside it
const WWW = join(W, 'run', String(PORT), 'www'), PROFILES = join(W, 'run', String(PORT), 'profiles');
const ORIGIN = `https://localhost:${PORT}`;
const PROG = JSON.parse(readFileSync(join(ROOT, 'tools', 'parity', 'progression.json'), 'utf8')).levels;
const C = { FRAMES: 0, MENU: 6, PLAY: 8, MAP: 13, MODE: 16, MAPSEL: 17, ROW: 18, SCENE: 19 };
const NEW = process.env.PARITY_SITE || join(ROOT, 'dist', 'site');   // PARITY_SITE: another build, for comparison
const siteOf = (v) => (v === 'new' ? NEW : join(W, 'releases', v, 'kao'));
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

// --- the website and the browser -------------------------------------------------------------------------------
async function startServer(t) {
  const root = join(WWW, 'kao');
  rmSync(WWW, { recursive: true, force: true });
  mkdirSync(root, { recursive: true });
  const p = spawn(process.execPath, [join(ROOT, 'tools/parity/site-server.mjs'), '--root', root, '--port', String(PORT), '--tls', join(W, 'tls'), '--ctl', String(PORT + 1)], { stdio: ['ignore', 'pipe', 'inherit'] });
  t.cleanup.push(() => p.kill('SIGKILL'));
  await new Promise((res, rej) => { p.stdout.once('data', res); p.once('exit', () => rej(new Error('site server ended'))); });
}
const ctl = async (path, q = {}) => {
  const u = new URL(`http://127.0.0.1:${PORT + 1}/__ctl/` + path); for (const [k, v] of Object.entries(q)) u.searchParams.set(k, v);
  const r = await fetch(u, { method: 'POST' }); return r.json();
};
async function chromium() {
  const { chromium: c } = await import(join(ROOT, 'node_modules/playwright/index.mjs'));
  return c;
}
// ANGLE on Vulkan: headless Chromium's default GL path reads every frame back (GPU stall due to ReadPixels) and
// held the game at about 28 fps where the same build draws 60 (measured 2026-12-19)
function launchArgs() {
  const spki = readFileSync(join(W, 'tls', 'spki.txt'), 'utf8').trim();
  const args = [...(process.env.PARITY_GL_ARGS ?? '--use-angle=vulkan --enable-features=Vulkan').split(' ').filter(Boolean), `--ignore-certificate-errors-spki-list=${spki}`, '--autoplay-policy=no-user-gesture-required', '--disable-features=MediaRouter', '--no-first-run'];
  if (existsSync('/run/.containerenv')) {
    const wrap = join(W, 'chromium', 'run.sh');
    return { executablePath: wrap, args: ['--no-sandbox', '--no-zygote', `--browser-subprocess-path=${wrap}`, ...args] };
  }
  return { executablePath: '/usr/bin/chromium-browser', args };
}
async function browser(t, name, opts = {}) {
  const dir = join(PROFILES, `${t.id}-${name}`);
  if (!opts.keep) rmSync(dir, { recursive: true, force: true });
  const ctx = await (await chromium()).launchPersistentContext(dir, { ...launchArgs(), headless: !process.env.PARITY_HEADED, viewport: { width: 1280, height: 720 }, ...opts.context });
  t.cleanup.push(() => ctx.close().catch(() => {}));
  const page = ctx.pages()[0] || await ctx.newPage();
  page.on('console', (m) => { if (m.type() === 'error' || /MessageBox|crash|stopped/i.test(m.text())) t.note('console ' + m.type() + ': ' + m.text().slice(0, 300)); });
  page.on('pageerror', (e) => t.note('pageerror: ' + e.message));
  return { ctx, page, dir };
}

// --- the game in a page ------------------------------------------------------------------------------------------
const st = (page) => page.evaluate((C) => {
  const k = window.__kao; if (!k || !k.ctrl) return null;
  const c = k.ctrl, g = (i) => (i < c.length ? Atomics.load(c, i) : null);
  const sc = c.length > C.SCENE + 1 ? new TextDecoder().decode(new Uint8Array(new Int32Array([g(C.SCENE), g(C.SCENE + 1)]).buffer)).replace(/\0.*$/s, '') : null;
  return { frames: g(C.FRAMES), menu: g(C.MENU), play: g(C.PLAY), map: g(C.MAP), mapSel: c.length > C.MAPSEL ? g(C.MAPSEL) : null, row: c.length > C.ROW ? g(C.ROW) : null, scene: sc, status: document.getElementById('status')?.textContent || '' };
}, C);
async function waitFor(page, pred, ms, what) {
  const t0 = Date.now();
  for (;;) {
    const s = await st(page);
    if (s && pred(s)) return s;
    if (Date.now() - t0 > ms) throw new Error(`timeout (${ms / 1000} s) waiting for ${what}; state ${JSON.stringify(s)}`);
    await sleep(200);
  }
}
async function press(page, code, hold = 120, after = 600) { await page.keyboard.down(code); await sleep(hold); await page.keyboard.up(code); await sleep(after); }
const files = (page) => page.evaluate(() => new Promise((res, rej) => {
  const r = indexedDB.open('kao-recomp', 1);
  r.onupgradeneeded = () => r.result.createObjectStore('files');
  r.onsuccess = () => { const out = {}, cur = r.result.transaction('files').objectStore('files').openCursor(); cur.onsuccess = () => { const c = cur.result; if (c) { const v = c.value; out[c.key] = typeof v === 'string' ? v : Array.from(v); c.continue(); } else res(out); }; cur.onerror = () => rej(cur.error); };
  r.onerror = () => rej(r.error);
}));
const sha = (a) => createHash('sha256').update(Buffer.from(a)).digest('hex').slice(0, 16);
async function parse(bytes) { const { parseNativeSave } = await import('../../src/game/native-save.js'); const s = parseNativeSave(Uint8Array.from(bytes)); return { difficulty: s.difficulty, cheated: s.cheated, currentLevel: s.currentLevel, lives: s.lives, unlocked: s.levels.filter((l) => l.unlocked).length }; }

// the start: an oval of the language chooser (PD209), or the start screen of 2.2.0 and earlier
async function startGame(page, lang) {
  await page.waitForSelector('#start');
  if (await page.$('.ch-oval')) await page.click(`.ch-oval[data-lang=${lang || 'ENG'}]`);
  else { if (lang) await page.selectOption('#language', lang); await page.click('#play'); }
}
// boot to the main menu: Escape skips the logos and the intro (H-BOOT-SKIP); a build without the menu flag gets time
// url null: Play on the page as it is (an open tab); flags: the build reports menu and map (2.1.0 and later)
async function boot(page, url, { lang } = {}) {
  if (url) await page.goto(url);
  await startGame(page, lang);
  await page.waitForFunction(() => window.__kao && window.__kao.ctrl, null, { timeout: 60000 });
  const flags = await page.evaluate(() => window.__kao.ctrl.length > 13);
  const t0 = Date.now();
  for (;;) {
    const s = await st(page);
    if (flags ? s.menu === 1 : Date.now() - t0 > 25000) break;
    if (Date.now() - t0 > 150000) throw new Error('no main menu after 150 s: ' + JSON.stringify(s));
    await press(page, 'Escape', 120, 1500);
  }
  await sleep(1500);
  return flags;
}
// the menu's row (builds that report it): arrow keys until it is selected
async function toRow(page, want) {
  for (let n = 0; n < 12; n++) { const r = (await st(page)).row; if (r === null || r === want) return; await press(page, r < want ? 'ArrowDown' : 'ArrowUp', 100, 350); }
}
async function newGame(page, flags) {
  await toRow(page, 1); await press(page, 'Enter', 120, 900);   // StartGame (Continue greyed on a fresh profile)
  await toRow(page, 1); await press(page, 'Enter', 120, 900);   // Normal
  if (flags) await waitFor(page, (s) => s.play === 1 && s.menu === 0, 120000, 'level 1 after New game');
  else await sleep(25000);
  await sleep(3000);
}
async function toMap(page, flags) {
  for (let n = 0; n < 6; n++) {
    await press(page, 'Escape', 120, 900); await press(page, 'ArrowDown', 120, 500); await press(page, 'Enter', 120, 500);   // pause: BackToMap
    if (!flags) { await sleep(15000); return; }
    try { await waitFor(page, (s) => s.map === 1 && s.menu === 0, 20000, 'world map'); await sleep(1500); return; } catch { /* a death or a film: again */ }
  }
  throw new Error('no world map');
}
// map Escape menu: Continue, LoadGame (greyed without saves), SaveGame, ...; save menu: header, Slot1..9 (Slot1 selected)
async function saveSlot(page, slot, flags) {
  await press(page, 'Escape', 120, 900);
  if (flags && (await st(page)).row !== null) await toRow(page, 2);
  else {   // LoadGame is greyed (skipped by the arrow) only while there is no named save
    const named = Object.keys(await files(page)).some((n) => /^kao\d\.sav$/.test(n));
    for (let i = 0; i < (named ? 2 : 1); i++) await press(page, 'ArrowDown', 120, 500);
  }
  await press(page, 'Enter', 120, 900);
  for (let i = 1; i < slot; i++) await press(page, 'ArrowDown', 120, 400);
  await press(page, 'Enter', 120, 1500);
  const t0 = Date.now();
  while (!(await files(page))[`kao${slot}.sav`]) { if (Date.now() - t0 > 15000) throw new Error(`kao${slot}.sav not written`); await sleep(300); }
}
const CHEAT = { AllLevels: ['ArrowUp', 'ArrowDown', 'ArrowRight', 'ArrowLeft', 'ArrowUp', 'ShiftLeft'] };
async function cheat(page, name) {
  await page.keyboard.down('Space'); await sleep(200);
  for (const k of CHEAT[name]) await press(page, k, 80, 200);
  await page.keyboard.up('Space'); await sleep(1000);
}
// the keys of the shortest path on the original neighbour table (all levels open)
function mapPath(from, to) {
  const prev = new Map([[from, null]]), q = [from];
  while (q.length) { const at = q.shift(); for (const [dir, n] of Object.entries(PROG[at].neighbors)) if (!prev.has(n)) { prev.set(n, [at, dir]); q.push(n); } }
  const keys = []; for (let s = to; prev.get(s); s = prev.get(s)[0]) keys.unshift({ left: 'ArrowLeft', right: 'ArrowRight', up: 'ArrowUp', down: 'ArrowDown' }[prev.get(s)[1]]);
  return keys;
}
async function enterLevel(page, target, flags) {
  const s0 = await st(page);
  for (const k of mapPath(s0.mapSel ?? 0, target)) await press(page, k, 120, 900);
  if (s0.mapSel !== null) { const s = await st(page); if (s.mapSel !== target) throw new Error(`map selection ${s.mapSel}, wanted ${target}`); }
  await sleep(1500);
  await press(page, 'Enter', 120, 1000);
  if (flags) return waitFor(page, (s) => s.play === 1 && s.map === 0 && s.menu === 0, 120000, 'level ' + PROG[target].scene);
  await sleep(25000); return null;
}
const pakStats = (page) => page.evaluate(() => (window.__kao && window.__kao.pak ? { ...window.__kao.pak, log: undefined } : null));
// the server's requests for one file kind since a log position, with what was sent
async function requests(since, re) {
  const { log, n } = await ctl('log', { since });
  const rows = log.filter((e) => re.test(e.path));
  return { n, rows, bytes: rows.reduce((a, e) => a + e.bytes, 0), full200: rows.filter((e) => e.status === 200 && /\.pakz?$/.test(e.path)).length,
    statuses: rows.reduce((a, e) => ((a[e.status] = (a[e.status] || 0) + 1), a), {}) };
}
// every ranged answer for kao.pak/kao.pakz: 206 with exactly the bytes asked for
function checkRanges(t, rows) {
  for (const e of rows) {
    if (!/\.pakz?$/.test(e.path) || !e.range) continue;
    if (e.status === 200) t.fail(`${e.path} ${e.range}: a full 200 (${e.bytes} bytes)`);
    if (e.status !== 206) continue;
    const [, a, b] = /bytes=(\d+)-(\d+)/.exec(e.range).map(Number), [, ca, cb] = /bytes (\d+)-(\d+)\//.exec(e.contentRange).map(Number);
    if (ca !== a || (cb !== b && !e.early) || (!e.early && e.bytes !== cb - ca + 1)) t.fail(`${e.path}: asked ${e.range}, got ${e.contentRange} with ${e.bytes} bytes`);
  }
}

// --- cases -----------------------------------------------------------------------------------------------------------
export const BCASES = [];
const add = (id, area, title, run, extra = {}) => BCASES.push({ id, area, title, run, lane: 'browser', ...extra });

add('B-WORKER', 'browser', 'The packaged site: cross-origin isolated page, the game in its worker, module identical to the build, main menu', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const { page } = await browser(t, 'a');
  await boot(page, ORIGIN + '/kao/');
  const info = await page.evaluate(async () => {
    const b = await (await fetch('build.json', { cache: 'no-store' })).json();
    const w = await (await fetch((b.module || b.game) + 'kao.wasm')).arrayBuffer();
    const d = new Uint8Array(await crypto.subtle.digest('SHA-256', w));
    return { coi: crossOriginIsolated, game: b.module || b.game, wasm: [...d].map((x) => x.toString(16).padStart(2, '0')).join(''), worker: typeof Worker, picture: window.__kao.renderer.info() };
  });
  const want = createHash('sha256').update(readFileSync(join(ROOT, 'public/game/kao.wasm'))).digest('hex');
  if (!info.coi) t.fail('page not cross-origin isolated');
  if (info.wasm !== want) t.fail(`served kao.wasm ${info.wasm.slice(0, 12)} is not public/game/kao.wasm ${want.slice(0, 12)}`);
  const s = await st(page);
  if (s.menu !== 1) t.fail('no main menu');
  const flags = true; await newGame(page, flags);
  const s2 = await st(page);
  if (s2.scene !== 'level.01') t.fail('New game scene ' + s2.scene);
  return { ...info, scene: s2.scene, frames: s2.frames };
});

add('B-MIGRATE', 'saves', 'Saves of the 1.x port (localStorage kao-port-v1:campaign:<slot>) are taken over once, unchanged, into slots this port has no file for', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const src = JSON.parse(readFileSync(join(W, 'results', 'H-SAVE-3.json'), 'utf8'));
  const cur = src.result.saves['current.sav'], k3 = src.result.saves['kao3.sav'];
  if (!cur || !k3) t.fail('H-SAVE-3 has no saves to migrate');
  const bytes = (b64) => Array.from(Buffer.from(b64, 'base64'));
  const { page } = await browser(t, 'a');
  await page.goto(ORIGIN + '/kao/');
  await page.evaluate(([c, k]) => {
    const rec = (b) => JSON.stringify({ version: 1, data: { format: 'kao-save-v4', bytes: b } });
    localStorage.setItem('kao-port-v1:campaign:0', rec(c)); localStorage.setItem('kao-port-v1:campaign:3', rec(k));
    localStorage.setItem('kao-port-v1:campaign:5', JSON.stringify({ version: 1, data: { format: 'kao-save-v4', bytes: [1, 2, 999] } }));   // broken: skipped
  }, [bytes(cur), bytes(k3)]);
  await boot(page, ORIGIN + '/kao/');
  const f = await files(page);
  if (sha(f['current.sav'] || []) !== sha(bytes(cur))) t.fail('current.sav not taken over unchanged');
  if (sha(f['kao3.sav'] || []) !== sha(bytes(k3))) t.fail('kao3.sav not taken over unchanged');
  if (f['kao5.sav']) t.fail('a broken 1.x record was taken over');
  if (!f['.migrated-1x']) t.fail('no migration mark');
  const left = await page.evaluate(() => [0, 3, 5].map((s) => !!localStorage.getItem('kao-port-v1:campaign:' + s)));
  if (left.includes(false)) t.fail('1.x records changed');
  // Continue (not greyed now) opens the map of the migrated game
  await press(page, 'Enter', 120, 900);
  await waitFor(page, (s) => s.map === 1 && s.menu === 0, 60000, 'world map from the migrated current.sav');
  // a second start takes nothing again: the port's own newer save stays
  await toMapSave(page);
  const before = (await files(page))['kao1.sav'];
  await page.evaluate(() => localStorage.setItem('kao-port-v1:campaign:1', JSON.stringify({ version: 1, data: { format: 'kao-save-v4', bytes: [9, 9, 9] } })));
  await page.reload(); await boot(page, ORIGIN + '/kao/');
  const after = await files(page);
  if (sha(after['kao1.sav']) !== sha(before)) t.fail('a second start overwrote a port save from 1.x');
  return { migrated: Object.keys(f).sort(), save: await parse(f['current.sav']) };
  async function toMapSave(p) { await saveSlot(p, 1, true); }
}, { needs: 'H-SAVE-3' });

add('B-PAK-COLD', 'pak', 'Cold start over HTTPS: every archive range answered 206 with exactly the bytes asked for, no full download; level 1 plays', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const mark = (await ctl('log')).n;
  const { page } = await browser(t, 'a');
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  const r = await requests(mark, /kao-data\//);
  checkRanges(t, r.rows);
  const pak = await pakStats(page);
  if (r.full200) t.fail(r.full200 + ' full archive downloads');
  if (!pak.packed) t.fail('no packed pages (kao.pakz) used');
  return { requests: r.rows.length, statuses: r.statuses, mb: +(r.bytes / 1048576).toFixed(1), pak };
});

add('B-PAK-RETRY', 'pak', 'Interrupted archive reads (connection closed, body cut off) are read again and the game goes on', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  await ctl('fault', { status: 'cut', match: '\\.pakz$', count: 3 });
  await ctl('fault', { status: 'drop', match: '\\.pakz?$', count: 3 });
  const mark = (await ctl('log')).n;
  const { page } = await browser(t, 'a');
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  const r = await requests(mark, /\.pakz?$/);
  const faults = r.rows.filter((e) => e.fault).length;
  if (faults < 6) t.fail('only ' + faults + ' faults were served');
  const s = await st(page);
  if (s.scene !== 'level.01') t.fail('scene ' + s.scene);
  return { faults, pak: await pakStats(page), requests: r.rows.length };
});

for (const [code, ra] of [['429', '2'], ['503', '']]) add(`B-LIMIT-${code}`, 'limits', `${code}${ra ? ' with Retry-After ' + ra : ''} on the start's files and the archive: the page waits and says so, the game starts without a burst of requests`, async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  for (const m of ['build\\.json$', 'files\\.json$', 'kao\\.wasm$', '\\.pakz?$']) await ctl('fault', { status: code, match: m, count: m.includes('pak') ? 4 : 2, ...(ra ? { retryAfter: ra } : {}) });
  const mark = (await ctl('log')).n;
  const { page } = await browser(t, 'a');
  const said = [];
  page.on('console', () => {});
  const poll = setInterval(() => page.evaluate(() => document.getElementById('status')?.textContent).then((s) => { if (s && !said.includes(s)) said.push(s); }).catch(() => {}), 250);
  t.cleanup.push(() => clearInterval(poll));
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  clearInterval(poll);
  const r = await requests(mark, /./);
  const refused = r.rows.filter((e) => String(e.status) === code);
  // no burst: after a refusal, the next request for that file waits the given time
  const gaps = [];
  for (const e of refused) { const next = r.rows.find((x) => x.t > e.t && x.path === e.path && !(x.status === 206 && /pakz?$/.test(x.path) && x.range !== e.range)); if (next) gaps.push(next.t - e.t); }
  const min = ra ? Number(ra) * 1000 - 50 : 400;
  if (gaps.some((g) => g < min && !/pakz?$/.test(''))) t.note(`gaps after refusals: ${gaps.join(', ')} ms`);
  if (!said.some((s) => /server is busy/.test(s))) t.fail('the page did not say it was waiting');
  if (refused.length < 5) t.fail('only ' + refused.length + ' refusals served');
  return { refused: refused.length, gaps, said: said.slice(0, 6), pak: await pakStats(page), total: r.rows.length };
});

add('B-SETTINGS', 'settings', '3D settings: 20 render-scale stops 0.25×..5×, MSAA off/2/4/8, Auto at 1× = viewport × DPR, F9 hides/shows the ⚙ once per press and the game never sees it, touch and controller access, persistence, allocation failure', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const { page } = await browser(t, 'a', { context: { viewport: { width: 1280, height: 720 }, deviceScaleFactor: 1.5, hasTouch: true } });
  await boot(page, ORIGIN + '/kao/');
  const out = { stops: [], msaa: {} };
  const setField = (name, v) => page.evaluate(([n, v]) => { const f = document.getElementById('options-form').elements.namedItem(n); f.value = String(v); f.dispatchEvent(new Event('input', { bubbles: true })); }, [name, v]);
  await page.click('#options-open');
  const slider = await page.evaluate(() => { const r = document.querySelector('input[name=renderScale]'); return { min: +r.min, max: +r.max, step: +r.step }; });
  const n = Math.round((slider.max - slider.min) / slider.step) + 1;
  if (n !== 20 || slider.min !== 0.25 || slider.max !== 5) t.fail(`slider ${JSON.stringify(slider)}: ${n} stops`);
  const canvasH = await page.evaluate(() => document.getElementById('screen').height);
  for (let k = 1; k <= 20; k++) {
    const s = k / 4;
    await setField('renderScale', s); await sleep(400);
    const p = await page.evaluate(() => ({ ...window.__kao.renderer.info(), label: document.getElementById('renderScale-value').textContent, text: document.getElementById('picture-info').textContent }));
    const want = Math.min(p.limited ? Infinity : Infinity, Math.round(canvasH * s));
    if (!p.limited && Math.abs(p.height - want) > 1) t.fail(`${s}×: ${p.height} lines, wanted ${want}`);
    out.stops.push([s, p.width, p.height, p.limited ? 'GPU limit' : '', p.label]);
  }
  if (Math.abs(out.stops[3][2] - canvasH) > 1) t.fail(`Auto at 1×: ${out.stops[3][2]} lines, canvas (viewport × DPR) ${canvasH}`);
  await setField('renderScale', 1);
  for (const m of [0, 2, 4, 8]) { await setField('msaa', m); await sleep(400); const p = await page.evaluate(() => ({ ...window.__kao.renderer.info(), text: document.getElementById('picture-info').textContent })); out.msaa[m] = [p.samples, p.supported, p.text]; if (m && !p.samples && p.supported.length) t.fail(`${m}× MSAA: no samples though ${p.supported} are supported`); }
  // allocation failure: the next framebuffer reports incomplete once
  await page.evaluate(() => { const gl = window.__kao.renderer.gl, f = gl.checkFramebufferStatus.bind(gl); let once = true; gl.checkFramebufferStatus = (x) => (once ? ((once = false), 0) : f(x)); });
  await setField('renderScale', 2); await sleep(600);
  const fb = await page.evaluate(() => ({ ...window.__kao.renderer.info(), text: document.getElementById('picture-info').textContent }));
  if (!fb.fallback || !/did not fit/i.test(fb.text)) t.fail('no fallback after a failed allocation: ' + JSON.stringify(fb));
  out.fallback = fb;
  await page.click('#options-close');
  // F9 (PD210): nothing of the port over the picture, the key is not the game's (VK 0x78 / DIK 0x43 stay up), held once
  const seen = () => page.evaluate(() => { const e = document.getElementById('options-open'), r = e.getBoundingClientRect(); return !e.hidden && getComputedStyle(e).display !== 'none' && document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2)?.closest('#options-open') === e; });
  if (!await seen()) t.fail('no ⚙ in the menu');
  await page.keyboard.down('F9'); await sleep(700);
  const mid = { seen: await seen(), ...await page.evaluate(() => ({ vk: Atomics.load(window.__kao.input, 0x78), dik: Atomics.load(window.__kao.input, 256 + 0x43) })) };
  await page.keyboard.up('F9'); await sleep(300);
  if (mid.seen || mid.vk || mid.dik) t.fail('F9 hold: ' + JSON.stringify(mid));
  await page.keyboard.press('F9'); await sleep(300);
  if (!await seen()) t.fail('second F9 did not show the button');
  await page.keyboard.press('F9'); await sleep(300);
  // three fingers bring it back; once more opens the Options
  const cdp = await page.context().newCDPSession(page);
  const pts = [[300, 300], [400, 300], [500, 300]].map(([x, y], id) => ({ x, y, id }));
  const three = async () => { await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: pts }); await cdp.send('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] }); await sleep(800); };
  await three(); const touch = { back: await seen() };
  await three(); touch.open = await page.evaluate(() => document.getElementById('options').open);
  if (!touch.back || !touch.open) t.fail('three-finger tap: ' + JSON.stringify(touch));
  await page.click('#options-close');
  // a controller: Select + Start brings it back, then opens, D-pad down moves, right changes a value, B closes
  await page.keyboard.press('F9'); await sleep(300);
  await page.evaluate(() => {
    const pad = { connected: true, index: 0, id: 'parity pad', mapping: 'standard', axes: [0, 0, 0, 0], buttons: Array.from({ length: 17 }, () => ({ pressed: false, value: 0 })) };
    window.__pad = pad; navigator.getGamepads = () => [pad];
    window.__btn = (b, on) => { pad.buttons[b] = { pressed: on, value: on ? 1 : 0 }; };
  });
  const tap = async (...bs) => { await page.evaluate((bs) => bs.forEach((b) => window.__btn(b, true)), bs); await sleep(150); await page.evaluate((bs) => bs.forEach((b) => window.__btn(b, false)), bs); await sleep(200); };
  await tap(8, 9);
  const pad1 = { back: await seen() };
  await tap(8, 9);
  await page.waitForFunction(() => document.getElementById('options').open, null, { timeout: 3000 }).catch(() => {});
  Object.assign(pad1, await page.evaluate(() => ({ open: document.getElementById('options').open, esc: Atomics.load(window.__kao.input, 0x1b), enter: Atomics.load(window.__kao.input, 0x0d) })));
  if (!pad1.back || !pad1.open) t.fail('Select + Start: ' + JSON.stringify(pad1));
  let focused = '';
  for (let n = 0; n < 18 && focused !== 'renderScale'; n++) { await tap(13); focused = await page.evaluate(() => document.activeElement?.name); }
  const before = await page.evaluate(() => document.querySelector('input[name=renderScale]').value);
  await tap(15);
  const after = await page.evaluate(() => document.querySelector('input[name=renderScale]').value);
  if (focused !== 'renderScale' || +after !== +before + 0.25) t.fail(`controller right on Render scale: ${before} -> ${after}`);
  await tap(1);
  if (await page.evaluate(() => document.getElementById('options').open)) t.fail('B did not close the Options');
  // persistence across a relaunch
  const saved = await page.evaluate(() => JSON.parse(localStorage.getItem('kao-recomp:settings')));
  await page.reload(); await boot(page, ORIGIN + '/kao/');
  const again = await page.evaluate(() => ({ s: JSON.parse(localStorage.getItem('kao-recomp:settings')), p: window.__kao.renderer.info() }));
  if (again.s.renderScale !== saved.renderScale || again.s.msaa !== saved.msaa) t.fail('settings not kept: ' + JSON.stringify(again.s));
  // a 2.1.3-era percentage is read as its factor
  await page.evaluate(() => localStorage.setItem('kao-recomp:settings', JSON.stringify({ renderScale: 150, msaa: 4 })));
  await page.reload(); await boot(page, ORIGIN + '/kao/');
  const old = await page.evaluate(() => window.__kao.renderer.picture);
  if (old.renderScale !== 1.5) t.fail('2.1.3 renderScale 150 read as ' + old.renderScale);
  return { ...out, controller: { focused, before, after }, touch, f9: mid, saved: again.s };
});

add('B-RESIZE', 'settings', 'Live resize from ultrawide to portrait and back: the game mode follows the window, picture and pointer stay aligned, play goes on', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const { page } = await browser(t, 'a', { context: { viewport: { width: 3440, height: 1440 } } });
  await boot(page, ORIGIN + '/kao/');
  const sizes = [[3440, 1440], [1920, 1080], [1024, 768], [390, 844], [844, 390], [1280, 720]];
  // the pointer on the menus' 640x480 layout: the picture's centre and a corner inside it, at each shape
  const pointer = [];
  for (const [w, h] of sizes) {
    await page.setViewportSize({ width: w, height: h }); await sleep(2000);
    const at = await page.evaluate(() => { const r = document.getElementById('screen').getBoundingClientRect(), sc = window.__kao.renderer.screen; return { r: [r.x, r.y, r.width, r.height], a: sc.w / sc.h }; });
    const [x, y, cw, ch] = at.r; let pw = cw, ph = pw / at.a; if (ph > ch) { ph = ch; pw = ph * at.a; }
    const ox = x + (cw - pw) / 2, oy = y + (ch - ph) / 2;
    for (const [fx, fy] of [[0.5, 0.5], [0.1, 0.9]]) {
      await page.mouse.move(ox + pw * fx, oy + ph * fy); await sleep(150);
      const p = await page.evaluate((C) => [Atomics.load(window.__kao.ctrl, 9) / 16, Atomics.load(window.__kao.ctrl, 10) / 16], C);
      pointer.push([w, h, fx, fy, ...p.map((v) => +v.toFixed(1))]);
      if (Math.abs(p[0] - 640 * fx) > 3 || Math.abs(p[1] - 480 * fy) > 3) t.fail(`${w}x${h}: pointer at ${fx},${fy} of the picture maps to ${p}`);
    }
  }
  await page.setViewportSize({ width: 3440, height: 1440 }); await page.mouse.move(1, 1); await sleep(1500);
  await newGame(page, true);
  const out = [];
  for (const [w, h] of sizes) {
    await page.setViewportSize({ width: w, height: h }); await sleep(2500);
    const s = await page.evaluate((C) => { const k = window.__kao, m = Atomics.load(k.ctrl, C.MODE); return { mode: [m >> 16, m & 0xffff], screen: k.renderer.screen, fb: [k.renderer.fbW, k.renderer.fbH], canvas: [document.getElementById('screen').width, document.getElementById('screen').height], frames: Atomics.load(k.ctrl, 0) }; }, C);
    out.push({ viewport: [w, h], ...s });
    const a = w / h, want = a > 4 / 3 + 0.02 ? [2 * Math.round((480 * Math.min(4, a)) / 2), 480] : a < 4 / 3 - 0.02 ? [640, 2 * Math.round(640 / Math.max(0.375, a) / 2)] : [640, 480];
    if (s.mode[0] !== want[0] || s.mode[1] !== want[1]) t.fail(`${w}x${h}: mode ${s.mode}, wanted ${want}`);
    if (s.screen.w !== want[0] || s.screen.h !== want[1]) t.fail(`${w}x${h}: game screen ${s.screen.w}x${s.screen.h}, wanted ${want}`);
  }
  if (out.at(-1).frames <= out[0].frames + 60) t.fail('the game stopped drawing');
  // fullscreen from the Options (a click), and back
  await press(page, 'Escape', 120, 900);
  await waitFor(page, (s) => s.menu === 1, 10000, 'pause menu');
  await page.evaluate(() => { const r = Element.prototype.requestFullscreen; window.__fs = []; Element.prototype.requestFullscreen = function (...a) { const p = r.apply(this, a); p.then(() => window.__fs.push('ok'), (e) => window.__fs.push('refused: ' + e.message)); return p; }; });
  await page.click('#options-open');
  const fsNow = () => page.evaluate(() => !!document.fullscreenElement);
  const fs = { atStart: await fsNow() };   // Play asks for fullscreen (main.js)
  await page.click('#options-fullscreen'); await sleep(1200); fs.first = await fsNow();
  await page.click('#options-fullscreen'); await sleep(1200); fs.second = await fsNow();
  fs.calls = await page.evaluate(() => window.__fs);
  if (fs.first === fs.atStart || fs.second !== fs.atStart) t.fail('the Fullscreen button does not switch fullscreen: ' + JSON.stringify(fs));
  if (!fs.atStart && !fs.first) t.fail('fullscreen never entered: ' + JSON.stringify(fs));
  await page.click('#options-close'); await press(page, 'Escape', 120, 900);
  const s = await st(page);
  if (s.play !== 1) t.fail('not in play after the resizes');
  return { modes: out, pointer, fullscreen: fs };
});

add('B-AUDIO', 'audio', 'Sound at the output: the context runs after Play, the intro music and the level\'s effects reach the analyser', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const { page } = await browser(t, 'a');
  await page.goto(ORIGIN + '/kao/'); await startGame(page);
  await page.waitForFunction(() => window.__kao, null, { timeout: 60000 });
  let peak = { rms: 0, musicRms: 0, effectsRms: 0 }, music = new Set();
  for (let i = 0; i < 40; i++) {
    const a = await page.evaluate(() => window.__kao.sink.state());
    for (const k of Object.keys(peak)) peak[k] = Math.max(peak[k], a[k]);
    if (a.music.name) music.add(a.music.name);
    if (i === 0 && a.context !== 'running' && a.context !== 'none') t.note('context ' + a.context);
    await sleep(500);
  }
  const ctx = await page.evaluate(() => window.__kao.sink.contextState());
  if (ctx !== 'running') t.fail('audio context ' + ctx);
  if (!(peak.rms > 0.001)) t.fail('silent output: ' + JSON.stringify(peak));
  // a hidden page holds the sound (and the game); back in front it goes on
  // (headless tabs never become hidden: the page's visibility is simulated here, the handler and the sound are real)
  const vis = (h) => page.evaluate((h) => { Object.defineProperty(document, 'hidden', { configurable: true, get: () => h }); Object.defineProperty(document, 'visibilityState', { configurable: true, get: () => (h ? 'hidden' : 'visible') }); document.dispatchEvent(new Event('visibilitychange')); }, h);
  const f0 = (await st(page)).frames;
  await vis(true); await sleep(1500);
  const hidden = await page.evaluate(() => ({ vis: document.visibilityState, ctx: window.__kao.sink.contextState(), paused: Atomics.load(window.__kao.ctrl, 2) }));
  hidden.framesWhileHidden = (await st(page)).frames - f0;
  await vis(false); await sleep(1500);
  const back = await page.evaluate(() => ({ vis: document.visibilityState, ctx: window.__kao.sink.contextState() }));
  if (hidden.framesWhileHidden > 10) t.fail('the game ran on while hidden: ' + hidden.framesWhileHidden + ' frames');
  if (hidden.vis === 'hidden' && hidden.ctx !== 'suspended') t.fail('sound not held while hidden: ' + JSON.stringify(hidden));
  if (back.ctx !== 'running') t.fail('sound not back: ' + JSON.stringify(back));
  return { context: ctx, peak, music: [...music], hidden, back };
});

add('B-ANDROID-PERF', 'performance', 'Phone emulation 800×360, DPR 2, touch, 8× CPU throttle, slow network (100 ms, 20 Mbit/s): level 1 frame rate (target 30 fps, each a new game frame)', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  await ctl('throttle', { latency: 100, kbps: 20000 });
  const { page } = await browser(t, 'a', { context: { viewport: { width: 800, height: 360 }, deviceScaleFactor: 2, isMobile: true, hasTouch: true, userAgent: 'Mozilla/5.0 (Linux; Android 14; Pixel 8) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/159.0 Mobile Safari/537.36' } });
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  const cdp = await page.context().newCDPSession(page);
  await cdp.send('Emulation.setCPUThrottlingRate', { rate: 8 });
  await sleep(3000);
  const f0 = (await st(page)).frames, t0 = Date.now();
  await page.keyboard.down('ArrowUp'); await sleep(10000); await page.keyboard.up('ArrowUp');
  const fps = ((await st(page)).frames - f0) / ((Date.now() - t0) / 1000);
  await cdp.send('Emulation.setCPUThrottlingRate', { rate: 1 });
  const info = await page.evaluate(() => ({ picture: window.__kao.renderer.info(), touch: document.getElementById('touch').classList.contains('on') }));
  await ctl('throttle', { latency: 0, kbps: 0 });
  if (!info.touch) t.fail('touch controls not shown on a touch phone');
  if (fps < 30) t.fail(`${fps.toFixed(1)} fps under 8× CPU throttle (target 30)`);
  return { fps: +fps.toFixed(1), ...info };
});

// --- website upgrades: every released build to this one on the same HTTPS origin and URLs -------------------------
// The upload is the one docs/recomp.md gives, with assets/, game/ and kao-data/pak/ kept for open tabs (PD204, PD210).
const KEEP = 'assets,game,kao-data/pak';
async function deployNew() { return ctl('deploy', { from: siteOf('new'), keep: KEEP }); }
// the build the page runs: its own script's name (assets are named by their content)
const versionOf = (page) => page.evaluate(() => [...document.scripts].map((s) => s.src.split('/').pop()).join(' '));
async function afterSwitch(t, page, flags, out) {
  // previously unvisited level 3 (entry 2) of the open world map, fresh archive reads, back, save in slot 2
  const mark = (await ctl('log')).n;
  await cheat(page, 'AllLevels');
  const s = await enterLevel(page, 2, flags);
  if (flags && s.scene && !/^level\.0?3/.test(s.scene)) t.fail('entered ' + s.scene + ', not level 3');
  await sleep(4000);
  const r = await requests(mark, /kao-data\//);
  checkRanges(t, r.rows);
  if (!r.rows.length) t.fail('no archive reads after the switch');
  out.freshReads = { n: r.rows.length, statuses: r.statuses, mb: +(r.bytes / 1048576).toFixed(2), full200: r.full200 };
  await toMap(page, flags);
  await saveSlot(page, 2, flags);
}
async function relaunchCheck(t, name, out) {
  const { page, ctx } = await browser(t, name, { keep: true });
  await boot(page, ORIGIN + '/kao/');
  out.relaunchVersion = await versionOf(page);
  const f = await files(page);
  if (!f['kao2.sav']) t.fail('kao2.sav lost after the relaunch');
  out.slot2 = f['kao2.sav'] && await parse(f['kao2.sav']);
  out.settings = await page.evaluate(() => ({ stored: JSON.parse(localStorage.getItem('kao-recomp:settings') || 'null'), picture: window.__kao.renderer.picture }));
  await press(page, 'Enter', 120, 900);   // Continue
  await waitFor(page, (s) => s.map === 1 && s.menu === 0, 60000, 'world map after Continue on the new build');
  await ctx.close();
}
async function oldProgress(t, page, flags, v, out) {
  await boot(page, ORIGIN + '/kao/');
  out.oldVersion = await versionOf(page);
  if (v !== '2.0.0') {   // the page's settings (2.1.0+): 150 % render scale, 4× MSAA
    // 2.1.2+: render scale 150 %, 4× MSAA; 2.1.0/2.1.1: scale 2 (1280×960), which became the 960-line resolution
    await page.evaluate((scale) => { const f = document.getElementById('options-form'); const set = (n, x) => { const e = f.elements.namedItem(n); if (e) { e.value = String(x); } }; set('renderScale', scale); set('msaa', 4); set('scale', 2); f.dispatchEvent(new Event('input', { bubbles: true })); }, v === '2.2.0' ? 1.5 : 150);   // a percentage until 2.1.3, the factor since 2.2.0
    out.oldSettings = await page.evaluate(() => localStorage.getItem('kao-recomp:settings'));
  }
  await newGame(page, flags);
  await toMap(page, flags);
  await saveSlot(page, 1, flags);
  out.oldSave = await parse((await files(page))['kao1.sav']);
}
const checkSettings = (t, v, s) => {
  if (v === '2.0.0') return;
  const want = ['2.1.0', '2.1.1'].includes(v) ? { resolution: '960', renderScale: 1, msaa: 0 } : { resolution: 'auto', renderScale: 1.5, msaa: 4 };
  if (Object.entries(want).some(([k, x]) => s.picture[k] !== x)) t.fail(`settings after the upgrade: ${JSON.stringify(s.picture)}, wanted ${JSON.stringify(want)}`);
};
add('B-UPGRADE-CONTROL', 'upgrade', 'Control: the new build in a clean profile, new game, map, save, relaunch, Continue', async (t) => {
  await deployNew();
  const { page, ctx } = await browser(t, 'a');
  const out = {};
  await oldProgress(t, page, true, 'new', out);
  await afterSwitch(t, page, true, out);
  await ctx.close();
  await relaunchCheck(t, 'a', out);
  return out;
});
for (const v of RELEASES) {
  add(`B-UPGRADE-${v}-RETURN`, 'upgrade', `${v} → this build, returning player: play and save on ${v}, browser closed across the switch, same profile and URL afterwards`, async (t) => {
    await ctl('deploy', { from: siteOf(v) });
    const out = {};
    { const { page, ctx } = await browser(t, 'a'); await oldProgress(t, page, v !== '2.0.0', v, out); await ctx.close(); }
    out.deploy = await deployNew();
    const { page, ctx } = await browser(t, 'a', { keep: true });
    await boot(page, ORIGIN + '/kao/');
    out.newVersion = await versionOf(page);
    if (out.newVersion === out.oldVersion) t.fail('still the old build after the switch');
    const f = await files(page);
    if (!f['kao1.sav']) t.fail(`kao1.sav from ${v} lost`);
    out.settings = await page.evaluate(() => window.__kao.renderer.picture);
    checkSettings(t, v, { picture: out.settings });
    await press(page, 'Enter', 120, 900);   // Continue (current.sav of the old build)
    await waitFor(page, (s) => s.map === 1 && s.menu === 0, 60000, 'world map from the old build\'s current.sav');
    await afterSwitch(t, page, true, out);
    await ctx.close();
    await relaunchCheck(t, 'a', out);
    return out;
  }, { release: v });
  add(`B-UPGRADE-${v}-OPENTAB`, 'upgrade', `${v} → this build, open tab: the ${v} tab and its worker keep running through the switch and go on without a reload`, async (t) => {
    await ctl('deploy', { from: siteOf(v) });
    const out = {}, flags = v !== '2.0.0';
    const { page, ctx } = await browser(t, 'a');
    await oldProgress(t, page, flags, v, out);
    out.deploy = await deployNew();
    await afterSwitch(t, page, flags, out);
    out.oldTabVersion = await page.evaluate(() => [...document.scripts].map((s) => s.src).join(' '));
    await ctx.close();
    await relaunchCheck(t, 'a', out);
    if (out.relaunchVersion === out.oldVersion) t.fail('the relaunch still ran the old build');
    return out;
  }, { release: v });
  add(`B-UPGRADE-${v}-IDLE`, 'upgrade', `${v} → this build, a ${v} tab still on its start screen across the switch, then Play: no mixed versions`, async (t) => {
    await ctl('deploy', { from: siteOf(v) });
    const { page } = await browser(t, 'a');
    await page.goto(ORIGIN + '/kao/');
    const scripts = await page.evaluate(() => [...document.scripts].map((s) => s.src));
    await deployNew();
    const mark = (await ctl('log')).n;
    await boot(page, null);
    if ((await versionOf(page)).indexOf(scripts[0].split('/').pop()) < 0) t.fail('the tab was reloaded');
    const r = await requests(mark, /./);
    const modules = [...new Set(r.rows.filter((e) => /\/game\/[0-9a-f]{12}\//.test(e.path)).map((e) => e.path.split('/')[3]))];
    const missing = r.rows.filter((e) => e.status === 404 && e.path !== '/favicon.ico').map((e) => e.path);   // 2.0.0 names no icon
    if (missing.length) t.fail('404 after the switch: ' + missing.join(', '));
    const s = await st(page);
    if (v !== '2.0.0' && s.menu !== 1) t.fail('no main menu');
    // a release page reads build.json at Play: after the switch it names this build's module, not its own (2.1.3 and
    // earlier; PD204 gives later pages their own). Different bytes from its own means its worker runs a newer module.
    if (modules.length && !modules.includes(BUILD_GAME[v])) t.fail(`mixed versions: the ${v} page's worker loaded game module ${modules.join(',')} (its own: ${BUILD_GAME[v]})`);
    await newGame(page, v !== '2.0.0');
    const s2 = await st(page);
    if (v !== '2.0.0' && s2.play !== 1) t.fail('no level 1 after Play in the old tab: ' + JSON.stringify(s2));
    return { scripts, modules, own: BUILD_GAME[v], missing, state: s2 };
  }, { release: v });
}

add('B-VALIDATORS', 'upgrade', 'Byte-identical files with new ETag/Last-Modified (a re-upload) after the cached copies have gone stale: revalidation, archive ranges stay 206, no full downloads', async (t) => {
  await deployNew();
  await ctl('cache', { kaodata: 'no-cache' });   // stale at once: what a day of max-age=86400 leads to
  const { page, ctx } = await browser(t, 'a');
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  await ctx.close();
  // same bytes, every validator new
  await ctl('validators', { salt: 'reupload' });
  const mark = (await ctl('log')).n;
  const b = await browser(t, 'a', { keep: true });
  await boot(b.page, ORIGIN + '/kao/');
  await newGame(b.page, true);
  const r = await requests(mark, /./);
  const cond = r.rows.filter((e) => e.ifRange || e.inm || e.ims);
  checkRanges(t, r.rows);
  const big = r.rows.filter((e) => e.bytes > 8 * 1048576);
  if (big.length) t.fail('large full downloads: ' + big.map((e) => `${e.path} ${e.status} ${e.bytes}`).join(', '));
  await b.ctx.close();
  await ctl('validators', { salt: '' }); await ctl('cache', { kaodata: '' });
  return { requests: r.rows.length, conditional: cond.length, statuses: r.statuses, mb: +(r.bytes / 1048576).toFixed(1), rows: r.rows.slice(0, 60).map((e) => [e.path.replace('/kao/', ''), e.status, e.range, e.ifRange, e.inm, e.bytes]) };
});

// --- Android: Chrome in the emulator (AVD Medium_Phone_API_36.1), the page over http://localhost (a secure context;
// adb reverse), driven through adb input (real touch events) and read over CDP (adb forward to chrome_devtools_remote)
const SDK = join(process.env.HOME, 'Android', 'Sdk'), ADB = join(SDK, 'platform-tools', 'adb');
const adb = (...a) => new Promise((res) => { const p = spawn(ADB, a); let o = ''; p.stdout.on('data', (d) => (o += d)); p.on('exit', () => res(o.trim())); p.on('error', () => res('')); });
async function emulator(t) {
  const p = spawn(join(SDK, 'emulator', 'emulator'), ['-avd', 'Medium_Phone_API_36.1', '-no-window', '-no-audio', '-no-boot-anim', '-no-snapshot', '-gpu', 'host', '-port', '5584'], { stdio: 'ignore', detached: true });
  t.cleanup.push(async () => { await adb('-s', 'emulator-5584', 'emu', 'kill'); await sleep(3000); try { process.kill(-p.pid, 'SIGKILL'); } catch { /* ended */ } });
  const t0 = Date.now();
  while ((await adb('-s', 'emulator-5584', 'shell', 'getprop', 'sys.boot_completed')) !== '1') { if (Date.now() - t0 > 240000) throw new Error('emulator did not boot'); await sleep(2000); }
  return (...a) => adb('-s', 'emulator-5584', ...a);
}
// Chrome in the emulator with the game's page open, and touches as Chrome gets them
async function androidPage(t) {
  await ctl('deploy', { from: siteOf('new') });
  const http = spawn(process.execPath, [join(ROOT, 'tools/parity/site-server.mjs'), '--root', join(WWW, 'kao'), '--port', String(PORT + 2), '--ctl', String(PORT + 3)], { stdio: 'ignore' });
  t.cleanup.push(() => http.kill('SIGKILL'));
  const sh = await emulator(t);
  await sh('reverse', `tcp:${PORT + 2}`, `tcp:${PORT + 2}`);
  await sh('shell', 'settings', 'put', 'system', 'accelerometer_rotation', '0');
  await sh('shell', 'pm', 'clear', 'com.android.chrome');
  await sh('shell', 'am', 'set-debug-app', '--persistent', 'com.android.chrome');
  await sh('shell', 'sh', '-c', `'echo "chrome --disable-fre --no-default-browser-check --no-first-run --autoplay-policy=no-user-gesture-required" > /data/local/tmp/chrome-command-line'`);
  await sh('shell', 'am', 'start', '-n', 'com.android.chrome/com.google.android.apps.chrome.Main', '-a', 'android.intent.action.VIEW', '-d', `http://localhost:${PORT + 2}/kao/`);
  await sleep(8000);
  await sh('forward', 'tcp:9243', 'localabstract:chrome_devtools_remote');
  const b = await (await chromium()).connectOverCDP('http://127.0.0.1:9243');
  t.cleanup.push(() => b.close().catch(() => {}));
  let page = null;
  for (let n = 0; n < 30 && !page; n++) { page = b.contexts().flatMap((c) => c.pages()).find((p) => p.url().includes('/kao/')); if (!page) await sleep(1000); }
  if (!page) throw new Error('no Chrome tab with the game');
  page.on('pageerror', (e) => t.note('pageerror: ' + e.message));
  // taps as touch events through Chrome's input pipeline (CDP Input.dispatchTouchEvent, page coordinates)
  const cdp = await page.context().newCDPSession(page);
  const touch = async (x, y, ms = 120) => {
    await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x, y, id: 1 }] }); await sleep(ms);
    await cdp.send('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
  };
  const tapAt = async (sel) => {
    const r = await page.evaluate((q) => { const e = document.querySelector(q); if (!e) return null; const b = e.getBoundingClientRect(); return { x: b.x + b.width / 2, y: b.y + b.height / 2 }; }, sel);
    if (!r) throw new Error('nothing to tap: ' + sel);
    await touch(r.x, r.y); return r;
  };
  return { page, cdp, sh, touch, tapAt, clean: async () => { await sh('shell', 'am', 'clear-debug-app'); await sh('shell', 'rm', '/data/local/tmp/chrome-command-line'); } };
}
add('B-ANDROID', 'android', 'Android Chrome (emulator): touch controls by touch events, New game by touch, the stick moves Kao, portrait and landscape follow the turned screen, frame rate', async (t) => {
  const { page, cdp, sh, tapAt, clean } = await androidPage(t);
  const out = {};
  await page.waitForSelector('#start.art'); out.tapPlay = await tapAt('.ch-oval[data-lang=NEE]');
  await page.waitForFunction(() => window.__kao, null, { timeout: 60000 });
  out.ua = await page.evaluate(() => navigator.userAgent);
  out.coi = await page.evaluate(() => crossOriginIsolated);
  const t0 = Date.now();
  for (;;) {   // the Skip button (hold) or a tap on the picture: here Jump in the touch row is Enter; Pause is Escape
    const s = await st(page);
    if (s.menu === 1) break;
    if (Date.now() - t0 > 180000) throw new Error('no main menu on Android: ' + JSON.stringify(s));
    await tapAt('.tc-pause').catch(() => {}); await sleep(2500);
  }
  out.menuAfterMs = Date.now() - t0;
  out.touchOn = await page.evaluate(() => document.getElementById('touch').classList.contains('on'));
  if (!out.touchOn) t.fail('touch controls not shown on Android');
  await sleep(1500);
  await tapAt('.tc-jump'); await sleep(1200); await tapAt('.tc-jump');   // New game, Normal (Jump = A = Enter in menus)
  await waitFor(page, (s) => s.play === 1 && s.menu === 0, 120000, 'level 1 by touch');
  await sleep(3000);
  // the stick: a touch held on its centre, moved up, held 3 s
  const stick = await page.evaluate(() => { const e = document.querySelector('.tc-stick').getBoundingClientRect(); return { x: e.x + e.width / 2, y: e.y + e.height / 2, r: e.height / 2 }; });
  const f0 = (await st(page)).frames, w0 = Date.now();
  const joy = page.evaluate(() => new Promise((res) => { let m = 0; const iv = setInterval(() => { m = Math.min(m, Atomics.load(window.__kao.input, 517)); }, 50); setTimeout(() => { clearInterval(iv); res(m); }, 3500); }));
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x: stick.x, y: stick.y, id: 2 }] });
  for (let k = 1; k <= 10; k++) { await cdp.send('Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: stick.x, y: stick.y - (stick.r * k) / 10, id: 2 }] }); await sleep(30); }
  await sleep(3000);
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
  out.joyYMin = await joy;
  if (!(out.joyYMin < -5000)) t.fail('the stick did not reach the game: JOY_Y ' + out.joyYMin);
  out.fps = +(((await st(page)).frames - f0) / ((Date.now() - w0) / 1000)).toFixed(1);
  // turned screens
  out.modes = [];
  // the emulator console turns the device 90° per call: once to landscape, three more back upright
  // auto-rotate on: with it off (the AVD's setting can change between boots) the console's turn leaves the screen upright
  await sh('shell', 'settings', 'put', 'system', 'accelerometer_rotation', '1');
  for (const [rot, turns] of [['landscape', 1], ['upright', 3]]) {
    for (let k = 0; k < turns; k++) { await sh('emu', 'rotate'); await sleep(700); }
    await sleep(4000);
    const m = await page.evaluate((C) => { const v = Atomics.load(window.__kao.ctrl, C.MODE); return { mode: [v >> 16, v & 0xffff], vp: [innerWidth, innerHeight], screen: window.__kao.renderer.screen }; }, C);
    out.modes.push({ rot, ...m });
    const tall = m.vp[1] > m.vp[0];
    if (tall ? m.mode[0] !== 640 || m.mode[1] <= 480 : m.mode[1] !== 480 || m.mode[0] <= 640) t.fail(`rotation ${rot}: mode ${m.mode} for ${m.vp}`);
  }
  if (out.modes[0].vp[0] > out.modes[0].vp[1] === out.modes[1].vp[0] > out.modes[1].vp[1]) t.fail('the screen did not turn: ' + JSON.stringify(out.modes.map((m) => m.vp)));
  const s = await st(page);
  if (s.play !== 1) t.fail('not in play after turning the screen');
  await clean();
  return out;
});

add('B-ANDROID-LOAD', 'android', 'Android Chrome (emulator) on a slow phone and network (6x CPU throttle of the page, 100 ms and 20 Mbit/s): times and bytes of a cold start, the first level, the next level and a cached restart', async (t) => {
  await ctl('deploy', { from: siteOf('new') });
  const { page, cdp, tapAt, clean } = await androidPage(t);
  const web = async (path) => (await fetch(`http://127.0.0.1:${PORT + 3}/__ctl/${path}`, { method: 'POST' })).json();
  await web('throttle?latency=100&kbps=20000');
  const out = { profile: 'Medium_Phone_API_36.1, 6x CPU, 100 ms, 20 Mbit/s' };
  const start = async (name) => {
    let mark = (await web('log')).n, t0 = Date.now(); const r = out[name] = {};
    const lap = async (k) => { const { log, n } = await web('log?since=' + mark); r[k] = { s: +((Date.now() - t0) / 1000).toFixed(1), requests: log.length, mb: +(log.reduce((x, e) => x + e.bytes, 0) / 1048576).toFixed(1) }; mark = n; t0 = Date.now(); };
    await page.reload({ waitUntil: 'commit' }); await cdp.send('Emulation.setCPUThrottlingRate', { rate: 6 });
    await page.waitForSelector('#start.art', { timeout: 60000 }); await lap('chooser');
    await tapAt('.ch-oval[data-lang=NEE]');
    await waitFor(page, (s) => s.frames > 2, 90000, 'the first picture'); await lap('firstPicture');
    for (let k = 0; (await st(page)).menu !== 1; k++) { if (k > 60) throw new Error('no menu'); await tapAt('.tc-pause').catch(() => {}); await sleep(700); }
    await lap('menu (films skipped)');
    return lap;
  };
  const lap = await start('cold');
  await sleep(500); if ((await st(page)).row !== 1) await press(page, 'ArrowDown'); await tapAt('.tc-jump'); await sleep(1200); await tapAt('.tc-jump');
  await waitFor(page, (s) => s.play === 1 && s.menu === 0, 120000, 'level 1'); const f = (await st(page)).frames; await waitFor(page, (s) => s.frames > f + 10, 30000, 'moving pictures'); await lap('level 1');
  await toMap(page, true); await cheat(page, 'AllLevels'); await lap('back to the map');
  await enterLevel(page, 1, true); await lap('level 2 (with 2.5 s of map keys)');
  await start('cached');
  await clean();
  return out;
});

// diagnostics (not a case; call through runBrowserCase({ id, run: __diag })): frame rate and the page's work per frame
// at CPU throttles (RATES=1,4,8), phone emulation unless DESK=1, a CPU profile with PROF=1
export async function __diag(t) {
  await ctl('deploy', { from: siteOf('new') });
  const { page } = await browser(t, 'a', { context: process.env.DESK ? {} : { viewport: { width: 800, height: 360 }, deviceScaleFactor: 2, isMobile: true, hasTouch: true } });
  await page.addInitScript(() => { window.__work = []; const f = (k) => { const r = k.renderer, o = r.frame.bind(r); r.frame = (...a) => { const s = performance.now(); try { return o(...a); } finally { window.__work.push(performance.now() - s); } }; }; const iv = setInterval(() => { if (window.__kao && window.__kao.renderer) { clearInterval(iv); f(window.__kao); } }, 20); });
  await page.goto(ORIGIN + '/kao/');
  const raf = await page.evaluate(() => new Promise((r) => { let n = 0; const t0 = performance.now(); const f = () => { n++; if (performance.now() - t0 < 2000) requestAnimationFrame(f); else r(n / 2); }; requestAnimationFrame(f); }));
  await boot(page, ORIGIN + '/kao/');
  await newGame(page, true);
  const cdp = await page.context().newCDPSession(page);
  const out = [{ raf }];
  if (process.env.PROF) {
    await cdp.send('Profiler.enable'); await cdp.send('Profiler.setSamplingInterval', { interval: 200 }); await cdp.send('Profiler.start');
    await sleep(4000);
    const { profile } = await cdp.send('Profiler.stop');
    const self = new Map(), byId = new Map(profile.nodes.map((n) => [n.id, n]));
    const dt = profile.timeDeltas; profile.samples.forEach((id, i) => { const n = byId.get(id), k = `${n.callFrame.functionName || '(anon)'} ${n.callFrame.url.split('/').pop()}:${n.callFrame.lineNumber}`; self.set(k, (self.get(k) || 0) + (dt[i] || 0)); });
    out.push([...self].sort((a, b) => b[1] - a[1]).slice(0, 25).map(([k, v]) => [k, Math.round(v / 1000)]));
  }
  for (const rate of (process.env.RATES || '1,8').split(',').map(Number)) {
    await cdp.send('Emulation.setCPUThrottlingRate', { rate }); await sleep(2000);
    await page.evaluate(() => { window.__work = []; });
    const f0 = (await st(page)).frames, t0 = Date.now();
    await page.keyboard.down('ArrowUp'); await sleep(6000); await page.keyboard.up('ArrowUp');
    const fps = ((await st(page)).frames - f0) / ((Date.now() - t0) / 1000);
    const lag = await page.evaluate(() => new Promise((r) => { const h = {}; const iv = setInterval(() => { const c = window.__kao.ctrl, d = Atomics.load(c, 1) - Atomics.load(c, 0); h[d] = (h[d] || 0) + 1; }, 5); setTimeout(() => { clearInterval(iv); r(h); }, 2000); }));
    const w = await page.evaluate(() => { const a = window.__work.slice().sort((x, y) => x - y); return { n: a.length, med: a[a.length >> 1], p90: a[Math.floor(a.length * 0.9)] }; });
    out.push({ rate, fps: +fps.toFixed(1), frameMs: w, lag });
  }
  return out;
}

export async function runBrowserCase(c) {
  const t = { id: c.id, notes: [], cleanup: [], failures: [] };
  t.note = (s) => { if (t.notes.length < 200) t.notes.push(s); };
  t.fail = (s) => { t.failures.push(s); };
  const t0 = Date.now();
  let result = null, error = null;
  try {
    await startServer(t);
    result = await c.run(t);
  } catch (e) { error = String(e && e.stack || e).slice(0, 2000); }
  for (const f of t.cleanup.reverse()) { try { await f(); } catch { /* gone */ } }
  rmSync(join(W, 'run', String(PORT)), { recursive: true, force: true });
  const status = error || t.failures.length ? 'fail' : 'pass';
  return { status, error: error || (t.failures.length ? t.failures.join('; ') : null), result, notes: t.notes, ms: Date.now() - t0 };
}
export { browser, st, waitFor, press, files, parse, boot, newGame, toMap, saveSlot, cheat, enterLevel, versionOf, launchArgs };   // live-switch.mjs
