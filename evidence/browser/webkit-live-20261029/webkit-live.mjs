// Live-site check in Playwright WebKit: startup -> menu -> level.01.
// Usage: node webkit-live.mjs <outdir> [desktop|iphone]
import { createRequire } from 'node:module';
import fs from 'node:fs';
const require = createRequire('/home/rick/Documents/Rebuilds/KAO the Kangaroo/package.json');
const { webkit, devices } = require('playwright');
const [out, profile = 'desktop'] = process.argv.slice(2);
fs.mkdirSync(out, { recursive: true });
const URL = process.env.URL || 'https://games.nostalgiarealm.com/kao/';
const log = { profile, url: URL, steps: [], console: [], pageErrors: [], failed: [], bad: [] };
const step = (name, data = {}) => { const e = { t: Math.round(performance.now()), name, ...data }; log.steps.push(e); console.log(JSON.stringify(e)); };
const browser = await webkit.launch({ headless: true, executablePath: process.env.WEBKIT_PATH });
const context = await browser.newContext(profile === 'iphone' ? { ...devices['iPhone 13'] } : { viewport: { width: 1280, height: 800 } });
const page = await context.newPage();
page.on('console', m => log.console.push(`${m.type()}: ${m.text()}`));
page.on('pageerror', e => log.pageErrors.push(String(e)));
page.on('requestfailed', r => log.failed.push([r.url(), r.failure()?.errorText]));
page.on('response', r => { if (r.status() >= 400) log.bad.push([r.url(), r.status()]); });
const kao = () => page.evaluate(() => ({ mode: window.__kao?.mode, scene: window.__kao?.scene, tick: window.__kao?.tick, movie: document.querySelector('#movie')?.src?.split('/').pop() || '', status: document.querySelector('#status')?.textContent || '' }));
try {
  await page.goto(URL, { waitUntil: 'load' });
  log.env = await page.evaluate(() => { const c = document.createElement('canvas').getContext('webgl2'), e = c?.getExtension('WEBGL_debug_renderer_info');
    const v = document.createElement('video');
    return { ua: navigator.userAgent, webgl2: !!c, gpu: e ? c.getParameter(e.UNMASKED_RENDERER_WEBGL) : c?.getParameter(c.RENDERER), h264: v.canPlayType('video/mp4; codecs="avc1.42E01E"'), touch: navigator.maxTouchPoints, audioContext: typeof (window.AudioContext || window.webkitAudioContext) }; });
  step('loaded', { ...(await kao()), env: log.env });
  await page.waitForTimeout(1500);
  await page.screenshot({ path: `${out}/1-startup.png` });
  step('startup', await kao());
  // Skip the startup logos: hold E (desktop) or tap (touch), then skip the 3D intro.
  for (let i = 0; i < 3 && !['intro', 'menu', 'paused'].includes((await kao()).mode); i++) {
    if (profile === 'iphone') await page.touchscreen.tap(200, 300);
    else { await page.keyboard.down('KeyE'); await page.waitForTimeout(1900); await page.keyboard.up('KeyE'); }
    await page.waitForTimeout(1500);
    step('skip-logos', await kao());
  }
  await page.waitForFunction(() => ['intro', 'paused', 'menu'].includes(window.__kao?.mode), null, { timeout: 60000 });
  await page.waitForTimeout(2500);
  await page.screenshot({ path: `${out}/2-intro.png` });
  const t0 = (await kao()).tick; await page.waitForTimeout(2000); const t1 = (await kao()).tick;
  step('intro', { ...(await kao()), ticksPerSec: (t1 - t0) / 2 });
  if (await page.locator('#resume').isVisible()) await page.locator('#resume').click();
  if (profile === 'iphone') await page.touchscreen.tap(200, 300); else await page.keyboard.press('Escape');
  await page.waitForSelector('#menu', { state: 'visible', timeout: 30000 });
  await page.waitForTimeout(1500);
  await page.screenshot({ path: `${out}/3-menu.png` });
  step('menu', await kao());
  await page.locator('[data-menu=new]').click();
  await page.waitForTimeout(500);
  await page.locator('[data-difficulty=normal]').click();
  const l0 = Date.now();
  await page.waitForFunction(() => window.__kao.scene === 'level.01' && window.__kao.state && document.querySelector('#loading').hidden, null, { timeout: 180000 });
  step('level-loaded', { ...(await kao()), loadMs: Date.now() - l0 });
  for (let i = 0; i < 4; i++) { await page.waitForTimeout(1500); if ((await kao()).mode === 'paused') { step('auto-pause', await kao()); await page.locator('#resume').click(); } }
  const a = await kao(); await page.waitForTimeout(3000); const b = await kao();
  step('level-idle', { ...b, ticksPerSec: (b.tick - a.tick) / 3 });
  const pos = () => page.evaluate(() => { const s = window.__kao.state; return s ? [s.x, s.y, s.z].map(Math.round) : null; });
  const p0 = await pos();
  if (profile === 'iphone') {
    const stick = await page.locator('#touch-move').first().boundingBox().catch(() => null);
    if (stick) { const cx = stick.x + stick.width / 2, cy = stick.y + stick.height / 2;
      await page.evaluate(([x, y]) => { const el = document.elementFromPoint(x, y); const ev = (t, yy) => el.dispatchEvent(new PointerEvent(t, { pointerId: 7, pointerType: 'touch', clientX: x, clientY: yy, bubbles: true, isPrimary: true })); ev('pointerdown', y); ev('pointermove', y - 60); window.__stickEl = [el, ev]; }, [cx, cy]);
      await page.waitForTimeout(1500);
      await page.evaluate(([x, y]) => window.__stickEl[1]('pointerup', y), [cx, cy]);
    }
  } else { await page.keyboard.down('ArrowUp'); await page.waitForTimeout(1500); await page.keyboard.up('ArrowUp'); }
  await page.waitForTimeout(500);
  step('moved', { from: p0, to: await pos() });
  await page.screenshot({ path: `${out}/4-level.png` });
  log.resources = await page.evaluate(() => { const r = performance.getEntriesByType('resource'); return { count: r.length, mb: +(r.reduce((s, e) => s + (e.transferSize || e.encodedBodySize || 0), 0) / 1048576).toFixed(1) }; });
  log.kaoReport = await page.evaluate(() => ({ missingModels: window.__kao.missingModels?.length ?? window.__kao.missingModels, unsupportedEvents: window.__kao.unsupportedEvents?.length ?? window.__kao.unsupportedEvents, dimensions: window.__kao.dimensions, audio: window.__kao.audio && { state: window.__kao.audio.state ?? window.__kao.audio.context?.state } }));
} catch (e) {
  log.error = String(e?.stack || e);
  await page.screenshot({ path: `${out}/error.png` }).catch(() => {});
  log.at = await kao().catch(() => null);
}
fs.writeFileSync(`${out}/result.json`, JSON.stringify(log, null, 1));
console.log(JSON.stringify({ error: log.error, at: log.at, env: log.env, console: log.console.slice(-25), pageErrors: log.pageErrors, failed: log.failed, bad: log.bad, resources: log.resources, kaoReport: log.kaoReport }, null, 1));
await browser.close();
