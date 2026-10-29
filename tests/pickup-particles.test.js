import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePickupParticles} from '../src/game/pickup-particles.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/pickup-particles-emulated.json',import.meta.url)));
for(const c of fixture.cases)for(const coordinateZ of [-1,1])test(`pickup15 original PC24 ${c.name} z=${coordinateZ}`,()=>{
 const sounds=[],manager=new NativePickupParticles({coordinateZ,sounds:{play:sample=>sounds.push(sample)}}),scheduler=new NativeParticleScheduler();scheduler.register('pickup',manager);
 const id=manager.spawnEmitter({classId:15,min:c.position,max:c.position,param1:c.type});
 assert.deepEqual(sounds,c.native.sounds.map(s=>s.sample));assert.deepEqual(manager.groups.get(id).bounds,c.native.bounds);
 for(const row of c.native.rows){const g=manager.groups.get(id);assert.equal(!!g,row.alive,`step${row.step}`);
  if(g){assert.equal(g.age,row.age);assert.equal(g.counter,row.counter);assert.deepEqual(g.particles.map(({position,velocity,acceleration,age,size,rgba,drawPosition,drawFlags})=>({position,velocity,acceleration,age,size,rgba,drawPosition,drawFlags})),row.particles,`step${row.step}`);
   if(row.light&&Object.keys(row.light).length)assert.deepEqual(g.light,{...row.light,position:{x:row.light.position[0],y:row.light.position[1],z:row.light.position[2]*coordinateZ}});
   assert.deepEqual(row.phaseFlags,[0,0,0]);manager.stepGroup(id);
  }
 }
 assert.equal(scheduler.slots.filter(Boolean).length,0);assert.deepEqual(manager.lights,[]);
});
for(const [index,c]of fixture.producers.entries())test(`pickup producer4678f0 original boundary ${index}`,()=>{
 const events=[],p={position:{x:10,y:20,z:-30},health:c.health??100,coins:c.coins??0,lives:3,tick:1,config:{Energy:100}},
  pickups=new NativePickups(p,[{type:c.type,position:[12,25,-32],difficulty:2}],{random:{range:()=>c.resolvedType},
   sounds:{play:sound=>events.push({sound})},spawnEffect:({tick,...effect})=>events.push({...effect,position:effect.position.map((v,k)=>k===2?-v:v)})});
 const output=pickups.update({tick:0,quarterStep:true});assert.deepEqual(events,c.native.events);assert.equal(p.health,c.native.health);assert.equal(p.coins,c.native.coins);assert.equal(p.lives,c.native.lives);assert.equal(+pickups.items[0].active,c.native.active);
 const sound=new NativeSoundEvents([]);assert.doesNotThrow(()=>sound.pickupEvents(output));assert.deepEqual(sound.drain(),[],'constructor/coin already scheduled sound once');
});
test('checkpoint15 is created after native-world capture, before decrement, at hero base',()=>{
 const order=[],p={position:{x:1,y:2,z:3},health:100,grounded:true,tick:4,config:{Energy:100}},pickups=new NativePickups(p,[],{spawnEffect:e=>order.push({effect:e,count:p.checkpoints})});
 assert.equal(pickups.placeCheckpoint({held:new Set(['checkpoint']),tick:4,groundNormalY:1,sceneId:'level.01'},()=>{order.push('capture');return {};}),true);
 assert.deepEqual(order,['capture',{effect:{classId:15,param1:254,position:[1,2,3],tick:4},count:1}]);assert.equal(p.checkpoints,0);assert.equal(pickups.events[0].soundHandled,true);
});
