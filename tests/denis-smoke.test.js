import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeDenisSmoke}from'../src/game/denis-smoke.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/denis-smoke-emulated.json',import.meta.url)));
class Random {constructor(seed){this.state=seed;}next(){return this.state=(Math.imul(this.state,214013)+2531011)>>>0;}}
function near(a,b,label){assert.ok(Math.abs(a-b)<=Math.max(2e-5,Math.abs(b)*2e-7),`${label}: ${a} vs ${b}`);}
for(const c of evidence.cases)test(`original x86 Denis smoke: ${c.name}`,()=>{
 const random=new Random(1),player={position:Object.fromEntries(['x','y','z'].map((k,i)=>[k,c.player[i]])),yawUnits:c.yaw},manager=new NativeDenisSmoke({random,coordinateZ:1,getPlayer:()=>player});manager.spawnEmitter(c.record);let step=0;
 for(const sample of c.native){while(step<sample.step){step++;for(const [i,k]of['x','y','z'].entries())player.position[k]=Math.fround(c.player[i]+c.playerVelocity[i]*Math.min(step,c.stopAfter??Infinity));manager.stepGroup(0,step*4,player);}assert.equal(random.state,sample.randomState,`${step} RNG`);
  const g=manager.groups.get(0),n=sample.groups[0];for(const key of['age','counter','capacity'])assert.equal(g[key],n[key],`${step}/group/${key}`);assert.equal(g.record.param4,n.recordCounter);assert.deepEqual(g.record.position,n.recordPosition);assert.equal(g.particles.length,n.particles.length);
  for(let i=0;i<g.particles.length;i++){const p=g.particles[i],q=n.particles[i];for(const key of['age','lifetime','color','rgba','rotation','drawFlags'])assert.deepEqual(p[key],q[key],`${step}/${i}/${key}`);for(const key of['position','velocity','acceleration','growth','drawPosition','size'])[p[key]].flat().forEach((v,k)=>near(v,[q[key]].flat()[k],`${step}/${i}/${key}/${k}`));}
 }
});

test('Denis smoke requires the current hero only on creation and update and preserves checkpoint state',async()=>{
 const {NativeParticleScheduler}=await import('../src/game/particle-scheduler.js'),random=new Random(1),pool=new NativeParticleScheduler(),player={position:{x:10,y:20,z:30},yawUnits:0x1234},manager=pool.register('denisSmoke',new NativeDenisSmoke({random,getPlayer:()=>player}));
 const unbound=new NativeDenisSmoke({random});assert.throws(()=>unbound.spawnEmitter(evidence.cases[0].record),/current player/);assert.throws(()=>manager.spawnEmitter({...evidence.cases[0].record,param1:15658734}),/texture mode/);assert.equal(random.state,1);
 manager.spawnEmitter(evidence.cases[0].record);manager.spawnEmitter(evidence.cases[4].record);assert.deepEqual(pool.slots.slice(0,2).map(s=>[s.classId,s.phase,s.fast,s.whileSuspended]),[[18,'simulation',false,false],[18,'simulation',false,false]]);
 for(let tick=0;tick<160;tick++)pool.updateSimulation(tick,player);const saved=manager.capture(),schedule=pool.capture(),seed=random.state;
 for(let tick=160;tick<1000;tick++){player.position.x=tick;pool.updateSimulation(tick,player);}const expected=manager.capture(),end=random.state;manager.restore(saved);pool.restore(schedule);random.state=seed;
 for(let tick=160;tick<1000;tick++){player.position.x=tick;pool.updateSimulation(tick,player);pool.updateSimulation(tick,player);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);
 manager.remove(0);assert.equal(pool.slots.some(s=>s?.id===0&&s.name==='denisSmoke'),false);
});

test('Denis smoke renders original dust, snow and alpha-smoke variants',async()=>{
 const THREE=await import('three'),{createDenisSmokeVisuals}=await import('../src/denis-smoke-visuals.js'),urls=[],scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}},visuals=await createDenisSmokeVisuals(scene),player={position:{x:10,y:20,z:30},yawUnits:0x1234},manager=new NativeDenisSmoke({random:new Random(1),getPlayer:()=>player});
 for(const i of[0,2,4])manager.spawnEmitter(evidence.cases[i].record);for(const id of manager.groups.keys())manager.stepGroup(id,4,player);visuals.update(manager);
 assert.deepEqual(urls,['/assets/images/particle/smoke1.bmp.png','/assets/images/particle/snowbord.tga.png','/assets/images/particle/smoke.bmp.alpha.png']);
 for(const [id,e]of visuals.entries){const g=manager.groups.get(id),p=g.particles[0],alpha=g.record.param1===2;assert.equal(e.material.blendSrc,alpha?THREE.SrcAlphaFactor:THREE.OneFactor);assert.equal(e.material.blendDst,alpha?THREE.OneMinusSrcAlphaFactor:THREE.OneFactor);assert.equal(e.material.fog,alpha);assert.equal(e.material.depthWrite,false);assert.equal(e.geometry.drawRange.count,g.particles.length*6);const a=e.geometry.getAttribute('position').array;[0,1,2].forEach(k=>near((a[k]+a[k+6])/2,p.drawPosition[k]*(k===2?-1:1),'render center'));}
 for(const g of manager.groups.values())g.renderVisible=false;visuals.update(manager);assert.ok([...visuals.entries.values()].every(e=>!e.mesh.visible));
 for(const g of manager.groups.values())g.renderVisible=true;visuals.update(manager);assert.ok([...visuals.entries.values()].every(e=>e.mesh.visible));
 for(const id of manager.groups.keys())manager.remove(id);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();assert.equal(scene.scene.children.length,0);
});
