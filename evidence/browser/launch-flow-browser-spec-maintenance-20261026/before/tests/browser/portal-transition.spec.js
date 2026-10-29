import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {portalEntryFixture,portalCarriedHealthFixture,bonusHurtFixture,PORTAL_FIXTURE_SPAWN,PORTAL_FIXTURE_SETUP,PORTAL_CARRIED_HEALTH_SETUP,BONUS_HURT_FIXTURE_SETUP,BONUS_RETURN_TARGET,summarizePortalDeparture} from '../fixtures/portal-transition.js';

async function menu(page) {
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
}
async function read(page) {return page.evaluate(()=>({scene:window.__kao.scene,tick:window.__kao.tick,mode:window.__kao.mode,state:window.__kao.state,leave:window.__kao.playerLeave,phase:window.__kao.playerPhase,entryDispatch:window.__kao.entryDispatch,returnDispatch:window.__kao.returnDispatch,presentation:window.__kao.transitionPresentation,loading:!document.querySelector('#loading').hidden}));}
async function ticks(page,count) {
  const start=await read(page);
  await page.waitForFunction(({scene,tick,count})=>window.__kao.scene!==scene||window.__kao.tick>=tick+count,{scene:start.scene,tick:start.tick,count},{timeout:12000});
}
function yawError(target,current){return((target-current+32768)&65535)-32768;}
async function faceReturn(page,commands) {
  for(let attempt=0;attempt<4;attempt++){
    const before=await read(page), dx=BONUS_RETURN_TARGET[0]-before.state.x,dz=BONUS_RETURN_TARGET[1]-before.state.z;
    const target=(Math.round(Math.atan2(-dx,dz)*65536/(Math.PI*2))+65536)&65535;
    const error=yawError(target,before.state.yawUnits);
    if(Math.abs(error)<1500)return;
    const key=error>0?'ArrowRight':'ArrowLeft',started=Date.now(),startTick=before.tick;
    await page.keyboard.down(key);
    try{
      while(true){
        await page.waitForTimeout(24);
        const row=await read(page);
        if(row.scene!=='bonus.01'||row.state.health<=0||row.tick<startTick)throw new Error('Bonus return facing interrupted');
        const now=yawError(target,row.state.yawUnits);
        if(Math.abs(now)<=1200||Math.sign(now)!==Math.sign(error))break;
        if(Date.now()-started>10000||row.tick-startTick>400)throw new Error('Bonus return facing exceeded its input bound');
      }
    }finally{await page.keyboard.up(key);}
    await ticks(page,40);commands.push({kind:'face',key,target,before,after:await read(page)});
  }
  throw new Error('Bonus return facing did not converge');
}

for(const returnHealth of [100,35,65])test(`original portal departure and trusted bonus return retain ${returnHealth} health with one restored-tick dispatch`,async({page})=>{
  test.setTimeout(120000);await page.setViewportSize({width:640,height:480});
  const carriedHealth=returnHealth===65;
  const errors=[],missing=[],commands=[],fixtureResponses=[];let result=null;
  page.on('pageerror',e=>errors.push(e.message));
  page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
  page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  await page.route('**/assets/scenes/level.01.json',async route=>{
    const response=await route.fetch(),text=await response.text(),source=JSON.parse(text);
    fixtureResponses.push({sourceSha256:createHash('sha256').update(text).digest('hex'),originalSpawn:source.spawn.position,fixtureSpawn:[...PORTAL_FIXTURE_SPAWN],appendedInitialCommand:carriedHealth?PORTAL_CARRIED_HEALTH_SETUP:PORTAL_FIXTURE_SETUP});
    await route.fulfill({response,json:carriedHealth?portalCarriedHealthFixture(source):portalEntryFixture(source)});
  });
  if(returnHealth===35)await page.route('**/assets/scenes/bonus.01.json',async route=>{
    const response=await route.fetch(),text=await response.text();
    fixtureResponses.push({scene:'bonus.01',sourceSha256:createHash('sha256').update(text).digest('hex'),appendedInitialCommand:BONUS_HURT_FIXTURE_SETUP});
    await route.fulfill({response,json:bonusHurtFixture(JSON.parse(text))});
  });
  // This observer only copies detached diagnostics. It does not assign engine
  // state, invoke game methods, alter localStorage, or advance the game clock.
  await page.addInitScript(()=>{
    window.__portalTestRows=[];let previous='';
    const sample=()=>{
      const k=window.__kao;
      if(k?.state&&k.mode==='playing'&&document.querySelector('#loading')?.hidden){
        const key=`${k.scene}:${k.tick}:${k.playerLeave?.state}`;
        if(key!==previous&&window.__portalTestRows.length<6000){previous=key;window.__portalTestRows.push({scene:k.scene,tick:k.tick,state:k.state,leave:k.playerLeave,phase:k.playerPhase,entryDispatch:k.entryDispatch,returnDispatch:k.returnDispatch,presentation:k.transitionPresentation});}
      }
      requestAnimationFrame(sample);
    };requestAnimationFrame(sample);
  });
  try{
    await menu(page);
    await page.getByRole('button',{name:'NEW GAME',exact:true}).click();
    await page.getByRole('button',{name:'NORMAL',exact:true}).click();
    await page.waitForFunction(()=>window.__kao.scene==='bonus.01'&&window.__kao.state&&document.querySelector('#loading').hidden,{},{timeout:30000});
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.waitForFunction(health=>window.__kao.scene==='bonus.01'&&window.__kao.state.animation==='stop'&&window.__kao.state.health===health&&window.__kao.tick>=250,returnHealth);
    const bonus=await read(page);
    expect(bonus.state.health).toBe(returnHealth);expect(bonus.leave.state).toBe(0);expect(bonus.leave.renderScale).toBe(1);expect(bonus.leave.meshScale).toEqual([1,1,1]);
    expect(bonus.leave.parentArchive?.sceneId).toBe('level.01');
    expect(bonus.entryDispatch).toEqual({kind:'bonus',tick:0,nextTick:1,playerTick:1,
      phase:{phase:1,drawPhase:0,quarterStep:false},particleTick:0,nextCheckpointTick:125,
      healthDuringDispatch:carriedHealth?65:100,healthAfterDispatch:carriedHealth?65:100});
    await faceReturn(page,commands);
    const walkStart=await read(page);await page.keyboard.down('ArrowUp');
    try{
      await page.waitForFunction(start=>window.__kao.scene!=='bonus.01'||window.__kao.playerLeave?.transition?.kind==='next'||window.__kao.state?.health<=0||window.__kao.tick<start,walkStart.tick,{timeout:12000});
    }finally{await page.keyboard.up('ArrowUp');}
    commands.push({kind:'walk-return',key:'ArrowUp',before:walkStart,after:await read(page)});
    await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,{},{timeout:30000});
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    const returned=await read(page);await ticks(page,140);const settled=await read(page);
    const observed=await page.evaluate(()=>({rows:window.__portalTestRows,bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),status:document.querySelector('#status').innerText,pending:window.__kao.pendingSystems,unsupported:window.__kao.unsupportedEvents}));
    const entry=summarizePortalDeparture(observed.rows,'level.01','bonus'),back=summarizePortalDeparture(observed.rows,'bonus.01','next');
    result={bundle:observed.bundle,entry,back,bonus,returned,settled,rows:observed.rows,status:observed.status,pending:observed.pending,unsupported:observed.unsupported};
    for(const summary of [entry,back]){expect(summary.violations).toEqual([]);expect(summary.elapsedSamples).toBeGreaterThan(5);expect(summary.minimumScale).toBeLessThan(0.15);}
    const archive=bonus.leave.parentArchive;
    expect(archive.tick).toBeGreaterThanOrEqual(entry.transition.due);
    expect(archive.tick).toBeLessThanOrEqual(entry.transition.due+1);
    if(carriedHealth){
      expect(entry.transition.start).toBe(336);expect(entry.transition.due).toBe(461);expect(archive.tick).toBe(462);
      const parentRows=observed.rows.filter(r=>r.scene==='level.01'&&!r.returnDispatch);
      const hurtRows=parentRows.filter(r=>r.tick>320&&r.tick<=336);
      expect(hurtRows.length).toBeGreaterThan(0);
      for(const row of hurtRows){expect(row.state.health).toBe(65);expect(row.leave.transition).toBeNull();}
      //This departure starts in the established local phase. The source pull
      //summary verifies each observed interpolation, without inventing an
      //unmeasured final XYZ for the delayed fixture.
      expect(Object.values(archive.position).every(Number.isFinite)).toBe(true);
    }else{
      //Immediate reset-phase departure has122 pull steps at archive126;
      //its separate original-backed fixture proves this partial position.
      expect(archive.tick).toBe(126);
      expect(archive.position).toEqual({x:-1420.3226318359375,y:31.588947296142578,z:3008});
    }
    expect(returned.returnDispatch).toEqual({tick:archive.tick,nextTick:archive.tick+1,playerTick:archive.tick+1,phase:{phase:1,drawPhase:0,quarterStep:false},particleTick:archive.tick,healthDuringDispatch:100,returnedHealth:returnHealth});
    expect(returned.presentation.mask.start).toBe(archive.tick);expect(returned.presentation.mask.duration).toBe(125);
    expect(returned.leave.state).toBe(0);expect(returned.leave.renderScale).toBe(1);expect(returned.leave.meshScale).toEqual([1,1,1]);expect(returned.leave.parentArchive).toBe(null);
    expect(Math.hypot(returned.state.x-archive.position.x,returned.state.z-archive.position.z)).toBeLessThan(1);
    expect(returned.state.health).toBe(returnHealth);expect(settled.scene).toBe('level.01');expect(settled.state.health).toBe(returnHealth);expect(settled.state.y).toBe(PORTAL_FIXTURE_SPAWN[1]);expect(settled.state.fallTicks).toBe(0);expect(settled.leave.transition).toBe(null);
    expect(observed.pending).toEqual([]);expect(observed.unsupported).toEqual([]);expect(observed.status).toBe('');expect(errors).toEqual([]);expect(missing).toEqual([]);
  }finally{
    for(const key of ['ArrowUp','ArrowLeft','ArrowRight'])await page.keyboard.up(key).catch(()=>{});
    if(!result)result=await page.evaluate(()=>({bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),rows:window.__portalTestRows??[],last:window.__kao?{scene:window.__kao.scene,tick:window.__kao.tick,state:window.__kao.state,leave:window.__kao.playerLeave}:null})).catch(()=>null);
    await fs.mkdir('evidence/browser',{recursive:true});
    await fs.writeFile(`evidence/browser/portal-transition${carriedHealth?'-carried-health':returnHealth===35?'-damaged':''}.json`,JSON.stringify({scope:'Fresh isolated browser context; test-only Level1 response changes spawn.position and appends the original z_zone_z3.vEnableObjects(T) initialization command normally executed by the bypassed approach trigger. Original running vBonus/vNext scripts and bonus01 assets/spawn/progression are untouched. The35-health variant additionally schedules one original c_Denis.vHurt(65) command at tick320 in bonus initialization. The65-health variant preserves immediate floor support but disables the portal zone until its original vEnable(T):84 command at336, after c_Denis.vHurt(35):80 at320; delaying floor support instead would make the isolated spawn fall. Bonus entry and return must both carry65 health. Trusted keyboard movement crosses the original return zone. Detached diagnostics verify entry bootstrap, restored update and carried health. This is not an earned bonus entrance/completion, a matched native visual trace, or full campaign progression.',returnHealth,fixtureResponses,commands,result,errors,missing},null,2));
  }
});
