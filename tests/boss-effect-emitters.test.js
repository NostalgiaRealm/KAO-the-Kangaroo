import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeBossEffectEmitters}from'../src/game/boss-effect-emitters.js';
import{NativeLasers}from'../src/game/lasers.js';import{NativeFlameHazards}from'../src/game/flame-hazards.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/particle-producer-gaps-emulated.json',import.meta.url)));
const point=(p,z=1)=>({x:p[0],y:p[1],z:p[2]*z});
test('96 original421560 animation producers preserve shared actor-order cooldowns and rotated origins',()=>{
 for(const c of evidence.animations)for(const z of[1,-1]){
  const events=[],owner={coordinateZ:z,spawnParticle:r=>events.push(r)},m=new NativeBossEffectEmitters(owner);m.cooldowns=c.cooldowns.slice();m.afterActor({specialType:c.type,animationSlot:c.slot,frame:c.frame,yawIndex:c.yawIndex,position:point(c.position,z)});
  assert.deepEqual({events,cooldowns:m.cooldowns},c.native,JSON.stringify(c));
 }
});
test('original474830 hazard gate dispatches4 then7 after state5, before noRespawn, excluding byte255',()=>{
 for(const c of evidence.hazards){const events=[],actor={state:c.state,destroyable:c.destroyable,position:{x:c.hit?0:1000,y:0,z:0}},enemies={actors:[actor],spawnActorParticle(a,classId){events.push({classId,state:a.state,noRespawn:a.noRespawn?1:0});}};
  if(c.height===32){const m=new NativeLasers({coordinateZ:1});m.spawnEmitter({min:[-100,c.height,0],max:[100,c.height,0],param2:0,flags:0});m.stepGroup(0,0,null,enemies);}
  else {const m=new NativeFlameHazards({coordinateZ:1});m.flameDamage({id:0,record:{flags:1},particles:[{position:[-100,c.height,0],active:true,age:0,lifetime:10},{position:[100,c.height,0],active:true,age:0,lifetime:10}]},0,null,enemies);}
  assert.deepEqual({events,state:actor.state,noRespawn:actor.noRespawn?1:0},c.native,JSON.stringify(c));
 }
});
test('flying boss rain uses source128 particles,64 bounds, floor masks1/0 and movement record velocity',()=>{
 for(const c of evidence.rainStart)for(const z of[1,-1]){const events=[],owner={coordinateZ:z,pending:new Set()},rainParticles={spawnEmitter(r){events.push({type:'spawn',...r});return 7;}},m=new NativeBossEffectEmitters(owner,{rainParticles,bossRainFloorAt(p,o){assert.equal(o.above,0);events.push({type:'floor',position:[p.x,p.y,p.z*z],objectMask:o.objectMask});return c.floor;}});m.startRain({position:point(c.position,z)});assert.deepEqual({events,handle:m.rainHandle},c.native);}
 for(const c of evidence.rainUpdate)for(const z of[1,-1]){const events=[],group={record:{}},owner={coordinateZ:z,pending:new Set()},m=new NativeBossEffectEmitters(owner,{rainParticles:{groups:new Map(c.live?[[7,group]]:[])},bossRainFloorAt(p,o){events.push({type:'floor',position:[p.x,p.y,p.z*z],objectMask:o.objectMask});return c.floor;}});m.rainHandle=7;m.updateRain({position:point(c.position,z)},point(c.previous,z));if(c.live){const{min,max,velocity}=group.record;events.push({type:'update',handle:7,min,max,velocity});}assert.deepEqual({events},c.native);}
});
test('native checkpoint retains boss particle cooldowns while explicit replay and full reset restore them',()=>{
 const m=new NativeBossEffectEmitters({coordinateZ:1}),initial=m.capture();m.cooldowns=[4,5,6];m.rainHandle=7;m.restore(initial,{mode:'native-world'});assert.deepEqual(m.capture(),{cooldowns:[4,5,6],rainHandle:7});m.restore(initial,{mode:'native-world',reset:true});assert.deepEqual(m.capture(),initial);m.cooldowns=[1,2,3];m.restore(initial);assert.deepEqual(m.capture(),initial);
});
