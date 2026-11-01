#!/usr/bin/env node
// Level 1 frame-rate benchmark on an emulated phone (default 800×360, DPR 2, 8× CPU
// throttle). Starts through the real startup and menu, then samples standing and
// running in real time. A software GPU makes this a comparison between builds, not a
// prediction of a phone's frame rate.
//
//   CHROME_PATH=... node tools/mobile-performance.mjs --url http://127.0.0.1:4176/ --out report.json
//     [--throttle 8] [--seconds 10] [--width 800 --height 360 --dpr 2]
//     [--cpu-profile out.cpuprofile] [--map dist/assets/index-X.js.map] [--shots dir] [--settings '{"resolution":"auto"}']
import { chromium } from 'playwright';
import { writeFileSync, readFileSync, mkdirSync } from 'node:fs';
import { SourceMap } from 'node:module';

const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i < 0 ? fallback : process.argv[i + 1]; };
const url = option('url', 'http://127.0.0.1:4176/'), throttle = +option('throttle', 8), seconds = +option('seconds', 10);
const device = { viewport: { width: +option('width', 800), height: +option('height', 360) }, deviceScaleFactor: +option('dpr', 2), isMobile: true, hasTouch: true };
const traceOut = option('trace', ''), out = option('out', ''), cpuOut = option('cpu-profile', ''), mapFile = option('map', ''), shots = option('shots', ''), settings = option('settings', '');
const browser = await chromium.launch({ executablePath: process.env.CHROME_PATH || undefined, headless: true,
  args: ['--autoplay-policy=no-user-gesture-required', '--enable-unsafe-swiftshader', '--enable-precise-memory-info'] });
const context = await browser.newContext(device), page = await context.newPage(), errors = [];
page.on('pageerror', e => errors.push(e.message));
page.on('console', m => { if (m.type() === 'error') errors.push(m.text()); });
await page.addInitScript(storedSettings => {
  performance.setResourceTimingBufferSize(20000); // The default keeps only the first 250 entries.
  if (storedSettings) localStorage.setItem('kao-port-v1:settings', JSON.stringify({ version: 1, data: JSON.parse(storedSettings) }));
  // Time each animation-frame callback of the game's own loop.
  const raf = window.requestAnimationFrame.bind(window), perf = window.__perf = { work: [], stamps: [], record: false };
  window.requestAnimationFrame = cb => raf(t => { const s = performance.now(); try { cb(t); } finally { if (perf.record) { perf.work.push(performance.now() - s); perf.stamps.push(s); } } });
}, settings);
await page.goto(url);
const mode = () => page.evaluate(() => window.__kao?.mode);
for (let i = 0; i < 60 && !['intro', 'paused', 'menu'].includes(await mode()); i++) { await page.touchscreen.tap(400, 150).catch(() => {}); await page.waitForTimeout(500); }
for (let i = 0; i < 60 && !(await page.locator('#menu').isVisible()); i++) {
  if (await page.locator('#resume').isVisible()) await page.locator('#resume').click({ force: true }).catch(() => {});
  await page.touchscreen.tap(400, 150).catch(() => {}); await page.waitForTimeout(500);
}
await page.waitForTimeout(800);
if (shots) { mkdirSync(shots, { recursive: true }); await page.screenshot({ path: `${shots}/menu.png` }); }
await page.evaluate(() => document.querySelector('[data-menu=new]').click());
await page.waitForTimeout(400);
await page.evaluate(() => document.querySelector('[data-difficulty=normal]').click());
const loadStart = Date.now();
await page.waitForFunction(() => window.__kao.scene === 'level.01' && window.__kao.state && document.querySelector('#loading').hidden, null, { timeout: 180000 });
const levelLoadMs = Date.now() - loadStart;
const resume = async () => { if (await mode() === 'paused') await page.evaluate(() => document.querySelector('#resume')?.click()); };
const cdp = await context.newCDPSession(page);
await page.waitForTimeout(1500); await resume();
await cdp.send('Emulation.setCPUThrottlingRate', { rate: throttle });
await page.waitForTimeout(3000); await resume();
if (process.env.HIDE_HUD) await page.addStyleTag({ content: `${process.env.HIDE_HUD}{display:none!important}` });
if (process.env.EXTRA_CSS) await page.addStyleTag({ content: process.env.EXTRA_CSS });
const sample = async ms => {
  await page.evaluate(() => { const p = window.__perf; p.work = []; p.stamps = []; p.record = true; p.tick0 = window.__kao.tick; p.t0 = performance.now(); p.paused = 0; p.resources0 = performance.getEntriesByType('resource').length;
  });
  let pauses = 0; const end = Date.now() + ms;
  while (Date.now() < end) { await page.waitForTimeout(400); if (await mode() === 'paused') { pauses++; await resume(); } }
  return { ...(await page.evaluate(() => {
    const p = window.__perf; p.record = false; const t = performance.now() - p.t0, g = p.stamps.slice(1).map((v, i) => v - p.stamps[i]), s = [...g].sort((a, b) => a - b), w = [...p.work].sort((a, b) => a - b);
    const q = (a, f) => +(a[Math.floor(a.length * f)] ?? 0).toFixed(1);
    const fetched = performance.getEntriesByType('resource').slice(p.resources0);
    return { fetched: fetched.length, fetchedKiB: Math.round(fetched.reduce((a, e) => a + (e.decodedBodySize || 0), 0) / 1024), fetchMs: Math.round(fetched.reduce((a, e) => a + e.duration, 0)), fetchedNames: fetched.slice(0, 12).map(e => e.name.split('/assets/').pop()), over50: g.filter(v => v > 50).length, over100: g.filter(v => v > 100).length, fps: +(g.length * 1000 / Math.max(1, s.reduce((a, b) => a + b, 0))).toFixed(1), frames: g.length, ticksPerSecond: Math.round((window.__kao.tick - p.tick0) * 1000 / t),
      gapP50: q(s, .5), gapP95: q(s, .95), gapMax: +(s.at(-1) ?? 0).toFixed(0), workP50: q(w, .5), workP95: q(w, .95), workMean: +(w.reduce((a, b) => a + b, 0) / Math.max(1, w.length)).toFixed(1), ticksPerFrame: +((window.__kao.tick - p.tick0) / Math.max(1, g.length)).toFixed(1) };
  })), autoPauses: pauses };
};
if (cpuOut && option('profile-phase', 'running') === 'standing') { await cdp.send('Profiler.enable'); await cdp.send('Profiler.setSamplingInterval', { interval: 500 }); await cdp.send('Profiler.start'); await page.waitForTimeout(1500); await resume(); await page.waitForTimeout(300); }
const result = { url, throttle, levelLoadMs, standing: await sample(seconds * 1000) };
let standingProfile = null;
if (cpuOut && option('profile-phase', 'running') === 'standing') ({ profile: standingProfile } = await cdp.send('Profiler.stop'));
if (shots) await page.screenshot({ path: `${shots}/standing.png` });
await resume();
const before = await page.evaluate(() => { const s = window.__kao.state; return [s.x, s.y, s.z].map(Math.round); });
if (cpuOut && !standingProfile) { await cdp.send('Profiler.enable'); await cdp.send('Profiler.setSamplingInterval', { interval: 500 }); await cdp.send('Profiler.start'); await page.waitForTimeout(1500); await resume(); await page.waitForTimeout(300); }
await page.keyboard.down('ArrowUp');
if (traceOut) await browser.startTracing(page, { categories: ['devtools.timeline', 'disabled-by-default-devtools.timeline', 'blink', 'cc', 'gpu', 'toplevel', 'v8', 'disabled-by-default-v8.compile', 'disabled-by-default-v8.turbofan', 'webgl', 'blink.animation'] });
result.running = await sample(seconds * 1000);
if (traceOut) {
  const events = JSON.parse((await browser.stopTracing()).toString()).traceEvents, totals = {}, threads = {}, frames = result.running.frames || 1;
  for (const e of events) if (e.ph === 'M' && e.name === 'thread_name') threads[`${e.pid}:${e.tid}`] = e.args.name;
  for (const e of events) if (e.ph === 'X' && e.dur) { const t = threads[`${e.pid}:${e.tid}`] || '?'; if (!/CrRendererMain|CrGpuMain/.test(t)) continue; const k = `${t} ${e.name}`; totals[k] = (totals[k] || 0) + e.dur; }
  result.trace = Object.entries(totals).sort((a, b) => b[1] - a[1]).slice(0, 70).map(([k, v]) => `${(v / 1000 / frames).toFixed(1).padStart(7)} ms/frame ${k}`);
  writeFileSync(traceOut, result.trace.join('\n') + '\n');
}
let profile = standingProfile;
if (cpuOut && !standingProfile) ({ profile } = await cdp.send('Profiler.stop'));
await page.keyboard.up('ArrowUp');
result.moved = { from: before, to: await page.evaluate(() => { const s = window.__kao.state; return [s.x, s.y, s.z].map(Math.round); }) };
if (shots) await page.screenshot({ path: `${shots}/running.png` });
await cdp.send('Emulation.setCPUThrottlingRate', { rate: 1 });
result.env = await page.evaluate(() => ({ dimensions: window.__kao.dimensions && [window.__kao.dimensions.width, window.__kao.dimensions.height], calls: window.__kao.rendering?.calls, cores: navigator.hardwareConcurrency, ua: navigator.userAgent.match(/Chrome\/[\d.]+/)?.[0], bundle: [...document.scripts].map(s => s.src.split('/').pop()).find(Boolean) }));
result.errors = errors;
if (profile) {
  writeFileSync(cpuOut, JSON.stringify(profile));
  const map = mapFile ? new SourceMap(JSON.parse(readFileSync(mapFile, 'utf8'))) : null, nodes = new Map(profile.nodes.map(n => [n.id, n])), parent = new Map();
  for (const n of profile.nodes) for (const c of n.children ?? []) parent.set(c, n.id);
  const label = n => { const f = n.callFrame; const e = map && /index-.*\.js/.test(f.url) ? map.findEntry(f.lineNumber, f.columnNumber) : null;
    return e?.originalSource ? `${e.name || f.functionName || '(anon)'} ${e.originalSource.replace(/^.*?(src|node_modules)\//, '$1/')}:${e.originalLine + 1}` : `${f.functionName || '(anon)'} [${f.url.split('/').pop() || 'native'}]`; };
  const self = new Map(), incl = new Map(); let total = 0;
  profile.samples.forEach((id, i) => { const dt = profile.timeDeltas[i] || 0; total += dt; const seen = new Set(); self.set(label(nodes.get(id)), (self.get(label(nodes.get(id))) || 0) + dt);
    for (let at = id; at !== undefined; at = parent.get(at)) { const k = label(nodes.get(at)); if (!seen.has(k)) { seen.add(k); incl.set(k, (incl.get(k) || 0) + dt); } } });
  const top = (m, n) => [...m].sort((a, b) => b[1] - a[1]).slice(0, n).map(([k, v]) => `${(100 * v / total).toFixed(1).padStart(5)}% ${k}`);
  result.inclusive = top(incl, 60); result.self = top(self, 50);
}
await browser.close();
if (out) writeFileSync(out, JSON.stringify(result, null, 1));
const { inclusive, self, ...summary } = result;
console.log(JSON.stringify(summary));
