import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeBallisticHazards}from'../src/game/ballistic-hazards.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/ballistic-hazards-emulated.json',import.meta.url)));
class Random {constructor(seed){this.state=seed;}next(){return this.state=(Math.imul(this.state,214013)+2531011)>>>0;}}
function near(actual,expected,label){assert.ok(Math.abs(actual-expected)<=Math.max(2e-5,Math.abs(expected)*2e-7),`${label}: ${actual} vs ${expected}`);}
for(const c of evidence.cases)test(`original x86 ballistic hazard: ${c.name}`,()=>{
 const random=new Random(c.seed??1),sounds=[],effects=[],damage=[],manager=new NativeBallisticHazards({random,coordinateZ:1,applyDamage:(p,amount,{direction})=>{damage.push([direction,amount,0]);return c.acceptDamage??1;},spawnEffect:e=>effects.push(e),sounds:{
  play:(sample,tick,{position=null,near=0,far=0}={})=>sounds.push({type:'play',sample,position,near,far}),stop:()=>{},pitch:(id,value)=>sounds.push({type:'pitch',value}),volume:(id,value)=>sounds.push({type:'volume',value}),move:(id,position,tick,{near,far})=>sounds.push({type:'position',position,near,far})
 }});manager.spawnEmitter(c.record);const player={position:Object.fromEntries(['x','y','z'].map((a,i)=>[a,(c.player||[10000,10000,10000])[i]])),yawUnits:0x1234};
 let step=0;for(const sample of c.native){while(step<sample.step){sounds.length=effects.length=damage.length=0;if(c.removeAt===step)manager.remove(0,false);for(const id of manager.groups.keys())manager.stepGroup(id,step*4,player);step++;}
  assert.equal(random.state,sample.randomState,`RNG at${step}`);assert.equal(manager.groups.size,sample.groups.length);assert.deepEqual(damage,sample.damage.map(d=>[d[0]&65535,...d.slice(1)]),`damage at${step}`);
  for(const original of sample.groups){const g=manager.groups.get(original.id);for(const key of ['age','counter','capacity'])assert.equal(g[key],original[key],`group ${step}/${g.id}/${key}`);assert.equal(g.record.param3,original.damageEnabled);g.record.position.forEach((n,i)=>near(n,original.recordPosition[i],`${step}/recordPosition/${i}`));assert.equal(g.particles.length,original.particles.length);
   for(let i=0;i<g.particles.length;i++){const p=g.particles[i],n=original.particles[i];for(const key of ['age','lifetime','rgba','rotation'])assert.deepEqual(p[key],n[key],`${step}/${g.id}/${i}/${key}`);if(c.record.classId===7)assert.equal(p.texture,n.texture);
    for(const key of ['position','velocity','growth','height','drawPosition','size'])[p[key]].flat().forEach((v,k)=>near(v,[n[key]].flat()[k],`${step}/${g.id}/${i}/${key}/${k}`));}
  }
  assert.equal(sounds.length,sample.sounds.length,`sound count at${step}`);sounds.forEach((s,i)=>{const n=sample.sounds[i];assert.equal(s.type,n.type);for(const key of ['sample','near','far'])if(n[key]!==undefined)assert.equal(s[key],n[key]);if(n.position)s.position.forEach((v,k)=>near(v,n.position[k],`${step}/sound position`));if(n.value!==undefined)near(s.value,n.value,`${step}/sound value`);});
  assert.equal(effects.length,sample.effects.length);effects.forEach((e,i)=>{const n=sample.effects[i];assert.equal(e.classId,n.classId);e.position.forEach((v,k)=>near(v,n.classId===30?Math.fround((n.descriptorFloats[k+3]+n.descriptorFloats[k+6])*.5):n.descriptorFloats[k],`${step}/effect position`));assert.equal(e.flags,n.descriptorWords[18]);});
  if(sample.light.position&&manager.groups.has(0)){const light=manager.groups.get(0).light;for(const key of ['position','color','radius'])[light[key]].flat().forEach((v,k)=>near(v,[sample.light[key]].flat()[k],`${step}/light/${key}`));}
 }
});

test('ballistic groups reserve parent then child, preserve shared RNG and snapshot replay, and stop looping bomb audio',async()=>{
 const {NativeParticleScheduler}=await import('../src/game/particle-scheduler.js'),random=new Random(1),pool=new NativeParticleScheduler(),calls=[];
 const manager=pool.register('ballistics',new NativeBallisticHazards({random,sounds:{play:(...a)=>calls.push(['play',...a]),stop:(...a)=>calls.push(['stop',...a])}}));
 manager.spawnEmitter(evidence.cases[0].record);manager.spawnEmitter(evidence.cases[3].record);
 assert.deepEqual(pool.slots.slice(0,4).map(s=>[s.name,s.id,s.classId,s.phase,s.fast]),[['ballistics',0,31,'simulation',false],['ballistics',1,17,'simulation',false],['ballistics',2,22,'simulation',false],['ballistics',3,17,'simulation',false]]);
 assert.deepEqual(pool.slots.slice(0,4).map(s=>s.whileSuspended),[false,true,true,true]);
 for(let tick=0;tick<40;tick++)pool.updateSimulation(tick);const state=manager.capture(),schedule=pool.capture(),seed=random.state;
 for(let tick=40;tick<800;tick++)pool.updateSimulation(tick);const expected=manager.capture(),end=random.state;
 manager.restore(state);pool.restore(schedule);random.state=seed;for(let tick=40;tick<800;tick++){pool.updateSimulation(tick);pool.updateSimulation(tick);}
 assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);assert.ok(calls.some(c=>c[0]==='stop'&&c[1]==='bomb:0'));assert.equal(pool.slots[0],null);assert.equal(pool.slots[1],null);
});

test('bomb contact uses the native hero center, reflected Z, radius and shared damage immunity',()=>{
 const effects=[],manager=new NativeBallisticHazards({random:new Random(1),spawnEffect:e=>effects.push(e)}),record={classId:31,min:[0,32,-100],max:[400,32,-100],param1:16};
 const player={position:{x:0,y:0,z:100},health:100,yawUnits:1234};manager.spawnEmitter(record);manager.stepGroup(0,0,player);
 assert.equal(player.health,80);assert.equal(manager.groups.size,0);assert.equal(effects[0].classId,30);assert.equal(effects[0].position[2],100);
 manager.spawnEmitter(record);manager.stepGroup(2,4,player);assert.equal(player.health,80);assert.equal(manager.groups.size,2);
});

test('ballistic billboards retain source textures, keyed bomb, additive trails, camera roll and cleanup',async()=>{
 const THREE=await import('three'),{createBallisticHazardVisuals}=await import('../src/ballistic-hazard-visuals.js'),urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}};scene.camera.rotation.set(.12,.3,.2,'YXZ');
 const visuals=await createBallisticHazardVisuals(scene),manager=new NativeBallisticHazards({random:new Random(1)});manager.spawnEmitter(evidence.cases[0].record);manager.stepGroup(0,0);manager.stepGroup(1,0);visuals.update(manager);
 const bomb=visuals.entries.get(0),trail=visuals.entries.get(1),p=manager.groups.get(0).particles[0];assert.equal(bomb.geometry.drawRange.count,6);assert.equal(bomb.material.alphaTest,.5);assert.equal(bomb.material.blending,THREE.NoBlending);assert.equal(trail.material.blendSrc,THREE.OneFactor);assert.equal(trail.material.blendDst,THREE.OneFactor);assert.equal(trail.material.depthWrite,false);
 const positions=bomb.geometry.getAttribute('position').array;[0,1,2].forEach(k=>near((positions[k]+positions[6+k])/2,p.drawPosition[k]*(k===2?-1:1),'billboard center'));assert.ok(urls.includes('/assets/images/particle/bomb.bmp.keyed.png'));
 manager.remove(0);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();assert.equal(scene.scene.children.length,0);
});

test('lava hit creates70 original star particles, delayed hurt voice, source light and descriptor-ordered texture runs',async()=>{
 const THREE=await import('three'),{createBallisticHazardVisuals}=await import('../src/ballistic-hazard-visuals.js'),{NativeParticleScheduler}=await import('../src/game/particle-scheduler.js');
 const sounds=[],pool=new NativeParticleScheduler(),manager=pool.register('ballistics',new NativeBallisticHazards({random:new Random(1),sounds:{play:(...a)=>sounds.push(a)}}));
 const position=[10,20,30],id=manager.spawnImpact({position,flags:99}),group=manager.groups.get(id);assert.equal(group.particles.length,70);assert.deepEqual(group.record.position,[10,20,-30]);assert.equal(sounds.length,0);
 const player={position:{x:90,y:80,z:70}},scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async()=>new THREE.Texture()},visuals=await createBallisticHazardVisuals(scene);
 for(let tick=0;tick<=16;tick++)pool.updateSimulation(tick,player);assert.equal(group.age,5);assert.deepEqual(group.light,{position,color:[510,64,64],radius:480});assert.equal(sounds[0][0],'charact/ouch');assert.deepEqual(sounds[0][2],{position:[90,80,70],near:1024,far:2048});
 pool.syncRenderSlots();visuals.update(manager);const ordered=[...visuals.entries.entries()].sort(([,a],[,b])=>a.mesh.renderOrder-b.mesh.renderOrder);assert.deepEqual(ordered.flatMap(([key,e])=>Array(e.geometry.getAttribute('position').count/6).fill(Number(key.split('/')[1].slice(4)))),group.particles.map(p=>p.texture));assert.equal([...visuals.entries.values()].reduce((sum,e)=>sum+e.geometry.drawRange.count,0),70*6);
 const originalState=structuredClone(group.particles);group.renderVisible=false;visuals.update(manager);assert.ok([...visuals.entries.values()].every(e=>!e.mesh.visible));assert.deepEqual(group.particles,originalState);
 group.renderVisible=true;visuals.update(manager);assert.ok([...visuals.entries.values()].every(e=>e.mesh.visible));assert.equal([...visuals.entries.values()].reduce((sum,e)=>sum+e.geometry.drawRange.count,0),70*6);
 for(let tick=17;tick<=236;tick++)pool.updateSimulation(tick,player);assert.equal(manager.groups.size,0);assert.equal(pool.slots[0],null);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();
});
