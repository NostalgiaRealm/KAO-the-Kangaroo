import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

test.use({trace:'off'});
test('ordinary backward fall produces the native cue and keeps the camera endpoint',async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const report={scope:'Controlled Level28 save fixture and ordinary UI/backward keyboard input off the authored starting platform. Read-only scene/camera/sound observations; no player, animation, health, clock or runtime writes. Bounded falling-audio and camera integration, not earned progression or audible/native audiovisual parity.',errors:[],missing:[],rows:[]};
  page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  const state=createNativeCampaign();state.currentLevel=27;state.levels[27].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
  await page.addInitScript(record=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record})),record);
  let cdp;
  try {
    await page.goto('/');report.bundle=await page.locator('script[type="module"][src]').getAttribute('src');
    await page.locator('#begin').click();
    await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
    await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
    await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
    await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
    await page.getByRole('button',{name:'Start LEVEL.28',exact:true}).click();
    await page.waitForFunction(()=>__kao.scene==='level.28'&&__kao.state&&document.querySelector('#loading').hidden);
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.waitForFunction(()=>__kao.tick>=250&&__kao.state.animation==='stop');
    cdp=await page.context().newCDPSession(page);
    const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
    const name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];
    if(!name)throw Error('Scene getter shape changed');
    const props=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
    const scopes=await cdp.send('Runtime.getProperties',{objectId:props.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
    let sceneId;
    for(const scope of scopes.result.filter(p=>p.value?.objectId)){
      const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
      const variable=variables.result.find(v=>v.name===name&&v.value?.objectId);if(variable){sceneId=variable.value.objectId;break;}
    }
    if(!sceneId)throw Error('Scene closure missing');
    const read=async()=>{
      const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,returnByValue:true,functionDeclaration:`function(){
        const p=this.events.player,v=p.fallVoice,c=this.followCamera;
        return {tick:__kao.tick,scene:this.id,state:__kao.state,outputSampleRate:__kao.outputSampleRate,
          floorQueryFound:p.floorQueryFound,kill:p.cameraKillLatched,kill2:p.cameraKill2Latched,
          endpoint:{...c.endpoint},target:{...c.target},voice:v?{...v.capture(),active:v.active}:null,
          sounds:[...this.sounds.active.values()].filter(v=>v.sample==='engine/fall'),
          physical:[...this.sounds.runtime.physical.values()].filter(v=>v.descriptor.sample==='engine/fall')};
      }`});
      if(result.exceptionDetails)throw Error('Read-only scene observation failed');return result.result.value;
    };
    report.before=await read();expect(report.before.endpoint.y).toBe(189);expect(report.before.voice.attempted).toBe(false);
    await page.keyboard.down('ArrowDown');
    const deadline=Date.now()+8000;
    while(Date.now()<deadline){
      const row=await read();report.rows.push(row);
      if(row.voice?.active&&row.physical.length)break;
      if(row.state.health<=0||row.state.lives<3)throw Error('Unexpected death or retry before the falling cue');
      await page.waitForTimeout(32);
    }
    await page.keyboard.up('ArrowDown');
    const started=report.rows.at(-1);expect(started.state.animation).toBe('fly');expect(started.voice.active).toBe(true);
    expect(started.floorQueryFound).toBe(false);expect(started.kill2).toBe(false);
    expect(started.sounds).toHaveLength(1);expect(started.sounds[0]).toMatchObject({sample:'engine/fall',near:512,far:1024,loop:false});
    expect(started.physical).toHaveLength(1);expect(started.physical[0].descriptor.url).toMatch(/engine\/fall\.wav$/);
    await page.waitForFunction(tick=>__kao.tick>=tick+12,started.tick);
    report.later=await read();expect(report.later.endpoint).toEqual(started.endpoint);
    expect(report.later.target.y).toBeLessThan(started.target.y);expect(report.later.state.health).toBe(100);
    await page.locator('#pause-button').click();report.paused=await read();
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
    await page.screenshot({path:'evidence/browser/player-fall-voice.png'});
  } finally {
    await page.keyboard.up('ArrowDown').catch(()=>{});await cdp?.detach().catch(()=>{});
    await fs.writeFile('evidence/browser/player-fall-voice.json',JSON.stringify(report,null,2)+'\n');
  }
});
