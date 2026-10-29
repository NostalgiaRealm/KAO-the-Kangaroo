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
  const sc = window.__kaoDiag.scene, orig = sc.updateCollisionWorld.bind(sc), reasons = {version: 0, matrix: 0, qb: 0, missing: 0, pose: 0, none: 0, samePositions: 0, total: 0};
  const prevPos = new Map();
  sc.updateCollisionWorld = world => {
    const pre = new Map();
    for (const [id, e] of sc.proxyColliders) { const v = e.actor.mesh.geometry.getAttribute('position').version;
      pre.set(id, {version: v !== e.version, qb: e.queryBoundsVersion !== e.collider.queryBounds.version, missing: !world.dynamicParts.has(e.collider.part.sourceOffset), pose: e.collider.pose}); }
    const r = orig(world);
    for (const [id, e] of sc.proxyColliders) { const p = pre.get(id); reasons.total++;
      const matrixChanged = false; // matrix compared after updateMatrixWorld inside; approximate via pose object identity below
      const poseChanged = p.pose && ['motion','flags','sourceFrame','targetFrame','weight'].some(k => p.pose[k] !== e.collider.pose[k]);
      if (p.version) reasons.version++; if (p.qb) reasons.qb++; if (p.missing) reasons.missing++; if (poseChanged) reasons.pose++;
      if (!p.version && !p.qb && !p.missing && !poseChanged) reasons.none++;
      const pos = e.collider.part.positions, old = prevPos.get(id); if (old && old.every((v, k) => v === pos[k])) reasons.samePositions++; prevPos.set(id, Float32Array.from(pos)); }
    return r; };
  setTimeout(() => { sc.updateCollisionWorld = orig; done(reasons); }, 3000);
}));
console.log(JSON.stringify(out, null, 1));
await browser.close().catch(() => {});
