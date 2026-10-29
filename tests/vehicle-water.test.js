import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {compareVehicleWater} from '../tools/compare_vehicle_water.mjs';
import {nativeVehicleWake} from '../src/game/vehicle-wake.js';
import {NativeVehicleWaterParticles} from '../src/game/vehicle-water-particles.js';
import {createVehicleParticleState,resetVehicleParticleStateForLevel} from '../src/game/vehicle-particle-state.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeRandom} from '../src/game/pickups.js';
const read=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url)));
test('15 original wake geometry cases match every coordinate, alpha and UV',()=>{for(const c of read('../evidence/native/vehicle-wake-emulated.json').cases)assert.equal(JSON.stringify(nativeVehicleWake(c.history,c.current,c)),JSON.stringify(c.native),c.name);});
test('six original motorboat/crocodile sequences match438 snapshots and35424 wake vertices exactly',()=>{const result=compareVehicleWater(read('../evidence/native/vehicle-water-emulated.json'));assert.equal(result.coordinateError,0);assert.deepEqual(result.errors,[]);assert.equal(result.sequences,6);});
test('water group is fast, suspension stops updates, archive preserves shared identity',()=>{
 const p={position:{x:4,y:4,z:48},yawUnits:123},random=new NativeRandom(1),shared=createVehicleParticleState(),pool=new NativeParticleScheduler(),m=pool.register('water',new NativeVehicleWaterParticles({shared,random,getPlayer:()=>p,getVehicle:()=>p,floorAt:()=>({y:4,surfaceFlags:1})})),id=m.spawnEmitter({classId:36,position:[4,2,-48]});
 for(let tick=0;tick<12;tick++)pool.updateSimulation(tick,p);assert.equal(m.groups.get(id).age,12);for(let tick=12;tick<20;tick++)pool.updateSimulation(tick,p,null,{suspended:true});assert.equal(m.groups.get(id).age,12);assert.equal(pool.slots[0].fast,true);
 const saved=m.capture();m.stepGroup(id,20,p);m.restore(saved);assert.equal(m.shared,shared);assert.deepEqual(m.capture(),saved);
});
test('full level reset stops both voices and resets only source air boost plus speed cursor',()=>{
 const shared=createVehicleParticleState(),calls=[];Object.assign(shared,{loopSound:'a',secondLoopSound:'b',engineAirBoost:2,pan:.07,previousPosition:[1,2,3]});shared.ground.jumpCooldown=7;shared.wakeHistory=[{position:[1,2,3],water:1}];resetVehicleParticleStateForLevel(shared,{stop:(...args)=>calls.push(args)},88);
 assert.deepEqual(calls,[['a',88],['b',88]]);assert.equal(shared.loopSound,null);assert.equal(shared.secondLoopSound,null);assert.equal(shared.engineAirBoost,0);assert.equal(shared.pan,.07);assert.equal(shared.ground.jumpCooldown,7);assert.deepEqual(shared.previousPosition,[1,2,3]);assert.equal(shared.wakeHistory.length,1);
});
test('water renderer uses original TGA, alpha blend, nativeZ conversion and dynamic UVs',async()=>{
 const THREE=await import('three'),{createVehicleWaterParticleVisuals}=await import('../src/vehicle-water-particle-visuals.js'),textures=[],scene={scene:new THREE.Scene(),texture:async url=>{textures.push(url);return new THREE.Texture();}},c=read('../evidence/native/vehicle-water-emulated.json').cases[3],n=c.native.samples[50],particle={...n,drawn:true},manager={coordinateZ:-1,groups:new Map([[1,{record:{classId:36},particles:[particle]}]])};
 const visuals=await createVehicleWaterParticleVisuals(scene);visuals.update(manager);assert.deepEqual(textures,['/assets/images/particle/wasser.tga.png']);const e=visuals.entries.get(1),t=n.triangles[20],offset=20*9;
 assert.deepEqual([...e.geometry.getAttribute('position').array].slice(offset,offset+9),t.vertices.flatMap(i=>{const p=n.vertices[i];return[p[0],p[1],-p[2]];}));assert.equal(e.material.blendSrc,THREE.SrcAlphaFactor);assert.equal(e.material.blendDst,THREE.OneMinusSrcAlphaFactor);assert.equal(e.material.depthWrite,false);assert.equal(e.material.fog,true);assert.equal(e.geometry.drawRange.count,240);
 manager.groups.get(1).renderVisible=false;visuals.update(manager);assert.equal(e.mesh.visible,false);manager.groups.clear();visuals.update(manager);assert.equal(scene.scene.children.length,0);visuals.dispose();
});
