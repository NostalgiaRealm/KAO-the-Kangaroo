# Instructions

- Following Playwright test failed.
- Explain why, be concise, respect Playwright best practices.
- Provide a snippet of code with the fix, if possible.

# Test info

- Name: vehicles.spec.js >> level.27 controlled save fixture boards the original vehicle through keyboard movement
- Location: tests/browser/vehicles.spec.js:15:121

# Error details

```
Error: Vehicle approach observation gap 44 exceeds32ticks
```

# Page snapshot

```yaml
- main "KAO the Kangaroo" [ref=e2]:
  - generic "Game view" [active] [ref=e4]
  - img "Health 100; lives 3; gloves 1; coins 0; checkpoints 1"
  - button "Pause" [ref=e5] [cursor=pointer]: Ⅱ
  - generic:
    - generic: Development build · parity incomplete
    - button "Inspect assets" [ref=e6] [cursor=pointer]
    - button "Fullscreen" [ref=e7] [cursor=pointer]
```

# Test source

```ts
  1  | import {test,expect} from '@playwright/test';
  2  | import fs from 'node:fs/promises';
  3  | import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';
  4  | import {TriangleWorld} from '../../src/game/collision.js';
  5  | import {NativeObjectStates} from '../../src/object-state.js';
  6  | import * as THREE from 'three';
  7  | import {NativeProxyCollision} from '../../src/proxy-collision.js';
  8  | import {applyNativeProxyRotation} from '../../src/proxy-transform.js';
  9  | import {poseModel} from '../../src/animation.js';
  10 | 
  11 | // Per-action trace screenshots add GPU readbacks to the feedback steering
  12 | // loop. Retain the action/network trace and final failure screenshot instead.
  13 | test.use({trace:{mode:'retain-on-failure',screenshots:false,snapshots:true}});
  14 | 
  15 | for(const [scene,index] of [['level.03',2],['level.27',26],['level.10',9],['level.15',14],['level.22',21],['extra',30]])test(`${scene} controlled save fixture boards the original vehicle through keyboard movement`,async({page})=>{
  16 |   await page.setViewportSize({width:640,height:480});
  17 |   const errors=[],missing=[],approach=[];let boarded=false;page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  18 |   const state=createNativeCampaign();state.currentLevel=index;state.levels[index].unlocked=1;
  19 |   const record={format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
  20 |   await page.addInitScript(record=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record})),record);
  21 |   try {
  22 |   await page.goto('/');await page.locator('#begin').click();
  23 |   await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  24 |   await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  25 |   await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  26 |   if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  27 |   await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  28 |   await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
  29 |   await page.getByRole('button',{name:`Start ${scene.toUpperCase()}`,exact:true}).click();
  30 |   await page.waitForFunction(scene=>window.__kao.scene===scene&&window.__kao.state&&document.querySelector('#loading').hidden,scene);
  31 |   if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  32 |   await page.waitForFunction(()=>window.__kao.state.animation==='stop');
  33 |   if(scene==='level.03'||scene==='level.27')await page.keyboard.down('Space');
  34 |   await page.keyboard.down('ArrowUp');
  35 |   if(scene==='level.27'){
  36 |     // Original tank steering, using only held keyboard actions and read-only
  37 |     // observations; follow the approach toward the waiting ride's origin.
  38 |     const start=await page.evaluate(()=>window.__kao.tick),deadline=Date.now()+20000,turnKeys=new Set();
  39 |     const steer=async wanted=>{for(const key of ['ArrowLeft','ArrowRight']){if(turnKeys.has(key)&&key!==wanted){await page.keyboard.up(key);turnKeys.delete(key);}else if(!turnKeys.has(key)&&key===wanted){await page.keyboard.down(key);turnKeys.add(key);}}};
  40 |     for(;;){const {state,vehicle,tick}=await page.evaluate(()=>({state:window.__kao.state,vehicle:window.__kao.vehicle,tick:window.__kao.tick}));const previous=approach.at(-1);approach.push({state,vehicle,tick,wall:Date.now()});if(vehicle.active){boarded=true;break;}if(tick-start>2500||Date.now()>deadline||state.health<=0)break;
> 41 |       if(previous&&tick-previous.tick>32)throw Error(`Vehicle approach observation gap ${tick-previous.tick} exceeds32ticks`);
     |                                                ^ Error: Vehicle approach observation gap 44 exceeds32ticks
  42 |       const target=vehicle.records[0].position,desired=Math.round(Math.atan2(-(target.x-state.x),target.z-state.z)*32768/Math.PI)&65535,delta=((desired-state.yawUnits)<<16)>>16;
  43 |       await steer(delta>600?'ArrowRight':delta< -600?'ArrowLeft':null);
  44 |       await page.waitForTimeout(32);
  45 |     }
  46 |     await page.keyboard.up('ArrowLeft');await page.keyboard.up('ArrowRight');
  47 |   }
  48 |   if(!boarded)await page.waitForFunction(()=>!!window.__kao.vehicle?.active,null,{timeout:15000});boarded=true;await page.keyboard.up('ArrowUp');
  49 |   await page.keyboard.up('Space');
  50 |   const expectedClass={'level.03':48,'level.27':36,'level.10':35,'level.15':34,'level.22':33,extra:35}[scene];
  51 |   await page.waitForFunction(classId=>window.__kao.particles?.slots.some(s=>s.classId===classId),expectedClass,{timeout:5000});
  52 |   const activeEffects=await page.evaluate(()=>({tick:window.__kao.tick,particles:window.__kao.particles,pending:window.__kao.pendingSystems,state:window.__kao.state,vehicle:window.__kao.vehicle}));
  53 |   expect(activeEffects.state.health).toBeGreaterThan(0);expect(activeEffects.vehicle.active).toBeTruthy();
  54 |   const start=await page.evaluate(()=>window.__kao.tick);await page.waitForFunction(start=>window.__kao.tick>=start+125,start);
  55 |   await page.screenshot({path:`evidence/browser/${scene}-fixture.png`});
  56 |   const evidence=await page.evaluate(()=>({scene:window.__kao.scene,state:window.__kao.state,vehicle:window.__kao.vehicle,actors:window.__kao.actors,pending:window.__kao.pendingSystems,resources:window.__kao.resources,particles:window.__kao.particles,deathPresentation:window.__kao.deathPresentation,rendering:window.__kao.rendering,playerPresentation:window.__kao.playerPresentation,audio:window.__kao.audio,bundles:[...document.scripts].map(s=>s.src)}));
  57 |   await fs.writeFile(`evidence/browser/${scene}-fixture.json`,JSON.stringify({scope:'Controlled browser save fixture and trusted boarding; verifies corresponding native vehicle effect is allocated. Not normal campaign progression, course completion or victory verification.',evidence,activeEffects,boarded,approach,errors,missing},null,2));
  58 |   expect(evidence.vehicle.records.length).toBeGreaterThan(0);
  59 |   if(scene==='level.15')for(const kind of['hero','proxy'])expect(evidence.rendering.reflections.some(r=>r.kind===kind&&r.visible)).toBe(true);
  60 |   if(scene==='level.22')expect(evidence.playerPresentation.accessories.map(a=>[a.name,a.visible,a.heroTexture])).toEqual([['cosmos',true,true],['bottle',true,true]]);
  61 |   expect(evidence.audio.physical).toBeLessThanOrEqual(32);expect(evidence.audio.owners).toBe(1);
  62 |   if(['level.03','level.27','extra'].includes(scene)){
  63 |     // This extended observation deliberately releases steering for125ticks.
  64 |     // The glider, crocodile and extra snowboard hit supplied obstacle faces.
  65 |     expect(evidence.state.health).toBe(0);expect(evidence.vehicle.active).toBeNull();
  66 |     expect(evidence.vehicle.lastDetach?.reason).toBe('obstacle');
  67 |     expect(evidence.vehicle.lastDetach?.contacts.length).toBeGreaterThan(0);
  68 |     expect(evidence.vehicle.lastDetach?.contacts.every(item=>Number.isInteger(item.sourceOffset)&&Number.isInteger(item.faceIndex))).toBe(true);
  69 |     // Independently query supplied polygons at the recorded fatal sphere.
  70 |     const data=JSON.parse(await fs.readFile(`public/assets/scenes/${scene}.json`,'utf8')),world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
  71 |     const hit=evidence.vehicle.lastDetach;
  72 |     // Extra's tree is a static frame0 animated-model proxy, not map triangles.
  73 |     for(const p of data.proxies.filter(p=>hit.contacts.some(c=>c.sourceOffset===p.sourceOffset))){
  74 |       const model=JSON.parse(await fs.readFile(`public/assets/models/objects/${p.model.toLowerCase()}/output.bin.json`,'utf8')),
  75 |         mesh=new THREE.Object3D(),collider=new NativeProxyCollision(model,p);mesh.position.fromArray(p.position);mesh.scale.setScalar(p.scale);applyNativeProxyRotation(mesh,p.rotationRaw);mesh.updateMatrixWorld();
  76 |       collider.update(poseModel(model,model.motions[0],0,new Float32Array(model.mesh.sourcePositions.length)),mesh.matrixWorld);world.updateDynamicPart(collider.part);
  77 |     }
  78 |     const original=world.sphereQuery(hit.center,hit.radius,{objectMask:21});
  79 |     for(const contact of hit.contacts)expect(original.some(item=>item.sourceOffset===contact.sourceOffset&&item.faceIndex===contact.faceIndex)).toBe(true);
  80 |     expect(evidence.deathPresentation.active).toBe(true);expect(evidence.deathPresentation.angelAlpha).toBe(128);expect(evidence.deathPresentation.heroAlpha).toBe(0);
  81 |   }else{expect(evidence.state.health).toBeGreaterThan(0);expect(evidence.vehicle.active).toBeTruthy();}
  82 |   expect(errors).toEqual([]);expect(missing).toEqual([]);
  83 |   expect(activeEffects.pending).toEqual([]);expect(evidence.pending).toEqual([]);
  84 |   } catch(error) {
  85 |     const observed=await page.evaluate(()=>({tick:window.__kao?.tick,mode:window.__kao?.mode,state:window.__kao?.state,vehicle:window.__kao?.vehicle,pending:window.__kao?.pendingSystems,bundles:[...document.scripts].map(s=>s.src)})).catch(()=>null);
  86 |     await fs.writeFile(`evidence/browser/${scene}-fixture-failure.json`,JSON.stringify({scope:'Failed controlled boarding/vehicle check; retained observations for diagnosis, not normal progression.',failure:String(error),approach,observed,errors,missing},null,2));
  87 |     throw error;
  88 |   }
  89 | });
  90 | 
```