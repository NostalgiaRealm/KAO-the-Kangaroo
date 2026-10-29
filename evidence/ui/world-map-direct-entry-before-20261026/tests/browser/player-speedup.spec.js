import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';
import assert from 'node:assert/strict';

test('authored Level18 speed pickup powers movement, pauses, and expires through normal input',async({page})=>{
  const report={scope:'Synthetic Normal current-save selects Level18, with only the scene spawn moved to the authored Level18 type9 pickup. Pickup record, model roots, scripts, enemies and timers are untouched. Trusted keys and UI exercise power, pause and expiry; detached observations do not modify gameplay state. Not an earned route or native pixel/audio comparison.',errors:[],missing:[]};
  page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  await page.setViewportSize({width:640,height:480});
  await page.route('**/assets/scenes/level.18.json',async route=>{
    const response=await route.fetch(),text=await response.text(),scene=JSON.parse(text);
    report.sourceSha256=createHash('sha256').update(text).digest('hex');report.originalSpawn=structuredClone(scene.spawn);
    report.pickup=scene.bonuses[78];expect(report.pickup.type).toBe(9);
    scene.spawn.position=[report.pickup.position[0],-166.78338623046875,report.pickup.position[2]];
    scene.spawn.rotationRaw[1]=32768;report.fixtureSpawn=structuredClone(scene.spawn);
    assert.deepEqual({...scene,spawn:report.originalSpawn},JSON.parse(text));report.changedFields=['spawn.position','spawn.rotationRaw[1]'];
    await route.fulfill({response,json:scene});
  });
  const campaign=createNativeCampaign();campaign.currentLevel=17;campaign.levels[17].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(campaign)]};
  await page.addInitScript(record=>{localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record}));window.__speedRows=[];let last=-1;function sample(){const k=window.__kao;if(k?.scene==='level.18'&&k.state&&k.tick!==last){last=k.tick;window.__speedRows.push({tick:k.tick,state:k.state});}requestAnimationFrame(sample);}requestAnimationFrame(sample);},record);
  const sample=()=>page.evaluate(()=>({tick:__kao.tick,state:__kao.state,mode:__kao.mode}));
  async function move(expected){
    await page.keyboard.down('ArrowUp');
    try{await page.waitForFunction(name=>__kao.state.animation===name,expected);const start=await sample();
      await page.waitForFunction(t=>__kao.tick>=t+60,start.tick);const end=await sample();
      return{start,end,distance:Math.hypot(end.state.x-start.state.x,end.state.z-start.state.z),ticks:end.tick-start.tick};
    }finally{await page.keyboard.up('ArrowUp');}
  }
  try{
    page.setDefaultTimeout(25000);await page.goto('/');await page.locator('#begin').click();
    for(const film of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));await page.keyboard.press('Escape');}
    await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.keyboard.press('Escape');await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.getByRole('button',{name:'Start LEVEL.18',exact:true}).click();
    await page.waitForFunction(()=>__kao.scene==='level.18'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    report.powered=await move('speedup');await page.waitForFunction(()=>__kao.state.animation==='stop');
    await page.locator('#pause-button').click();report.paused=await sample();await page.waitForTimeout(250);
    expect(await sample()).toEqual(report.paused);await page.locator('#resume').click();
    await page.waitForFunction(()=>__kao.tick>=1000);
    report.expired=await move('run');await page.locator('#pause-button').click();
    report.final=await sample();report.rows=await page.evaluate(()=>window.__speedRows);
    const poweredRate=report.powered.distance/report.powered.ticks,ordinaryRate=report.expired.distance/report.expired.ticks;
    expect(poweredRate).toBeGreaterThan(ordinaryRate*1.3);
    expect(report.rows.filter(r=>r.tick>=1000).every(r=>r.state.animation!=='speedup')).toBe(true);
    expect(report.final.state.health).toBe(100);expect(report.final.state.deathTicks).toBe(0);
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
    await page.screenshot({path:'evidence/browser/player-speedup-fixture.png'});
  }catch(error){report.failure=String(error);throw error;}finally{
    report.last=await sample().catch(()=>null);
    report.bundle=await page.locator('script[type="module"][src]').getAttribute('src').catch(()=>null);
    report.rows??=await page.evaluate(()=>window.__speedRows).catch(()=>[]);
    await fs.writeFile('evidence/browser/player-speedup-fixture.json',JSON.stringify(report,null,2)+'\n');
  }
});
