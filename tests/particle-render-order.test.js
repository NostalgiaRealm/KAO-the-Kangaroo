import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import * as THREE from 'three';
import {WebGLRenderLists} from 'three/src/renderers/webgl/WebGLRenderLists.js';
import {NativeParticleRenderPool} from '../src/game/particle-render-pool.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {nativeParticleRenderOrder,nativeParticleDepthWrite,setNativeParticleRenderOrder,applyNativeParticleRenderState,compareNativeParticleRenderItems} from '../src/particle-render-order.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/particle-render-order-emulated.json',import.meta.url)));

test('original renderer allocation reuses holes independently of simulation slots, including invisible zero-capacity groups',()=>{
 const p=new NativeParticleRenderPool(),n=fixture.allocation;
 assert.deepEqual(Array.from({length:6},(_,i)=>p.allocate('test',i)),n.first);
 for(const id of n.released)p.release('test',id);
 assert.deepEqual([6,7,8].map(id=>p.allocate('test',id)),n.reused);
 p.reset();assert.equal(p.allocate('held-cork',0),n.rendererOnlySlot);
 for(const row of n.zeroCapacityMappings)assert.equal(p.allocate('zero-capacity',row.simulationSlot),row.renderSlot);
 assert.equal(p.highWater,n.countAfterResetAndAllocations);
 const copy=new NativeParticleRenderPool();copy.restore(p.capture());assert.deepEqual(copy.capture(),p.capture());
 for(let i=p.highWater;i<1024;i++)p.allocate('fill',i);assert.throws(()=>p.allocate('overflow',0),/capacity1024/);
});

test('original draw phase traversal is slot then lines, billboards, indexed meshes and models',()=>{
 const rows=fixture.traversal.events.filter(e=>e.phase),keys=rows.map((e,i)=>nativeParticleRenderOrder(e.slot,e.phase,e.phase==='line'?e.color%100:0));
 assert.deepEqual(keys,[...keys].sort((a,b)=>a-b));assert.deepEqual([...new Set(rows.map(e=>e.slot))],[0,3]);
 assert.deepEqual(fixture.traversal.cachedVisible,[1,0,1,1]);assert.deepEqual(fixture.traversal.rendererStates[0],['state',1,0]);
});

test('all16 original model blend/alpha decisions reproduce depth-write toggles; other primitives never write depth',()=>{
 for(const c of fixture.modelStates){const native=c.events.some(e=>e[0]==='state'&&e[1]===1&&e[2]===1),rgba=((c.alpha<<24)|0x123456)>>>0;
  assert.equal(nativeParticleDepthWrite('model',c.blend,rgba),native,JSON.stringify(c));
  for(const kind of['line','billboard','indexed'])assert.equal(nativeParticleDepthWrite(kind,c.blend,rgba),false);
  const m=new THREE.MeshBasicMaterial({alphaTest:.5,fog:true});applyNativeParticleRenderState(m,{primitive:'model',blend:c.blend,rgba});
  assert.equal(m.depthWrite,native);assert.equal(m.transparent,true);assert.equal(m.alphaTest,.5);assert.equal(m.fog,true);assert.equal(m.blending,c.blend===0?THREE.NoBlending:THREE.CustomBlending);
 }
});

test('actual Three render list preserves interleaved opaque/alpha native order and source element order independent of depth/material/group',()=>{
 const scene=new THREE.Scene(),list=new WebGLRenderLists().get(scene,0);list.init();
 const descriptors=[{slot:2,kind:'model',i:0,blend:0,z:-50},{slot:0,kind:'billboard',i:1,blend:2,z:900},{slot:1,kind:'billboard',i:0,blend:0,z:0},{slot:0,kind:'line',i:0,blend:2,z:-900},{slot:0,kind:'billboard',i:0,blend:1,z:-999}];
 const objects=[];
 for(const d of descriptors){const m=new THREE.MeshBasicMaterial({transparent:false,depthWrite:d.kind==='model',blending:d.blend===0?THREE.NoBlending:THREE.CustomBlending}),mesh=new THREE.Mesh(new THREE.BufferGeometry(),m);
  const old={blending:m.blending,depthWrite:m.depthWrite};setNativeParticleRenderOrder(mesh,d.slot,d.kind,d.i);assert.deepEqual({blending:m.blending,depthWrite:m.depthWrite},old);
  list.push(mesh,mesh.geometry,m,999-d.slot,d.z,null,{reversedDepth:false});objects.push(mesh);
 }
 list.finish();list.sort(null,compareNativeParticleRenderItems);
 assert.equal(list.opaque.length,0);assert.deepEqual(list.transparent.map(r=>r.object.userData.nativeParticleOrder),[
  {slot:0,primitive:'line',index:0},{slot:0,primitive:'billboard',index:0},{slot:0,primitive:'billboard',index:1},{slot:1,primitive:'billboard',index:0},{slot:2,primitive:'model',index:0}]);
 for(const o of objects){o.geometry.dispose();o.material.dispose();}
});

test('scheduler publishes slots after constructors, component replay restores them, native checkpoint retains the renderer-only cork',()=>{
 const p=new NativeParticleScheduler(),groups=new Map(),manager={groups,remove(id){groups.delete(id);this.scheduler.release(this.schedulerName,id);}};p.register('effects',manager);
 p.renderPool.allocate('boss5-held-cork',0);assert.equal(p.allocate('effects',20,38),0);groups.set(20,{id:20});
 p.allocate('effects',21,39);groups.set(21,{id:21});p.syncRenderSlots();assert.equal(groups.get(20).renderSlot,1);assert.equal(groups.get(21).renderSlot,2);
 const s=p.capture();p.release('effects',20);p.allocate('effects',22,40);groups.set(22,{id:22});p.restore(s);assert.equal(p.renderPool.slot('effects',20),1);assert.equal(p.renderPool.slot('effects',22),-1);
 p.clearNative(100);assert.equal(p.renderPool.slot('boss5-held-cork',0),0);assert.equal(p.renderPool.slot('effects',20),-1);assert.equal(p.renderPool.highWater,3);
 p.allocate('effects',23,44);groups.set(23,{id:23});p.syncRenderSlots();assert.equal(groups.get(23).renderSlot,1);
});

test('component restore does not synthesize presentation metadata before the next render',()=>{
 const p=new NativeParticleScheduler(),groups=new Map([[7,{id:7,particles:[]}]]);p.register('effects',{groups});p.allocate('effects',7,39);
 const snapshot=p.capture(),before=structuredClone(groups.get(7));p.restore(snapshot);
 assert.deepEqual(groups.get(7),before);assert.deepEqual(p.capture(),snapshot);
 p.syncRenderSlots();assert.equal(groups.get(7).renderSlot,0);
});

test('actual nested constructors match original allocation order: water children before parent, teleport parent before six children, invisible controllers retain slots',async()=>{
 const {NativeRandom}=await import('../src/game/pickups.js'),{NativeAmbientParticles}=await import('../src/game/ambient-particles.js'),{NativeWaterEntryParticles}=await import('../src/game/water-entry.js'),{NativeTeleportBParticles}=await import('../src/game/teleport-b-particles.js'),{NativePlayerParticles}=await import('../src/game/player-particles.js'),{NativeGliderParticles}=await import('../src/game/glider-particles.js');
 for(const row of fixture.constructors){
  const scheduler=new NativeParticleScheduler(),player={position:{x:0,y:0,z:0},yawUnits:0},random=new NativeRandom(1),ambient=scheduler.register('ambient',new NativeAmbientParticles({random}));
  let manager;
  if(row.classId===25)manager=new NativeWaterEntryParticles({random,getPlayer:()=>player,spawn:r=>ambient.spawnEmitter(r)});
  else if(row.classId===38)manager=new NativeTeleportBParticles();
  else if(row.classId===48)manager=new NativeGliderParticles({getPlayer:()=>player});
  else manager=new NativePlayerParticles();
  scheduler.register('subject',manager);const id=manager.spawnEmitter({classId:row.classId,min:[0,0,0],max:[0,0,0],position:[0,0,0],param1:8});scheduler.syncRenderSlots();
  const subjectSlot=scheduler.slots.findIndex(s=>s?.name==='subject'&&s.id===id);assert.equal(subjectSlot,row.resultSimulationSlot);
  assert.deepEqual(scheduler.slots.filter(Boolean).map(s=>s.renderSlot),row.trace.map(t=>t.renderSlot));
  assert.deepEqual(scheduler.slots.filter(Boolean).map(s=>scheduler.renderPool.slot(s.name,s.id)),row.trace.map(t=>t.renderSlot));
 }
});

test('final boss reclaims held-cork renderer only at source init/full reset; checkpoint and replay preserve it',async()=>{
 const {NativeFinalBoss}=await import('../src/game/boss-final.js'),pool=new NativeParticleRenderPool();
 pool.allocate('named',0);pool.allocate('named',1);
 const actors=Array.from({length:6},(_,i)=>({name:String(i),specialType:7,path:[[i,0,0],[i+1,0,2]],flags:3}));
 const boss=new NativeFinalBoss({enemies:{actors},difficulty:2,pending:new Set()},{particleRenderPool:pool});assert.equal(boss.renderSlot,2);
 const s=boss.snapshot();pool.release('named',0);boss.restore(s,{mode:'native-world'});assert.equal(boss.renderSlot,2);
 boss.restore(s,{mode:'native-world',reset:true});assert.equal(boss.renderSlot,0);assert.equal(pool.slot('named',1),1);
 const replay=pool.capture();pool.release('boss5-held-cork',0);pool.allocate('extra',7);pool.restore(replay);boss.restore(s);assert.equal(boss.renderSlot,0);
});

test('original billboard and indexed loops retain mixed texture/blend descriptor order and skip inactive descriptors',()=>{
 for(const row of fixture.descriptorOrder){assert.deepEqual(row.events.filter(e=>e[0]==='state'&&e[1]===3).map(e=>e[2]),[30,10,20]);assert.deepEqual(row.events.filter(e=>e[0]==='state'&&e[1]===5).map(e=>e[2]),[1,2,0]);assert.equal(row.events.filter(e=>e[0]==='draw').length,row.primitive==='indexed'?6:3);assert.equal(row.events.some(e=>e[0]==='state'&&e[1]===1),false);}
});
