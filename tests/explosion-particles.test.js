import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { Scene,PerspectiveCamera,Texture,OneFactor,Matrix4 } from 'three';
import { NativeRandom } from '../src/game/pickups.js';
import { NativeObjectExplosionParticles,nativeExplosionParticleDescriptors } from '../src/game/object-explosion-particles.js';
import { createExplosionParticleVisuals,objectExplosionFaces } from '../src/explosion-particle-visuals.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/explosion-particles-emulated.json',import.meta.url)));
for(const fixture of evidence.cases)test(`original x86 explosion particle${fixture.descriptor.type} state, birth, reset and lifetime`,()=>{
  const rng=new NativeRandom(evidence.seed),state=new NativeObjectExplosionParticles(rng);state.spawn([fixture.descriptor]);let step=0;
  for(const expected of fixture.samples) {
    while(step<expected.step){step++;state.updateNativeTicks(step*4-1);}
    assert.equal(rng.state,expected.randomState,`step${step} RNG`);
    assert.equal(state.groups.length,expected.dead?0:1);if(expected.dead)continue;
    const group=state.groups[0];assert.equal(group.age,expected.groupAge);assert.equal(group.particles.length,expected.particles.length);
    group.particles.forEach((p,i)=>{
      const n=expected.particles[i];for(const key of ['age','lifetime','growth','size'])assert.equal(p[key]??0,n[key],`step${step} particle${i} ${key}`);
      for(const key of ['position','velocity'])if(p[key])p[key].forEach((v,k)=>assert.ok(Math.abs(v-n[key][k])<=Math.max(3e-5,Math.abs(v)*3e-7),`step${step} ${key}${k}: ${v} vs${n[key][k]}`));
      if(step)assert.equal(p.alpha,n.rgba>>>24);
    });
  }
});
test('particle updates only on original four tick batches and component replay consumes identical random draws',()=>{
  const random=new NativeRandom(1),state=new NativeObjectExplosionParticles(random);state.spawn([evidence.cases[0].descriptor]);
  for(let tick=0;tick<40;tick++)state.updateNativeTicks(tick);
  const snapshot=state.capture(),seed=random.state;
  for(let tick=40;tick<140;tick++)state.updateNativeTicks(tick);const expected=state.capture(),end=random.state;
  state.restore(snapshot);random.state=seed;
  for(let tick=40;tick<140;tick++){state.updateNativeTicks(tick);state.updateNativeTicks(tick);}
  assert.deepEqual(state.capture(),expected);assert.equal(random.state,end);
});
test('object particle sampler uses original polygon count and bbox flash selection',()=>{
  const faces=Array.from({length:24},(_,i)=>[[i,0,0],[i,6,0],[i,0,3]]),bounds={min:[0,0,0],max:[30,40,0]},state={nativeFlags:0,explosion:{speed:.3,spread:1,gravity:.2,rate:1}};
  const smoke=nativeExplosionParticleDescriptors(state,bounds,faces);assert.equal(smoke.length,8);assert.deepEqual(smoke.map(p=>p.position[0]),[0,3,6,9,12,15,18,21]);
  const flash=nativeExplosionParticleDescriptors({...state,nativeFlags:0x80000},bounds,faces);assert.deepEqual(flash,[{type:30,position:[15,20,0],growth:.25}]);
});
test('moving object smoke samples untriangulated source polygons in world coordinates',()=>{
  const scene={data:{collisions:[{sourceOffset:5,positions:[0,0,0,1,0,0,1,0,1,0,0,1],polygons:[[0,1,2,3]]}]},events:{transforms:new Map([[5,{matrix:new Matrix4().makeTranslation(20,30,40)}]])}};
  assert.deepEqual(objectExplosionFaces(scene,{id:5}),[[[20,30,40],[21,30,40],[21,30,41],[20,30,41]]]);
});
test('explosion particle adapter restores render entries, atlas frames and additive state without private RNG',async()=>{
  const scene={scene:new Scene(),camera:new PerspectiveCamera(),texture:async()=>new Texture(),events:{random:new NativeRandom(1)}};
  const adapter=await createExplosionParticleVisuals(scene);adapter.state.spawn([{type:30,position:[1,2,3],growth:.5}]);adapter.updateNativeTicks(3);adapter.updateNativeTicks(7);adapter.update();
  const entry=[...adapter.entries.values()][0];assert.equal(entry.material.blendSrc,OneFactor);assert.equal(entry.material.blendDst,OneFactor);assert.equal(entry.material.depthWrite,false);
  assert.deepEqual(entry.mesh.position.toArray(),[1,2,3]);assert.equal(entry.mesh.scale.x,80);assert.equal(entry.geometry.getAttribute('uv').getX(0),1/8);
  const snapshot=adapter.capture();adapter.restore();assert.equal(adapter.entries.size,0);adapter.restore(snapshot);assert.equal(adapter.entries.size,1);
  adapter.dispose();assert.equal(scene.scene.children.length,0);
});
