import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeAmbientParticles}from'../src/game/ambient-particles.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/ambient-particles-emulated.json',import.meta.url)));
class Random {constructor(seed){this.state=seed;}next(){return this.state=(Math.imul(this.state,214013)+2531011)>>>0;}}
function near(a,b,label){assert.ok(Math.abs(a-b)<=Math.max(2e-5,Math.abs(b)*2e-7),`${label}: ${a} vs ${b}`);}
for(const c of evidence.cases)test(`original x86 ambient particles: ${c.name}`,()=>{
 const random=new Random(1),manager=new NativeAmbientParticles({random,coordinateZ:1});manager.spawnEmitter(c.record);let step=0;
 for(const sample of c.native){while(step<sample.step){manager.events.length=0;manager.stepGroup(0);step++;}assert.equal(random.state,sample.randomState,`${step} RNG`);
  const g=manager.groups.get(0),n=sample.groups[0];assert.equal(Boolean(g),Boolean(n));if(!g)continue;
  for(const key of ['age','counter','capacity','spawnInterval','lifetime'])assert.equal(g[key],n[key],`${step}/group/${key}`);assert.equal(g.particles.length,n.particles.length);
  for(let i=0;i<g.particles.length;i++){const p=g.particles[i],q=n.particles[i];for(const key of ['age','lifetime','dead'])assert.equal(p[key],q[key],`${step}/${i}/${key}`);
   for(const key of ['position','velocity','acceleration','growth','height','fade'])[p[key]].flat().forEach((v,k)=>near(v,[q[key]].flat()[k],`${step}/${i}/${key}/${k}`));
   if(q.dead)continue;for(const key of ['rgba','rotation','drawFlags'])assert.deepEqual(p[key],q[key],`${step}/${i}/${key}`);
   for(const key of ['drawPosition','size'])[p[key]].flat().forEach((v,k)=>near(v,[q[key]].flat()[k],`${step}/${i}/${key}/${k}`));
  }
  assert.equal(manager.events.length,sample.effects.length);manager.events.forEach((e,i)=>{const q=sample.effects[i];assert.equal(e.classId,6);e.position.forEach((v,k)=>near(v,q.descriptorFloats[k],'ripple position'));for(const [key,index] of [['param1',13],['param2',14],['param3',15]])assert.equal(e[key],q.descriptorWords[index]);});
 }
});

test('ambient scheduler and checkpoint preserve source emission order and single-shot removal',async()=>{
 const {NativeParticleScheduler}=await import('../src/game/particle-scheduler.js'),random=new Random(1),pool=new NativeParticleScheduler(),manager=pool.register('ambient',new NativeAmbientParticles({random}));
 manager.spawnEmitter(evidence.cases[0].record);manager.spawnEmitter(evidence.cases[4].record);manager.spawnEmitter(evidence.cases[5].record);
 assert.deepEqual(pool.slots.slice(0,3).map(s=>[s.classId,s.phase,s.fast]),[[3,'simulation',false],[5,'simulation',false],[5,'simulation',false]]);
 for(let tick=0;tick<160;tick++)pool.updateSimulation(tick);const snapshot=manager.capture(),schedule=pool.capture(),seed=random.state;
 for(let tick=160;tick<1000;tick++)pool.updateSimulation(tick);const expected=manager.capture(),end=random.state;assert.ok(manager.groups.size>1);assert.equal(manager.groups.has(1),false);
 manager.restore(snapshot);pool.restore(schedule);random.state=seed;for(let tick=160;tick<1000;tick++){pool.updateSimulation(tick);pool.updateSimulation(tick);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);
 const ringId=manager.spawnRipple([1,2,3],.7);assert.equal(manager.groups.get(ringId).record.classId,6);manager.remove(ringId);assert.equal(pool.slots.some(s=>s?.id===ringId&&s.name==='ambient'),false);
});

test('ambient rendering uses original smoke, bubble and ripple assets, additive state and reflected coordinates',async()=>{
 const THREE=await import('three'),{createAmbientParticleVisuals}=await import('../src/ambient-particle-visuals.js'),urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}},visuals=await createAmbientParticleVisuals(scene),manager=new NativeAmbientParticles({random:new Random(1)});
 for(const i of [0,2,6])manager.spawnEmitter(evidence.cases[i].record);for(const id of manager.groups.keys())manager.stepGroup(id);visuals.update(manager);
 assert.deepEqual(urls,['/assets/images/particle/smoke.bmp.png','/assets/images/particle/banka.bmp.png','/assets/images/particle/okr2.bmp.png']);
 for(const [id,entry]of visuals.entries){const group=manager.groups.get(id),p=group.particles[0];assert.equal(entry.material.blendSrc,THREE.OneFactor);assert.equal(entry.material.blendDst,THREE.OneFactor);assert.equal(entry.material.depthWrite,false);assert.equal(entry.geometry.drawRange.count,group.particles.length*6);
  const a=entry.geometry.getAttribute('position').array;[0,1,2].forEach(k=>near((a[k]+a[k+6])/2,p.drawPosition[k]*(k===2?-1:1),'render center'));}
 const ripple=visuals.entries.get(2).geometry.getAttribute('position').array;near(ripple[1]-ripple[7],manager.groups.get(2).particles[0].size*Math.cos((0x3fff&~7)*Math.PI/32768),'original quantized ripple pitch');for(const id of manager.groups.keys())manager.remove(id);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();assert.equal(scene.scene.children.length,0);
});
