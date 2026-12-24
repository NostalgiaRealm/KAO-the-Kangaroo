#!/usr/bin/env node
// The game on a host with a request limit (PD210; the shared rule web-host-request-limits.md). A local server that
// refuses requests past LIMIT in WINDOW seconds; a fresh profile goes from the chooser to level 1 (the cold start), back
// to the map and into another level, and its save is kept. Cases, side by side:
//   count      no limit: how many requests a cold start and a level change make (docs/hosting.md)
//   429, 503   refused without Retry-After;  429-after: with Retry-After: 3;  429-date: with a date
//   blackout   every request refused from the start on until the page gives up, names the file and offers a new try
//   midgame    the same while a level loads: the game goes on after the new try
//   old-count  the previous release without a limit;  old   429 on the previous release (--old DIR, its folder), for comparison; not part of the verdict
// Usage: node tools/recomp/check-rate-limit.mjs [--cases a,b] [--old DIR] [--json out]      never against a live host
import { createHash } from 'node:crypto';
import { createServer, request } from 'node:http';
import { openSync, readFileSync, readSync, statSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { ROOT, fakePad, key, launchBrowser, newGame, pick, serveSite, sleep, state, toMenu, until } from './browser-kit.mjs';

const arg = (k, d) => { const i = process.argv.indexOf('--' + k); return i > 0 ? process.argv[i + 1] : d; };
const LIMIT = 12, WINDOW = 5000, PAGE = 65536;
const must = (c, s) => { if (!c) throw new Error(typeof s === 'string' ? s : JSON.stringify(s)); };
const LEVELS = JSON.parse(readFileSync(join(ROOT, 'tools/parity/progression.json'), 'utf8')).levels;
const pakFile = join(ROOT, 'original-game/installed/kao.pak'), pak = openSync(pakFile), pakSize = statSync(pakFile).size;
const pageHash = (p) => { const n = Math.min(PAGE, pakSize - p * PAGE), b = Buffer.alloc(n); readSync(pak, b, 0, n, p * PAGE); return createHash('sha256').update(b).digest('hex').slice(0, 16); };

async function limited({ limit = 0, status = 429, after = null, dir }) {
  const inner = await serveSite({ dir }), to = new URL(inner.url), times = [], log = [];
  const s = { limit, dark: false, log, counts: () => ({ requests: log.length, refused: log.filter((e) => e.refused).length, sync: log.filter((e) => /\/game\/kao\.pak$/.test(e.path)).length }) };
  const server = createServer((req, res) => {
    const now = Date.now();
    while (times.length && times[0] <= now - WINDOW) times.shift();
    const refused = s.dark || (s.limit && times.length >= s.limit);
    log.push({ t: now, path: req.url.split('?')[0], range: req.headers.range, refused });
    if (refused) { res.writeHead(status, { 'Content-Type': 'text/html', 'Cache-Control': 'no-store', 'Cross-Origin-Resource-Policy': 'same-origin', ...(after ? { 'Retry-After': after === 'date' ? new Date(now + 4000).toUTCString() : after } : {}) }); res.end('<h1>refused</h1>'); return; }
    times.push(now);
    req.pipe(request({ port: to.port, path: req.url, method: req.method, headers: req.headers }, (r) => { res.writeHead(r.statusCode, r.headers); r.pipe(res); }).on('error', () => res.destroy()));
  });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  s.url = `http://127.0.0.1:${server.address().port}${to.pathname}`;
  s.stop = () => { server.close(); server.closeAllConnections(); inner.stop(); };
  return s;
}

const browser = await launchBrowser();
async function play(srv, { old = false, onLevel = null, onStart = null } = {}) {
  const c = await browser.newContext({ viewport: { width: 960, height: 540 }, locale: 'nl-NL' }), page = await c.newPage(), errors = [];
  page.on('pageerror', (e) => errors.push(e.message));
  page.on('console', (m) => { if (/crash|MessageBox/.test(m.text())) errors.push(m.text()); });
  await fakePad(page);
  await page.addInitScript(() => localStorage.setItem('kao-recomp:logos-seen', '1'));
  const t0 = Date.now(), said = new Set();
  await page.goto(srv.url + '?dev');
  const listen = setInterval(() => page.evaluate(() => [document.getElementById('status')?.textContent, document.getElementById('retry')?.hidden === false && document.getElementById('retry-text').textContent]).then((l) => l.filter(Boolean).forEach((x) => said.add(x)), () => {}), 200);
  const out = {};
  try {
    if (old) { await page.selectOption('#language', 'NEE'); await page.click('#play'); await toMenu(page, null, { hold: 1500 }); }
    else { await page.waitForSelector('#start'); if (onStart) await onStart(page); await toMenu(page, 'NEE'); }
    await newGame(page);
    out.coldStart = { ...srv.counts(), seconds: Math.round((Date.now() - t0) / 1000) };
    if (await page.evaluate(() => document.fullscreenElement && document.exitFullscreen().then(() => true))) await sleep(300);
    const t1 = Date.now();
    await key(page, 'Escape', 120, 900); await pick(page, 1);
    await until(page, (s) => s.map === 1 && s.menu === 0, 90000, 'the map'); await sleep(1200);
    await page.keyboard.down('Space'); await sleep(150);
    for (const k of ['ArrowUp', 'ArrowDown', 'ArrowRight', 'ArrowLeft', 'ArrowUp', 'ShiftLeft']) await key(page, k, 90, 120);   // the original's AllLevels code
    await page.keyboard.up('Space'); await sleep(300);
    const from = (await state(page)).mapSel, dir = Object.keys(LEVELS[from].neighbors)[0], to = LEVELS[from].neighbors[dir];
    await key(page, { left: 'ArrowLeft', right: 'ArrowRight', up: 'ArrowUp', down: 'ArrowDown' }[dir], 80, onLevel ? 60 : 500);
    if (onLevel) await onLevel(page);
    await key(page, 'Enter', 120, 100);
    if (onLevel) await onLevel(page, true);
    await until(page, (s) => s.play === 1 && s.map === 0 && s.scene === LEVELS[to].scene.slice(0, 8), 120000, 'the next level');
    const a = (await state(page)).frames; await sleep(1500); must((await state(page)).frames > a + 20, 'the level stands still');
    out.levelChange = { ...Object.fromEntries(Object.entries(srv.counts()).map(([k, v]) => [k, v - out.coldStart[k]])), seconds: Math.round((Date.now() - t1) / 1000) };
    const saves = await page.evaluate(() => new Promise((ok) => { const r = indexedDB.open('kao-recomp'); r.onsuccess = () => { const q = r.result.transaction('files').objectStore('files').getAllKeys(); q.onsuccess = () => ok(q.result); }; }));
    must(saves.includes('current.sav'), 'no save: ' + saves);
    if (!old) {
      const pages = await page.evaluate(() => window.__kaoPages), wrong = pages.filter(([p, h]) => pageHash(p) !== h);
      must(pages.length > 50 && !wrong.length, `${wrong.length} of ${pages.length} pages differ from kao.pak`);
      out.pagesCompared = pages.length;
    }
    must(!errors.length, errors.join(' | '));
  } finally { clearInterval(listen); out.said = [...said].slice(0, 5); srv.last = out; await c.close().catch(() => {}); }
  return out;
}
const refusing = (o) => async () => {
  const srv = await limited(o);
  try {
    const r = await play(srv, o.play);
    if (o.limit) {
      must(srv.counts().refused > 0, 'nothing was refused');
      must(r.said.some((s) => /De server is druk/.test(s)), { said: r.said });
      // the gate: after a refusal nobody asks before the wait is over (requests under way together count as one)
      const l = srv.log; let early = 0;
      for (let i = 0; i < l.length; i++) if (l[i].refused) { const wait = o.after === '3' ? 2900 : o.after === 'date' ? 2900 : 950; early += l.slice(i + 1).filter((e) => e.t > l[i].t + 250 && e.t < l[i].t + wait).length; }
      must(!early, early + ' requests during a wait');
    }
    return r;
  } finally { srv.stop(); }
};
// the page gives up (1+2+4+8+16+30 s), says which file and why; "Try again" goes on
const giveUp = (page, srv) => async () => {
  const t = Date.now();
  await page.waitForSelector('#retry:not([hidden])', { timeout: 80000 });
  const text = await page.textContent('#retry-text'), n = srv.log.filter((e) => e.refused).length;
  must(/503/.test(text) && /\S+\.\S+/.test(text) && /voortgang/.test(text), text);
  await sleep(1500); must(srv.log.filter((e) => e.refused).length === n, 'it still asks after giving up');
  srv.dark = false; await page.click('#retry-button');
  return { text, seconds: Math.round((Date.now() - t) / 1000), refused: n };
};
const CASES = {
  count: refusing({ limit: 0 }),
  429: refusing({ limit: LIMIT }),
  503: refusing({ limit: LIMIT, status: 503 }),
  '429-after': refusing({ limit: LIMIT, after: '3' }),
  '429-date': refusing({ limit: LIMIT, after: 'date' }),
  blackout: async () => {
    const srv = await limited({ status: 503 }); let gave = null;
    try { const r = await play(srv, { onStart: async (page) => { await page.waitForSelector('#start.art'); srv.dark = true; setTimeout(() => giveUp(page, srv)().then((g) => { gave = g; }, (e) => { gave = String(e); }), 500); } }); must(gave && gave.text, { gave }); return { ...r, gave }; } finally { srv.stop(); }
  },
  midgame: async () => {
    const srv = await limited({ status: 503 }); let gave = null;
    try { const r = await play(srv, { onLevel: async (page, entered) => { if (!entered) srv.dark = true; else gave = await giveUp(page, srv)(); } }); return { ...r, gave }; } finally { srv.stop(); }
  },
  'old-count': async () => { const srv = await limited({ dir: arg('old') }); try { return await play(srv, { old: true }); } finally { srv.stop(); } },
  old: async () => { const srv = await limited({ limit: LIMIT, dir: arg('old') }); try { return await play(srv, { old: true }).catch((e) => ({ failed: String(e.message).split('\n')[0], ...srv.last, counts: srv.counts() })); } finally { srv.stop(); } },
};
const names = arg('cases', '').split(',').filter(Boolean), list = names.length ? names : Object.keys(CASES).filter((n) => !n.startsWith('old') || arg('old'));
const results = await Promise.all(list.map(async (n) => {
  let r; try { r = { case: n, ok: true, ...(await CASES[n]()) }; } catch (e) { r = { case: n, ok: false, error: String(e.message || e).split('\n')[0] }; process.exitCode = 1; }
  console.log(r.ok ? 'pass' : 'FAIL', n, JSON.stringify({ ...r, case: undefined, ok: undefined })); return r;
}));
await browser.close();
const out = arg('json'); if (out) writeFileSync(out, JSON.stringify({ limit: LIMIT, windowMs: WINDOW, simulated: true, results }, null, 1));
process.exit();
