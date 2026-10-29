import {test,expect} from '@playwright/test';
import fs from 'node:fs';
// PD092-PD095: idle level.01 state trace keyed by scene tick, for comparing builds.
const OUT=process.env.TRACE_OUT;
test('idle level.01 trace',async({page})=>{
  test.setTimeout(400000);const errors=[];page.on('pageerror',e=>errors.push(e.message));
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:30000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.evaluate(()=>{window.__trace=new Map();const s=()=>{const k=window.__kao;if(k.scene==='level.01'&&k.state&&k.mode==='playing'){const t=k.tick;if(!window.__trace.has(t))window.__trace.set(t,JSON.stringify({p:k.state,a:k.actors,v:k.vehicle,c:k.camera&&{p:k.camera.position,a:k.camera.angles},calls:k.rendering?.calls}));}requestAnimationFrame(s);};requestAnimationFrame(s);});
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:90000});
  for(let i=0;i<60;i++){if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    if(await page.evaluate(()=>window.__kao.tick>=3000))break;await page.waitForTimeout(1000);}
  const trace=await page.evaluate(()=>Object.fromEntries(window.__trace));
  fs.writeFileSync(OUT,JSON.stringify({bundle:await page.locator('script[type="module"][src]').getAttribute('src'),errors,trace}));
  expect(errors).toEqual([]);
});
