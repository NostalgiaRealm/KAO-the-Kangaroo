#!/usr/bin/env node
// The music on a simulated mobile line (the shared rule sound-while-loading.md): a fresh profile plays the logos, the
// intro, level 1, the map and a second level. Counts on the page, so also for an older build (--dir), how long the music's
// stream was playing in the game while nothing of it was left to hear, and how long a picture stood still.
// Lines: wire (no limit, the control), 4g (70 ms, 12 Mbit/s), 3g (200 ms, 3 Mbit/s); -quick skips the films.
// Usage: quiet-audio node tools/recomp/check-slow.mjs [--lines wire,4g,3g,3g-quick] [--engine chromium] [--dir dist/site] [--json out]
import { createServer, request } from 'node:http';
import { readFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { Readable, Transform } from 'node:stream';
import { ROOT, key, launchBrowser, newGame, pick, serveSite, sleep, state, toMenu, until } from './browser-kit.mjs';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const LINES = { wire: {}, '4g': { delay: 70, rate: 12e6 / 8 }, '3g': { delay: 200, rate: 3e6 / 8 } };
const LEVELS = JSON.parse(readFileSync(join(ROOT, 'tools/parity/progression.json'), 'utf8')).levels;

/** The site behind one line that all answers share. Its game thread notes when it stops a sound and sends a piece of the
 *  music (at): the messages leave with the next picture, so a stop just before a load arrives after it. */
const noteTimes = (js) => { const out = js.replace(/(t:([`'"])(?:stop|stream)\2)(?=,id)/g, '$1,sent:performance.timeOrigin+performance.now()'); if (out.split('sent:performance').length !== 3) throw new Error('the game thread\'s sound messages were not found'); return out; };
async function slowSite({ delay = 0, rate = 0 }, dir) {
  const inner = await serveSite({ dir }), to = new URL(inner.url), log = [];
  let free = 0;
  const paced = () => new Transform({ transform(chunk, _, done) { free = Math.max(free, performance.now()) + chunk.length * 1000 / rate; setTimeout(() => done(null, chunk), free - performance.now()); } });
  const server = createServer((req, res) => setTimeout(() => {
    log.push({ path: req.url, range: req.headers.range });
    if (/\/assets\/worker-[^/]*\.js/.test(req.url)) {
      fetch(new URL(req.url, inner.url), { headers: { 'Accept-Encoding': 'identity' } }).then(async (r) => { const b = Buffer.from(noteTimes(await r.text())), h = Object.fromEntries(r.headers); delete h['content-encoding']; res.writeHead(r.status, { ...h, 'content-length': b.length }); (rate ? Readable.from([b]).pipe(paced()) : Readable.from([b])).pipe(res); }).catch((e) => { console.error(e.message); res.destroy(); });
      return;
    }
    req.pipe(request({ port: to.port, path: req.url, method: req.method, headers: req.headers }, (r) => { res.writeHead(r.statusCode, r.headers); (rate ? r.pipe(paced()) : r).pipe(res); }).on('error', () => res.destroy()));
  }, delay));
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  return { url: `http://127.0.0.1:${server.address().port}${to.pathname}`, log, stop: () => { server.close(); server.closeAllConnections(); inner.stop(); } };
}

/** In the page, before its scripts: the stream's pieces as they are scheduled (start with a time; effects start at 0). */
const listen = () => {
  const h = window.__heard = { lost: 0, holes: 0, seconds: 0, still: 0, list: [] }, live = new Set(), recent = [];
  // around a hole: the last batches [arrived, first piece sent, last piece sent, left in the queue before it] in ms, and busy spells of the page
  const note = (...x) => { recent.push(x.map(Math.round)); if (recent.length > 6) recent.shift(); }, busy = window.__busy = [];
  try { new PerformanceObserver((l) => { for (const e of l.getEntries()) { busy.push([Math.round(e.startTime), Math.round(e.duration)]); if (busy.length > 200) busy.shift(); } }).observe({ entryTypes: ['longtask'] }); } catch { /* Chromium only */ }
  let end = 0, resting = true, ctx = null, frameAt = 0;
  const where = () => { const c = window.__kao.ctrl; return (c[6] ? 'menu ' : c[13] ? 'map ' : c[8] ? 'level ' : 'film/loading ') + new TextDecoder().decode(new Uint8Array(new Int32Array([c[19], c[20]]).buffer)).replace(/\0.*$/s, ''); };
  const hole = (s) => { if (s > 0.002) { h.lost += s * 1000; h.holes++; h.list.push([Math.round(performance.now() / 100) / 10, Math.round(s * 1000), where(), recent.slice()]); } };
  const start = AudioBufferSourceNode.prototype.start;
  AudioBufferSourceNode.prototype.start = function (when = 0, off = 0, ...more) {
    if (when > 0) {
      ctx = this.context;
      if (!resting && when > end) hole(when - end);
      resting = false;
      const stop = when + this.buffer.duration - off;
      h.seconds += Math.max(0, stop - Math.max(end, when)); end = Math.max(end, stop);
    }
    return start.call(this, when, off, ...more);
  };
  let kao;
  Object.defineProperty(window, '__kao', { configurable: true, get: () => kao, set(v) {
    kao = v;
    const { handle, mute } = v.sink;
    v.sink.handle = (list) => {
      const pieces = list.filter((m) => m.t === 'stream');
      if (pieces.length && ctx) note(performance.now(), pieces[0].sent - performance.timeOrigin, pieces.at(-1).sent - performance.timeOrigin, (end - ctx.currentTime) * 1000);
      for (const m of list) {
        if (m.t === 'stream') live.add(m.id);
        else if ((m.t === 'stop' || m.t === 'free') && live.delete(m.id) && !live.size) { if (!resting && ctx) hole(ctx.currentTime - (performance.timeOrigin + performance.now() - m.sent) / 1000 - end); resting = true; }
      }
      handle(list);
      if (!live.size) resting = true;   // the last piece and the stop after it came in one batch
    };
    v.sink.mute = (on) => { resting = true; mute(on); };
  } });
  const watch = () => { const n = kao && kao.ctrl[0], t = performance.now(); if (n && n === watch.n) h.still = Math.max(h.still, t - frameAt); else { watch.n = n; frameAt = t; } setTimeout(watch, 20); };
  watch();
};

const browser = await launchBrowser(arg('engine', 'chromium'));
async function play(name) {
  const [line, quick] = name.split('-'), srv = await slowSite(LINES[line], arg('dir')), errors = [], marks = [], t0 = Date.now();
  const c = await browser.newContext({ viewport: { width: 960, height: 540 }, locale: 'nl-NL' }), page = await c.newPage();
  page.on('pageerror', (e) => errors.push(e.message));
  page.on('console', (m) => { if (/crash|MessageBox/.test(m.text())) errors.push(m.text()); });
  await page.addInitScript(listen);
  const mark = async (what) => { const h = await page.evaluate(() => { const r = { lost: Math.round(window.__heard.lost), holes: window.__heard.holes, still: Math.round(window.__heard.still) }; window.__heard.still = 0; return r; }); marks.push({ what, at: Math.round((Date.now() - t0) / 1000), ...h }); };
  const walk = async (ms) => { for (const t = Date.now(); Date.now() - t < ms;) for (const k of ['ArrowUp', 'ArrowLeft', 'ArrowDown', 'ArrowRight']) await key(page, k, 700, 300); };
  try {
    await page.goto(srv.url + '?dev');
    if (quick) await toMenu(page, 'NEE');
    else {
      await page.waitForSelector('#start', { timeout: 120000 }); await page.click('.ch-oval[data-lang=NEE]');
      await until(page, (s) => s.frames > 5, 180000, 'first picture'); await mark('first picture');
      await until(page, (s) => s.menu, 300000, 'the menu after the films');
    }
    await mark('menu'); if (!quick) await sleep(8000);
    await newGame(page); await mark('level 1 begins'); await walk(quick ? 5000 : 45000); await mark('level 1 played');
    if (await page.evaluate(() => document.fullscreenElement && document.exitFullscreen().then(() => true))) await sleep(300);   // else the browser takes Escape
    await key(page, 'Escape', 120, 900); await pick(page, 1);
    await until(page, (s) => s.map === 1 && s.menu === 0, 120000, 'the map'); await sleep(quick ? 1200 : 6000); await mark('map');
    await page.keyboard.down('Space'); await sleep(150);
    for (const k of ['ArrowUp', 'ArrowDown', 'ArrowRight', 'ArrowLeft', 'ArrowUp', 'ShiftLeft']) await key(page, k, 90, 120);   // the original's AllLevels code
    await page.keyboard.up('Space'); await sleep(300);
    const from = (await state(page)).mapSel, dir = Object.keys(LEVELS[from].neighbors)[0], to = LEVELS[from].neighbors[dir];
    await key(page, { left: 'ArrowLeft', right: 'ArrowRight', up: 'ArrowUp', down: 'ArrowDown' }[dir], 80, 500);
    await key(page, 'Enter', 120, 100);
    await until(page, (s) => s.play === 1 && s.map === 0 && s.scene === LEVELS[to].scene.slice(0, 8), 180000, 'the next level'); await mark('next level begins');
    await walk(quick ? 5000 : 25000); await mark('next level played');
  } catch (e) { errors.push(e.message); }
  const h = await page.evaluate(() => window.__heard).catch(() => null), sync = srv.log.filter((e) => /\/game\/kao\.pak/.test(e.path)).length;
  const pak = await page.evaluate(() => ({ ...window.__kao.pak, log: undefined })).catch(() => null);
  const busy = await page.evaluate(() => window.__busy).catch(() => []);
  await c.close().catch(() => {}); srv.stop();
  return { name, pass: !errors.length && !!h && h.lost < 200 && h.holes < 3 && h.seconds > 30, busy, lost: h && Math.round(h.lost), holes: h && h.holes, music: h && Math.round(h.seconds), requests: srv.log.length, kaoPak: sync, errors, marks, list: h && h.list.slice(0, 60), pak };
}
const results = await Promise.all(arg('lines', 'wire,4g,3g,3g-quick').split(',').map(play));
await browser.close();
for (const r of results) {
  console.log(`${r.pass ? 'PASS' : 'FAIL'} ${r.name}: ${r.lost} ms of music lost in ${r.holes} holes, ${r.music} s heard, ${r.requests} requests (${r.kaoPak} of kao.pak)${r.errors.length ? ' | ' + r.errors.join(' | ') : ''}`);
  for (const m of r.marks) console.log(`   ${m.at} s ${m.what}: ${m.lost} ms in ${m.holes} holes so far, longest still picture ${m.still} ms`);
  for (const [at, ms, where, around] of r.list || []) console.log(`   hole ${at} s, ${ms} ms, ${where}: ${JSON.stringify(around)} busy ${JSON.stringify(r.busy.filter(([t]) => t > at * 1000 - 1500 && t < at * 1000 + 300))}`);
  console.log('   ' + JSON.stringify(r.pak));
}
if (arg('json')) writeFileSync(arg('json'), JSON.stringify(results, null, 1));
process.exit(results.every((r) => r.pass) ? 0 : 1);
