import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

async function menu(page) {
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
}
async function ready(page) {
  await page.waitForFunction(()=>window.__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
}
test('checkpoint, map rollback, named save and Continue persist with original entry resets',async({page})=>{
  const errors=[];page.on('pageerror',e=>errors.push(e.message));await menu(page);
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();await ready(page);
  await page.screenshot({path:'evidence/browser/level01-spawn-4x3.png'});
  const audio=await page.evaluate(()=>({listener:window.__kao.audioListener,state:window.__kao.state}));
  expect(audio.listener).toEqual({position:[Math.fround(audio.state.x),Math.fround(audio.state.y+100),Math.fround(audio.state.z)],yawUnits:audio.state.yawUnits});
  await expect(page.locator('#view')).toBeFocused();
  await page.keyboard.down('Enter');await expect.poll(()=>page.evaluate(()=>window.__kao.state.checkpoints)).toBe(0);await page.keyboard.up('Enter');
  await expect(page.locator('#inventory-hud')).toHaveAttribute('aria-label',/checkpoints 0/);
  const checkpoint=await page.evaluate(()=>window.__kao.checkpointDispatch);
  expect(checkpoint.tick).toBeGreaterThan(checkpoint.admissionTick);expect(checkpoint.tick-checkpoint.admissionTick).toBeLessThanOrEqual(4);expect(checkpoint.tick%4).toBe(0);
  expect(checkpoint.playerTick).toBe(checkpoint.tick);expect(checkpoint.archiveTick).toBe(checkpoint.tick);expect(checkpoint.archiveSceneTick).toBe(checkpoint.tick);
  expect(checkpoint.countBefore).toBe(1);expect(checkpoint.countAfter).toBe(0);expect(checkpoint.cooldown).toBe(checkpoint.admissionTick+125);
  await fs.writeFile('evidence/browser/checkpoint-dispatch.json',JSON.stringify({scope:'Fresh Normal game and trusted Enter. Read-only dispatch record verifies deferred prephysics capture and inventory/cooldown order in the integrated browser.',bundle:await page.locator('script[type="module"][src]').getAttribute('src'),checkpoint},null,2));
  await page.keyboard.down('Numpad0');await expect.poll(()=>page.evaluate(()=>window.__kao.camera.lookTicks)).toBe(32);await page.keyboard.up('Numpad0');
  await page.locator('#pause-button').click();await page.locator('#back-map').click();
  await expect(page.locator('#world-map')).toBeVisible();
  expect(await page.evaluate(()=>window.__kao.map.unlocked.filter(Boolean).length)).toBe(1);
  await page.screenshot({path:'evidence/browser/world-map.png'});
  await page.getByRole('button',{name:'Menu',exact:true}).click();await page.locator('#save-slot').click();
  await page.getByRole('button',{name:'Slot 1: EMPTY SLOT',exact:true}).click();await expect(page.locator('#save-slots')).not.toBeVisible();
  await expect(page.locator('#pause')).not.toBeVisible();
  await page.getByRole('button',{name:'Menu',exact:true}).click();
  await page.locator('#back-menu').click();await expect(page.locator('#menu')).toBeVisible();
  await expect(page.getByRole('button',{name:'CONTINUE',exact:true})).toBeEnabled();await expect(page.getByRole('button',{name:'LOAD GAME',exact:true})).toBeEnabled();
  await menu(page);await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await expect(page.locator('#world-map')).toBeVisible();
  await page.getByRole('button',{name:'Start LEVEL.01',exact:true}).click();await ready(page);
  expect(await page.evaluate(()=>window.__kao.state.checkpoints)).toBe(1);expect(await page.evaluate(()=>window.__kao.state.health)).toBe(100);
  expect(errors).toEqual([]);
});

test('repeated ordinary gameplay entry releases hero props and graphics resources',async({page})=>{
  const errors=[],rows=[];page.on('pageerror',e=>errors.push(e.message));await menu(page);
  const saveReport=()=>fs.writeFile('evidence/browser/gameplay-load-resources.json',JSON.stringify({scope:'Five normal UI entries to Level1 with Back to Map between entries. Immediate scene-resource/owner release and bounded3-second resumed WebAudio settlement are separate; Chromium counters, not a heap profiler or campaign route.',rows,errors},null,2));
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  for(let cycle=0;cycle<5;cycle++){
    await ready(page);await page.locator('#pause-button').click();
    rows.push({cycle,...await page.evaluate(()=>({tick:window.__kao.tick,resources:{...window.__kao.resources},audio:window.__kao.audio}))});
    await page.locator('#back-map').click();await expect(page.locator('#world-map')).toBeVisible();
    rows.at(-1).afterDisposal=await page.evaluate(()=>({resources:{...window.__kao.resources},audio:window.__kao.audio}));
    //The map becomes visible before asynchronous AudioContext.resume settles.
    //Completed short-cue history and native orphan voices can still await
    //onended while suspended; do not truncate their valid pending delivery.
    const settlementStarted=Date.now();
    try{
      await expect.poll(()=>page.evaluate(()=>({state:window.__kao.audio.state,voices:window.__kao.audio.voices})),{timeout:3000}).toEqual({state:'running',voices:0});
    }finally{
      rows.at(-1).settlementMilliseconds=Date.now()-settlementStarted;
      rows.at(-1).settledAfterDisposal=await page.evaluate(()=>({resources:{...window.__kao.resources},audio:window.__kao.audio}));
      await saveReport(); //Retain exact state if settlement fails, too.
    }
    if(cycle<4)await page.getByRole('button',{name:'Start LEVEL.01',exact:true}).click();
  }
  await saveReport();
  // GPU uploads are lazy: animated pickup frames can differ at the entry
  // sample. The empty map baseline after full scene disposal is decisive.
  for(const row of rows){expect(row.afterDisposal.resources).toEqual({geometries:0,textures:0});expect(row.afterDisposal.audio.owners).toBe(0);expect(row.afterDisposal.audio.emitters).toBe(0);expect(row.settledAfterDisposal.audio.state).toBe('running');expect(row.settledAfterDisposal.audio.voices).toBe(0);expect(row.settledAfterDisposal.audio.physical).toBe(0);expect(row.audio.owners).toBe(1);expect(row.audio.physical).toBeLessThanOrEqual(32);expect(row.settledAfterDisposal.audio.buffers).toBe(row.audio.buffers);}
  for(const row of rows.slice(1))expect(row.audio.buffers).toBe(rows[0].audio.buffers);
  expect(errors).toEqual([]);
});
