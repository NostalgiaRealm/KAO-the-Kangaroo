import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import {queueNativeSceneTransition} from '../src/game/scene-transition.js';
import {SceneEvents} from '../src/scene-events.js';

const read=path=>fs.readFileSync(new URL(path,import.meta.url),'utf8');
const fixture=JSON.parse(read('../evidence/native/checkpoint-dispatch-emulated.json'));
const model=JSON.parse(read('../public/assets/models/charact/denis.win/output.bin.json'));
const definition=read('../decoded/charact/denis.win/anim3.def');
const held=new Set(['checkpoint']),idle={held:new Set()};

function setup(){
  const player=new NativePlayer(model,definition,{initialAnimation:'stop'});
  player.tick=125;player.reset({x:10,y:0,z:30},0,'stop');
  const effects=[],pickups=new NativePickups(player,[],{spawnEffect:e=>effects.push(e)});
  return {player,pickups,effects};
}
function admitAfterRealReset(player,pickups){
  for(let i=0;i<5;i++){
    const tick=player.tick;pickups.beginTick({tick,held,sceneId:'level.01',groundNormalY:1});
    player.update({held},{beforeInput:()=>pickups.collectQuarter(),afterInput:()=>pickups.admitCheckpoint()});
    assert.deepEqual(pickups.finishTick(),[]);
    assert.equal(!!pickups.pendingCheckpoint,i===4);
  }
  assert.equal(pickups.pendingCheckpoint.tick,129);
  assert.equal(player.nextCheckpointTick,254);
}

test('production transition guard agrees with all36 original vNext/vBonus cases including state4',()=>{
  const kinds={4:'checkpoint',12:'bonus',13:'return',14:'next',16:'next'};
  for(const c of fixture.guards){
    const request={kind:c.function==='0044cf00'?'bonus':'next',target:'level.02'};
    const pending=c.pending?{kind:kinds[c.pending]}:null;
    const result=queueNativeSceneTransition(request,130,{pending,bonusArchive:c.parentArchive?{}:null});
    assert.equal(!!result,c.native.pending!==c.pending,JSON.stringify(c));
    if(result)assert.deepEqual(result,{...request,start:130,due:255});
  }
});

test('accepted vNext cancels an admitted checkpoint without an archive, effect, charge or cooldown refund',()=>{
  for(const parentArchive of [null,{}]){
    const {player,pickups,effects}=setup();admitAfterRealReset(player,pickups);
    let pending={kind:'checkpoint',start:129};
    // This is the public coordinator contract used by main.acceptSceneRequests.
    // The guard result is independently compared with original code above.
    const next=queueNativeSceneTransition({kind:'next',target:'level.02'},130,{pending,bonusArchive:parentArchive});
    assert.ok(next);assert.equal(pickups.cancelCheckpoint(),true);pending=next;
    for(const tick of [130,131,132,136]){
      pickups.beginTick({tick});assert.deepEqual(pickups.finishTick(),[]);
      assert.deepEqual(pickups.commitCheckpoint({tick,captureCheckpoint:()=>assert.fail('superseded archive')}),[]);
    }
    assert.equal(pending.kind,'next');assert.equal(pickups.checkpoint,null);assert.equal(pickups.checkpointGraphic,null);
    assert.equal(player.checkpoints,1);assert.equal(player.nextCheckpointTick,254);assert.deepEqual(effects,[]);
  }
});

test('rejected vBonus preserves the admitted checkpoint and commits it exactly once',()=>{
  const {player,pickups,effects}=setup();admitAfterRealReset(player,pickups);
  const pending={kind:'checkpoint',start:129};
  assert.equal(queueNativeSceneTransition({kind:'bonus',target:'bonus.01'},130,{pending}),null);
  let captures=0;
  for(const tick of [130,131,132,136]){
    player.tick=tick;
    const events=pickups.commitCheckpoint({tick,captureCheckpoint:()=>{captures++;return {tick};}});
    assert.equal(events.length,tick===132?1:0);
  }
  assert.equal(captures,1);assert.equal(player.checkpoints,0);assert.equal(player.nextCheckpointTick,254);
  assert.deepEqual(effects.map(e=>[e.classId,e.param1,e.tick]),[[15,254,132]]);
});

test('death after admission saves the due pose; native archive roundtrip restores a live hero without resurrecting state4',()=>{
  const {player,pickups,effects}=setup();
  const scene={scene:new THREE.Scene(),sky:{object:{visible:true}},difficulty:2,proxyActors:new Map(),
    enemies:{random:{next:()=>0}},data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},
    objectStates:{capture:()=>({}),restore:()=>{},apply:()=>{},get:()=>null},pickups};
  scene.scene.background=new THREE.Color(0);
  const events=new SceneEvents(scene);events.player=player;
  const restores=[];
  const lifecycle=new NativeLifecycle(player,pickups,{sceneId:'level.01',
    captureWorld:()=>({sceneTicks:player.tick,events:events.capture({mode:'native-world'})}),
    restoreWorld:(snapshot,options)=>{restores.push(options.reset);events.restore(snapshot.events,snapshot.sceneTicks,options);},
    startWorld:()=>events.restart()});
  lifecycle.captureInitial();admitAfterRealReset(player,pickups);
  player.health=0;player.grounded=false;
  for(const tick of [130,131]){
    assert.equal(player.tick,tick);
    pickups.beginTick({tick});player.update(idle);pickups.finishTick();
    assert.deepEqual(lifecycle.update({tick,transitionBlocked:true}),[]);
    assert.equal(pickups.checkpoint,null);assert.equal(effects.length,0);assert.deepEqual(restores,[]);
  }
  assert.equal(player.tick,132);assert.equal(player.health,0);assert.equal(player.deathTicks,2);
  const duePose={...player.position};
  const savedEvents=pickups.commitCheckpoint({tick:132,captureCheckpoint:()=>{
    assert.equal(pickups.pendingCheckpoint,null,'44b388 clears the dispatch request before any archive routine');
    return lifecycle.captureCheckpoint();
  }});
  assert.equal(savedEvents.length,1);assert.equal(player.checkpoints,0);
  // Use the actual SceneEvents native-world archive and a JSON roundtrip. The
  // scene archive is not a general replay snapshot of an in-flight dispatcher.
  pickups.checkpoint=JSON.parse(JSON.stringify(pickups.checkpoint));
  const archive=pickups.checkpoint.world;
  assert.deepEqual(archive.position,duePose);assert.equal(archive.tick,132);
  assert.equal(archive.world.events.mode,'native-world');
  const visit=value=>{
    if(value&&typeof value==='object')for(const [key,child]of Object.entries(value)){
      assert.ok(!['pendingCheckpoint','pendingTransition','tickContext','nextCheckpointTick','deathTicks'].includes(key),`transient field ${key}`);
      visit(child);
    }
  };
  visit(archive);assert.equal('health' in archive,false);
  assert.equal(archive.world.events.checkpointGraphic,null,'capture precedes the new graphic');
  let respawn;
  for(let i=0;i<900&&!respawn;i++){
    const tick=player.tick;player.update(idle);
    respawn=lifecycle.update({tick}).find(e=>e.type==='respawn');
  }
  assert.ok(respawn);assert.equal(respawn.tick,132);assert.deepEqual(player.position,duePose);
  assert.equal(player.health,100);assert.equal(player.deathTicks,0);assert.equal(player.phase,0);
  assert.equal(player.nextCheckpointTick,0);assert.equal(player.checkpoints,0);assert.equal(player.lives,2);
  assert.deepEqual(restores,[true,false]);assert.equal(pickups.checkpointGraphic,null);
  assert.equal(pickups.pendingCheckpoint,null);assert.equal(pickups.checkpointDue(136),false);
  assert.deepEqual(pickups.commitCheckpoint({tick:136,captureCheckpoint:()=>assert.fail('restored phantom request')}),[]);
  assert.deepEqual(effects.map(e=>[e.classId,e.param1,e.tick]),[[15,254,132]]);
});
