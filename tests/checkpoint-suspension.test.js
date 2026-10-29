import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{nativeCheckpointSuspended,NativeCheckpointSuspension}from'../src/game/checkpoint-suspension.js';
import{SceneEvents}from'../src/scene-events.js';
import{NativePickupPopups}from'../src/game/pickup-popups.js';
import{NativeEvents}from'../src/game/events.js';
import{NativeObjectStates}from'../src/object-state.js';
import{OriginalMotion}from'../src/object-motion.js';
const source=JSON.parse(fs.readFileSync(new URL('../evidence/native/checkpoint-suspension-emulated.json',import.meta.url)));
test('checkpoint grace gate matches50 original x86 cases, movie/menu/release gates and signed wrap',()=>{
 for(const c of source.cases)assert.equal(nativeCheckpointSuspended(c.tick,c.lastLoadTick,{releaseVersion:c.releaseVersion??1,movieActive:!!c.movieLoaded&&!c.movieStopped,menuEnabled:!!c.menuEnabled}),!!c.nativeSuspended,c.name);
});
test('thirteen original dispatcher traces preserve hero/camera while stopping ordinary world updates',()=>{
 for(const c of source.traces){const frozen=nativeCheckpointSuspended(c.tick,c.lastLoadTick),batch=(c.tick&3)===0;
  const calls=['0045a440','00494c00',batch?'00477610':'00478f30'];if(!frozen){calls.push('004aac30','004ab200');if(batch)calls.push('00443080');}
  calls.push('004aab00','004ab130','0046a7b0','00426eb0');if(!frozen)calls.push('004a46a0');calls.push('00429330');if(!frozen)calls.push('0040c800','0043cb50');if(batch)calls.push('00419840');
  assert.deepEqual(calls,c.calls,`tick${c.tick}`);assert.equal(frozen,!!c.suspended);
 }
});
test('only a load starts checkpoint suspension; capture and clear preserve exact last-load tick',()=>{
 const s=new NativeCheckpointSuspension();assert.equal(s.lastLoadTick,-125000);for(let i=0;i<200;i++)assert.equal(s.active(i),false);
 s.loaded(1000);assert.equal(s.active(1003),false);assert.equal(s.active(1004),true);assert.equal(s.active(1186),true);assert.equal(s.active(1187),false);assert.equal(s.active(1010,{movieActive:true}),false);
 const snapshot=s.capture();s.clear();assert.equal(s.active(1010),false);s.restore(snapshot);assert.equal(s.active(1010),true);
 const menu=new NativeCheckpointSuspension({menuEnabled:true});menu.loaded(1000);assert.equal(menu.active(1010),false);
});
//Fixture carries production fields added later: difficulty bits (4aac6a/4aadef) and
//proxySoundBounds (4aab00). Assertions are unchanged.
test('scene suspension stops animation/scripts while expiry and frozen-frame transforms continue',()=>{
 const motion=new OriginalMotion([{positionMode:0,rotationMode:0,frameCount:8,loop:true,positionKeys:[{frame:0,position:[0,0,0]},{frame:4,position:[40,0,0]}],rotationKeys:[]}]);
 const actor={playing:true,flags:2,frame:0,animation:{motion:{frameCount:20}},mesh:{name:'plant'}},objectStates=new NativeObjectStates({objectStates:[{id:1,object:'x_test',name:'test',kind:'moving',flags:2}],zones:[]});
 const events=new NativeEvents('b_ready.vSet(T):1','');events.start(500);
 objectStates.activate(1,{tick:0});const poses=[],context={scene:{objectStates,difficulty:2,sounds:{proxyAnimation(){}}},pickupPopups:new NativePickupPopups(),proxySoundBounds:{refresh(){},position:()=>null},moving:new Map([['platform',{motion,flags:2}]]),actors:new Map([['plant',actor]]),events,render(tick){poses.push(motion.sample(tick).position[0]);}};
 SceneEvents.prototype.update.call(context,504,{}, {suspended:true});
 assert.equal(objectStates.get(1).removed,true);assert.equal(motion.frame,0);assert.equal(actor.frame,0);assert.equal(events.variables.has('b_ready'),false);
 SceneEvents.prototype.update.call(context,505,{}, {suspended:true});assert.deepEqual(poses,[0,2.5]);
 SceneEvents.prototype.update.call(context,688,{}, {suspended:false});assert.equal(motion.frame,1);assert.equal(actor.frame,1);assert.equal(events.variables.get('b_ready'),true);
});
