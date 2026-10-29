// Trap three.js material-property writes that happen only inside getProgram, per frame, with the cause.
import {chromium} from 'playwright';
const browser = await chromium.connectOverCDP('http://127.0.0.1:9222');
const context = browser.contexts()[0]; const page = context.pages()[0];
await page.goto('http://127.0.0.1:4178/'); await page.evaluate(() => localStorage.clear()); await page.goto('http://127.0.0.1:4178/'); await page.waitForTimeout(800);
await page.keyboard.press('KeyA');
await page.waitForFunction(() => /x-ray\.mp4/.test(document.querySelector('#movie')?.src || ''), null, {timeout: 30000}); await page.keyboard.press('Escape');
await page.waitForFunction(() => /tate\.mp4/.test(document.querySelector('#movie')?.src || ''), null, {timeout: 30000}); await page.keyboard.press('Escape');
await page.waitForFunction(() => ['intro', 'paused'].includes(window.__kao.mode), null, {timeout: 60000});
if (await page.locator('#pause').isVisible()) await page.evaluate(() => document.querySelector('#resume').click());
await page.keyboard.press('Escape'); await page.waitForSelector('#menu', {state: 'visible'});
await page.evaluate(() => document.querySelector('[data-menu=new]').click()); await page.waitForTimeout(400);
await page.evaluate(() => document.querySelector('[data-difficulty=normal]').click());
await page.waitForFunction(() => window.__kao.scene === 'level.01' && window.__kao.state && document.querySelector('#loading').hidden, null, {timeout: 180000});
await page.waitForTimeout(2500); if (await page.evaluate(() => window.__kao.mode === 'paused')) await page.evaluate(() => document.querySelector('#resume').click());
await page.waitForTimeout(1000);
const out = await page.evaluate(() => new Promise(done => {
  const sc = window.__kaoDiag.scene, w = sc.collisionWorld, orig = w.updateDynamicPart.bind(w), per = new Map(); let calls = 0, items = 0;
  w.updateDynamicPart = (part, o) => { calls++; items += part.indices.length / 3; per.set(part.name, (per.get(part.name) || [0, part.indices.length / 3]).map((v, i) => i ? v : v + 1)); return orig(part, o); };
  const t0 = window.__kao.tick; setTimeout(() => { w.updateDynamicPart = orig; const ticks = window.__kao.tick - t0;
    done({ticks, callsPerTick: calls / ticks, itemsPerTick: items / ticks, parts: w.dynamicParts.size, proxies: sc.proxyColliders.size,
      top: [...per].sort((a, b) => b[1][0] * b[1][1] - a[1][0] * a[1][1]).slice(0, 15).map(([k, [n, t]]) => `${k}: ${(n / ticks).toFixed(2)}/tick × ${t} tris`)}); }, 3000);
}));
console.log(JSON.stringify(out, null, 1));
await browser.close().catch(() => {});
