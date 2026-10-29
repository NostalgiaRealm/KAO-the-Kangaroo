// Android Chrome performance probe over CDP (adb forward tcp:9222 localabstract:chrome_devtools_remote).
// Usage: node probe.mjs <label> '<settings json>' [profile]
import {chromium} from 'playwright';
import fs from 'node:fs';
const [label='default', settingsJson='{}', profile=''] = process.argv.slice(2);
import {fileURLToPath} from 'node:url';
const out = fileURLToPath(new URL('./', import.meta.url));
const local = !!process.env.LOCAL;
const browser = local ? await chromium.launch({executablePath: process.env.CHROMIUM_PATH, args: (process.env.CHROMIUM_EXTRA_ARGS || '').split(' ').filter(Boolean).concat(['--ignore-gpu-blocklist', '--enable-gpu-rasterization'])})
  : await chromium.connectOverCDP('http://127.0.0.1:9222');
const context = local ? await browser.newContext({viewport: {width: 411, height: 834}, deviceScaleFactor: 2.625, isMobile: true, hasTouch: true, userAgent: 'Mozilla/5.0 (Linux; Android 10; K) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/153.0.0.0 Mobile Safari/537.36'}) : browser.contexts()[0];
let page = local ? await context.newPage() : (context.pages().find(p => p.url().includes(''+(process.env.PORT||4176)+'')) || context.pages()[0]);
if (local && process.env.THROTTLE) { const c = await context.newCDPSession(page); await c.send('Emulation.setCPUThrottlingRate', {rate: +process.env.THROTTLE}); }
await page.addInitScript(() => {
  // Time every rAF callback (the game's frame()) so main-thread work per frame is known without a profiler.
  const raf = window.requestAnimationFrame.bind(window); window.__rafWork = [];
  window.requestAnimationFrame = cb => raf(t => { const s = performance.now(); try { cb(t); } finally { const w = window.__rafWork; w.push(performance.now() - s); if (w.length > 4000) w.splice(0, 2000); } });
  addEventListener('webglcontextlost', () => { window.__contextLost = (window.__contextLost || 0) + 1; }, true);
});
if (!local && process.env.THROTTLE) { const c = await context.newCDPSession(page); await c.send('Emulation.setCPUThrottlingRate', {rate: +process.env.THROTTLE}); }
await page.goto('http://127.0.0.1:'+(process.env.PORT||4176)+'/');
await page.evaluate(s => { localStorage.clear(); const d = JSON.parse(s); if (Object.keys(d).length) localStorage.setItem('kao-port-v1:settings', JSON.stringify({version: 1, data: {resolution: 'auto', renderScale: 100, ...d}})); }, settingsJson);
await page.goto('http://127.0.0.1:'+(process.env.PORT||4176)+'/'); await page.waitForTimeout(800);
const click = sel => page.evaluate(s => document.querySelector(s)?.click(), sel);
const t0 = Date.now();
await page.keyboard.press('KeyA');
await page.waitForFunction(() => /x-ray\.mp4/.test(document.querySelector('#movie')?.src || ''), null, {timeout: 30000}); await page.keyboard.press('Escape');
await page.waitForFunction(() => /tate\.mp4/.test(document.querySelector('#movie')?.src || ''), null, {timeout: 30000}); await page.keyboard.press('Escape');
await page.waitForFunction(() => ['intro', 'paused'].includes(window.__kao.mode), null, {timeout: 60000});
// Sample the menu/intro too: this is the first 3D scene a player sees.
const sample = ms => page.evaluate(ms => new Promise(done => {
  window.__rafWork.length = 0; const iv = [], long = []; let last = performance.now(), t1 = window.__kao.tick, end = last + ms;
  const po = new PerformanceObserver(l => { for (const e of l.getEntries()) long.push(Math.round(e.duration)); }); try { po.observe({type: 'longtask'}); } catch {}
  const step = now => { iv.push(now - last); last = now; if (now < end) requestAnimationFrame(step); else { po.disconnect();
    const w = [...window.__rafWork].sort((a, b) => a - b), wq = p => +w[Math.min(w.length - 1, Math.floor(p * w.length))].toFixed(1); const s = [...iv].sort((a, b) => a - b), q = p => +s[Math.min(s.length - 1, Math.floor(p * s.length))].toFixed(1), sum = iv.reduce((a, b) => a + b, 0);
    done({trace: iv.slice(0, 60).map(x => Math.round(x)), workP50: wq(.5), workP90: wq(.9), workMean: +(w.reduce((a, b) => a + b, 0) / w.length).toFixed(1), contextLost: window.__contextLost || 0, frames: iv.length, fps: +(iv.length * 1000 / sum).toFixed(1), p50: q(.5), p90: q(.9), p99: q(.99), max: +s.at(-1).toFixed(1), over50ms: iv.filter(x => x > 50).length,
      ticksPerSecond: +((window.__kao.tick - t1) * 1000 / sum).toFixed(1), longTasks: long.length, longTaskMs: long.reduce((a, b) => a + b, 0), mode: window.__kao.mode, scene: window.__kao.scene}); } };
  requestAnimationFrame(n => { last = n; requestAnimationFrame(step); });
}), ms);
const result = {label, settings: JSON.parse(settingsJson), samples: {}};
result.samples.intro = await sample(4000);
if (await page.locator('#pause').isVisible()) await click('#resume');
await page.keyboard.press('Escape'); await page.waitForSelector('#menu', {state: 'visible'});
result.samples.menu = await sample(4000);
await page.evaluate(() => document.querySelector('[data-menu=new]').click());
await page.waitForTimeout(400);
await page.evaluate(() => document.querySelector('[data-difficulty=normal]').click());
const loadStart = Date.now();
await page.waitForFunction(() => window.__kao.scene === 'level.01' && window.__kao.state && document.querySelector('#loading').hidden, null, {timeout: 180000});
result.levelLoadMs = Date.now() - loadStart;
// Count automatic pauses (rendering interruptions) while settling, resuming each time.
result.autoPauses = [];
for (let i = 0; i < 8; i++) {
  await page.waitForTimeout(1500);
  const st = await page.evaluate(() => ({mode: window.__kao.mode, status: document.querySelector('#status')?.textContent || ''}));
  if (st.mode !== 'paused') continue;
  result.autoPauses.push(st.status); await click('#resume');
}
result.env = await page.evaluate(() => { const c = document.createElement('canvas').getContext('webgl2'), e = c?.getExtension('WEBGL_debug_renderer_info');
  return {ua: navigator.userAgent, dpr: devicePixelRatio, inner: [innerWidth, innerHeight], cores: navigator.hardwareConcurrency, memory: navigator.deviceMemory,
    gpu: e ? c.getParameter(e.UNMASKED_RENDERER_WEBGL) : null, dimensions: window.__kao.dimensions, touch: !document.querySelector('#touch')?.hidden}; });
let cdp;
if (profile) { cdp = await context.newCDPSession(page); await cdp.send('Profiler.enable'); await cdp.send('Profiler.setSamplingInterval', {interval: 200}); await cdp.send('Profiler.start'); }
if (await page.evaluate(() => window.__kao.mode === 'paused')) await click('#resume');
result.samples.levelIdle = await sample(6000);
if (await page.evaluate(() => window.__kao.mode === 'paused')) await click('#resume');
await page.keyboard.down('ArrowUp');
result.samples.levelRunning = await sample(6000);
await page.keyboard.up('ArrowUp');
result.rendering = await page.evaluate(() => { const r = window.__kao.rendering; return {calls: r?.calls, layers: r?.layers}; });
result.resources = await page.evaluate(() => window.__kao.resources);
if (profile) {
  const {profile: p} = await cdp.send('Profiler.stop');
  fs.writeFileSync(`${out}${label}.cpuprofile`, JSON.stringify(p));
  // Self time per function, top 40.
  const self = new Map(), byId = new Map(p.nodes.map(n => [n.id, n]));
  const dt = p.timeDeltas; for (let i = 0; i < p.samples.length; i++) { const n = byId.get(p.samples[i]), cf = n.callFrame, k = `${cf.functionName || '(anon)'} ${cf.url.split('/').pop()}:${cf.lineNumber + 1}:${cf.columnNumber + 1}`; self.set(k, (self.get(k) || 0) + (dt[i] || 0)); }
  const total = [...self.values()].reduce((a, b) => a + b, 0);
  result.profileTop = [...self].sort((a, b) => b[1] - a[1]).slice(0, 40).map(([k, v]) => `${(v / 1000).toFixed(0).padStart(6)}ms ${(100 * v / total).toFixed(1).padStart(5)}% ${k}`);
}
result.totalMs = Date.now() - t0;
fs.writeFileSync(`${out}${label}.json`, JSON.stringify(result, null, 1));
console.log(JSON.stringify({...result, profileTop: result.profileTop?.slice(0, 25)}, null, 1));
await browser.close().catch(() => {});
