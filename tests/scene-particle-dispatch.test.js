import test from 'node:test';
import assert from 'node:assert/strict';
import {SceneEvents} from '../src/scene-events.js';
import {NativeGloveSmokeParticles} from '../src/game/glove-smoke-particles.js';
import {NativeObjectExplosionParticles} from '../src/game/object-explosion-particles.js';
import {NativeRandom} from '../src/game/pickups.js';

test('native no-op and undefined classes never enter a particle manager',()=>{
  const events={electricity:{pending:new Set()},particleManager:()=>{throw new Error('no-op dispatched to a particle manager');}};
  for(const [classId,handle]of [[12,0],[27,-1],[2,-1],[20,-1]])assert.equal(SceneEvents.prototype.spawnNativeParticle.call(events,{classId}),handle);
  assert.deepEqual([...events.electricity.pending],['undefined native particle class2','undefined native particle class20']);
});

test('native glove completion places its child flash at reflected bounds center exactly once',()=>{
  const random=new NativeRandom(0x12345),explosions=new NativeObjectExplosionParticles(random);
  const events={scene:{explosionParticles:{state:explosions}},spawnEffect:SceneEvents.prototype.spawnEffect};
  const trail=new NativeGloveSmokeParticles({random,coordinateZ:-1,spawn:r=>SceneEvents.prototype.spawnNativeParticle.call(events,r)});
  const id=trail.startGlove();trail.moveGlove([128,256,512]);trail.finishGlove(id,'hit');trail.stepGroup(id);
  assert.equal(explosions.groups.length,1);
  assert.deepEqual(explosions.groups[0].descriptor.position,[128,224,-512]);
  assert.equal(explosions.groups[0].descriptor.type,30);
  trail.stepGroup(id);assert.equal(explosions.groups.length,1);
});

test('named beam live predicate follows the actual group even when its authored Active flag remains set',()=>{
  const beams=new Map(),record={classId:10,active:true,handle:0};
  const events={particles:{get:()=>record},particleManager:()=>({beams})};
  const live=()=>SceneEvents.prototype.particleLive.call(events,'boss-beam');
  assert.equal(live(),false);beams.set(0,{id:0});assert.equal(live(),true);
  beams.delete(0);assert.equal(live(),false);
  record.handle=null;beams.set(0,{id:0});assert.equal(live(),false);
});
