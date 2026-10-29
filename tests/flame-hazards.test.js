import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { Scene,PerspectiveCamera,Texture,OneFactor } from 'three';
import { NativeFlameHazards } from '../src/game/flame-hazards.js';
import { NativeRandom } from '../src/game/pickups.js';
import { createFlameVisuals } from '../src/flame-visuals.js';
const reference=JSON.parse(fs.readFileSync(new URL('../evidence/native/flame-hazards-emulated.json',import.meta.url)));
for(const fixture of reference.cases)test(`original x86 flame simulation: ${fixture.name}`,()=>{
  const random=new NativeRandom(fixture.seed),manager=new NativeFlameHazards({random,coordinateZ:1});manager.torchIndex=fixture.torchIndex||0;manager.spawnEmitter(fixture.record);
  const player=fixture.player&&{position:Object.fromEntries(['x','y','z'].map((axis,i)=>[axis,fixture.player[i]])),yawUnits:0x1234,health:10000};let step=0;
  for(const expected of fixture.native) {
    while(step<expected.step){step++;manager.update(step*4-1,player);}
    assert.equal(random.state,expected.randomState,`step${step} RNG`);
    assert.equal(manager.groups.size,expected.dead?0:1);if(expected.dead)continue;
    const group=manager.groups.get(0);assert.equal(group.age,expected.age);assert.equal(group.capacity,expected.capacity);assert.equal(group.soundThreshold,expected.soundThreshold);
    assert.equal(group.particles.length,expected.particles.length);
    group.particles.forEach((p,i)=>{
      const n=expected.particles[i];for(const key of ['age','lifetime','growth','fade','size','rotation'])assert.equal(p[key]??0,n[key],`step${step} particle${i} ${key}`);
      for(const key of ['position','velocity'])p[key].forEach((v,k)=>assert.ok(Math.abs(v-n[key][k])<=Math.max(1e-5,Math.abs(v)*2e-7),`step${step} ${i} ${key}${k}: ${v} vs${n[key][k]}`));
      assert.equal(p.alpha??0,n.rgba>>>24,`step${step} particle${i} alpha`);
    });
    if(group.light){assert.deepEqual(group.light,expected.light,`step${step} light`);}
    assert.equal(manager.events.filter(e=>e.type==='flamer-contact').length,expected.damage.length,`step${step} damage calls`);
  }
});
test('flame checkpoint restore preserves shared RNG and future sounds, removal and lights',()=>{
  const random=new NativeRandom(1),manager=new NativeFlameHazards({random});manager.spawnEmitter(reference.cases[0].record);manager.spawnEmitter(reference.cases[1].record);
  for(let tick=0;tick<80;tick++)manager.update(tick);const snapshot=manager.capture(),seed=random.state;
  for(let tick=80;tick<500;tick++)manager.update(tick);const result=manager.capture(),end=random.state;
  manager.restore(snapshot);random.state=seed;for(let tick=80;tick<500;tick++){manager.update(tick);manager.update(tick);}
  assert.deepEqual(manager.capture(),result);assert.equal(random.state,end);
});
test('flamer kills eligible actors with original segment spheres and preserves Flags1 hero exclusion',()=>{
  const manager=new NativeFlameHazards({random:new NativeRandom(1),coordinateZ:1});manager.spawnEmitter({...reference.cases[1].record,flags:1});
  const actor={position:{x:0,y:0,z:0},state:0,destroyable:true},excluded={position:{...actor.position},state:0,destroyable:false};
  const player={position:{...actor.position},health:100,yawUnits:0};
  for(let tick=0;tick<200;tick++)manager.update(tick,player,{actors:[actor,excluded]});
  assert.equal(actor.state,5);assert.equal(actor.noRespawn,true);assert.equal(excluded.state,0);assert.equal(player.health,100);
});
test('flame renderer uses original encoded RGB, reflected position, additive state and source rotation quantization',async()=>{
  const scene={scene:new Scene(),camera:new PerspectiveCamera(),texture:async()=>new Texture()},visuals=await createFlameVisuals(scene),manager=new NativeFlameHazards({random:new NativeRandom(1)});
  manager.spawnEmitter(reference.cases[0].record);manager.update(3);visuals.update(manager);
  const p=manager.groups.get(0).particles[0],entry=[...visuals.entries.values()][0];
  assert.deepEqual(entry.mesh.position.toArray(),[p.position[0],p.position[1],-p.position[2]]);assert.equal(entry.material.blendSrc,OneFactor);assert.equal(entry.material.blendDst,OneFactor);assert.equal(entry.material.depthWrite,false);
  assert.equal(entry.mesh.rotation.z,(p.rotation&~7)*Math.PI/32768);
  const group=manager.groups.get(0);group.renderVisible=false;visuals.update(manager);assert.equal(entry.mesh.visible,false);assert.equal(p.drawn,true);
  p.position[0]+=12;group.renderVisible=true;visuals.update(manager);assert.equal(entry.mesh.visible,true);assert.equal(entry.mesh.position.x,p.position[0]);
  p.drawn=false;visuals.update(manager);assert.equal(entry.mesh.visible,false);
  manager.remove(0);visuals.update(manager);assert.equal(visuals.entries.size,0);visuals.dispose();
});
