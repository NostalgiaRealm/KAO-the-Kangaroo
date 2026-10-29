import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('menu birds and sharks animate with no hero, and their configured trails stay active',async({page})=>{
  const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  await page.goto('/');await page.locator('#begin').click();
  for(const film of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(`${film}\\.mp4`));await page.keyboard.press('Escape');}
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.waitForFunction(()=>window.__kao.mode==='menu'&&window.__kao.tick>=200);
  const sample=()=>page.evaluate(()=>({tick:window.__kao.tick,actors:window.__kao.actors,hero:window.__kao.state,particles:window.__kao.particles,pending:window.__kao.pendingSystems}));
  const first=await sample();await page.waitForFunction(tick=>window.__kao.tick>=tick+83,first.tick);const second=await sample();
  expect(first.hero).toBeNull();expect(second.hero).toBeNull();expect(second.actors.map(a=>a.id).sort()).toEqual(['orzel-m','orzel-m','rekin-m','rekin-m']);
  for(const actor of second.actors){const before=first.actors.find(a=>a.index===actor.index);expect(actor.frame!==before.frame||Math.hypot(...['x','y','z'].map(k=>actor.position[k]-before.position[k]))>.01).toBe(true);}
  expect(second.particles.slots.filter(s=>s.classId===17)).toHaveLength(2);expect(second.pending).toEqual([]);expect(errors).toEqual([]);expect(missing).toEqual([]);
  await fs.writeFile('evidence/browser/menu-characters.json',JSON.stringify({scope:'Bounded ordinary menu entry and continued animation, no state writes or hero simulation; native pixel/audio comparison separate.',bundles:await page.evaluate(()=>[...document.scripts].map(s=>s.src)),first,second,errors,missing},null,2));
  await page.screenshot({path:'evidence/browser/menu-characters.png'});
});
