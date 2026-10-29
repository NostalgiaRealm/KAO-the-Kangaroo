import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativeDeathAngel} from '../src/game/death-angel.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const fixture=json('evidence/native/player-phase-emulated.json'),model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const create=()=>new NativePlayer(model,definition,{position:{x:0,y:100,z:0},initialAnimation:'stop'});
const input={held:new Set(['forward']),pressed:new Set(),released:new Set()};
const floor={move:(_from,to)=>({position:{...to,y:100},grounded:true,floorHeight:100})};

test('a genuine graph call advances original frame keys even when world time is zero',()=>{
 assert.equal(fixture.graphFrames.length,4);
 for(const c of fixture.graphFrames){
  const p=create();p.tick=c.tick;p.phase=4;p.update({},floor);
  assert.deepEqual([p.sourceAnimation,p.animation,p.sourceFrame,p.targetFrame],
   [c.native.source,c.native.target,c.native.sourceFrame,c.native.targetFrame]);
 }
});

test('real player reset and archive restore match every original phase step at all four world-time residues',()=>{
 for(const c of fixture.cases.filter(c=>['direct','archive'].includes(c.reset))){
  const p=create();p.tick=c.globalTick;p.phase=3;p.drawPhase=9;p.quarterStep=true;
  if(c.reset==='archive')restoreNativePlayerArchive(p,captureNativePlayerArchive(p));else p.reset(p.position);
  assert.deepEqual(p.capturePhase(),{phase:0,drawPhase:9,quarterStep:false},c.name);
  let graphCalls=0;const advance=p.advanceAnimation.bind(p);p.advanceAnimation=(...args)=>{graphCalls++;return advance(...args);};
  for(const n of c.native.steps){
   const before=graphCalls;p.update(input,floor);
   assert.equal(graphCalls-before,Number(n.sampleInputAndGraph),`${c.name} tick${n.globalTick}`);
   assert.deepEqual(p.capturePhase(),{phase:n.counterAfter,drawPhase:n.renderPhase,quarterStep:n.sampleInputAndGraph},c.name);
   assert.equal(p.tick,n.globalTick+1);assert.equal(p.visualState.blend,n.renderPhase/4);
  }
 }
});

test('ordinary local phase uses original unsigned wrap and keeps the last draw snapshot after world time advances',()=>{
 for(const c of fixture.cases.filter(c=>c.reset==='none')){
  const p=create();p.phase=c.phase;p.tick=c.globalTick??126;
  for(const n of c.native.steps){
   p.update({},floor);assert.deepEqual(p.capturePhase(),{phase:n.counterAfter,drawPhase:n.renderPhase,quarterStep:n.sampleInputAndGraph},c.name);
   assert.equal(p.visualState.blend,n.renderPhase/4);assert.equal(p.frame,p.sourceFrame+n.renderPhase/4);
  }
 }
});

test('ordinary death and fatal riding share reset-local graph, angel and snapshot timing',()=>{
 const phases=fixture.cases.find(c=>c.name==='archive-tick126').native.steps;
 for(const vehicle of [false,true]){
  const p=create();p.tick=126;p.health=0;p.deathAngel=new NativeDeathAngel(p,json('public/assets/models/charact/angel/output.bin.json'));
  if(vehicle){const v=new NativeVehicles(p,json('public/assets/scenes/level.10.json').proxies,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},definitions:{decha:read('decoded/objects/decha/control.def')}});p.health=100;v.attach(v.records[0].sourceOffset);p.health=0;}
  for(const [index,n] of phases.entries()){
   p.update({},floor);assert.equal(p.deathTicks,index+1);assert.equal(p.tick,127+index);
   assert.deepEqual(p.capturePhase(),{phase:n.counterAfter,drawPhase:n.renderPhase,quarterStep:n.sampleInputAndGraph});
   assert.equal(p.deathAngel.quarter,n.renderPhase);
   assert.equal(p.animation,index<4?'stop':'falldie');
   assert.equal(p.deathAngel.active,vehicle&&index>=4);
  }
 }
});

test('active riding advances controls and both animation graphs only on the local wrap, and owns no second clock increment',()=>{
 const p=create();p.tick=127;
 const v=new NativeVehicles(p,json('public/assets/scenes/level.10.json').proxies,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},definitions:{decha:read('decoded/objects/decha/control.def')},floorAt:q=>({height:q.y,surfaceFlags:12}),sphereContacts:()=>[]});
 v.attach(v.records[0].sourceOffset);let advances=0;const advance=v.active.heroAnimation.update.bind(v.active.heroAnimation);v.active.heroAnimation.update=(...args)=>{advances++;return advance(...args);};
 for(let i=0;i<12;i++){
  // Public manager entry delegates to the same complete player dispatcher.
  if(i&1)v.update(input);else p.update(input);
  assert.equal(advances,Math.floor(i/4));assert.equal(p.tick,128+i);assert.equal(p.totalTicks,i+1);
  assert.equal(v.visualState.blend,v.active.animation.blendFrames?(v.active.animation.blendProgress+p.drawPhase/4)/v.active.animation.blendFrames:p.drawPhase/4);
 }
});

test('SceneEvents component replay restores phase without changing world time; native archive omits it and player reset restarts it',()=>{
 const p=create(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 p.tick=125;for(let i=0;i<7;i++)p.update({},floor);
 const saved=p.capturePhase(),replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
 assert.deepEqual(replay.playerPhase,saved);assert.equal(Object.hasOwn(native,'playerPhase'),false);
 p.update({},floor);const worldTick=p.tick;events.restore(replay);assert.deepEqual(p.capturePhase(),saved);assert.equal(p.tick,worldTick);
 p.update({},floor);const current=p.capturePhase();native.playerPhase=saved;
 events.restore(native);assert.deepEqual(p.capturePhase(),current);
 p.reset(p.position);assert.deepEqual(p.capturePhase(),{phase:0,drawPhase:current.drawPhase,quarterStep:false});
 assert.equal(Object.hasOwn(captureNativePlayerArchive(p),'phase'),false);
});

test('bonus and checkpoint hooks surround fresh input before graph/vehicle controls on each actual local wrap',()=>{
 for(const kind of ['ordinary','dead','vehicle','fatal-vehicle']){
  const p=create();p.tick=125;const calls=[];
  if(kind.includes('vehicle')){
   const v=new NativeVehicles(p,json('public/assets/scenes/level.10.json').proxies,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},definitions:{decha:read('decoded/objects/decha/control.def')},floorAt:q=>({height:q.y,surfaceFlags:12}),sphereContacts:()=>[]});
   v.attach(v.records[0].sourceOffset);
   const advance=v.active.heroAnimation.update.bind(v.active.heroAnimation);v.active.heroAnimation.update=(...args)=>{calls.push('vehicle-graph');return advance(...args);};
  }
  if(kind==='dead'||kind==='fatal-vehicle')p.health=0;
  for(const [method,label] of [['emitAttackWindows','attack'],['sampleInputs','input'],['advanceAnimation','graph']]){
   const original=p[method].bind(p);p[method]=(...args)=>{calls.push(label);return original(...args);};
  }
  const collision={...floor,beforeInput(actor,tick){assert.equal(actor,p);assert.equal(tick,129);assert.equal(actor.phase,0);calls.push('pickup');},afterInput(actor,tick){assert.equal(actor,p);assert.equal(tick,129);calls.push('checkpoint');}};
  for(let i=0;i<4;i++)p.update(input,collision);
  assert.deepEqual(calls,[],kind);p.update(input,collision);
  assert.deepEqual(calls,['attack','pickup','input','checkpoint',kind==='vehicle'?'vehicle-graph':'graph'],kind);
 }
});
