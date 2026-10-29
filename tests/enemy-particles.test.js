import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeEnemyParticles,nativeEnemyParticleDescriptor,nativePlayerHurtParticleDescriptor}from'../src/game/enemy-particles.js';
import{NativeRandom}from'../src/game/pickups.js';import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';
import{compareEnemyParticles}from'../tools/compare_enemy_particles.mjs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-particles-emulated.json',import.meta.url))),descriptors=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-particle-descriptors-emulated.json',import.meta.url)));
test('enemy4/8 original PC24 kernels and both constructor defects match, with separately labelled lifetime correction',()=>{
 const result=compareEnemyParticles(fixture);assert.deepEqual(result.errors,[]);assert.deepEqual(result.maxErrors,{});assert.equal(result.samples,619);assert.equal(result.particles,9670);
 for(const constructor of['4764e0','477a10']){const source=fixture.cases.find(c=>(Object.hasOwn(c,'constructor')?c.constructor:'4764e0')===constructor&&c.record.classId===4&&!c.correctedLifetime),corrected=fixture.cases.find(c=>(Object.hasOwn(c,'constructor')?c.constructor:'4764e0')===constructor&&c.correctedLifetime);
  assert.equal(source.native[0].lifetime,0);assert.equal(source.native[1].removed,true);assert.equal(corrected.native[0].lifetime,100);assert.equal(corrected.native.at(-1).step,100);assert.equal(corrected.native.at(-1).removed,true);
  const manager=new NativeEnemyParticles({random:new NativeRandom(corrected.seed)}),id=manager.spawnEmitter(corrected.record);assert.equal(manager.groups.get(id).lifetime,100);
  assert.equal(manager.random.state,corrected.native[0].randomState,'correction does not change constructor RNG draws');for(let i=0;i<100;i++)manager.stepGroup(id);assert.equal(manager.groups.size,0);assert.equal(manager.random.state,corrected.native.at(-1).randomState);
  assert.notEqual(corrected.native.at(-1).randomState,source.native.at(-1).randomState,'visible corrected effect intentionally consumes its update RNG');
 }
});
test('409560 effect descriptors reproduce native frame lookup, actor-local midpoint rotation and class-specific parameter fields',()=>{
 for(const c of descriptors.cases)for(const coordinateZ of[-1,1]){const position={x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ},frames=Array.from({length:c.frameCount},()=>c.bounds),actor={position,yawIndex:c.yawIndex,motion:c.motion,frame:c.frame,model:{motions:[]}};actor.model.motions[c.motion]={frameCount:c.frameCount,frameBoundsRaw:frames};
  const record=nativeEnemyParticleDescriptor(actor,c.classId,{coordinateZ}),center=c.classId===4?record.min:record.position;assert.deepEqual(center,c.native.center);assert.deepEqual(center,c.native.storedCenter);assert.equal(c.native.queriedFrame,c.frame%c.frameCount);assert.equal(record.classId,c.native.classId);
 }
 const player={position:{x:12,y:45,z:67},coordinateZ:-1};assert.deepEqual(nativePlayerHurtParticleDescriptor(player).position,[12,109,-67]);assert.equal(nativeEnemyParticleDescriptor({bounds:null},4),null);
});
test('enemy particle shared scheduling respects suspension/visibility, and replay snapshots preserve RNG and allocation',()=>{
 const scheduler=new NativeParticleScheduler(),random=new NativeRandom(197),manager=scheduler.register('enemy',new NativeEnemyParticles({random}));
 const id=manager.spawnEmitter(fixture.cases[0].record),other=manager.spawnEmitter(fixture.cases.find(c=>c.record.classId===8).record);assert.deepEqual(scheduler.slots.slice(0,2).map(s=>[s.classId,s.fast,s.phase]),[[4,false,'simulation'],[8,false,'simulation']]);
 scheduler.updateSimulation(0,null,null,{suspended:true});assert.equal(manager.groups.get(id).age,0);scheduler.updateSimulation(4,null,null,{visible:()=>false});assert.equal(manager.groups.get(other).age,0);
 for(let tick=5;tick<60;tick++)scheduler.updateSimulation(tick);const before=manager.capture(),pool=scheduler.capture(),rng=random.state;
 for(let tick=60;tick<410;tick++)scheduler.updateSimulation(tick);const expected=manager.capture(),expectedPool=scheduler.capture(),expectedRng=random.state;
 manager.restore(before);scheduler.restore(pool);random.state=rng;for(let tick=60;tick<410;tick++)scheduler.updateSimulation(tick);assert.deepEqual(manager.capture(),expected);assert.deepEqual(scheduler.capture(),expectedPool);assert.equal(random.state,expectedRng);assert.equal(manager.groups.size,0);assert.ok(scheduler.slots.every(s=>s===null));
});
test('enemy sprites use existing original textures, additive blending and release geometry',async()=>{
 const THREE=await import('three'),{createEnemyParticleVisuals,ENEMY_PARTICLE_TEXTURES}=await import('../src/enemy-particle-visuals.js'),texture=new THREE.Texture(),urls=[];
 for(const url of Object.values(ENEMY_PARTICLE_TEXTURES))assert.ok(fs.existsSync(new URL(`../public${url}`,import.meta.url)),url);
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return texture;}},manager=new NativeEnemyParticles({random:new NativeRandom(197),coordinateZ:-1}),visuals=await createEnemyParticleVisuals(scene);
 const id=manager.spawnEmitter(fixture.cases[0].record),other=manager.spawnEmitter(fixture.cases.find(c=>c.record.classId===8).record);manager.update(0);visuals.update(manager);assert.deepEqual(urls,Object.values(ENEMY_PARTICLE_TEXTURES));assert.equal(visuals.entries.size,2);
 for(const [key,e]of visuals.entries){assert.equal(e.material.blendSrc,THREE.OneFactor);assert.equal(e.material.blendDst,THREE.OneFactor);assert.equal(e.material.depthWrite,false);assert.equal(e.material.fog,false);assert.equal(e.material.map,texture);assert.equal(e.geometry.drawRange.count,key===id?6:384);}
 const light=manager.groups.get(id).light;assert.deepEqual(manager.lights[0].position,[light.position[0],light.position[1],-light.position[2]]);
 let freed=0;for(const e of visuals.entries.values())for(const resource of[e.material,e.geometry])resource.addEventListener('dispose',()=>freed++);manager.remove(id);manager.remove(other);visuals.update(manager);assert.equal(freed,4);assert.equal(scene.scene.children.length,0);visuals.dispose();texture.dispose();
});
