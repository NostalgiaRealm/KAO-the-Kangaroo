import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeWaterEntryParticles} from '../src/game/water-entry.js';
import {NativeAmbientParticles} from '../src/game/ambient-particles.js';
import {NativeWeatherParticles} from '../src/game/weather.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeRandom} from '../src/game/pickups.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/water-entry-emulated.json',import.meta.url)));
function setup(c){
  const random=new NativeRandom(c.seed??1),pool=new NativeParticleScheduler(),audio=[];
  const ambient=pool.register('ambient',new NativeAmbientParticles({random,coordinateZ:1}));
  const weather=pool.register('weather',new NativeWeatherParticles({random,coordinateZ:1}));
  const water=pool.register('water',new NativeWaterEntryParticles({random,coordinateZ:1,getPlayer:()=>({position:{x:c.hero[0],y:c.hero[1],z:c.hero[2]}}),
    spawn:r=>ambient.spawnEmitter(r),spawnSplash:(p,s)=>weather.spawnRainSplash(p,s),sounds:{play:(sample,tick,options={})=>audio.push({sample,position:options.position||null,near:options.near||0,far:options.far||0})}}));
  water.spawnEmitter({...c.record,classId:25});return {random,pool,ambient,weather,water,audio};
}
function near(a,b,label){assert.ok(Math.abs(a-b)<=Math.max(2e-5,Math.abs(b)*2e-7),`${label}: ${a} vs ${b}`);}
for(const c of evidence.cases)test(`original water-entry droplets, children and shared RNG: ${c.name}`,()=>{
  const {random,pool,water,audio}=setup(c);let step=0;
  assert.equal(pool.slots[c.native.slot].name,'water');
  assert.deepEqual(pool.slots.slice(0,3).map(x=>[x.classId,x.phase,x.fast]),[[5,'simulation',false],[6,'simulation',false],[25,'simulation',false]]);
  for(const n of c.native.samples){
    while(step<n.step)pool.updateSimulation(++step*4);
    assert.equal(random.state,n.randomState,`step${step} RNG`);
    const g=water.groups.get(0);assert.equal(!!g,n.alive,`step${step} alive`);if(!g)continue;
    assert.equal(g.age,n.age);assert.equal(g.particles.length,n.particles.length);
    for(let i=0;i<g.particles.length;i++){
      const p=g.particles[i],q=n.particles[i];
      for(const key of ['age','dead','rgba','drawFlags'])assert.deepEqual(p[key],q[key],`${step}/${i}/${key}`);
      for(const key of ['position','velocity','acceleration','growth','drawPosition','size'])
        [p[key]].flat().forEach((v,k)=>near(v,[q[key]].flat()[k],`${step}/${i}/${key}/${k}`));
    }
    if(!step)assert.deepEqual(audio,n.sounds);
  }
});

test('water child callbacks preserve initializer order, source sound coordinates and replay RNG',()=>{
  const c=evidence.cases[0],{random,pool,water,weather,ambient}=setup(c);
  assert.deepEqual(water.events.map(e=>e.classId),[5,6]);
  assert.deepEqual(water.groups.get(0).bounds,{min:[-65553,-65553,-65553],max:[65553,65553,65553]});
  for(let tick=4;tick<=40;tick+=4)pool.updateSimulation(tick);
  const saved={water:water.capture(),weather:weather.capture(),ambient:ambient.capture(),pool:pool.capture(),random:random.state};
  for(let tick=44;tick<=200;tick+=4)pool.updateSimulation(tick);
  const expected={water:water.capture(),weather:weather.capture(),ambient:ambient.capture(),pool:pool.capture(),random:random.state};
  water.restore(saved.water);weather.restore(saved.weather);ambient.restore(saved.ambient);pool.restore(saved.pool);random.state=saved.random;
  for(let tick=44;tick<=200;tick+=4)pool.updateSimulation(tick);
  assert.deepEqual({water:water.capture(),weather:weather.capture(),ambient:ambient.capture(),pool:pool.capture(),random:random.state},expected);
});

test('water droplets use original ripple texture and preserve visibility and disposal',async()=>{
  const THREE=await import('three'),{createWaterEntryVisuals}=await import('../src/water-entry-visuals.js'),urls=[];
  const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}};
  const visuals=await createWaterEntryVisuals(scene),{water}=setup(evidence.cases[0]);water.coordinateZ=-1;water.stepGroup(0);visuals.update(water);
  assert.deepEqual(urls,['/assets/images/particle/ripple.bmp.png']);
  const e=visuals.entries.get(0),p=water.groups.get(0).particles[0],a=e.geometry.getAttribute('position').array;
  assert.equal(e.geometry.drawRange.count,96);assert.equal(e.material.blendSrc,THREE.OneFactor);assert.equal(e.material.depthWrite,false);
  for(let k=0;k<3;k++)near((a[k]+a[k+6])/2,p.drawPosition[k]*(k===2?-1:1),'prepared center');
  water.groups.get(0).renderVisible=false;visuals.update(water);assert.equal(e.mesh.visible,false);
  water.groups.get(0).renderVisible=true;visuals.update(water);assert.equal(e.mesh.visible,true);
  water.remove(0);visuals.update(water);assert.equal(visuals.entries.size,0);visuals.dispose();assert.equal(scene.scene.children.length,0);
});
