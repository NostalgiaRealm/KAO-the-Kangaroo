import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {checkpointRetryFixture,CHECKPOINT_RETRY_COMMAND,CHECKPOINT_RETRY_DAMAGE_TICK,CHECKPOINT_RETRY_SCOPE} from '../fixtures/checkpoint-retry.js';

async function startNormal(page){
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();
  await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await expect(page.locator('#view')).toBeFocused();
}

for(const withCheckpoint of [false,true])test(`production retry ${withCheckpoint?'retains the nonzero Enter checkpoint draw until the next real update':'bootstraps the automatic tick0 archive once without a placed flag'}`,async({page})=>{
  test.setTimeout(45000);await page.setViewportSize({width:640,height:480});
  const errors=[],missing=[],responses=[];let result=null;
  page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
  page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  await page.route('**/assets/scenes/level.01.json',async route=>{
    const response=await route.fetch(),text=await response.text();
    responses.push({sourceSha256:createHash('sha256').update(text).digest('hex'),appendedInitialCommand:CHECKPOINT_RETRY_COMMAND});
    await route.fulfill({response,json:checkpointRetryFixture(JSON.parse(text))});
  });
  await page.addInitScript(()=>{
    //Observe detached public getters only. Do not call engine methods, assign
    //runtime state, modify the clock, or replace requestAnimationFrame.
    const observed=window.__retryTest={rows:[],startedAt:null,firstRetry:null,done:null,error:null};
    let previous='';
    const sample=()=>{
      const k=window.__kao;
      if(k?.scene==='level.01'&&k.state&&document.querySelector('#loading')?.hidden){
        if(observed.startedAt===null&&k.mode!=='playing'){requestAnimationFrame(sample);return;}
        observed.startedAt??=performance.now();
        if(k.mode!=='playing'){observed.error=`Retry scene stopped: ${k.mode} ${document.querySelector('#status')?.textContent}`;return;}
        const retry=k.retryDispatch,phase=k.playerPhase,key=`${k.tick}:${retry?.tick??'-'}:${!!k.retryPresentation}`;
        if(key!==previous){
          previous=key;const particles=k.particles;
          const row={wallMilliseconds:performance.now()-observed.startedAt,tick:k.tick,state:k.state,phase,
            particles:{simulationTick:particles.simulationTick,renderBatch:particles.renderBatch},
            entry:k.entryDispatch,retry,retryPresentation:k.retryPresentation,checkpoint:k.checkpointDispatch,lifecycle:k.lifecycle,
            audioMilliseconds:k.audio.timeMilliseconds};
          observed.rows.push(row);
          if(retry&&!observed.firstRetry)observed.firstRetry=row;
          if(retry&&k.tick>=retry.nextTick+8){observed.done=row;return;}
        }
        if(performance.now()-observed.startedAt>18000){observed.error='Retry did not finish within18seconds of gameplay';return;}
      }
      requestAnimationFrame(sample);
    };requestAnimationFrame(sample);
  });
  try{
    await startNormal(page);
    if(withCheckpoint){
      await page.keyboard.down('Enter');
      try{await page.waitForFunction(()=>!!window.__kao.checkpointDispatch,null,{timeout:2500});}
      finally{await page.keyboard.up('Enter');}
      const checkpoint=await page.evaluate(()=>window.__kao.checkpointDispatch);
      expect(checkpoint.tick).toBeGreaterThan(0);expect(checkpoint.tick).toBeLessThan(CHECKPOINT_RETRY_DAMAGE_TICK);
      expect(checkpoint.tick%4).toBe(0);expect(checkpoint.countAfter).toBe(0);
    }
    await page.waitForFunction(()=>window.__retryTest.done||window.__retryTest.error,null,{timeout:20000});
    result=await page.evaluate(()=>({...window.__retryTest,bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),status:document.querySelector('#status').textContent,unsupported:window.__kao.unsupportedEvents}));
    expect(result.error).toBeNull();expect(result.done).not.toBeNull();expect(responses).toHaveLength(1);
    const first=result.firstRetry,d=first.retry,before=result.rows.filter(r=>!r.retry),dead=before.filter(r=>r.state.health===0);
    expect(before[0].entry).toEqual({kind:'main',tick:0,nextTick:1,playerTick:1,
      phase:{phase:1,drawPhase:0,quarterStep:false},particleTick:0,nextCheckpointTick:125,
      healthDuringDispatch:100,healthAfterDispatch:100});
    expect(dead.length).toBeGreaterThan(5);expect(dead[0].tick).toBeGreaterThanOrEqual(CHECKPOINT_RETRY_DAMAGE_TICK+1);
    expect(dead[0].tick-dead[0].state.deathTicks).toBe(CHECKPOINT_RETRY_DAMAGE_TICK);
    expect(before.filter(r=>r.tick<=CHECKPOINT_RETRY_DAMAGE_TICK).every(r=>r.state.health===100)).toBe(true);
    expect(first.tick).toBe(d.nextTick);expect(d.nextTick).toBe(d.tick+1);expect(d.playerTick).toBe(d.nextTick);
    expect(first.state.health).toBe(100);expect(first.state.deathTicks).toBe(0);expect(first.state.lives).toBe(2);
    expect(first.particles.simulationTick).toBe(d.particleTick);
    expect(d.bootstrap).toBe(!withCheckpoint);expect(d.retainedDraw).toBe(withCheckpoint);
    if(withCheckpoint){
      expect(d.tick).toBe(first.checkpoint.tick);expect(first.lifecycle.checkpointTick).toBe(d.tick);
      expect(first.lifecycle.lastLoadTick).toBe(d.tick);expect(first.state.checkpoints).toBe(0);
      expect(d.phase.phase).toBe(0);expect(d.phase.quarterStep).toBe(false);expect(first.phase).toEqual(d.phase);
      expect(d.particleTick).toBe(d.tick-1);
      expect(first.retryPresentation).not.toBeNull();
      const r=first.retryPresentation.retained;
      expect(first.retryPresentation.meshPosition).toEqual([r.position.x,r.position.y,r.position.z]);
      expect(first.retryPresentation.visual.source).toBe(r.sourceAnimation);expect(first.retryPresentation.visual.target).toBe(r.animation);
    }else{
      expect(d.tick).toBe(0);expect(first.lifecycle.checkpointTick).toBe(0);expect(first.lifecycle.lastLoadTick).toBe(0);expect(first.state.checkpoints).toBe(1);
      expect(first.checkpoint).toBeNull();
      expect(d.phase).toEqual({phase:1,drawPhase:0,quarterStep:false});expect(first.phase).toEqual(d.phase);
      expect(d.particleTick).toBe(0);expect(first.retryPresentation).toBeNull();
    }
    const resumed=result.rows.filter(r=>r.retry&&r.tick>d.nextTick);
    expect(resumed.length).toBeGreaterThan(0);
    for(const row of resumed){
      //A displayed frame can contain several8ms updates. Check the exact
      //phase from observed dispatch count instead of requiring a60Hz sample.
      const updates=row.tick-d.nextTick+(d.bootstrap?1:0);
      expect(row.phase.phase).toBe((updates-1)%4+1);expect(row.phase.drawPhase).toBe((updates-1)%4);
      expect(row.phase.quarterStep).toBe(updates>4&&(updates-1)%4===0);
      expect(row.retryPresentation).toBeNull();expect(row.particles.simulationTick).toBe(row.tick-1);
      expect(row.state.health).toBe(100);expect(row.state.lives).toBe(2);
    }
    expect(result.status).toBe('');expect(result.unsupported).toEqual([]);expect(errors).toEqual([]);expect(missing).toEqual([]);
  }finally{
    await page.keyboard.up('Enter').catch(()=>{});
    if(!result)result=await page.evaluate(()=>({...window.__retryTest,bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),last:{scene:window.__kao?.scene,mode:window.__kao?.mode,tick:window.__kao?.tick,state:window.__kao?.state,status:document.querySelector('#status')?.textContent}})).catch(()=>null);
    await fs.mkdir('evidence/browser',{recursive:true});
    await fs.writeFile(`evidence/browser/checkpoint-retry-${withCheckpoint?'nonzero':'zero'}.json`,JSON.stringify({scope:CHECKPOINT_RETRY_SCOPE,withCheckpoint,damageTick:CHECKPOINT_RETRY_DAMAGE_TICK,responses,result,errors,missing},null,2));
  }
});
