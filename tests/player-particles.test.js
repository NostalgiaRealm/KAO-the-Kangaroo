import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativePlayerParticles}from'../src/game/player-particles.js';import {NativeParticleScheduler}from'../src/game/particle-scheduler.js';import{NativeRandom}from'../src/game/pickups.js';import{comparePlayerParticles}from'../tools/compare_player_particles.mjs';
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
const makePlayer=()=>({motions:new Map(model.motions.map(m=>[m.name,m])),config:{RunAni:'run',RStrafeAni:'strr',LStrafeAni:'strl',BackAni:'back',ReadyAni:'stop'},sourceAnimation:'stop',animation:'stop',sourceFrame:0,targetFrame:1,position:{x:100,y:40,z:200},coordinateZ:-1,yawUnits:0});
const record=classId=>({classId,min:[0,0,0],max:[0,0,0],param1:28});
test('original41/44 controllers and40/43 children, floor triangle and fade match every captured field',()=>{const result=comparePlayerParticles();assert.deepEqual(result.errors,[]);assert.deepEqual(result.maxErrors,{});assert.equal(result.samples,922);});
test('player particle component replay restores shared slot order, frame suppression and RNG-driven breath',()=>{
 const random=new NativeRandom(1),player=makePlayer(),scheduler=new NativeParticleScheduler(),manager=scheduler.register('player',new NativePlayerParticles({random,player,floorAt:()=>({y:0,type:0,ownerEnabled:true})}));
 manager.spawnEmitter(record(41));manager.spawnEmitter(record(44));for(let t=0;t<300;t++)scheduler.updateSimulation(t,player);
 const snapshot=manager.capture(),pool=scheduler.capture(),seed=random.state;for(let t=300;t<1300;t++)scheduler.updateSimulation(t,player);const expected=manager.capture(),end=random.state;
 manager.restore(snapshot);scheduler.restore(pool);random.state=seed;for(let t=300;t<1300;t++){scheduler.updateSimulation(t,player);scheduler.updateSimulation(t,player);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);
});
test('footprints reject moving or invisible owners, retain frozen invalid geometry and report stale handles',()=>{
 const player=makePlayer(),messages=[],manager=new NativePlayerParticles({player,onInvalidHandle:e=>messages.push(e),floorAt:()=>({y:4,type:1,sourceOffset:1,ownerEnabled:true})});
 const id=manager.spawnEmitter(record(40)),p=manager.groups.get(id).particles[0];assert.deepEqual(p.rgba,[0,0,0]);assert.deepEqual(p.vertices[0],p.vertices[1]);manager.stepGroup(id);assert.deepEqual(p.rgba,[0,0,0]);
 const parent=manager.spawnEmitter(record(41)),g=manager.groups.get(parent);g.handles.push(manager.groups.get(id).slot);manager.remove(id);manager.stepGroup(parent);assert.deepEqual(messages,[{kind:'invalid-footprint-handle',slot:0}]);
});
test('footprint and breath renderer use supplied textures, original UV bytes/blends and free all resources',async()=>{
 const THREE=await import('three'),{createPlayerParticleVisuals}=await import('../src/player-particle-visuals.js'),textures=[],scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{textures.push(url);return new THREE.Texture();}};
 const manager=new NativePlayerParticles({player:makePlayer(),floorAt:()=>({y:4,type:0,ownerEnabled:true})});manager.spawnEmitter(record(40));manager.spawnEmitter({...record(43),velocity:[1,0,0]});manager.update(0);
 const visuals=await createPlayerParticleVisuals(scene);visuals.update(manager);assert.deepEqual(textures,['/assets/images/particle/step.tga.png','/assets/images/particle/smoke.bmp.png']);
 const e=visuals.entries.get(0),p=manager.groups.get(0).particles[0];assert.deepEqual([...e.geometry.getAttribute('position').array],p.vertices.flatMap(v=>[v[0],v[1],-v[2]]));assert.deepEqual([...e.geometry.getAttribute('uv').array],[0,1,255/256,1,0,1/256]);
 assert.equal(e.material.blendSrc,THREE.SrcAlphaFactor);assert.equal(e.material.blendDst,THREE.OneMinusSrcAlphaFactor);assert.equal(e.material.depthWrite,false);assert.equal(e.material.fog,true);assert.equal(visuals.breath.entries.get(1).material.blendSrc,THREE.OneFactor);assert.equal(visuals.breath.entries.get(1).material.fog,false);
 let disposed=0;for(const g of[...visuals.entries.values(),...visuals.breath.entries.values()])for(const resource of[g.geometry,g.material])resource.addEventListener('dispose',()=>disposed++);
 manager.remove(0);manager.remove(1);visuals.update(manager);assert.equal(disposed,4);assert.equal(scene.scene.children.length,0);visuals.dispose();
});
