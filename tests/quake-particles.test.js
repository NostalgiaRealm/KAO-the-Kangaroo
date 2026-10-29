import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeQuakeParticles} from '../src/game/quake-particles.js';
import {NativeRandom} from '../src/game/pickups.js';
const evidence = JSON.parse(fs.readFileSync(new URL('../evidence/native/quake-emulated.json',import.meta.url)));
for (const c of evidence.cases) test(`original x86 quake: ${c.name}`, () => {
  const random = new NativeRandom(c.seed ?? 1), sounds = [], manager = new NativeQuakeParticles({random, coordinateZ:1, sounds:{play:(...args)=>sounds.push(args)}});
  manager.spawnEmitter(c.record); let step = 0;
  for (const sample of c.native) {
    while (step < sample.step) { manager.stepGroup(0); step++; }
    const group = manager.groups.get(0);
    assert.equal(random.state, sample.randomState, `RNG at ${step}`);
    for (const key of ['age','counter','capacity']) assert.equal(group[key], sample[key]);
    assert.equal(group.particles.length, sample.particles.length);
    for (let i=0; i<group.particles.length; i++) for (const [key,value] of Object.entries(sample.particles[i])) assert.deepEqual(group.particles[i][key],value,`${step}/${i}/${key}`);
    if (sample.light.radius !== undefined) {
      assert.deepEqual(group.light.position,Object.fromEntries(['x','y','z'].map((k,i)=>[k,sample.light.position[i]])));
      assert.deepEqual(group.light.color,sample.light.color); assert.equal(group.light.radius,sample.light.radius,`light at ${step}`);
    }
  }
  assert.equal(sounds[0][0],'engine/quake'); assert.equal(sounds[0][2].near,c.native[0].sounds[0].near); assert.equal(sounds[0][2].far,c.native[0].sounds[0].far);
});

test('quake pool slots, checkpoint replay, sound cleanup and original texture',async()=>{
 const random=new NativeRandom(1),calls=[],sounds=[],manager=new NativeQuakeParticles({random,sounds:{play:(...args)=>sounds.push(args),stop:(...args)=>sounds.push(args)}});
 manager.schedulerName='quake';manager.scheduler={allocate:(...args)=>calls.push(args),allocateLight:(...args)=>calls.push(['light',...args]),release:(...args)=>calls.push(args)};manager.spawnEmitter(evidence.cases[0].record);
 assert.deepEqual(calls[0],['quake',0,14,{phase:'simulation',whileSuspended:true}]);assert.deepEqual(calls[1],['light','quake',0]);
 for(let tick=0;tick<100;tick++)manager.update(tick);const snapshot=manager.capture(),seed=random.state;
 for(let tick=100;tick<700;tick++)manager.update(tick);const expected=manager.capture(),end=random.state;
 manager.restore(snapshot);random.state=seed;for(let tick=100;tick<700;tick++){manager.update(tick);manager.update(tick);}assert.deepEqual(manager.capture(),expected);assert.equal(random.state,end);
 const THREE=await import('three'),{createWeatherVisuals}=await import('../src/weather-visuals.js'),urls=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async url=>{urls.push(url);return new THREE.Texture();}};
 const visuals=await createWeatherVisuals(scene,{textures:{14:'/assets/images/particle/quake.bmp.png'}});visuals.update(manager);
 assert.deepEqual(urls,['/assets/images/particle/quake.bmp.png']);assert.equal(visuals.entries.get(0).geometry.drawRange.count,48);
 manager.remove(0);assert.deepEqual(sounds.at(-1),['quake:0',0]);visuals.update(manager);assert.equal(scene.scene.children.length,0);visuals.dispose();
});
