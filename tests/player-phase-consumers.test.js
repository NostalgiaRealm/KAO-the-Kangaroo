import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeCamera} from '../src/game/camera.js';
import {NativeFallRecovery} from '../src/game/fall-recovery.js';
const read=path=>fs.readFileSync(new URL(path,import.meta.url),'utf8');
const fixture=JSON.parse(read('../evidence/native/player-phase-consumers-emulated.json'));
const model=JSON.parse(read('../public/assets/models/charact/denis.win/output.bin.json'));
const definition=read('../decoded/charact/denis.win/anim3.def');
const input={held:new Set(['checkpoint']),pressed:new Set(),released:new Set()};
const make=()=>new NativePlayer(model,definition,{initialAnimation:'stop'});

test('36 original consumer branches distinguish wrap, local-zero and global camera clocks',()=>{
 assert.equal(fixture.cases.length,36);
 for(const c of fixture.cases){
  const p=make();p.tick=c.tick;p.restorePhase({phase:c.phase,drawPhase:0,quarterStep:false});p.beginPhase();
  assert.equal(p.phase,c.native.phase,c.name);assert.equal(p.quarterStep,c.native.quarterStep,c.name);
  const pickups=new NativePickups(p,[{type:0,position:[0,50,0],difficulty:2}]);
  p.nextCheckpointTick=c.cooldown??0;
  const events=pickups.update({tick:c.tick,held:new Set(c.checkpointHeld===false?[]:['checkpoint']),
   sceneId:c.scene??'level.01',groundNormalY:Math.fround(c.normalY??1),captureCheckpoint:()=>({})});
  assert.equal(events.some(e=>e.type==='pickup'),c.native.calls.includes('pickups'),c.name);
  assert.equal(!!pickups.pendingCheckpoint,c.native.checkpointRequest===4,c.name);
  assert.equal(p.nextCheckpointTick,c.native.nextCheckpointTick,c.name);
  const camera=new NativeCamera(p,{'cma.dist':180,'cma.origin':250,'cma.target':10});
  camera.update({held:new Set(['cameraHome'])},p,{tick:c.tick});
  assert.equal(camera.sampledInput.has('cameraHome'),c.native.cameraKeyQueries.length>0,c.name);
  assert.deepEqual(c.native.calls,p.quarterStep?['glove','pickups','sample-input','apply-input']:['apply-input'],c.name);
  const fall=new NativeFallRecovery(p);p.fallTicks=7;fall.update({floorFound:true});
  assert.equal(p.fallTicks,c.native.fallCounter,c.name);
 }
});

test('real player reset delays pickups and checkpoint until fifth update at each world-clock alignment',()=>{
 for(const start of [0,125,126,127,128]){
  const p=make();p.tick=start;p.reset({x:0,y:0,z:0},0,'stop');
  const pickups=new NativePickups(p,[{type:0,position:[0,50,0],difficulty:2}]);
  let captures=0;const emitted=[];
  for(let i=0;i<9;i++){
   emitted.push(...pickups.commitCheckpoint({tick:p.tick,captureCheckpoint:()=>{captures++;return{}}}));
   p.update(input);
   const events=pickups.update({held:input.held,sceneId:'level.01',groundNormalY:1});
   emitted.push(...events);
   if(i<4){assert.equal(events.length,0,`reset ${start}, update ${i}`);assert.equal(p.coins,0);assert.equal(captures,0);}
  }
  assert.deepEqual(emitted.map(e=>[e.type,e.tick]),[['pickup',start+4],['checkpoint-placed',Math.floor((start+4)/4)*4+4]],`reset ${start}`);
  assert.equal(captures,1);assert.equal(p.nextCheckpointTick,start+129);
  // A second native reset at a different world phase restarts the delay.
  p.tick=start+15;p.reset({x:0,y:0,z:0},0,'stop');p.checkpoints=1;pickups.items[0].active=true;
  for(let i=0;i<5;i++){p.update(input);const events=pickups.update({held:input.held,sceneId:'level.01',groundNormalY:1});
   assert.equal(events.length,i===4?1:0,`second reset ${start}, update ${i}`);}
  assert.equal(pickups.pendingCheckpoint.tick,start+19);
 }
});

test('an absent hero phase never silently falls back to global quarter ticks',()=>{
 const p={position:{x:0,y:0,z:0},tick:4,health:100,grounded:true,config:{Energy:100}},pickups=new NativePickups(p,[{type:0,position:[0,50,0],difficulty:2}]);
 assert.deepEqual(pickups.update({tick:4}),[]);
 assert.equal(pickups.update({tick:5,quarterStep:true}).length,1);
});

test('collection before real input sampling makes a newly picked glove available on the same wrap',()=>{
 const p=make(),pickups=new NativePickups(p,[{type:5,position:[0,50,0],difficulty:2}]);
 p.gloves=0;p.tick=125;p.reset({x:0,y:0,z:0},0,'stop');p.findGloveTarget=()=>({id:4});
 const held=new Set(['glove']),order=[];
 for(let i=0;i<5;i++){
  const tick=p.tick;pickups.beginTick({tick,held});
  p.update({held},{beforeInput:(actor,now)=>{order.push(['collect',now]);assert.equal(actor.gloves,0);pickups.collectQuarter();},
   afterInput:(actor,now)=>{order.push(['admit',now]);assert.equal(actor.gloves,1);assert.ok(actor.sampledFlags.has('FIRE3'));pickups.admitCheckpoint();}});
  const events=pickups.finishTick();if(i<4)assert.equal(events.length,0);
 }
 assert.deepEqual(order,[['collect',129],['admit',129]]);
 assert.equal(p.animation,String(p.config.Attack3Ani).toLowerCase());
 assert.equal(p.gloves,1,'pickup is available to the graph; actual throwing frame consumes it later');
});

test('checkpoint admission precedes graph work but cannot capture until a later global quarter',()=>{
 const p=make();p.tick=125;p.restorePhase({phase:4,drawPhase:3,quarterStep:false});
 const pickups=new NativePickups(p,[]),order=[];let sampledFrame;
 pickups.beginTick({tick:125,held:input.held,sceneId:'level.01',groundNormalY:1});
 p.update(input,{beforeInput:()=>pickups.collectQuarter(),afterInput:()=>{
  sampledFrame=p.sourceFrame;order.push('admit');assert.equal(pickups.admitCheckpoint(),true);assert.equal(p.checkpoints,1);
 }});
 assert.equal(p.tick,126);assert.notEqual(p.sourceFrame,sampledFrame);
 const captureCheckpoint=()=>{order.push('capture');return{tick:p.tick,frame:p.sourceFrame};};
 assert.deepEqual(pickups.finishTick(),[]);assert.deepEqual(pickups.commitCheckpoint({tick:p.tick,captureCheckpoint}),[]);
 while(p.tick<128){pickups.beginTick({tick:p.tick});p.update({held:new Set()});pickups.finishTick();}
 const events=pickups.commitCheckpoint({tick:p.tick,captureCheckpoint});
 assert.deepEqual(order,['admit','capture']);assert.equal(events[0].tick,128);
 assert.deepEqual(pickups.checkpoint.world,{tick:128,frame:p.sourceFrame});assert.equal(p.checkpoints,0);
 assert.equal(p.nextCheckpointTick,250,'cooldown remains admission125+125');
 assert.deepEqual(pickups.commitCheckpoint({tick:132,captureCheckpoint}),[]);assert.deepEqual(order,['admit','capture'],'one commit only');
});

test('enemy freeze follows original old-count semantics and does not advance in a skipped AI dispatch',()=>{
 const p=make(),pickups=new NativePickups(p,[]);
 for(const row of fixture.enemyFreeze){pickups.freezeTicks=row.before;
  assert.equal(!!pickups.stepEnemyFreeze(),row.frozen);assert.equal(pickups.freezeTicks,row.after);}
 pickups.freezeTicks=2;
 for(let tick=0;tick<20;tick++){pickups.beginTick({tick});pickups.collectQuarter();pickups.finishTick();}
 assert.equal(pickups.freezeTicks,2,'selectively suspended enemy dispatch has no counter step');
 assert.equal(pickups.stepEnemyFreeze(),2);assert.equal(pickups.stepEnemyFreeze(),1);assert.equal(pickups.stepEnemyFreeze(),0);
 const freeze=new NativePickups(p,[{type:7,position:[0,50,0],difficulty:2}]);
 freeze.beginTick({tick:125,quarterStep:true});freeze.collectQuarter();freeze.finishTick();
 assert.equal(freeze.stepEnemyFreeze(),1000);assert.equal(freeze.freezeTicks,999,'newly picked freeze is consumed by the same enemy dispatch');
});
