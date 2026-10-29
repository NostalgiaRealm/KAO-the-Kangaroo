import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('trusted turnaround binding selects stationary and running motions with native yaw increments',async({page})=>{
 const report={scope:'Fresh Normal entry with trusted ArrowUp/ShiftLeft and UI pause. Read-only frame observations verify binding, authored motions and in-motion yaw increments. Original movement/collision ordering is established by the separate native dispatcher fixture; this browser run does not inject pose, saves or clock.',errors:[],missing:[],cases:[]};
 const keys=['ArrowUp','ShiftLeft'];
 page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
 await page.setViewportSize({width:640,height:480});
 await page.addInitScript(()=>{window.__turnRows=[];let last=-1;const observe=()=>{const k=window.__kao;if(k?.scene==='level.01'&&k.state&&k.tick!==last){last=k.tick;window.__turnRows.push({tick:k.tick,state:k.state,controls:k.playerControls});}requestAnimationFrame(observe);};requestAnimationFrame(observe);});
 const sample=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,state:__kao.state,controls:__kao.playerControls}));
 try{
  page.setDefaultTimeout(20000);await page.goto('/');await page.locator('#begin').click();
  for(const film of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));await page.keyboard.press('Escape');}
  await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>__kao.scene==='level.01'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  report.initial=await sample();
  for(const motion of ['stp180','run180']){
   if(motion==='run180'){await page.keyboard.down('ArrowUp');await page.waitForFunction(()=>__kao.state.animation==='run');}
   const before=await sample();await page.keyboard.down('ShiftLeft');await page.waitForFunction(motion=>__kao.state.animation===motion,motion);
   const admitted=await sample();await page.keyboard.up('ShiftLeft');
   await page.waitForFunction(motion=>__kao.state.animation!==motion,motion);
   await page.keyboard.up('ArrowUp');await page.waitForFunction(()=>__kao.state.animation==='stop');
   report.cases.push({motion,before,admitted,after:await sample()});
  }
  await page.locator('#pause-button').click();report.paused=await sample();await page.waitForTimeout(150);expect(await sample()).toEqual(report.paused);
  report.rows=await page.evaluate(()=>window.__turnRows);
  for(const motion of ['stp180','run180']){
   const rows=report.rows.filter(r=>r.state.animation===motion),pairs=[];
   for(let i=1;i<rows.length;i++){const a=rows[i-1],b=rows[i],ticks=b.tick-a.tick;if(ticks>0&&ticks<=8)pairs.push({ticks,delta:(b.state.yawUnits-a.state.yawUnits)&65535});}
   expect(pairs.length,`${motion} observed consecutive yaw intervals`).toBeGreaterThanOrEqual(2);
   for(const pair of pairs)expect(pair.delta,`${motion} over${pair.ticks}ticks`).toBe((819*pair.ticks)&65535);
   report.cases.find(c=>c.motion===motion).observedYawPairs=pairs;
  }
  expect(report.paused.state.health).toBe(100);expect(report.paused.state.deathTicks).toBe(0);
  expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  await page.screenshot({path:'evidence/browser/player-turnaround-fixture.png'});
 }catch(error){report.failure=String(error);throw error;}finally{
  for(const key of keys)await page.keyboard.up(key).catch(()=>{});
  report.last=await sample().catch(()=>null);report.bundle=await page.locator('script[type="module"][src]').getAttribute('src').catch(()=>null);
  report.rows??=await page.evaluate(()=>window.__turnRows).catch(()=>[]);
  await fs.writeFile('evidence/browser/player-turnaround-fixture.json',JSON.stringify(report,null,2)+'\n');
 }
});
