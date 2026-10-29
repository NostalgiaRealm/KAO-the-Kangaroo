import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

test.use({trace:'off'});
test('ordinary cube pushing and jumping produce the native action sounds',async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const report={scope:'Controlled Level23 save and spawn-only fixture beside original cube350040. Ordinary menu, forward, release and jump controls; unchanged geometry, scripts and enemies. Read-only scene and WebAudio observations. No live state writes, earned progression, full-course, speaker recording or native audible parity claim',errors:[],missing:[],rows:[]};
  page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  await page.route('**/assets/scenes/level.23.json',async route=>{
    const response=await route.fetch(),text=await response.text(),source=JSON.parse(text),modified=structuredClone(source);
    modified.spawn.position=[35,-1017.19189453125,95];modified.spawn.rotationRaw[1]=16384;
    assert.deepEqual({...modified,spawn:source.spawn},source);
    assert.deepEqual({...modified.spawn,position:source.spawn.position,rotationRaw:source.spawn.rotationRaw},source.spawn);
    assert.deepEqual([modified.spawn.rotationRaw[0],modified.spawn.rotationRaw[2]],[source.spawn.rotationRaw[0],source.spawn.rotationRaw[2]]);
    Object.assign(report,{sceneSourceSha256:createHash('sha256').update(text).digest('hex'),originalSpawn:source.spawn,fixtureSpawn:modified.spawn,changedFields:['spawn.position','spawn.rotationRaw[1]']});
    await route.fulfill({response,json:modified});
  });
  const state=createNativeCampaign();state.currentLevel=22;state.levels[22].unlocked=1;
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
    await page.getByRole('button',{name:'Start LEVEL.23',exact:true}).click();
    await page.waitForFunction(()=>__kao.scene==='level.23'&&__kao.state&&document.querySelector('#loading').hidden);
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
          voices:[...this.voices.values()].filter(v=>['engine/push','engine/impact'].includes(v.descriptor.sample)).map(v=>({
            id:v.descriptor.id,sample:v.descriptor.sample,url:v.descriptor.url,loop:v.source.loop,
            buffer:{sampleRate:v.source.buffer.sampleRate,duration:v.source.buffer.duration,channels:v.source.buffer.numberOfChannels},
            leftGain:v.left.gain.value,rightGain:v.right.gain.value,playbackRate:v.source.playbackRate.value,startTime:v.startTime}))};
      }`});
      if(result.exceptionDetails)throw Error('Read-only WebAudio observation failed');return result.result.value;
    };
    const read=async()=>{
      const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,returnByValue:true,functionDeclaration:`function(){
        const p=this.events.player,v=p.actionAudio,box=this.pushables.records.get(350040);
        return {tick:__kao.tick,scene:this.id,state:__kao.state,outputSampleRate:__kao.outputSampleRate,
          grounded:p.grounded,noGndFrames:p.noGndFrames,blendFrames:p.blendFrames,blendProgress:p.blendProgress,
          pushOwner:this.pushables.active?.id??null,pushOffset:[...box.offset],pushBounds:structuredClone(box.bounds),
          audio:{...v.capture(),pushActive:v.pushActive},
          sounds:[...this.sounds.active.values()].filter(v=>['engine/push','engine/impact'].includes(v.sample)),
          physical:[...this.sounds.runtime.physical.values()].filter(v=>['engine/push','engine/impact'].includes(v.descriptor.sample))};
      }`});
      if(result.exceptionDetails)throw Error('Read-only scene observation failed');return result.result.value;
    };
    async function observeUntil(label,done,maxTicks){
      const start=await read(),deadline=Date.now()+8000;
      while(Date.now()<deadline){
        const row=await read();row.webAudio=await readAudio();report.rows.push(row);
        // Native simulation and WebAudio presentation use separate clocks.
        // Short cues may finish logically before scheduled playback begins.
        for(const [sample,key]of [['engine/push','pushProduced'],['engine/impact','impactProduced']]){
          if(!report[key]&&row.sounds.some(v=>v.sample===sample))report[key]=row;
        }
        if(row.state.health!==100||row.state.lives!==3)throw Error(`${label}: unexpected damage`);
        if(done(row)){report[label]=row;return row;}
        if(row.tick>start.tick+maxTicks)throw Error(`${label}: simulation bound exceeded`);
        await page.waitForTimeout(16);
      }
      throw Error(`${label}: wall-clock timeout`);
    }
    const playing=(row,sample)=>row.webAudio.voices.find(v=>v.sample===sample&&row.webAudio.currentTime>=v.startTime&&v.leftGain+v.rightGain>0);
    report.before=await read();expect(report.before.grounded).toBe(true);expect(report.before.pushOffset).toEqual([0,0,0]);
    await page.keyboard.down('ArrowUp');
    const pushing=await observeUntil('pushing',r=>r.pushOffset[0]<=-16&&!!report.pushProduced&&playing(r,'engine/push'),240);
    await page.keyboard.up('ArrowUp');
    expect(pushing.state.animation).toBe('pusse');expect(pushing.pushOwner).toBe(350040);
    const loop=report.pushProduced.sounds.find(v=>v.sample==='engine/push'),output=playing(pushing,'engine/push');
    expect(loop).toMatchObject({loop:true,near:256,far:1024});expect(output.loop).toBe(true);
    expect(output.buffer.duration).toBeCloseTo(79134/22050,4);expect(output.buffer.sampleRate).toBe(pushing.outputSampleRate);
    const released=await observeUntil('released',r=>r.pushOwner===null&&!r.audio.pushActive&&r.state.animation==='stop'&&!r.blendFrames&&!r.webAudio.voices.some(v=>v.sample==='engine/push'),200);
    expect(released.pushOffset[0]).toBeLessThanOrEqual(pushing.pushOffset[0]);
    await page.keyboard.down('Space');
    await observeUntil('descending',r=>r.state.animation==='jmp4',180);
    await page.keyboard.up('Space');
    const impacted=await observeUntil('impacted',r=>!!playing(r,'engine/impact'),160);
    expect(impacted.grounded).toBe(true);expect(impacted.state.animation).toBe('stop');
    expect(report.impactProduced).toBeTruthy();
    const cue=report.impactProduced.sounds.find(v=>v.sample==='engine/impact'),impact=playing(impacted,'engine/impact');
    expect(cue).toMatchObject({loop:false,near:512,far:1024});expect(impact.loop).toBe(false);
    expect(impact.buffer.duration).toBeCloseTo(2722/22050,4);expect(impact.buffer.sampleRate).toBe(impacted.outputSampleRate);
    expect(impact.playbackRate).toBe(1);expect(impacted.webAudio.contextState).toBe('running');
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
    await page.locator('#pause-button').click();report.paused=await read();
    await page.screenshot({path:'evidence/browser/player-action-audio.png'});
  } catch(error){report.failure=String(error);throw error;} finally {
    await page.keyboard.up('ArrowUp').catch(()=>{});await page.keyboard.up('Space').catch(()=>{});await cdp?.detach().catch(()=>{});
    await fs.writeFile('evidence/browser/player-action-audio.json',JSON.stringify(report,null,2)+'\n');
  }
});
