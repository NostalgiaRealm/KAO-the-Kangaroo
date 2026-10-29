import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeTeleportBParticles} from '../src/game/teleport-b-particles.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {compareTeleportB} from '../tools/compare_teleport_b.mjs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/teleport-b-emulated.json',import.meta.url))),record=fixture.cases[0].record;
test('original x86 teleportB38/39 constructor, orbit, star recycle, light and recursive removal match exactly',()=>{
 const result=compareTeleportB();assert.deepEqual(result.errors,[]);assert.deepEqual(result.maxErrors,{});assert.equal(result.particles,3334);
});
test('teleportB uses seven shared slots and checkpoint restoration preserves scheduler order',()=>{
 const scheduler=new NativeParticleScheduler(),sound=[],manager=scheduler.register('teleportB',new NativeTeleportBParticles({sounds:{play(){},stop:id=>sound.push(id)}}));
 const parent=manager.spawnEmitter(record);assert.deepEqual(scheduler.slots.slice(0,7).map(s=>s.classId),[38,39,39,39,39,39,39]);
 assert.deepEqual(scheduler.slots.slice(0,7).map(s=>s.whileSuspended),[true,false,false,false,false,false,false]);
 for(let tick=0;tick<120;tick++)scheduler.updateSimulation(tick);const snapshot=manager.capture(),pool=scheduler.capture();
 for(let tick=120;tick<500;tick++)scheduler.updateSimulation(tick);const expected=manager.capture(),expectedPool=scheduler.capture();
 manager.restore(snapshot);scheduler.restore(pool);
 for(let tick=120;tick<500;tick++){scheduler.updateSimulation(tick);scheduler.updateSimulation(tick);}assert.deepEqual(manager.capture(),expected);assert.deepEqual(scheduler.capture(),expectedPool);
 assert.equal(manager.lights.length,2);assert.equal(manager.groups.get(1).particles.length,30);
 manager.remove(parent);assert.equal(manager.groups.size,0);assert.ok(scheduler.slots.every(s=>s===null));assert.deepEqual(sound,['teleportB:0']);
 const next=manager.spawnEmitter(record);assert.equal(scheduler.slots[0].id,next);assert.equal(scheduler.highWater,6);
});
test('teleportB stars use original additive texture and converted light positions, and release render resources',async()=>{
 const THREE=await import('three'),{createWeatherVisuals}=await import('../src/weather-visuals.js'),texture=new THREE.Texture(),urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return texture;}},manager=new NativeTeleportBParticles(),parent=manager.spawnEmitter(record);
 manager.update(0);const visuals=await createWeatherVisuals(scene,{textures:{39:'/assets/images/particle/star1.bmp.png'}});visuals.update(manager);
 assert.deepEqual(urls,['/assets/images/particle/star1.bmp.png']);assert.equal(visuals.entries.size,7);assert.equal(visuals.entries.get(parent).geometry.drawRange.count,0);
 for(const [id,e]of visuals.entries){assert.equal(e.material.blendSrc,THREE.OneFactor);assert.equal(e.material.blendDst,THREE.OneFactor);assert.equal(e.material.depthWrite,false);assert.equal(e.material.fog,false);if(id!==parent){assert.equal(e.material.map,texture);assert.equal(e.geometry.drawRange.count,6);}}
 const g=manager.groups.get(1);assert.deepEqual(g.light.position,{x:g.position[0],y:g.position[1],z:-g.position[2]});
 let freed=0;for(const e of visuals.entries.values())for(const resource of [e.material,e.geometry])resource.addEventListener('dispose',()=>freed++);
 manager.remove(parent);visuals.update(manager);assert.equal(freed,14);assert.equal(scene.scene.children.length,0);visuals.dispose();texture.dispose();
});
