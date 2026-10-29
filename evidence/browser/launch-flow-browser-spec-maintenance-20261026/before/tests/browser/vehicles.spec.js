import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';
import {TriangleWorld} from '../../src/game/collision.js';
import {NativeObjectStates} from '../../src/object-state.js';
import * as THREE from 'three';
import {NativeProxyCollision} from '../../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../../src/proxy-transform.js';
import {poseModel} from '../../src/animation.js';

// Tracing every API call makes the Level27 feedback loop stale. These cases
// retain detached observations, JS/network errors and terminal screenshots.
test.use({trace:'off'});

for(const [scene,index] of [['level.03',2],['level.27',26],['level.10',9],['level.15',14],['level.22',21],['extra',30]])test(`${scene} controlled save fixture boards the original vehicle through keyboard movement`,async({page})=>{
  await page.setViewportSize({width:640,height:480});
  const errors=[],missing=[],approach=[];let boarded=false;page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  const state=createNativeCampaign();state.currentLevel=index;state.levels[index].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
  await page.addInitScript(record=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record})),record);
  try {
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
  await page.getByRole('button',{name:`Start ${scene.toUpperCase()}`,exact:true}).click();
  await page.waitForFunction(scene=>window.__kao.scene===scene&&window.__kao.state&&document.querySelector('#loading').hidden,scene);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.waitForFunction(()=>window.__kao.state.animation==='stop');
  if(scene==='level.03'||scene==='level.27')await page.keyboard.down('Space');
  await page.keyboard.down('ArrowUp');
  if(scene==='level.27'){
    // Original tank steering, using only held keyboard actions and read-only
    // observations; follow the approach toward the waiting ride's origin.
    const start=await page.evaluate(()=>window.__kao.tick),deadline=Date.now()+20000,turnKeys=new Set();
    const steer=async wanted=>{for(const key of ['ArrowLeft','ArrowRight']){if(turnKeys.has(key)&&key!==wanted){await page.keyboard.up(key);turnKeys.delete(key);}else if(!turnKeys.has(key)&&key===wanted){await page.keyboard.down(key);turnKeys.add(key);}}};
    for(;;){const {state,vehicle,tick}=await page.evaluate(()=>({state:window.__kao.state,vehicle:window.__kao.vehicle,tick:window.__kao.tick}));const previous=approach.at(-1);approach.push({state,vehicle,tick,wall:Date.now()});if(vehicle.active){boarded=true;break;}if(tick-start>2500||Date.now()>deadline||state.health<=0)break;
      if(previous&&tick-previous.tick>32)throw Error(`Vehicle approach observation gap ${tick-previous.tick} exceeds32ticks`);
      const target=vehicle.records[0].position,desired=Math.round(Math.atan2(-(target.x-state.x),target.z-state.z)*32768/Math.PI)&65535,delta=((desired-state.yawUnits)<<16)>>16;
      await steer(delta>600?'ArrowRight':delta< -600?'ArrowLeft':null);
      await page.waitForTimeout(32);
    }
    await page.keyboard.up('ArrowLeft');await page.keyboard.up('ArrowRight');
  }
  if(!boarded)await page.waitForFunction(()=>!!window.__kao.vehicle?.active,null,{timeout:15000});boarded=true;await page.keyboard.up('ArrowUp');
  await page.keyboard.up('Space');
  const expectedClass={'level.03':48,'level.27':36,'level.10':35,'level.15':34,'level.22':33,extra:35}[scene];
  await page.waitForFunction(classId=>window.__kao.particles?.slots.some(s=>s.classId===classId),expectedClass,{timeout:5000});
  const activeEffects=await page.evaluate(()=>({tick:window.__kao.tick,particles:window.__kao.particles,pending:window.__kao.pendingSystems,state:window.__kao.state,vehicle:window.__kao.vehicle}));
  expect(activeEffects.state.health).toBeGreaterThan(0);expect(activeEffects.vehicle.active).toBeTruthy();
  const start=await page.evaluate(()=>window.__kao.tick);await page.waitForFunction(start=>window.__kao.tick>=start+125,start);
  await page.screenshot({path:`evidence/browser/${scene}-fixture.png`});
  const evidence=await page.evaluate(()=>({scene:window.__kao.scene,state:window.__kao.state,vehicle:window.__kao.vehicle,actors:window.__kao.actors,pending:window.__kao.pendingSystems,resources:window.__kao.resources,particles:window.__kao.particles,deathPresentation:window.__kao.deathPresentation,rendering:window.__kao.rendering,playerPresentation:window.__kao.playerPresentation,audio:window.__kao.audio,bundles:[...document.scripts].map(s=>s.src)}));
  await fs.writeFile(`evidence/browser/${scene}-fixture.json`,JSON.stringify({scope:'Controlled browser save fixture and trusted boarding; verifies corresponding native vehicle effect is allocated. Not normal campaign progression, course completion or victory verification.',evidence,activeEffects,boarded,approach,errors,missing},null,2));
  expect(evidence.vehicle.records.length).toBeGreaterThan(0);
  if(scene==='level.15')for(const kind of['hero','proxy'])expect(evidence.rendering.reflections.some(r=>r.kind===kind&&r.visible)).toBe(true);
  if(scene==='level.22')expect(evidence.playerPresentation.accessories.map(a=>[a.name,a.visible,a.heroTexture])).toEqual([['cosmos',true,true],['bottle',true,true]]);
  expect(evidence.audio.physical).toBeLessThanOrEqual(32);expect(evidence.audio.owners).toBe(1);
  if(['level.03','level.27','extra'].includes(scene)){
    // This extended observation deliberately releases steering for125ticks.
    // The glider, crocodile and extra snowboard hit supplied obstacle faces.
    expect(evidence.state.health).toBe(0);expect(evidence.vehicle.active).toBeNull();
    expect(evidence.vehicle.lastDetach?.reason).toBe('obstacle');
    expect(evidence.vehicle.lastDetach?.contacts.length).toBeGreaterThan(0);
    expect(evidence.vehicle.lastDetach?.contacts.every(item=>Number.isInteger(item.sourceOffset)&&Number.isInteger(item.faceIndex))).toBe(true);
    // Independently query supplied polygons at the recorded fatal sphere.
    const data=JSON.parse(await fs.readFile(`public/assets/scenes/${scene}.json`,'utf8')),world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
    const hit=evidence.vehicle.lastDetach;
    // Extra's tree is a static frame0 animated-model proxy, not map triangles.
    for(const p of data.proxies.filter(p=>hit.contacts.some(c=>c.sourceOffset===p.sourceOffset))){
      const model=JSON.parse(await fs.readFile(`public/assets/models/objects/${p.model.toLowerCase()}/output.bin.json`,'utf8')),
        mesh=new THREE.Object3D(),collider=new NativeProxyCollision(model,p);mesh.position.fromArray(p.position);mesh.scale.setScalar(p.scale);applyNativeProxyRotation(mesh,p.rotationRaw);mesh.updateMatrixWorld();
      collider.update(poseModel(model,model.motions[0],0,new Float32Array(model.mesh.sourcePositions.length)),mesh.matrixWorld);world.updateDynamicPart(collider.part);
    }
    const original=world.sphereQuery(hit.center,hit.radius,{objectMask:21});
    for(const contact of hit.contacts)expect(original.some(item=>item.sourceOffset===contact.sourceOffset&&item.faceIndex===contact.faceIndex)).toBe(true);
    expect(evidence.deathPresentation.active).toBe(true);expect(evidence.deathPresentation.angelAlpha).toBe(128);expect(evidence.deathPresentation.heroAlpha).toBe(0);
  }else{expect(evidence.state.health).toBeGreaterThan(0);expect(evidence.vehicle.active).toBeTruthy();}
  expect(errors).toEqual([]);expect(missing).toEqual([]);
  expect(activeEffects.pending).toEqual([]);expect(evidence.pending).toEqual([]);
  } catch(error) {
    const observed=await page.evaluate(()=>({tick:window.__kao?.tick,mode:window.__kao?.mode,state:window.__kao?.state,vehicle:window.__kao?.vehicle,pending:window.__kao?.pendingSystems,bundles:[...document.scripts].map(s=>s.src)})).catch(()=>null);
    await fs.writeFile(`evidence/browser/${scene}-fixture-failure.json`,JSON.stringify({scope:'Failed controlled boarding/vehicle check; retained observations for diagnosis, not normal progression.',failure:String(error),approach,observed,errors,missing},null,2));
    throw error;
  }
});
