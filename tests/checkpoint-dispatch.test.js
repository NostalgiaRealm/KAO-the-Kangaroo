import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
const read=path=>fs.readFileSync(new URL(path,import.meta.url),'utf8');
const fixture=JSON.parse(read('../evidence/native/checkpoint-dispatch-emulated.json'));
const model=JSON.parse(read('../public/assets/models/charact/denis.win/output.bin.json'));
const definition=read('../decoded/charact/denis.win/anim3.def');
const position=p=>[p.x,p.y,p.z];

for(const c of fixture.cases)test(`original state4 admission${c.admissionTick} commits the later global-quarter state`,()=>{
 const p=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:10,y:20,z:30}});
 p.tick=c.admissionTick;p.restorePhase({phase:4,drawPhase:3,quarterStep:false});p.beginPhase();
 const events=[],pickups=new NativePickups(p,[],{spawnEffect:e=>events.push({call:'pickup-effect',tick:e.tick,position:e.position,param1:e.param1,checkpoints:p.checkpoints}),
  onCheckpointPlaced:q=>events.push({call:'reflection-query',tick:p.tick,position:q,checkpoints:p.checkpoints})});
 p.checkpoints=2;let completed=c.admissionTick,captured;
 const lifecycle=new NativeLifecycle(p,pickups,{sceneId:'level.01',captureWorld:()=>({sceneTicks:p.tick,cameraThrough:completed,enemiesThrough:completed})});
 pickups.beginTick({tick:p.tick,held:new Set(['checkpoint']),sceneId:'level.01',groundNormalY:1});
 assert.equal(pickups.admitCheckpoint(),true);assert.equal(p.nextCheckpointTick,c.events[0].cooldown);assert.deepEqual(pickups.finishTick(),[]);
 assert.deepEqual(pickups.commitCheckpoint({tick:p.tick,captureCheckpoint:()=>assert.fail('cannot commit during admission dispatch')}),[]);
 for(const s of c.steps){
  p.tick=s.tick;
  const commit=pickups.commitCheckpoint({tick:s.tick,captureCheckpoint:()=>{
   assert.equal(pickups.pendingCheckpoint,null,'request clears before archive routines');
   events.push({call:'save',tick:p.tick,position:position(p.position),checkpoints:p.checkpoints,cooldown:p.nextCheckpointTick});
   captured=lifecycle.captureCheckpoint();return captured;
  }});
  assert.equal(p.checkpoints,s.checkpoints);assert.equal(p.nextCheckpointTick,s.cooldown);
  assert.equal(!!pickups.pendingCheckpoint,s.pending===4);
  if(s.pending===0){
   const nativeSave=s.events.find(e=>e.call==='save');
   assert.equal(captured.tick,s.tick);assert.deepEqual(position(captured.position),nativeSave.position);
   assert.deepEqual(captured.world,{sceneTicks:s.tick,cameraThrough:s.tick-1,enemiesThrough:s.tick-1});
   assert.equal(commit.length,1);assert.equal(commit[0].type,'checkpoint-placed');assert.equal(commit[0].tick,s.tick);
   assert.deepEqual(pickups.checkpointGraphic.position,c.graphic);
   const source=s.events.filter(e=>['save','pickup-effect','reflection-query'].includes(e.call));
   assert.deepEqual(events.map(e=>[e.call,e.tick,e.position,e.checkpoints]),source.map(e=>[e.call,e.tick,e.position,e.checkpoints]));
   assert.equal(pickups.cancelCheckpoint(),false);assert.deepEqual(pickups.commitCheckpoint({tick:s.tick+4,captureCheckpoint:()=>assert.fail('second archive')}),[]);
  }else{
   assert.deepEqual(commit,[]);assert.equal(captured,undefined);
   // Same explicit stand-in pose as native fixture: each intervening dispatch
   // completes before the next predispatch archive. No movement parity claim.
   p.position.x=10+(s.tick-c.admissionTick);completed=s.tick;
   pickups.beginTick({tick:s.tick});pickups.finishTick();
  }
 }
});

test('pending checkpoint survives beginTick; commit does not recheck changed eligibility and cancellation preserves admission cooldown',()=>{
 const p=new NativePlayer(model,definition,{initialAnimation:'stop'}),pickups=new NativePickups(p,[]);
 p.quarterStep=true;p.tick=129;
 pickups.beginTick({tick:129,held:new Set(['checkpoint']),sceneId:'level.01',groundNormalY:1});assert.equal(pickups.admitCheckpoint(),true);
 assert.equal(p.nextCheckpointTick,254);assert.equal(pickups.admitCheckpoint(),false);
 for(const tick of[130,131]){pickups.beginTick({tick});assert.deepEqual(pickups.finishTick(),[]);assert.equal(pickups.checkpointDue(tick),false);}
 assert.equal(pickups.cancelCheckpoint(),true);assert.equal(p.nextCheckpointTick,254);
 assert.deepEqual(pickups.commitCheckpoint({tick:132,captureCheckpoint:()=>assert.fail('superseded request must not save')}),[]);
 p.tick=254;pickups.beginTick({tick:254,held:new Set(['checkpoint']),sceneId:'level.01',groundNormalY:1});assert.equal(pickups.admitCheckpoint(),true);
 p.health=0;p.grounded=false;p.tick=256;
 const events=pickups.commitCheckpoint({tick:256,captureCheckpoint:()=>({tick:256})});
 assert.equal(events.length,1);assert.equal(p.checkpoints,0);assert.equal(p.nextCheckpointTick,379);
});

test('original vNext can supersede checkpoint4 while vBonus cannot; return13 remains guarded',()=>{
 assert.equal(fixture.guards.length,36);
 for(const c of fixture.guards){
  const accepted=c.function==='0044cf00'?c.pending===0&&!c.parentArchive:![13,14,16].includes(c.pending);
  const next=c.function==='0044cf00'?12:c.parentArchive?13:c.boss?16:14;
  assert.equal(c.native.pending,accepted?next:c.pending,JSON.stringify(c));
  assert.equal(c.native.events.length,accepted?2:0,JSON.stringify(c));
 }
});
