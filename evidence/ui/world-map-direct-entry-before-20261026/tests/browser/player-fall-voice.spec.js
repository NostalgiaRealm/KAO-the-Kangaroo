import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

test.use({trace:'off'});
test('ordinary fall from the Level2 controlled support produces the native cue and keeps the camera endpoint',async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const report={scope:'Controlled Level2 save and spawn-only asset fixture on the previously observed first-stump support. Ordinary menu and forward/release controls produce the fall; all geometry, scripts, enemies and systems are production inputs. Read-only scene/camera/sound/WebAudio observations; no live player, animation, health, clock or runtime writes. Bounded falling-audio and camera integration, not earned progression, full-level completion or audible/native audiovisual parity.',errors:[],missing:[],rows:[]};
  page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  await page.route('**/assets/scenes/level.02.json',async route=>{
    const response=await route.fetch(),text=await response.text(),source=JSON.parse(text),modified=structuredClone(source);
    modified.spawn.position=[499.0793151855469,-338.6210021972656,1746.53173828125];modified.spawn.rotationRaw[1]=39560;
    assert.deepEqual({...modified,spawn:source.spawn},source);
    assert.deepEqual({...modified.spawn,position:source.spawn.position,rotationRaw:source.spawn.rotationRaw},source.spawn);
    assert.deepEqual([modified.spawn.rotationRaw[0],modified.spawn.rotationRaw[2]],[source.spawn.rotationRaw[0],source.spawn.rotationRaw[2]]);
    Object.assign(report,{sceneSourceSha256:createHash('sha256').update(text).digest('hex'),originalSpawn:source.spawn,fixtureSpawn:modified.spawn,changedFields:['spawn.position','spawn.rotationRaw[1]']});
    await route.fulfill({response,json:modified});
  });
  const state=createNativeCampaign();state.currentLevel=1;state.levels[1].unlocked=1;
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
    await page.getByRole('button',{name:'Start LEVEL.02',exact:true}).click();
    await page.waitForFunction(()=>__kao.scene==='level.02'&&__kao.state&&document.querySelector('#loading').hidden);
    if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
    await page.waitForFunction(()=>__kao.tick>=300&&__kao.state.animation==='stop');
    cdp=await page.context().newCDPSession(page);
    async function closureObject(getterName,pattern){
      const getter=await cdp.send('Runtime.evaluate',{expression:`Object.getOwnPropertyDescriptor(__kao,${JSON.stringify(getterName)}).get`});
      const name=pattern.exec(getter.result.description)?.[1];if(!name)throw Error(`${getterName} getter shape changed`);
      const props=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
      const scopes=await cdp.send('Runtime.getProperties',{objectId:props.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
      for(const scope of scopes.result.filter(p=>p.value?.objectId)){
        const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
        const variable=variables.result.find(v=>v.name===name&&v.value?.objectId);if(variable)return variable.value.objectId;
      }
      throw Error(`${getterName} closure missing`);
    }
    const sceneId=await closureObject('scene',/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/);
    const audioId=await closureObject('audio',/voices:\s*([A-Za-z_$][\w$]*)\.voices/);
    const readAudio=async()=>{
      const result=await cdp.send('Runtime.callFunctionOn',{objectId:audioId,returnByValue:true,functionDeclaration:`function(){
        return {contextState:this.context.state,sampleRate:this.context.sampleRate,currentTime:this.context.currentTime,
          voices:[...this.voices.values()].filter(v=>v.descriptor.sample==='engine/fall').map(v=>({
            id:v.descriptor.id,sample:v.descriptor.sample,url:v.descriptor.url,loop:v.source.loop,
            buffer:{sampleRate:v.source.buffer.sampleRate,duration:v.source.buffer.duration,channels:v.source.buffer.numberOfChannels},
            leftGain:v.left.gain.value,rightGain:v.right.gain.value,playbackRate:v.source.playbackRate.value,startTime:v.startTime}))};
      }`});
      if(result.exceptionDetails)throw Error('Read-only WebAudio observation failed');return result.result.value;
    };
    const read=async()=>{
      const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,returnByValue:true,functionDeclaration:`function(){
        const p=this.events.player,v=p.fallVoice,c=this.followCamera;
        return {tick:__kao.tick,scene:this.id,state:__kao.state,outputSampleRate:__kao.outputSampleRate,
          grounded:p.grounded,floorQueryFound:p.floorQueryFound,kill:p.cameraKillLatched,kill2:p.cameraKill2Latched,
          endpoint:{...c.endpoint},target:{...c.target},voice:v?{...v.capture(),active:v.active}:null,
          sounds:[...this.sounds.active.values()].filter(v=>v.sample==='engine/fall'),
          physical:[...this.sounds.runtime.physical.values()].filter(v=>v.descriptor.sample==='engine/fall')};
      }`});
      if(result.exceptionDetails)throw Error('Read-only scene observation failed');return result.result.value;
    };
    report.before=await read();expect(report.before.grounded).toBe(true);expect(report.before.floorQueryFound).toBe(true);expect(report.before.voice.attempted).toBe(false);
    await page.keyboard.down('ArrowUp');
    const edgeDeadline=Date.now()+5000;
    while(Date.now()<edgeDeadline){
      const row=await read();report.rows.push(row);
      if(!row.floorQueryFound){report.edge=row;break;}
      if(row.state.health<100||row.tick>report.before.tick+350)throw Error('Controlled support departure failed');
      await page.waitForTimeout(16);
    }
    await page.keyboard.up('ArrowUp');expect(report.edge).toBeTruthy();
    const deadline=Date.now()+5000;
    while(Date.now()<deadline){
      const row=await read();row.webAudio=await readAudio();report.rows.push(row);
      const output=row.webAudio.voices[0];
      // A decoded source can exist before its scheduled presentation starts.
      if(row.voice?.active&&row.physical.length&&output&&row.webAudio.currentTime>=output.startTime&&output.leftGain+output.rightGain>0)break;
      if(row.state.health<100||row.state.lives<3||row.tick>report.edge.tick+250)throw Error('Unexpected damage or recovery before the falling cue');
      await page.waitForTimeout(16);
    }
    const started=report.rows.at(-1);expect(started.state.animation).toBe('fly');expect(started.voice.active).toBe(true);
    expect(started.floorQueryFound).toBe(false);expect(started.kill2).toBe(false);
    expect(started.sounds).toHaveLength(1);expect(started.sounds[0]).toMatchObject({sample:'engine/fall',near:512,far:1024,loop:false});
    expect(started.physical).toHaveLength(1);expect(started.physical[0].descriptor.url).toMatch(/engine\/fall\.wav$/);
    expect(started.webAudio.contextState).toBe('running');expect(started.webAudio.voices).toHaveLength(1);
    const output=started.webAudio.voices[0];expect(output.loop).toBe(false);expect(output.buffer.channels).toBe(1);
    expect(output.buffer.duration).toBeCloseTo(43520/22050,4);expect(output.buffer.sampleRate).toBe(started.outputSampleRate);
    expect(output.leftGain+output.rightGain).toBeGreaterThan(0);expect(output.playbackRate).toBe(1);
    await page.waitForFunction(tick=>__kao.tick>=tick+12,started.tick);
    report.later=await read();expect(report.later.endpoint).toEqual(started.endpoint);
    expect(report.later.target.y).toBeLessThan(started.target.y);expect(report.later.state.health).toBe(100);
    await page.locator('#pause-button').click();report.paused=await read();
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
    await page.screenshot({path:'evidence/browser/player-fall-voice.png'});
  } catch(error){report.failure=String(error);throw error;} finally {
    await page.keyboard.up('ArrowUp').catch(()=>{});await cdp?.detach().catch(()=>{});
    await fs.writeFile('evidence/browser/player-fall-voice.json',JSON.stringify(report,null,2)+'\n');
  }
});
