import { test, expect } from '@playwright/test';
import fs from 'node:fs/promises';
import {nativeMoonDescriptors} from '../../src/moon-sky.js';

test('every prepared scene loads with bounded graphics resources on repeated returns', async ({ page }) => {
  test.setTimeout(240000);
  const errors = [], rows = []; page.on('pageerror', error => errors.push(error.message));
  page.on('console',message=>{if(message.type()==='error')errors.push(message.text());});
  await page.goto('/'); await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src', /x-ray\.mp4/); await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src', /tate\.mp4/); await page.keyboard.press('Escape');
  await page.waitForFunction(() => ['intro','paused'].includes(window.__kao.mode));
  if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
  await page.keyboard.press('Escape'); await expect(page.locator('#menu')).toBeVisible();
  await page.locator('#inspection-button').click();
  const scenes = await page.locator('#scene-list option').evaluateAll(options => options.map(o => o.value));
  for (const id of [...scenes, 'menu', 'level.01', 'menu', 'level.01', 'menu']) {
    await page.locator('#scene-list').selectOption(id); const started = performance.now(); await page.locator('#load-scene').click();
    await page.waitForFunction(id => (window.__kao.scene === id || window.__kao.mode === 'gate') && document.querySelector('#loading').hidden, id, { timeout: 30000 });
    expect(await page.evaluate(() => window.__kao.scene), `${id}: ${await page.locator('#status').innerText()}`).toEqual(id);
    if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
    await page.evaluate(() => new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(resolve))));
    rows.push({ id, loadMs: Math.round(performance.now() - started), ...await page.evaluate(() => ({ bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),resources: { ...window.__kao.resources }, missing: window.__kao.missingModels, unsupportedEvents: window.__kao.unsupportedEvents,rendering:window.__kao.rendering })) });
    await fs.writeFile('evidence/browser/scene-load-audit.json', JSON.stringify({ scope: 'Partial direct inspection audit; no campaign progression verification', rows, errors }, null, 2));
    expect(rows.at(-1).missing, id).toEqual([]);
    const data=JSON.parse(await fs.readFile(`public/assets/scenes/${id}.json`,'utf8')),skyType=Number(data.config['sky.type']||0),expectedMoons=skyType>=1&&skyType<=4?nativeMoonDescriptors(data.config):[];
    expect(rows.at(-1).rendering.moons.map(m=>m.name)).toEqual(expectedMoons.map(m=>`native-moon${m.index||''}`));
    expect(rows.at(-1).rendering.particleOrder.unassigned,id).toEqual([]);expect(rows.at(-1).rendering.particleOrder.opaque,id).toEqual([]);
    expect(rows.at(-1).rendering.worldOrder.unassigned,id).toEqual([]);expect(rows.at(-1).rendering.worldOrder.opaque,id).toEqual([]);
    const reflective=['bonus.08','level.09','level.11','level.15'].includes(id);
    expect(rows.at(-1).rendering.reflections.length>0,id).toBe(reflective);
    for(const reflection of rows.at(-1).rendering.reflections)if(reflection.kind==='character')expect(reflection.lighting,id).toBe('copy');
    for(const shadow of rows.at(-1).rendering.shadows){expect(shadow.layer,id).toBe(8);expect(shadow.vertices,id).toBeGreaterThan(0);expect(shadow.alpha,id).toBeGreaterThanOrEqual(0);expect(shadow.alpha,id).toBeLessThanOrEqual(255);}
    if(['level.23','level.06','boss.05'].includes(id))await page.screenshot({path:`evidence/browser/shadows-sky-${id}.png`});
  }
  const menus = rows.slice(-5).filter(row => row.id === 'menu').map(row => row.resources);
  expect(menus[1]).toEqual(menus[0]); expect(menus[2]).toEqual(menus[0]);
  await fs.writeFile('evidence/browser/scene-load-audit.json', JSON.stringify({ scope: 'Direct asset inspection; no campaign progression verification', browser: 'Chromium software SwiftShader on Linux', scenes: scenes.length, rows, errors }, null, 2));
  expect(scenes).toHaveLength(65); expect(errors).toEqual([]);
});
