import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativeDeathAngel} from '../src/game/death-angel.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import {SimulationClock} from '../src/platform/clock.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {queueNativeSceneTransition} from '../src/game/scene-transition.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const fixture=json('evidence/native/checkpoint-retry-dispatch-emulated.json'),model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def'),angel=json('public/assets/models/charact/angel/output.bin.json');
const names=c=>c.native.calls.map(r=>r.call);
const floor={move:(_from,to)=>({position:to,floorHeight:0})};

test('original retry T>0 restores live state but retains every byte of the player draw region before render',()=>{
 assert.equal(fixture.cases.length,20);
 for(const c of fixture.cases.filter(c=>c.restoredTick>0&&c.checkpoint!==0)){
  const n=c.native,order=names(c),render=n.calls.find(r=>r.call==='render');
  assert.equal(order.includes('dispatch'),false,c.name);
  assert.ok(order.indexOf('world-reset')<order.indexOf('load-checkpoint'),c.name);
  assert.ok(order.indexOf('mask-open')<order.indexOf('refresh-input')||c.mask===0,c.name);
  assert.ok(order.indexOf('refresh-input')<order.indexOf('render'),c.name);
  assert.equal(render.tick,c.restoredTick);assert.equal(render.pending,0);
  assert.equal(n.tick,c.paused?c.restoredTick:c.restoredTick+1);
  assert.equal(n.snapshot.drawBytes,c.initialDrawBytes,c.name);
  assert.deepEqual(n.snapshot.position,[12.5,20,-100]);
  assert.deepEqual([n.snapshot.phase,n.snapshot.sourceMotion,n.snapshot.sourceFrame,n.snapshot.targetMotion,n.snapshot.targetFrame],[0,0,0,0,1]);
  assert.deepEqual([n.snapshot.drawPhase,n.snapshot.drawSourceMotion,n.snapshot.drawSourceFrame,n.snapshot.drawTargetMotion,n.snapshot.drawTargetFrame],[3,11,21,12,22]);
  assert.ok(n.calls.filter(r=>['world-reset','prog_ini','load-checkpoint','player-reset'].includes(r.call)).every(r=>r.pending===0),c.name);
  assert.equal(n.health,100);assert.equal(n.lives,c.infiniteLives?3:2);
 }
});

test('original tick0 retry has one generic bootstrap after input refresh, with no pending guard',()=>{
 for(const c of fixture.cases.filter(c=>c.restoredTick===0||c.checkpoint===0)){
  const order=names(c),dispatch=c.native.calls.filter(r=>r.call==='dispatch');
  assert.equal(dispatch.length,1,c.name);assert.equal(dispatch[0].tick,0);assert.equal(dispatch[0].pending,0);
  assert.ok(order.indexOf('refresh-input')<order.indexOf('dispatch'));assert.ok(order.indexOf('dispatch')<order.indexOf('render'));
  assert.equal(c.native.tick,1);
  const enabled=c.playerEnabled!==0;
  assert.equal(c.native.snapshot.phase,enabled?1:0);
  assert.equal(c.native.snapshot.drawBytes===c.initialDrawBytes,!enabled);
  if(enabled){assert.equal(c.native.snapshot.drawPhase,0);assert.deepEqual(c.native.snapshot.drawPosition,c.native.snapshot.position);assert.equal(c.native.calls.find(r=>r.call==='render').queriedForward,c.refreshedForward??0);}
 }
});

function setup(tick=126){
 const p=new NativePlayer(model,definition,{position:{x:12.5,y:20,z:-100}}),pickups=new NativePickups(p,[]),life=new NativeLifecycle(p,pickups,{sceneId:'level.01'});
 p.deathAngel=new NativeDeathAngel(p,angel);life.captureInitial();
 p.tick=tick;p.yawUnits=12345;pickups.checkpoint={world:life.captureCheckpoint()};
 p.position={x:101,y:202,z:303};p.yawUnits=6000;p.pitchUnits=40;p.rollUnits=80;
 p.sourceAnimation=model.motions[11].name.toLowerCase();p.animation=model.motions[12].name.toLowerCase();p.sourceFrame=21;p.targetFrame=22;p.blendProgress=5;p.blendFrames=8;p.phase=3;p.drawPhase=3;
 p.deathAngel.active=true;p.deathAngel.position={x:404,y:505,z:606};p.deathAngel.frame=4;p.deathAngel.quarter=3;p.deathAngel.presentation={heroAlpha:0,angelAlpha:86};
 p.snapshotDraw();p.health=0;p.deathTicks=501;p.tick=1000;
 return{p,pickups,life};
}

test('real retry adapter preserves saved keys, pose and alpha while live state resets, then releases on next update',()=>{
 for(const tick of[124,125,126,127]){
  const {p,life}=setup(tick),visual=p.visualState,death=p.deathAngel.visualState;
  const event=life.update({tick:999})[0];
  assert.deepEqual([event.renderTick,event.nextTick,event.bootstrap],[tick,tick+1,false]);
  assert.equal(p.tick,tick);assert.equal(p.phase,0);assert.equal(p.animation,'enter');assert.equal(p.health,100);
  assert.deepEqual(p.visualState,visual);assert.deepEqual(p.deathAngel.visualState,death);
  assert.deepEqual(p.retryPresentation.position,{x:101,y:202,z:303});assert.equal(p.retryPresentation.yawUnits,6000);
  assert.equal(p.retryPresentation.pitchUnits,40);assert.equal(p.retryPresentation.rollUnits,80);
  assert.equal(p.leave.renderScale,1);
  const detached=p.retryPresentation;detached.position.x=999;assert.equal(p.retryPresentation.position.x,101);
  p.tick=event.nextTick;p.update({},floor);
  assert.equal(p.retryPresentation,null);assert.equal(p.phase,1);assert.equal(p.drawPhase,0);
  assert.equal(p.visualState.target,'enter');assert.equal(p.deathAngel.visualState.active,false);
 }
});

test('invisible body retains last visible draw keys while its phase and angel presentation still advance',()=>{
 const{p}=setup();p.completedDraw=null;p.deathAngel.presentation.heroAlpha=200;p.snapshotDraw();
 const visible=p.captureDraw().completed;
 p.position={x:900,y:800,z:700};p.sourceFrame=99;p.drawPhase=1;p.deathAngel.presentation.heroAlpha=0;p.deathAngel.frame=7;p.snapshotDraw();
 assert.equal(p.completedDraw.sourceFrame,visible.sourceFrame);assert.deepEqual(p.completedDraw.position,visible.position);
 assert.equal(p.completedDraw.drawPhase,1);assert.equal(p.completedDraw.deathAngel.frame,7);assert.equal(p.completedDraw.deathAngel.heroAlpha,0);
});

test('retry caller discards old catchup, renders T, and first subsequent update starts at T+1',()=>{
 for(const tick of[0,126]){
  const{p,life}=setup(tick),clock=new SimulationClock(.008),calls=[];clock.frame(0,()=>{});
  clock.frame(.2,()=>{
   calls.push('retry');const e=life.update({tick:999})[0];clock.reset();
   if(e.bootstrap){calls.push(p.tick);p.update({held:new Set(['forward']),pressed:new Set(),released:new Set()},floor);}
   p.tick=e.nextTick;
  });
  assert.deepEqual(calls,tick===0?['retry',0]:['retry']);assert.equal(clock.remainder,0);
  clock.frame(.3,()=>assert.fail('new frame establishes clock origin'));
  clock.frame(.308,()=>{calls.push(p.tick);p.update({},floor);});
  assert.equal(calls.at(-1),tick+1);assert.equal(p.tick,tick+2);
 }
});

test('retry draw latch is component replay state, and native archives preserve the current latch',()=>{
 const{p,life}=setup();life.update({tick:999});
 const scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'})),saved=p.captureDraw();
 assert.deepEqual(replay.playerDraw,saved);assert.equal(Object.hasOwn(native,'playerDraw'),false);
 p.update({},floor);assert.equal(p.retryPresentation,null);events.restore(replay);assert.deepEqual(p.captureDraw(),saved);
 native.playerDraw={completed:null,retry:null};events.restore(native);assert.deepEqual(p.captureDraw(),saved);
});

test('original dying dispatch runs camera before arming7 and completes AI/attachments with7 pending',()=>{
 const evidence=json('evidence/native/checkpoint-retry-arm-emulated.json');assert.equal(evidence.cases.length,16);
 for(const c of evidence.cases){
  const rows=c.native.calls,order=rows.map(r=>r.call),arm=order.indexOf('write-pending'),suspended=c.name==='checkpoint-suspended';
  assert.ok(order.indexOf('0046a7b0')<order.indexOf('00426eb0'),c.name);
  if(arm>=0){
   assert.equal(rows[arm].value,7);assert.ok(order.indexOf('00426eb0')<arm);
   for(const name of['00429330','0040c800','0043cb50']){assert.ok(order.indexOf(name)>arm,c.name);assert.equal(rows.find(r=>r.call===name).pending,7);}
   if(((c.tick??1000)&3)===0)assert.equal(rows.find(r=>r.call==='00419840').pending,7);
  }
  assert.equal(order.includes('0040c800'),!suspended,c.name);assert.equal(order.includes('0043cb50'),!suspended,c.name);
 }
});

test('deferred retry runs the old-tick tail before saving its final inventory and resetting',()=>{
 const{p,pickups,life}=setup(),calls=[];life.resetWorld=()=>calls.push('reset');p.coins=49;
 calls.push('camera');const arm=life.update({tick:999,deferRetry:true});
 assert.deepEqual(arm,[{type:'retry-pending',tick:999}]);assert.equal(p.health,0);assert.equal(p.tick,1000);assert.equal(p.lives,3);assert.deepEqual(calls,['camera']);
 calls.push('ai');pickups.collect({active:true,type:0,position:[101,202,303]},999); //Controlled late-world side effect.
 assert.equal(p.coins,50);assert.equal(p.lives,4);calls.push('attachments');
 const result=life.commitRetry();assert.equal(result[0].type,'respawn');assert.equal(p.lives,3);assert.equal(p.coins,50);
 assert.deepEqual(calls,['camera','ai','attachments','reset']);assert.equal(life.pendingRetry,null);
 assert.deepEqual(life.commitRetry(),[]);assert.equal(p.lives,3);
});

test('late vBonus rejects pending retry but vNext may replace it without spending a life',()=>{
 const{p,life}=setup();let resets=0;life.resetWorld=()=>resets++;
 life.update({tick:999,deferRetry:true});const pending={kind:'retry',start:999};
 assert.equal(queueNativeSceneTransition({kind:'bonus',target:'bonus.01'},999,{pending}),null);
 assert.deepEqual(queueNativeSceneTransition({kind:'next',target:'level.02'},999,{pending}),{kind:'next',target:'level.02',start:999,due:1124});
 assert.equal(life.cancelRetry(),true);assert.deepEqual(life.commitRetry(),[]);assert.equal(p.lives,3);assert.equal(p.health,0);assert.equal(resets,0);
});
