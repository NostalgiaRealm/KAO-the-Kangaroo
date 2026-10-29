// Trap three.js material-property writes that happen only inside getProgram, per frame, with the cause.
import {chromium} from 'playwright';
const browser = await chromium.connectOverCDP('http://127.0.0.1:9222');
const context = browser.contexts()[0]; const page = context.pages()[0];
await page.goto('http://127.0.0.1:4177/'); await page.evaluate(() => localStorage.clear()); await page.goto('http://127.0.0.1:4177/'); await page.waitForTimeout(800);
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
  const sc = window.__kaoDiag.scene.scene, byMat = new Map();
  sc.traverse(o => { for (const m of [o.material].flat()) if (m) { if (!byMat.has(m)) byMat.set(m, []); byMat.get(m).push(o); } });
  const two = new Map(); let frames = 0;
  const step = () => { for (const [m, objs] of byMat) for (const o of objs) {
      let shown = o.visible; o.traverseAncestors(a => { shown = shown && a.visible; });
      if (shown && m.transparent && m.side === 2 && !m.forceSinglePass && m.visible !== false) {
        const dr = o.geometry?.drawRange, k = `${o.name} | count ${dr?.count === Infinity ? 'all' : dr?.count} | drawView ${!!o.userData.nativeModelDrawView} | hasViews ${o.children.some(c => c.userData?.nativeModelDrawViews)} | layer ${o.layers.mask}`; two.set(k, (two.get(k) || 0) + 1); } }
    if (++frames < 10) requestAnimationFrame(step); else done({two: [...two].sort((a, b) => b[1] - a[1]).map(([k, v]) => `${v / 10} ${k}`).slice(0, 40), total: [...two.values()].reduce((a, b) => a + b, 0) / 10}); };
  requestAnimationFrame(step);
}));
console.log(JSON.stringify(out, null, 1));
await browser.close().catch(() => {});
