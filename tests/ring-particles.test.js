import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeRingParticles}from'../src/game/ring-particles.js';import{NativeRandom}from'../src/game/pickups.js';import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/ring-particles-emulated-20261026.json',import.meta.url)));
for(const c of fixture.cases)test(`original CLASS_RING11: ${c.name}`,()=>{
 const random=new NativeRandom(c.seed??1),pool=new NativeParticleScheduler(),manager=pool.register('ring',new NativeRingParticles({random,coordinateZ:1}));
 if(c.lightHandle===0xffffffff)for(let i=0;i<128;i++)pool.lightPool.allocate('other',i);
 manager.spawnEmitter(c.record);assert.equal(pool.slots[0].lightHandles?.length||0,c.native.allocations);assert.equal(manager.groups.get(0).lightHandle,c.native.lightHandle===0xffffffff?-1:c.native.lightHandle);
 assert.deepEqual(manager.groups.get(0).bounds,c.native.bounds[0]);
 for(const n of c.native.samples){if(n.step)manager.stepGroup(0);assert.equal(random.state,n.randomState,`step${n.step} RNG`);const g=manager.groups.get(0);assert.equal(!g,n.dead);if(!g)continue;
  assert.equal(g.age,n.age);assert.deepEqual(g.light||{},n.light,`step${n.step} light`);
  for(const [key,value]of Object.entries(n.particle)){const actual=g.particles[0][key];if(value==='NaN')assert.ok(Number.isNaN(actual));else assert.deepEqual(actual,value,`step${n.step} ${key}`);}
 }
});
test('ring scheduled visibility/suspension, exact replay and native checkpoint removal retain shared RNG',()=>{
 const random=new NativeRandom(123),pool=new NativeParticleScheduler(),manager=pool.register('ring',new NativeRingParticles({random}));manager.spawnEmitter(fixture.cases[0].record);
 pool.updateSimulation(0,null,null,{visible:()=>false});assert.equal(manager.groups.get(0).age,0);pool.updateSimulation(4,null,null,{suspended:true});assert.equal(manager.groups.get(0).age,0);
 const saved={pool:pool.capture(),manager:manager.capture(),seed:random.state};
 const advance=()=>{for(let tick=8;tick<81;tick++)pool.updateSimulation(tick);return {pool:pool.capture(),manager:manager.capture(),seed:random.state};};const expected=advance();manager.restore(saved.manager);pool.restore(saved.pool);random.state=saved.seed;assert.deepEqual(advance(),expected);
 const seed=random.state;pool.clearNative(20);assert.equal(manager.groups.size,0);assert.equal(pool.lights.length,0);manager.spawnEmitter(fixture.cases[0].record);assert.equal(random.state,seed);assert.equal(manager.groups.get(1).age,0);assert.equal(pool.slots[0].lightHandles[0],0);
});
test('class11 dispatch is separate from class10 and class13 and invalid height never reaches rendering',async()=>{
 const {SceneEvents}=await import('../src/scene-events.js'),random=new NativeRandom(1),manager=new NativeRingParticles({random});
 const event={ring:manager,electricity:{},teleport:{},particleManager:SceneEvents.prototype.particleManager};
 assert.equal(event.particleManager(11),manager);assert.equal(event.particleManager(10),event.electricity);assert.equal(event.particleManager(13),event.teleport);
 const id=SceneEvents.prototype.spawnNativeParticle.call(event,fixture.cases[6].record);manager.stepGroup(id);assert.ok(Number.isNaN(manager.groups.get(id).particles[0].scale));assert.equal(manager.groups.get(id).particles[0].drawn,false);
 const THREE=await import('three'),{createTeleportVisuals}=await import('../src/teleport-visuals.js'),base=new THREE.Mesh(new THREE.BoxGeometry(),new THREE.MeshBasicMaterial()),policies=[];
 const scene={scene:new THREE.Scene(),model:async path=>{assert.equal(path,'particle/ring/ring.msh');return {mesh:base};},cloneModelDraw:()=>({setPolicy:p=>policies.push(p)})};
 const visuals=await createTeleportVisuals(scene,{name:'ring'});visuals.update(manager);assert.equal(visuals.entries.get('0:0').visible,false);assert.ok(Number.isFinite(visuals.entries.get('0:0').scale.x));
 manager.remove(id);const live=manager.spawnEmitter(fixture.cases[0].record);manager.stepGroup(live);manager.groups.get(live).renderSlot=37;visuals.update(manager);
 const mesh=visuals.entries.get('1:0'),particle=manager.groups.get(live).particles[0];assert.equal(mesh.name,'original-ring-1:0');assert.equal(mesh.visible,true);assert.deepEqual(mesh.position.toArray(),[particle.drawPosition[0],particle.drawPosition[1],-particle.drawPosition[2]]);assert.equal(mesh.material.opacity,(particle.rgba>>>24)/255);assert.equal(mesh.material.blendSrc,THREE.OneFactor);assert.equal(mesh.material.blendDst,THREE.OneFactor);assert.equal(mesh.material.depthWrite,false);assert.deepEqual(policies.at(-1),{forceDoubleSided:true});
 manager.remove(live);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();base.geometry.dispose();base.material.dispose();
});
test('actual scene named Ring checkpoint reconstructs only named owners and replay restores exact live state',async()=>{
 const THREE=await import('three'),{SceneEvents}=await import('../src/scene-events.js');
 const particle='Emiter Class=CLASS_RING\nEmiter Name=ring\nEmiter Active=1\nEmiter Min=1,2,3\nEmiter Max=10,100,30\nEmiter Param2=160\nEmiter Param3=16\nEmiter Param4=128\nEmiter Color=1223663';
 const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:new Map(),enemies:{random:{next:()=>0}},data:{zones:[],scripts:{particle,prog_ini:'',prog_run:''}},objectStates:{capture:()=>({}),restore(){},apply(){},get:()=>null}};scene.scene.background=new THREE.Color(0);
 const events=new SceneEvents(scene);assert.equal(events.ring.groups.size,1);assert.equal(events.electricity.beams.size,0);
 for(let tick=0;tick<=16;tick++)events.particleScheduler.updateSimulation(tick);const native=events.capture({mode:'native-world'}),saved=events.capture();assert.equal('ring'in native,false);assert.equal(saved.ring.groups[0][1].age,5);
 events.spawnNativeParticle(fixture.cases[0].record);events.particleScheduler.updateSimulation(20);events.restore(saved);assert.deepEqual(events.ring.capture(),saved.ring);assert.deepEqual(events.particleScheduler.capture(),saved.particleScheduler);
 events.spawnNativeParticle(fixture.cases[0].record);const seed=events.random.state;events.restore(native,16);assert.equal(events.ring.groups.size,1);assert.equal(events.random.state,seed);const id=events.particles.get('ring').handle;assert.equal(events.ring.groups.get(id).age,0);assert.deepEqual(events.particleScheduler.lightPool.slots.filter(Boolean).map(o=>[o.name,o.id]),[['ring',id]]);
});
