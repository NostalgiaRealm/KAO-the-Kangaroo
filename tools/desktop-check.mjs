#!/usr/bin/env node
// The desktop app, played: the same route on every platform.
//   play    a fresh profile: the chooser is the first screen, Nederlands by the arrows and Enter, the films skipped, New
//           game, level 1 (Kao walks, sound at the output, frames a second), back to the map (the game saves), the
//           game's own Exit closes the app
//   verify  started again: Nederlands has the focus, Continue in the menu, the save is there; Exit
//   shell   (own start only) isolation, types, ranges, refusals, F11, a second start, navigation, nothing from outside
//   node tools/desktop-check.mjs [--exe FILE] [--out DIR] [--headed]   a packaged app (default: this version's
//       linux-unpacked; --exe source: electron . on dist/site); on Linux under Xvfb unless --headed. All three modes.
//   node tools/desktop-check.mjs --cdp PORT --mode play|verify [--out DIR]   an app started by hand with
//       --remote-debugging-port=PORT (tools/wine/check-wine.sh)
import assert from 'node:assert/strict';
import { spawn, spawnSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { ROOT, key, newGame, pick, sleep, state, toMenu, until } from './recomp/browser-kit.mjs';

const args = process.argv.slice(2), opt = (k, d) => { const i = args.indexOf('--' + k); return i < 0 ? d : args[i + 1]; };
if (process.platform === 'linux' && !opt('cdp') && !args.includes('--headed') && !process.env.KAO_DISPLAY_READY) {
  const r = spawnSync('xvfb-run', ['-a', '-s', '-screen 0 1280x900x24', process.execPath, fileURLToPath(import.meta.url), ...args], { stdio: 'inherit', env: { ...process.env, KAO_DISPLAY_READY: '1' } });
  process.exit(r.status ?? 1);
}
const { _electron, chromium } = await import('playwright');
const version = JSON.parse(readFileSync(join(ROOT, 'package.json'), 'utf8')).version;
const out = resolve(ROOT, opt('out', 'dist/desktop-check'));
mkdirSync(out, { recursive: true });
const errors = [], outside = [], results = [];
const watch = (page) => {
  page.on('pageerror', (e) => errors.push(e.message));
  page.on('console', (m) => { if (m.type() === 'error' || /crash|MessageBox/.test(m.text())) errors.push(m.text()); });
  page.on('request', (r) => { if (!/^(kao:|blob:|data:)/.test(r.url())) outside.push(r.url()); });
};
const focused = (page) => page.evaluate(() => document.activeElement?.dataset.lang);
const saves = (page) => page.evaluate(() => new Promise((ok) => { const r = indexedDB.open('kao-recomp'); r.onsuccess = () => { const q = r.result.transaction('files').objectStore('files').getAllKeys(); q.onsuccess = () => { ok(q.result); r.result.close(); }; }; r.onerror = () => ok([]); }));
const rms = (page) => page.evaluate(() => window.__kao.sink.state());
const shot = (page, name) => page.screenshot({ path: join(out, name + '.png') }).catch(() => {});

/** Exit in the game's main menu (the last row, then Yes): resolves when the page is gone. */
async function exitGame(page) {
  const gone = new Promise((ok) => { page.once('close', () => ok(true)); setTimeout(() => ok(false), 15000); });
  await pick(page, 5).catch(() => {});                     // Continue, New game, Load, Options, Credits, Exit
  await shot(page, 'exit');
  if (!page.isClosed()) await pick(page, 1).catch(() => {}); // No, Yes, as New game's question
  return gone;
}
// An x64 app on an Apple silicon Mac: Rosetta translates the game's module while it runs, seconds per frame at first.
// There, and only there, the check waits until the game draws more than 10 frames a second; the seconds are reported.
const ROSETTA = process.platform === 'darwin' && /x64/.test(EXE_ARCH()) && spawnSync('sysctl', ['-n', 'hw.optional.arm64']).stdout?.toString().trim() === '1';
function EXE_ARCH() { const i = process.argv.indexOf('--exe'); return i > 0 ? spawnSync('lipo', ['-archs', process.argv[i + 1]]).stdout?.toString().replace('x86_64', 'x64') || '' : process.arch; }
async function settle(page) {
  if (!ROSETTA) return undefined;
  const t0 = Date.now();
  for (let fps = 0; Date.now() - t0 < 300000;) {
    const a = await state(page), t = Date.now(); await sleep(3000);
    fps = ((await state(page)).frames - a.frames) / ((Date.now() - t) / 1000);
    if (fps > 10) break;
  }
  return Math.round((Date.now() - t0) / 1000);
}
async function play(page) {
  const r = {};
  await page.waitForSelector('#start.art', { timeout: 90000 });
  r.ovals = await page.locator('.ch-oval').count(); assert.equal(r.ovals, 7);
  await shot(page, 'chooser');
  for (let k = 0; k < 8 && await focused(page) !== 'NEE'; k++) await key(page, k < 4 ? 'ArrowDown' : 'ArrowRight', 60, 120);
  if (await focused(page) !== 'NEE') await page.focus('.ch-oval[data-lang=NEE]');
  await page.keyboard.press('Enter');
  await toMenu(page); await sleep(500); await shot(page, 'menu');
  const menu = await settle(page);
  await newGame(page);
  const level = await settle(page); if (ROSETTA) r.rosettaSeconds = { menu, level };
  const a = await state(page), t = Date.now();
  let loud = 0;
  await page.keyboard.down('ArrowUp');
  for (let k = 0; k < 10; k++) { await sleep(300); loud = Math.max(loud, (await rms(page)).rms || 0); }
  await page.keyboard.up('ArrowUp');
  const b = await state(page);
  r.fps = +((b.frames - a.frames) / ((Date.now() - t) / 1000)).toFixed(1); r.hz = b.hz / 10; r.rms = +loud.toFixed(4); r.audio = (await rms(page)).context;
  r.gl = await page.evaluate(() => { const g = document.createElement('canvas').getContext('webgl2'), d = g?.getExtension('WEBGL_debug_renderer_info'); return d ? g.getParameter(d.UNMASKED_RENDERER_WEBGL) : null; });
  await shot(page, 'level1');
  assert.ok(r.rms > 0.001, 'no sound: ' + JSON.stringify(await rms(page)));
  assert.ok(r.fps > 10, 'frames a second: ' + r.fps);
  await key(page, 'Escape', 120, 900); r.fullscreenKept = await page.evaluate(() => !!document.fullscreenElement); await shot(page, 'pause');
  await pick(page, 1);
  await until(page, (s) => s.map === 1 && s.menu === 0, 90000, 'the map'); await sleep(1500); await shot(page, 'map');
  r.saves = await saves(page); assert.ok(r.saves.includes('current.sav'), 'no save');
  return r;
}
async function verify(page) {
  const r = {};
  await page.waitForSelector('#start.art', { timeout: 90000 });
  r.focus = await focused(page); assert.equal(r.focus, 'NEE');
  r.saves = await saves(page); assert.ok(r.saves.includes('current.sav'), 'the save is gone');
  await page.keyboard.press('Enter');
  await toMenu(page); await sleep(500); await shot(page, 'menu-again');
  await settle(page);
  r.exit = await exitGame(page); assert.ok(r.exit, 'Exit did not close the app');
  return r;
}
/** What a failed step leaves in the log: errors, the page's state and the graphics it got. */
async function diagnose(page, name) {
  await shot(page, name + '-failed');
  const now = await Promise.race([sleep(8000).then(() => 'no answer'), page.evaluate(async () => {
    const g = document.createElement('canvas').getContext('webgl2'), d = g?.getExtension('WEBGL_debug_renderer_info');
    let n = 0; const t = performance.now(); await new Promise((ok) => { const f = () => { n++; if (performance.now() - t < 1000) requestAnimationFrame(f); else ok(); }; requestAnimationFrame(f); setTimeout(ok, 1500); });
    return { visible: document.visibilityState, focus: document.hasFocus(), active: document.activeElement?.outerHTML.slice(0, 120), start: document.getElementById('start')?.className, text: document.body.innerText.slice(0, 400), kao: !!window.__kao, raf: n, gl: g ? (d ? g.getParameter(d.UNMASKED_RENDERER_WEBGL) : 'webgl2') : 'no webgl2' };
  }).catch((e) => String(e.message))]);
  const at = async () => [(await state(page).catch(() => null))?.frames, Date.now()], a = await at(); await sleep(2000); const b = await at();
  console.log('diagnosis', name, JSON.stringify({ gameFps: a[0] === undefined ? null : Math.round(((b[0] - a[0]) * 1000) / (b[1] - a[1])), now, errors, outside }));
}
async function run(name, f, page = null) {
  let r;
  try { r = { check: name, ok: true, ...(await f()) }; } catch (e) { r = { check: name, ok: false, error: String(e.message || e).split('\n').slice(0, 3).join(' ') }; process.exitCode = 1; }
  results.push(r); console.log(r.ok ? 'pass' : 'FAIL', name, JSON.stringify({ ...r, check: undefined, ok: undefined }));
  if (!r.ok && page) await diagnose(page, name);
  return r.ok;
}

if (opt('cdp')) {
  const url = `http://127.0.0.1:${opt('cdp')}`, mode = opt('mode', 'play');
  let browser = null, page = null;
  for (let k = 0; k < 60 && !page; k++) {
    if (!browser || k % 10 === 9) { await browser?.close().catch(() => {}); browser = await chromium.connectOverCDP(url).catch(() => null); }
    page = browser?.contexts().flatMap((c) => c.pages()).find((p) => p.url().startsWith('kao://'));
    if (!page) await sleep(1000);
  }
  if (!page) { console.log('FAIL no kao:// page on port', opt('cdp')); process.exit(1); }
  watch(page);
  await run(mode, () => (mode === 'verify' ? verify(page) : play(page)), page);
  if (!page.isClosed()) await page.evaluate(() => window.close()).catch(() => {});
  await sleep(1500); await browser.close().catch(() => {});
} else {
  const exe = opt('exe', `release/${version}/linux-unpacked/kao-the-kangaroo`), source = exe === 'source', profile = mkdtempSync(join(tmpdir(), 'kao-desktop-'));
  const env = { ...process.env, KAO_USER_DATA: profile }; delete env.ELECTRON_RUN_AS_NODE;
  // silent on the speakers; the sound is measured in the page before that
  const flags = ['--mute-audio', ...(process.platform === 'linux' ? ['--no-sandbox', '--ozone-platform=x11', '--disable-dev-shm-usage'] : [])];
  const software = args.includes('--software') || (process.platform === 'linux' && !args.includes('--headed')) ? ['--use-angle=swiftshader', '--enable-unsafe-swiftshader'] : [];
  const start = async () => {
    const app = await _electron.launch({ ...(source ? { args: ['.', ...flags, ...software], cwd: ROOT } : { executablePath: resolve(ROOT, exe), args: [...flags, ...software] }), env, timeout: 300000 });   // Rosetta translates Electron at its first start: minutes
    const page = await app.firstWindow({ timeout: 60000 }); page.setDefaultTimeout(30000); watch(page);
    return { app, page, closed: new Promise((ok) => app.once('close', () => ok(true))) };
  };
  try {
    let { app, page, closed } = await start();
    const info = await app.evaluate(({ app: a }) => ({ packaged: a.isPackaged, version: a.getVersion(), electron: process.versions.electron, platform: process.platform, arch: process.arch }));
    console.log(JSON.stringify(info));
    await run('shell', async () => {
      assert.equal(info.packaged, !source); if (!source) assert.equal(info.version, version);
      await page.waitForSelector('#start.art');
      const r = await page.evaluate(async () => {
        const g = async (u, h) => { const x = await fetch(u, { headers: h || {} }).catch(() => null); if (!x) return null; const b = await x.arrayBuffer(); return { s: x.status, n: b.byteLength, type: x.headers.get('content-type'), range: x.headers.get('content-range'), coep: x.headers.get('cross-origin-embedder-policy') }; };
        const pak = 'kao-data/game/kao.pak', size = (await (await fetch('kao-data/files.json')).json()).game['kao.pak'];
        return { size, isolated: crossOriginIsolated, node: typeof process, range: await g(pak, { Range: 'bytes=100-299' }), tail: await g(pak, { Range: 'bytes=-10' }), past: await g(pak, { Range: `bytes=${size}-` }), none: await g('nothing.js'), dots: await g('/%2e%2e/%2e%2e/package.json') };
      });
      assert.ok(r.isolated && r.node === 'undefined');
      assert.deepEqual([r.range.s, r.range.n, r.range.range], [206, 200, `bytes 100-299/${r.size}`]); assert.deepEqual([r.tail.s, r.tail.n], [206, 10]);
      assert.deepEqual([r.past.s, r.past.range], [416, `bytes */${r.size}`]); assert.equal(r.none.s, 404); assert.equal(r.none.coep, 'require-corp'); assert.ok(r.dots.s >= 400);
      const full = () => app.evaluate(({ BrowserWindow }) => BrowserWindow.getAllWindows()[0].isFullScreen());
      const f11 = () => app.evaluate(({ BrowserWindow }) => { const w = BrowserWindow.getAllWindows()[0].webContents; w.sendInputEvent({ type: 'keyDown', keyCode: 'F11' }); w.sendInputEvent({ type: 'keyUp', keyCode: 'F11' }); });
      await f11(); await sleep(1200); const on = await full(); await f11(); await sleep(1200); assert.ok(on && !await full(), 'F11');
      const cmd = source ? join(ROOT, 'node_modules/electron/dist/electron') : resolve(ROOT, exe);
      const second = spawn(cmd, [...(source ? ['.'] : []), ...flags, ...software], { cwd: ROOT, env, stdio: 'ignore' });
      const code = await new Promise((ok) => { second.once('exit', ok); setTimeout(() => { second.kill(); ok('still running'); }, 15000); });
      assert.equal(code, 0, 'the second start: ' + code);
      errors.length = 0;                                   // the 404, 416 and refused navigation above are this check's own
      return { f11: true, secondStart: code };
    });
    if (!await run('play', () => play(page), page)) {   // the rest builds on it
      console.log('graphics', JSON.stringify(await app.evaluate(({ app: a }) => a.getGPUFeatureStatus()).catch(() => null)));
      app.process().kill('SIGKILL'); process.exit(1);
    }
    // last here: Playwright waits for a navigation that the app refuses
    await run('navigation', async () => {
      const n = errors.length;
      await page.evaluate(() => { location.href = 'https://example.com/'; }).catch(() => {}); await sleep(400);
      const urls = await app.evaluate(({ BrowserWindow }) => BrowserWindow.getAllWindows().map((w) => w.webContents.getURL()));
      errors.length = n; for (let k = outside.length; k--;) if (/example\.com/.test(outside[k])) outside.splice(k, 1);   // asked for here, refused by the app
      assert.deepEqual(urls, ['kao://game/']); return {};
    });
    await app.close(); await closed;
    ({ app, page, closed } = await start());
    await run('verify', () => verify(page), page);
    await run('closed', async () => { assert.ok(await Promise.race([closed, sleep(10000).then(() => false)]), 'the app still runs after Exit'); return {}; });
    await app.close().catch(() => {});
  } finally { rmSync(profile, { recursive: true, force: true }); }
}
await run('quiet', async () => { assert.deepEqual([errors, outside], [[], []]); return {}; });
writeFileSync(join(out, `report${opt('mode') ? '-' + opt('mode') : ''}.json`), JSON.stringify({ version, platform: process.platform, arch: process.arch, exe: opt('exe', null), cdp: opt('cdp', null), results, errors, outside }, null, 1));
process.exit();
