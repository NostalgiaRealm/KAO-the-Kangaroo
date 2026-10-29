import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeLightPool}from'../src/game/light-pool.js';
import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';
import{NativeRandom}from'../src/game/pickups.js';
import{NativeEnvironmentEffects}from'../src/game/environment-effects.js';
import{NativeElectricity}from'../src/game/electricity.js';
import{NativeTeleportBParticles}from'../src/game/teleport-b-particles.js';
import{NativeBallisticHazards}from'../src/game/ballistic-hazards.js';
import{NativeFlameHazards}from'../src/game/flame-hazards.js';
import{NativeQuakeParticles}from'../src/game/quake-particles.js';
import{NativeEnemyParticles}from'../src/game/enemy-particles.js';
import {BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial}from'three';
import{NativeDynamicLights,nativeLightSphereVisible,adaptedLightPlanes,nativePointLightColor,nativeElectricityLights}from'../src/dynamic-lights.js';
import{nativeParticlePlanes}from'../src/particle-visibility.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/full-game-dynamic-light-pool-20261026.json',import.meta.url)));
const record={min:[10,20,30],max:[110,120,130],position:[10,20,30],param1:8,param2:0,param3:0,param4:0,color:0xffffff,flags:0};
test('original128 allocation limit, first-free reuse and one-step high water',()=>{
 const p=new NativeLightPool();assert.deepEqual(Array.from({length:129},(_,i)=>p.allocate('a',i)),fixture.capacity.initial_ids.map(n=>n===0xffffffff?-1:n));
 p.release(fixture.capacity.freed);assert.equal(p.allocate('b',0),fixture.capacity.reused);assert.equal(p.highWater,fixture.capacity.high_water);
 p.release(126);p.release(127);assert.equal(p.highWater,127);assert.equal(p.allocate('c',0),126);
});
test('confirmed original freed/reused ghost is corrected without changing handle reuse',()=>{
 const p=new NativeLightPool(),a=p.allocate('old',0),b=p.allocate('far',0),old={position:[0,0,0],radius:100,color:[100,0,0]},far={position:[10000,0,0],radius:1,color:[0,100,0]};
 const owners=new Map([['old',old],['far',far]]),render=()=>nativePointLightColor([20,40,60],{x:0,y:0,z:0},p.lights(o=>owners.get(o.name)));
 assert.deepEqual(render(),fixture.pool_render_lifecycle[0].vertex_RGB);p.release(a);assert.deepEqual(render(),[20,40,60]);assert.notDeepEqual(render(),fixture.pool_render_lifecycle[1].vertex_RGB);
 p.release(b);assert.equal(p.highWater,1);assert.equal(p.allocate('new',0),0);assert.deepEqual(render(),[20,40,60],'uninitialized replacement never inherits old radius/position');
 owners.set('new',{...old,color:[0,50,0]});assert.deepEqual(render(),[20,90,60]);p.enable(0,false);assert.deepEqual(render(),[20,40,60]);
});
test('pool order follows interleaved constructors and preserves failed allocation until reconstruction',()=>{
 const p=new NativeParticleScheduler(),a=p.register('a',new NativeEnvironmentEffects()),b=p.register('b',new NativeEnvironmentEffects());
 a.spawnEmitter({...record,classId:32});b.spawnEmitter({...record,classId:32});a.remove(0);a.spawnEmitter({...record,classId:32});
 assert.deepEqual(p.lightPool.slots.slice(0,2).map(o=>[o.name,o.id]),[['a',1],['b',0]]);
 for(let i=2;i<129;i++)a.spawnEmitter({...record,classId:32});assert.equal(p.slots.filter(Boolean).length,129);assert.equal(p.lightPool.slots.filter(Boolean).length,128);
 const rejected=p.slots.find(s=>s?.lightHandles?.includes(-1));assert.ok(rejected);a.remove(1);a.groups.get(rejected.id).radius=100;
 assert.equal(p.lightPool.slots.filter(Boolean).length,127);assert.equal(p.lights.includes(a.groups.get(rejected.id)),false);
});
test('original conditional and nested constructors share the same ledger',()=>{
 const p=new NativeParticleScheduler(),random=new NativeRandom(1),setup=(name,Type)=>p.register(name,new Type({random}));
 const electricity=setup('electricity',NativeElectricity),flame=setup('flame',NativeFlameHazards),quake=setup('quake',NativeQuakeParticles),ballistic=setup('ballistic',NativeBallisticHazards),portal=setup('portal',NativeTeleportBParticles);
 for(const enabled of [0,1]){electricity.spawnEmitter({...record,classId:10,param4:enabled});flame.spawnEmitter({...record,classId:21,param4:enabled});quake.spawnEmitter({...record,classId:14,param3:enabled});ballistic.spawnEmitter({...record,classId:17,param3:enabled});}
 assert.deepEqual(p.lightPool.slots.filter(Boolean).map(s=>s.name),['electricity','flame','quake','ballistic']);
 ballistic.spawnEmitter({...record,classId:31,param4:100});flame.spawnEmitter({...record,classId:23,param4:100});assert.equal(p.lightPool.slots.filter(Boolean).length,4,'bomb with trail and flamer reserve no light');
 ballistic.spawnEmitter({...record,classId:22,param4:128});assert.equal(p.lightPool.slots.filter(Boolean).length,5,'lava owns light but its smoke child does not');
 portal.spawnEmitter({...record,classId:38});assert.deepEqual(p.lightPool.slots.filter(o=>o?.name==='portal').map(o=>o.id),[1,4]);assert.equal(p.lights.length,2,'star children initialize their source radius immediately');
 portal.remove(0);assert.equal(p.lightPool.slots.filter(Boolean).length,5);
});
test('owner descriptor adapters reflect native positions and preserve electricity update position',()=>{
 const p=new NativeParticleScheduler(),random=new NativeRandom(1),enemy=p.register('enemy',new NativeEnemyParticles({random})),electricity=p.register('electricity',new NativeElectricity({random}));
 enemy.spawnEmitter({...record,classId:4});enemy.groups.get(0).light={position:[1,2,3],radius:10,color:[1,2,3]};electricity.spawnEmitter({...record,classId:10,param4:100});electricity.stepGroup(0,3);
 assert.deepEqual(p.lights[0],{position:[1,2,-3],radius:10,color:[1,2,3]});assert.deepEqual(p.lights[1],nativeElectricityLights(electricity.beams.values())[0]);
});
test('replay restores exact holes and checkpoint reconstruction retains original high water',()=>{
 const p=new NativeParticleScheduler(),environment=p.register('environment',new NativeEnvironmentEffects());
 for(let i=0;i<3;i++)environment.spawnEmitter({...record,classId:32});environment.remove(1);
 const saved=p.capture(),groups=environment.capture();environment.spawnEmitter({...record,classId:32});environment.restore(groups);p.restore(saved);assert.deepEqual(p.capture(),saved);
 p.clearNative(120);assert.equal(p.lightPool.slots.filter(Boolean).length,0);assert.equal(p.lightPool.highWater,2);
 const id=environment.spawnEmitter({...record,classId:32});assert.equal(p.slots[0].lightHandles[0],0);assert.equal(p.lightPool.slots[0].id,id);
 p.clearNative(0,{resetLights:true});assert.equal(p.lightPool.highWater,0);
});
test('legacy diagnostic snapshots explicitly qualify reconstructed light order',()=>{
 const p=new NativeParticleScheduler(),environment=p.register('environment',new NativeEnvironmentEffects());environment.spawnEmitter({...record,classId:32});const saved=p.capture();delete saved.lightPool;
 p.restore(saved);assert.equal(p.lightPool.legacyOrder,true);assert.deepEqual(p.slots[0].lightHandles,[0]);
});
test('004a5800 strict sphere admission matches16186 original executions',()=>{
 const source=JSON.parse(fs.readFileSync(new URL('../evidence/native/light-visibility-emulated-20261026.json',import.meta.url)));
 for(const [i,c]of source.cases.entries()){assert.equal(nativeLightSphereVisible(c.position,c.radius,c.view,c),c.visible,`${i}:${c.name}`);assert.equal(nativeLightSphereVisible([c.position[0],c.position[1],-c.position[2]],c.radius,c.view,{...c,coordinateZ:-1}),c.visible);}
});
test('responsive sphere planes preserve native4:3 bits and normalized distances',()=>{
 const native=nativeParticlePlanes();assert.deepEqual(adaptedLightPlanes(native),native);
 for(const aspect of [16/9,9/16])for(const p of adaptedLightPlanes(native,aspect))assert.ok(Math.abs(Math.hypot(...p.slice(0,3))-1)<1e-7);
});

test('pool camera rejection restores world baked colors on the following render',()=>{
 const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute([0,0,200,1,0,200,0,1,200],3));geometry.setAttribute('color',new Float32BufferAttribute(Array(3).fill([20/255,40/255,60/255]).flat(),3));
 const p=new NativeLightPool(),handle=p.allocate('a',0),light={position:[0,0,200],radius:100,color:[100,0,0]},system=new NativeDynamicLights();system.register(new Mesh(geometry,new MeshBasicMaterial()));
 const view=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],color=()=>Array.from(geometry.getAttribute('color').array.slice(0,3),c=>Math.round(c*255));
 system.update(p.lights(()=>light),{view});assert.deepEqual(color(),[120,40,60]);view[14]=-400;system.update(p.lights(()=>light),{view});assert.deepEqual(color(),[20,40,60]);
 view[14]=0;system.update(p.lights(()=>light),{view});assert.deepEqual(color(),[120,40,60]);p.release(handle);system.update(p.lights(()=>light),{view});assert.deepEqual(color(),[20,40,60]);
});
