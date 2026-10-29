import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

test('Level5 material5 chute accepts an ordinary walk without selecting ice animation',async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const report={scope:'Isolated synthetic Normal current-save selecting Level5. The scene response changes only spawn position and yaw to the supported plateau before the chute; original geometry, programs, material flags and gameplay systems remain intact. Trusted ArrowUp walks off the edge. Detached RAF observations check the production transition from ordinary movement to snowboarding. This is not earned entry, a complete chute route, or native pixel parity.',errors:[],missing:[]};
  page.on('pageerror',e=>report.errors.push(e.message));
  page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  await page.route('**/assets/scenes/level.05.json',async route=>{
    const response=await route.fetch(),text=await response.text(),source=JSON.parse(text);
    report.sceneSourceSha256=createHash('sha256').update(text).digest('hex');
    report.originalSpawn=structuredClone(source.spawn);
    source.spawn.position=[-2300,-32,-2993];source.spawn.rotationRaw[1]=16384;
    report.fixtureSpawn=structuredClone(source.spawn);await route.fulfill({response,json:source});
  });
  const state=createNativeCampaign();state.currentLevel=4;state.levels[4].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
  await page.addInitScript(record=>{
    localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record}));
    window.__descentRows=[];let previous=-1;
    function sample(){const k=window.__kao;if(k?.scene==='level.05'&&k.state&&k.tick!==previous){previous=k.tick;window.__descentRows.push({tick:k.tick,state:k.state,phase:k.playerPhase});}requestAnimationFrame(sample);}requestAnimationFrame(sample);
  },record);
  try{
    await page.goto('/');await page.locator('#begin').click();
    for(const film of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));await page.keyboard.press('Escape');}
    await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.keyboard.press('Escape');await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
    await page.getByRole('button',{name:'Start LEVEL.05',exact:true}).click();
    await page.waitForFunction(()=>__kao.scene==='level.05'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    report.start=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state}));
    await page.keyboard.down('ArrowUp');
    try{
      await page.waitForFunction(start=>__kao.state.animation==='snowbord'||__kao.tick>=start+500||__kao.state.health<=0,report.start.tick);
    }finally{await page.keyboard.up('ArrowUp');}
    await page.locator('#pause-button').click();
    report.end=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents}));
    report.rows=await page.evaluate(()=>window.__descentRows);
    await page.screenshot({path:'evidence/browser/level05-descent-fixture.png'});
    expect(report.rows.some(r=>r.state.animation==='ice')).toBe(false);
    expect(report.rows.some(r=>r.state.animation==='snowbord')).toBe(true);
    expect(report.end.state.y).toBeLessThan(-1800);expect(report.end.state.health).toBe(100);
    expect(report.end.pending).toEqual([]);expect(report.end.unsupported).toEqual([]);
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  }finally{
    report.bundle=await page.evaluate(()=>document.querySelector('script[type="module"][src]')?.getAttribute('src')).catch(()=>null);
    report.rows??=await page.evaluate(()=>window.__descentRows).catch(()=>[]);
    await fs.writeFile('evidence/browser/level05-descent-fixture.json',JSON.stringify(report,null,2)+'\n');
  }
});
