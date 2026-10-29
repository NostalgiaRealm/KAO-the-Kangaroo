import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{nativeFlyingBeamTarget}from'../src/game/flying-boss-floor.js';
import{NativeFlyingBoss}from'../src/game/boss-flying.js';
import{NativeRandom}from'../src/game/pickups.js';
import{NativeElectricity}from'../src/game/electricity.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/flying-boss-floor-emulated.json',import.meta.url)));
const point=(a,z=1)=>a&&({x:a[0],y:a[1],z:a[2]*z});
function fixture(position){
 const a={index:0,specialType:3,position:{...position},motions:[0,1,2],yawIndex:0,flyCrossTicks:70,motion:0,frame:20,attackPower:20},events=[];
 const o={difficulty:2,coordinateZ:1,enemies:{actors:[a]},player:{position:{x:0,y:0,z:0}},pending:new Set(),direct(a,slot,state){Object.assign(a,{motion:a.motions[slot],frame:0,animationSlot:slot,state});},emit(type,actor,extra){events.push({type,actor,...extra});}};
 return{a,o,events};
}
test('original41ea20 completes knockdown even without floor and retains queryY plus8',()=>{
 for(const c of evidence.crossings){const{a,o}=fixture(point(c.position)),queries=[],events=[];
  const flying=new NativeFlyingBoss(o,{fallFloorAt:p=>{queries.push({position:Object.values(p),objectMask:1,above:0});return c.floor??undefined;}});
  o.effects={impact(){events.push(46);}};a.flyCrossTicks=70;flying.crossStage=3;flying.crossingContains=()=>true;
  const result=Number(flying.crossing(a));const native={result,queries,events,state:a.state,motion:a.motion,frame:a.frame,animationSlot:a.animationSlot,flyTimer:a.flyTimer,flyFloor:a.flyFloor,attackPower:a.attackPower,crossStage:flying.crossStage};
  assert.deepEqual(native,c.native);assert.equal(o.pending.size,0);
 }
});
test('96 original beam endpoint cases match initial RNG jitter, retained XZ, proximity and ignored floor misses',()=>{
 for(const c of evidence.beams)for(const z of[1,-1]){const random=new NativeRandom(c.seed),queries=[];
  const{target}=nativeFlyingBeamTarget(point(c.position,z),point(c.player,z),{previousTarget:point(c.previousTarget,z),random,coordinateZ:z,
   floorAt:p=>{queries.push({position:[p.x,p.y,p.z*z],objectMask:0,above:0});return c.floor??undefined;}});
  assert.deepEqual([target.x,target.y,target.z*z],c.native.target);assert.deepEqual(queries,c.native.queries);assert.equal(random.state,c.native.randomState);
 }
});
test('dive keeps a live endpoint across movement/missed floors, archives it, and updates electricity',()=>{
 const{a,o,events}=fixture({x:12.5,y:292,z:-33.75});Object.assign(a,{config:{},path:[[0,292,0]],speeds:[0,3.5],yawDegrees:0,flyDiveOrigin:{...a.position}});o.player.position={x:1000,y:12,z:0};
 const random=new NativeRandom(197),flying=new NativeFlyingBoss(o,{sharedRandom:random,beamFloorAt:()=>undefined,electricityCollision:true});a.flyDiveTick=0;
 const electricity=new NativeElectricity({random,coordinateZ:1});
 flying.dive(a,0);electricity.consume(events,o.player);assert.equal(o.pending.size,0);assert.equal(electricity.beams.size,1);
 const previous={...flying.beamTarget},saved=flying.snapshot(),state=random.state;events.length=0;
 flying.dive(a,1);electricity.consume(events,o.player);assert.equal(flying.beamTarget.x,previous.x);assert.equal(flying.beamTarget.z,previous.z);assert.equal(flying.beamTarget.y,a.position.y);assert.notEqual(a.position.z,previous.z);
 assert.equal(random.state,state,'existing source handle consumes no endpoint jitter');assert.deepEqual(electricity.byName('boss:0').target,flying.beamTarget);
 flying.restore(saved);assert.deepEqual(flying.beamTarget,previous);flying.beamTarget.x=999;assert.equal(saved.beamTarget.x,previous.x,'snapshot endpoint is independent');
 a.flyDiveTick=31;events.length=0;flying.dive(a,2);electricity.consume(events,o.player);assert.equal(flying.beamTarget,null);assert.equal(electricity.beams.size,0);
});
test('absent geometry callbacks remain explicit missing adapters, distinct from no-hit queries',()=>{
 const{a,o}=fixture({x:0,y:292,z:0}),flying=new NativeFlyingBoss(o);a.flyCrossTicks=70;flying.crossStage=3;flying.crossingContains=()=>true;
 assert.equal(flying.crossing(a),false);assert.ok(o.pending.has('boss3 fall floor query flags1'));
 assert.deepEqual(nativeFlyingBeamTarget(a.position,{x:1000,y:0,z:0},{previousTarget:{x:10,y:0,z:20}}),{missing:'floor'});
});
