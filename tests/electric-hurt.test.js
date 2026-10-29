import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeElectricHurt}from'../src/game/electric-hurt.js';
import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/electric-hurt-emulated.json',import.meta.url)));
class Random{constructor(seed){this.state=seed;}next(){return this.state=(Math.imul(this.state,214013)+2531011)>>>0;}}
for(const c of evidence.cases)test(`original electrical hurt24: ${c.name}`,()=>{
 const random=new Random(c.seed),player={position:Object.fromEntries(['x','y','z'].map((k,i)=>[k,c.player[i]])),yawUnits:c.yaw},sounds=[],manager=new NativeElectricHurt({random,coordinateZ:1,getPlayer:()=>player,sounds:{play:(...a)=>sounds.push(a)}});manager.spawnEmitter(c.record);let step=0;
 for(const n of c.native){while(step<n.step){step++;for(const[i,k]of['x','y','z'].entries())player.position[k]=Math.fround(c.player[i]+c.velocity[i]*step);manager.stepGroup(0,step*4,player);}
  const g=manager.groups.get(0);assert.equal(Boolean(g),n.alive,`${step} alive`);assert.equal(random.state,n.randomState,`${step} RNG`);assert.deepEqual(n.phaseFlags,[0,0,0]);
  assert.deepEqual(sounds,n.sounds.length?[['engine/porazeni',0]]:[],`${step} sound`);sounds.length=0;
  if(!g)continue;assert.equal(g.age,n.age);assert.equal(g.particles.length,n.particles.length);
  g.particles.forEach((p,i)=>{const q=n.particles[i];for(const key of['offset','rgba','drawFlags','blendMode','angles'])assert.deepEqual(p[key],q[key],`${step}/${i}/${key}`);
   if(step)assert.deepEqual(p.matrix.slice(0,15),q.matrix.slice(0,15),`${step}/${i}/matrix`);else assert.equal(p.matrix,null);
  });
 }
});
test('electrical hurt shares simulation slots, preserves replay, and clears without stopping its one-shot',()=>{
 const random=new Random(1),pool=new NativeParticleScheduler(),player={position:{x:1,y:2,z:3},yawUnits:0},sounds=[],manager=pool.register('electricHurt',new NativeElectricHurt({random,getPlayer:()=>player,sounds:{play:(...a)=>sounds.push(a)}}));
 assert.throws(()=>new NativeElectricHurt({random}).spawnEmitter(evidence.cases[0].record),/current player/);assert.equal(random.state,1);
 manager.spawnEmitter(evidence.cases[0].record);assert.deepEqual(pool.slots[0],{name:'electricHurt',id:0,classId:24,phase:'simulation',fast:false,always:false,whileSuspended:false,renderSlot:0});
 pool.updateSimulation(0,player);const saved=manager.capture(),schedule=pool.capture(),seed=random.state;
 for(let tick=1;tick<60;tick++)pool.updateSimulation(tick,player);const expected=manager.capture(),end=random.state;
 manager.restore(saved);pool.restore(schedule);random.state=seed;
 for(let tick=1;tick<60;tick++){pool.updateSimulation(tick,player);pool.updateSimulation(tick,player);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);assert.equal(sounds.length,1);
 const age=manager.groups.get(0).age;pool.updateSimulation(60,player,null,{suspended:true});assert.equal(manager.groups.get(0).age,age);
 pool.clearNative(60);assert.equal(manager.groups.size,0);assert.equal(pool.slots.filter(Boolean).length,0);assert.equal(sounds.length,1);
});
test('original cross renderer uses ring2, native reflected matrices and visibility, and releases resources',async()=>{
 const THREE=await import('three'),{createElectricHurtVisuals,ELECTRIC_HURT_TEXTURE}=await import('../src/electric-hurt-visuals.js'),data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/particle/cross/cross.msh.json',import.meta.url)));
 const scene={scene:new THREE.Scene(),animations:[],resources:new Set(),requests:[]};scene.model=async(...args)=>{scene.requests.push(args);const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial({map:new THREE.Texture()})),animation={};scene.resources.add(geometry);scene.resources.add(mesh.material);scene.animations.push(animation);return {mesh,data,animation};};
 const visual=await createElectricHurtVisuals(scene),player={position:{x:1,y:2,z:3},yawUnits:0x1234},manager=new NativeElectricHurt({random:new Random(1),getPlayer:()=>player});manager.spawnEmitter(evidence.cases[0].record);visual.update(manager);
 assert.equal(scene.requests[0][0],'particle/cross/cross.msh');assert.equal(scene.requests[0][2],ELECTRIC_HURT_TEXTURE);assert.equal(scene.animations.length,0);
 let e=visual.entries.get(0);assert.equal(e.meshes.length,16);assert.deepEqual(e.meshes[0].matrix.elements,new THREE.Matrix4().elements);assert.equal(e.material.blendSrc,THREE.OneFactor);assert.equal(e.material.blendDst,THREE.OneFactor);assert.equal(e.material.depthWrite,false);assert.equal(e.material.alphaTest,0);assert.equal(e.material.side,THREE.DoubleSide);assert.equal(e.material.opacity,128/255);
 manager.stepGroup(0,4,player);visual.update(manager);const p=manager.groups.get(0).particles[0];
 assert.deepEqual(e.meshes[0].matrix.elements,p.matrix.map((v,k)=>v*((k%4===2)!==(Math.floor(k/4)===2)?-1:1)));assert.equal(e.material.opacity,(p.rgba>>>24)/255);
 manager.groups.get(0).renderVisible=false;visual.update(manager);assert.ok(e.meshes.every(m=>!m.visible));manager.groups.get(0).renderVisible=true;player.position.x=200;manager.stepGroup(0,8,player);visual.update(manager);assert.ok(e.meshes.every(m=>m.visible));assert.equal(e.meshes[0].matrix.elements[12],manager.groups.get(0).particles[0].matrix[12]);
 let disposed=0;e.geometry.addEventListener('dispose',()=>disposed++);e.material.addEventListener('dispose',()=>disposed++);manager.remove(0);visual.update(manager);assert.equal(disposed,2);assert.equal(scene.scene.children.length,0);visual.dispose();visual.dispose();assert.equal(scene.resources.size,0);
});
test('electrical cross cancellation after model loading disposes its owned geometry and material',async()=>{
 const THREE=await import('three'),{createElectricHurtVisuals}=await import('../src/electric-hurt-visuals.js'),controller=new AbortController(),scene={scene:new THREE.Scene(),resources:new Set(),animations:[]};
 scene.model=async()=>{const mesh=new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial()),animation={};scene.resources.add(mesh.geometry);scene.resources.add(mesh.material);scene.animations.push(animation);controller.abort();return {mesh,animation};};
 await assert.rejects(createElectricHurtVisuals(scene,{signal:controller.signal}),{name:'AbortError'});assert.equal(scene.resources.size,0);assert.equal(scene.animations.length,0);
});
