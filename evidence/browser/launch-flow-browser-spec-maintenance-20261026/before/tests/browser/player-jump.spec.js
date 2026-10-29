import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('fresh Normal jump retains direction release tail and freezes controls while paused',async({page})=>{
 const report={scope:'Fresh Normal New Game at the authored Level1 spawn. Trusted jump/forward/release controls and UI pause; detached read-only observations. No scene, save, pose, health or clock writes. Bounded controller integration, not a completed level or native pixel/audio comparison.',errors:[],missing:[]};
 page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
 await page.setViewportSize({width:640,height:480});
 await page.addInitScript(()=>{window.__jumpRows=[];let last=-1;function observe(){const k=window.__kao;if(k?.scene==='level.01'&&k.state&&k.tick!==last){last=k.tick;window.__jumpRows.push({tick:k.tick,state:k.state,controls:k.playerControls,phase:k.playerPhase});}requestAnimationFrame(observe);}requestAnimationFrame(observe);});
 const sample=()=>page.evaluate(()=>({tick:__kao.tick,state:__kao.state,controls:__kao.playerControls,phase:__kao.playerPhase,mode:__kao.mode}));
 try{
  page.setDefaultTimeout(25000);await page.goto('/');await page.locator('#begin').click();
  for(const film of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));await page.keyboard.press('Escape');}
  await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>__kao.scene==='level.01'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  report.initial=await sample();expect(report.initial.controls.directionDelay).toEqual({forward:0,backward:0});
  await page.keyboard.down('Space');await page.waitForFunction(()=>__kao.playerControls.sourceAnimation==='jmp2');
  report.airborne=await sample();expect(report.airborne.state.y).toBeGreaterThan(report.initial.state.y+50);
  await page.keyboard.down('ArrowUp');await page.waitForFunction(()=>__kao.playerControls.directionDelay.forward>=16);
  report.full=await sample();await page.keyboard.up('ArrowUp');
  await page.waitForFunction(()=>{const c=__kao.playerControls;return !c.flags.includes('FORW')&&c.directionDelay.forward>0&&c.directionDelay.forward<16;});
  report.release=await sample();expect(report.release.controls.directionDelay.forward).toBeGreaterThan(0);
  await page.locator('#pause-button').click();report.paused=await sample();await page.waitForTimeout(250);expect(await sample()).toEqual(report.paused);
  await page.keyboard.up('Space');await page.locator('#resume').click();
  await page.waitForFunction(()=>__kao.state.animation==='stop'&&__kao.playerControls.directionDelay.forward===0);
  await page.locator('#pause-button').click();report.final=await sample();
  expect(report.final.state.health).toBe(100);expect(report.final.state.deathTicks).toBe(0);
  expect(Math.hypot(report.final.state.x-report.initial.state.x,report.final.state.z-report.initial.state.z)).toBeGreaterThan(10);
  expect(report.final.state.y).toBeLessThan(report.airborne.state.y);
  report.rows=await page.evaluate(()=>window.__jumpRows);
  expect(report.rows.some(r=>r.controls?.flags.includes('FORW')&&r.controls.directionDelay.forward>0&&r.controls.directionDelay.forward<16)).toBe(true);
  expect(report.rows.every(r=>r.controls.directionDelay.forward>=0&&r.controls.directionDelay.forward<=17)).toBe(true);
  expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  await page.screenshot({path:'evidence/browser/player-jump-fixture.png'});
 }catch(error){report.failure=String(error);throw error;}finally{
  await page.keyboard.up('ArrowUp').catch(()=>{});await page.keyboard.up('Space').catch(()=>{});
  report.last=await sample().catch(()=>null);report.bundle=await page.locator('script[type="module"][src]').getAttribute('src').catch(()=>null);
  report.rows??=await page.evaluate(()=>window.__jumpRows).catch(()=>[]);
  await fs.writeFile('evidence/browser/player-jump-fixture.json',JSON.stringify(report,null,2)+'\n');
 }
});
