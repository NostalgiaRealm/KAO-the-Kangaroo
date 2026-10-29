import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

// Inspect the existing camera closure without exposing a mutation/debug API.
async function readCamera(page) {
  const cdp=await page.context().newCDPSession(page);
  try {
    const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'camera').get"});
    const name=/return\s+([A-Za-z_$][\w$]*)\s*\?/.exec(getter.result.description)?.[1];
    if(!name)throw Error('Camera getter shape changed');
    const props=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
    const scopeId=props.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId;
    const scopes=await cdp.send('Runtime.getProperties',{objectId:scopeId});
    for(const scope of scopes.result.filter(p=>p.value?.objectId)) {
      const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
      const camera=variables.result.find(v=>v.name===name&&v.value?.objectId);
      if(!camera)continue;
      const read=await cdp.send('Runtime.callFunctionOn',{objectId:camera.value.objectId,returnByValue:true,
        functionDeclaration:'function(){return {endpoint:{...this.endpoint},originHeight:this.originHeight,zones:this.zones,tracking:this.scripted.active,state:__kao.state,position:__kao.camera.position,scene:__kao.scene,tick:__kao.tick,mode:__kao.mode};}'});
      if(read.exceptionDetails)throw Error('Read-only camera inspection failed');
      return read.result.value;
    }
    throw Error('Camera closure missing');
  } finally {await cdp.detach();}
}

test('camera hole clamps the original Level28 entry endpoint above Kao',async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));
  page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  const campaign=createNativeCampaign();campaign.currentLevel=27;campaign.levels[27].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(campaign)]};
  await page.addInitScript(record=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record})),record);
  let observation=null;
  try {
    await page.goto('/');await page.locator('#begin').click();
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
    await page.locator('#pause-button').click();
    observation=await readCamera(page);
    const hole=observation.zones.find(z=>z.name==='zone_hole'),p=observation.state;
    expect(hole.type&0x100).toBe(0x100);
    expect(p.x).toBeGreaterThanOrEqual(hole.min[0]);expect(p.x).toBeLessThanOrEqual(hole.max[0]);
    expect(p.z).toBeGreaterThanOrEqual(hole.min[2]);expect(p.z).toBeLessThanOrEqual(hole.max[2]);
    expect(p.y).toBeLessThan(hole.min[1]);
    expect(p.y+observation.originHeight).toBeLessThan(hole.max[1]);
    expect(observation.endpoint.y).toBe(hole.max[1]);
    expect(observation.tracking).toBeNull();expect(p.fallTicks).toBe(0);expect(p.health).toBe(100);
    expect(errors).toEqual([]);expect(missing).toEqual([]);
    await page.screenshot({path:'evidence/browser/camera-hole-level28.png'});
  } finally {
    await fs.writeFile('evidence/browser/camera-hole-level28.json',JSON.stringify({
      scope:'Controlled save fixture, ordinary menu entry and Pause, then read-only camera closure inspection. Validates production loader/camera wiring and one authored XZ hole with hero outside Y bounds. Not earned progression, complete Level28 gameplay, or a native visual comparison.',
      bundle:await page.locator('script[type="module"][src]').getAttribute('src').catch(()=>null),observation,errors,missing,
    },null,2)+'\n');
  }
});
