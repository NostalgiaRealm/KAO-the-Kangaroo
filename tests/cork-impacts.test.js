import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeProjectiles} from '../src/game/projectiles.js';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeBallisticHazards} from '../src/game/ballistic-hazards.js';
import {NativeObjectExplosionParticles,nativeFlashDescriptor} from '../src/game/object-explosion-particles.js';
import {NativeRandom} from '../src/game/pickups.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/cork-impacts-emulated.json',import.meta.url)));
const xyz=a=>Object.fromEntries(['x','y','z'].map((k,i)=>[k,a[i]]));
for(const c of fixture.cases)for(const coordinateZ of [1,-1])test(`original cork impact producer ${c.name}, Z=${coordinateZ}`,()=>{
 const convert=a=>a.map((v,i)=>i===2?v*coordinateZ:v),log=[],player={position:xyz(convert(c.hero||[0,0,0])),health:100,yawUnits:0};
 const manager=new NativeProjectiles({coordinateZ,blocked:()=>c.blocked,
  sounds:{play:(sample,tick,options)=>log.push({type:'sound',position:options.position?convert(Object.values(options.position)):null,near:options.near,far:options.far})},
  applyDamage:(p,power)=>{log.push({type:'damage',power});return c.damage!==false;},
  spawnEffect:e=>log.push({...e,type:'effect',position:convert(e.position),min:convert(e.min),max:convert(e.max)})});
 const item=manager.spawn({origin:xyz(convert(c.position)),velocity:{x:0,y:0,z:0},power:25});
 item.velocity=xyz(convert(c.velocity||[0,0,0]));item.age=c.age||0;log.length=0;
 const remove=manager.remove.bind(manager);manager.remove=id=>{log.push({type:'remove'});remove(id);};manager.stepGroup(item.id,40,player);
 assert.deepEqual(log,c.native.events);assert.deepEqual(convert(Object.values(item.position)),c.native.position);assert.equal(item.age,c.native.age);
 const flashes=log.filter(e=>e.classId===30).map(e=>{const d=nativeFlashDescriptor(e);return {position:d.position,growth:d.growth};});assert.deepEqual(flashes,c.flashInitializers);
});
test('cork creates actual class7/30 children before freeing its pool slot, with source audio order',()=>{
 const scheduler=new NativeParticleScheduler(),random=new NativeRandom(123),audio=[],sounds={play:sample=>audio.push(sample)};
 const ballistics=scheduler.register('ballistics',new NativeBallisticHazards({random,sounds}));
 const flashes=scheduler.register('flashes',new NativeObjectExplosionParticles(random));
 const corks=scheduler.register('corks',new NativeProjectiles({sounds,spawnEffect:e=>e.classId===7?ballistics.spawnImpact(e):flashes.spawn([nativeFlashDescriptor(e)])}));
 const player={position:{x:10,y:0,z:-20},health:100,yawUnits:0,config:{}};
 corks.spawn({origin:{x:15,y:32,z:-25},velocity:{x:0,y:0,z:0},power:25});scheduler.updateSimulation(0,player);
 assert.deepEqual(audio,['engine/korek','engine/xplode','engine/punch']);assert.equal(scheduler.slots[0],null);
 assert.equal(scheduler.slots[1].classId,7);assert.equal(scheduler.slots[2].classId,30);
 assert.equal(ballistics.groups.get(0).age,1,'new child in a higher slot updates in this same native traversal');
 assert.deepEqual(ballistics.groups.get(0).record.position,[10,32,20]);
 assert.deepEqual(flashes.groups[0].particles[0].position,[15,32,-25],'flash uses cork bounds, not the hero-center origin');
 assert.equal(flashes.groups[0].age,1);assert.equal(player.health,75);assert.equal(player.enemyContactUntil,260);
});
