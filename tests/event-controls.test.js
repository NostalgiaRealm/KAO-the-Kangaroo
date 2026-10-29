import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeEvents} from '../src/game/events.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativePickupPopups} from '../src/game/pickup-popups.js';
import {nativeSeaHeight} from '../src/game/fall-recovery.js';
import {findWorldMeleeTargets} from '../src/game/combat.js';
const source=JSON.parse(fs.readFileSync(new URL('../evidence/native/event-controls-emulated.json',import.meta.url)));

test('30 original Continue dispatches stop subsequent rules, complete the current action list and reset between programs',()=>{
 for(const c of source.continues){
  const actions=`b_a.vSet(T),vContinue():${c.delay},b_b.vSet(T)`;
  const e=new NativeEvents(`${c.otherwise?'b_gate.bValue() -> ? ':''}${actions}\nb_c.vSet(T)`,'',{difficulty:c.difficulty});
  e.initial.rules.forEach(r=>r.mask=c.mask);e.variables.set('b_gate',!!c.gate);
  const state=()=>({values:['a','b','c'].map(k=>Number(e.variables.get(`b_${k}`)||false)),continue:Number(e.continueRequested),queue:e.queue.length});
  e.start();assert.deepEqual(state(),c.native.initial,JSON.stringify(c));
  e.update(4);assert.deepEqual(state(),{...c.native.queued,continue:0},'empty running program resets a queued Continue');
  e.variables.clear();e.execute(e.initial.rules.slice(1));assert.deepEqual(state(),c.native.next);assert.equal(e.unsupported.size,0);
 }
});

function controls(scene,player={}){
 const context=Object.create(SceneEvents.prototype);Object.assign(context,{scene,player,pickupPopups:new NativePickupPopups(),particles:{resolve(){}}});return context;
}
test('32 original sea toggles control the shared water query independently of configured sea.enable',()=>{
 for(const c of source.seas){
  const scene={sea:{enabled:c.enabled,active:c.initial,height:c.height}},events=controls(scene);
  const result=events.resolve({object:null,method:c.action==='enable'?'vseaenable':'vseadisable',args:[]})();
  assert.equal(Number(result),c.native.result);assert.equal(Number(scene.sea.active),c.native.active);
  assert.equal(nativeSeaHeight([0,c.y,0],{...scene.sea,tick:c.tick}),c.native.height);
 }
});

test('native world archive preserves sea activity without replacing the shared query object',()=>{
 const sea={enabled:true,active:false,height:50},color={getHex:()=>0,setHex(){}},scene={sea,scene:{background:color},sky:{object:{visible:true}}};
 const events=controls(scene);Object.assign(events,{particles:{capture:()=>[],restoreNative(){}},particleVisibility:{clear(){}},requests:[],events:new NativeEvents('',''),actors:new Map(),moving:new Map(),zones:new Map(),render(){}});
 const saved=events.capture({mode:'native-world'});sea.active=true;events.restore(saved);
 assert.equal(scene.sea,sea);assert.equal(sea.active,false);assert.equal(sea.enabled,true);assert.equal(sea.height,50);
 for(const c of source.seas){assert.equal(c.native.archiveBytes,4);assert.equal(c.native.restored,c.native.active);}
});

test('scripted attack expansion matches16 original object-query cases in both coordinate systems',()=>{
 for(const c of source.attacks)for(const z of[1,-1]){
  const player={position:{x:c.position[0],y:c.position[1],z:c.position[2]*z},yawUnits:c.yaw,coordinateZ:z},events=controls({},player);
  const result=events.resolve({object:null,method:'vattackexploderange',args:[c.range]})();
  assert.equal(Number(result),c.native.result);assert.equal(player.attackExplodeRange,c.native.range);
  const objects=c.bounds.map(b=>({bounds:{min:[b.min[0],b.min[1],(z===1?b.min[2]:b.max[2])*z],max:[b.max[0],b.max[1],(z===1?b.max[2]:b.min[2])*z]}}));
  const hits=findWorldMeleeTargets(player,objects,{extraRadius:player.attackExplodeRange});assert.deepEqual(objects.map(o=>hits.includes(o)),c.native.hits);
 }
});

test('actual bonus14 and21 scripts stop replay-only puzzle work after bPlayerAgain',()=>{
 for(const id of['bonus.14','bonus.21']){
  const data=JSON.parse(fs.readFileSync(new URL(`../public/assets/scenes/${id}.json`,import.meta.url))),seen=[];let insideExit=false;
  const e=new NativeEvents(data.scripts.prog_ini,data.scripts.prog_run,{resolve:c=>c.method==='bplayeragain'?()=>true:c.method==='binside'?()=>insideExit:()=>{seen.push(`${c.object||''}.${c.method}`);return true;}});
  e.start();assert.equal(seen.filter(c=>c.endsWith('.vhidebonuses')).length,3,id);assert.equal(e.continueRequested,true);seen.length=0;e.update(4);assert.deepEqual(seen,[],id);assert.equal(e.unsupported.size,0);
  insideExit=true;e.update(8);assert.deepEqual(seen,['.vnext'],'exit rule preceding Continue remains active');
 }
});
