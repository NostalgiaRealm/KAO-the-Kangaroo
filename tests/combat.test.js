import test from 'node:test';import assert from 'node:assert/strict';
import {playerIntersectsActor,findMeleeTarget,findGloveTarget,gloveTargetPoint,gloveFlightTicks,NativeCombat} from '../src/game/combat.js';
const player=()=>({position:{x:0,y:0,z:0},yawUnits:32768,coordinateZ:1,config:{},health:100});
const actor=(x=0,z=90)=>({position:{x,y:0,z},yawDegrees:0,bounds:[-30,0,-30,30,110,30],state:1,flags:3,enemyType:0,specialType:0,destroyable:1});
test('native melee uses both player heights and positive/negative reach against animated local bounds',()=>{
 const p=player(),a=actor();assert.equal(playerIntersectsActor(p,a,80),true);assert.equal(playerIntersectsActor(p,a,-16),false);
 a.position.z=0;assert.equal(playerIntersectsActor(p,a,-16),true);
 a.bounds=[-30,95,-30,30,110,30];assert.equal(playerIntersectsActor(p,a,0),true);
 a.bounds=[-30,65,-30,30,90,30];assert.equal(playerIntersectsActor(p,a,0),false);
});
test('melee first-record selection, state/type/visible/destroyable filters and close heading override',()=>{
 const p=player(),a=actor(),b=actor(0,70);assert.equal(findMeleeTarget(p,[a,b]),a);
 for(const [field,value] of [['state',5],['enemyType',1],['flags',2],['destroyable',0]]){const clone={...a,[field]:value};assert.equal(findMeleeTarget(p,[clone,b]),b);}
 p.yawUnits=0;assert.equal(findMeleeTarget(p,[a]),null);a.position.z=30;assert.equal(findMeleeTarget(p,[a]),a);
});
test('glove sector picks nearest3D target without distance cutoff and requires both runtime flags',()=>{
 const p=player(),a=actor(0,2000),b=actor(0,5000);assert.equal(findGloveTarget(p,[b,a]),a);
 for(const [field,value] of [['state',6],['state',255],['flags',1],['flags',2],['destroyable',0]])assert.equal(gloveTargetPoint({...a,[field]:value}),null);
 a.position.x=3000;assert.equal(findGloveTarget(p,[a,b]),b);
 assert.ok(gloveTargetPoint({...b,state:5}),'shrinking melee-defeated targets retain native glove eligibility');
});
test('native and reflected scene coordinates select the same targets',()=>{
 const p=player(),a=actor(0,90);const q={...p,coordinateZ:-1,position:{...p.position}},b={...a,position:{...a.position,z:-a.position.z}};
 assert.equal(findMeleeTarget(q,[b]),b);assert.equal(findGloveTarget(q,[b]),b);
 assert.deepEqual(gloveTargetPoint(a),gloveTargetPoint(b,-1));
});
test('glove quadratic path duration uses arc length, then state6 disables respawn',()=>{
 assert.equal(gloveFlightTicks(100,0),20);assert.equal(gloveFlightTicks(0,100),20);assert.equal(gloveFlightTicks(0,0),5);
 const p=player(),a=actor(0,180),c=new NativeCombat(p,[a]);p.gloveInFlight=true;
 c.update([{type:'attack-window',attack:'glove',target:a}]);const duration=c.projectile.duration;
 for(let i=0;i<=duration+1;i++)c.update([]);
 assert.equal(a.state,6);assert.equal(a.noRespawn,true);assert.equal(c.projectile,null);assert.equal(p.gloveInFlight,false);
});
test('blocked glove does not defeat target and releases in-flight lock',()=>{
 const p=player(),a=actor(0,180),c=new NativeCombat(p,[a],{projectileBlocked:()=>true});p.gloveInFlight=true;
 c.update([{type:'attack-window',attack:'glove',target:a}]);assert.equal(a.state,1);assert.equal(p.gloveInFlight,false);
 assert.equal(c.events.at(-1).reason,'blocked');
});
test('quarter attack resolution allocates the glove before pickups without moving it twice',()=>{
 const p=player(),a=actor(0,180),calls=[],c=new NativeCombat(p,[a],{projectileBlocked:()=>false,gloveParticles:{startGlove(){calls.push('trail');return 7;},moveGlove(){calls.push('move');}}});
 p.gloveInFlight=true;c.beginTick();c.consumeAttacks([{type:'attack-window',attack:'glove',target:a}]);
 assert.equal(c.projectile.tick,0);assert.deepEqual(calls,['trail']);calls.push('pickup');
 c.finishTick();assert.equal(c.projectile.tick,1);assert.deepEqual(calls,['trail','pickup','move']);assert.deepEqual(c.events.map(e=>e.type),['glove-launch']);
 c.beginTick();c.finishTick();assert.equal(c.projectile.tick,2);assert.equal(calls.filter(c=>c==='trail').length,1);assert.deepEqual(c.events,[]);
});
test('world melee marks all expanded bounds, including hidden/noncollidable records',async()=>{
 const {findWorldMeleeTargets}=await import('../src/game/combat.js');const p=player();
 const a={bounds:{min:[9.999,94,20],max:[11,95,21]},visible:false,runtimeFlags:1};
 const b={bounds:{min:[10.01,94,20],max:[11,95,21]}};
 assert.deepEqual(findWorldMeleeTargets(p,[a,b]),[a]);
});
test('native world archive clears glove flight; explicit replay archive restores target by record index',()=>{
 const p=player(),a=actor(0,180),c=new NativeCombat(p,[a]);c.launch(a);p.gloveInFlight=true;
 const world=c.snapshot(),replay=c.snapshot({mode:'replay'});assert.equal(world.projectile,null);
 c.restore(world);assert.equal(c.projectile,null);assert.equal(p.gloveInFlight,false);
 c.restore(replay);assert.equal(c.projectile.target,a);assert.equal(c.projectile.duration,replay.projectile.duration);assert.equal(p.gloveInFlight,true);
});

//4636fb-463736: modes1 and2 write hurt direction0.
test('damage queues no pain direction while sliding mode1 or riding',async()=>{
  const {damagePlayer}=await import('../src/game/pickups.js');
  for(const [extra,expected]of [[{},1],[{sliding:{mode:1}},0],[{sliding:{mode:3}},1],[{vehicles:{active:{}}},0]]){
    const player={health:100,yawUnits:0x8000,tick:1000,config:{},...extra};
    assert.equal(damagePlayer(player,10,{tick:1000,direction:0}),true);assert.equal(player.hurtDirection,expected);assert.equal(player.health,90);
  }
});
