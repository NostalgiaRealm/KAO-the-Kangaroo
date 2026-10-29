import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {nativeZoneType,nativeZoneRecord,nativeVehicleFireAllowed} from '../src/game/zone-types.js';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {compareVehicleZones,noJumpEvidence as evidence} from '../tools/compare_vehicle_nojump.mjs';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');
function unlocked(v){v.initial=false;for(const a of [v.active.animation,v.active.heroAnimation])Object.assign(a,{state:3,sourceSlot:3,targetSlot:3,sourceFrame:0,targetFrame:1,blendFrames:0,blendProgress:0,locked:false});v.syncPlayerAnimation();}

test('original loader:30 records overwrite all five prefix bits, preserve other bits and initialize enabled',()=>{
 assert.equal(evidence.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
 assert.equal(evidence.loader.records.length,30);assert.equal(evidence.loader.count,30);assert.deepEqual(evidence.loader.allocationBytes,[30*0x4c]);
 for(const r of evidence.loader.records){assert.equal(nativeZoneType(r.name,r.rawType),r.nativeType,r.name);assert.equal(r.nativeEnabled,1);}
 assert.equal(nativeZoneType('ZONE_KILL2_suffix',0),0x240);
 const original={name:'Zone_NoJump_00',type:0x100,min:[1,2,3],max:[4,5,6],enabled:false};
 assert.deepEqual(nativeZoneRecord(original),{...original,type:0x20});assert.equal(original.type,0x100);
});

test('56 original attached vehicle calls match actual manager in both coordinate conventions, including mismatched hero/object slots',()=>{
 const result=compareVehicleZones();assert.equal(result.comparisons,112);assert.deepEqual(result.mismatches,[]);
 //The two independent consumers leave modes1/3 (unattached sliding) alone.
 const sliding=evidence.cases.filter(c=>[1,3].includes(c.mode));assert.equal(sliding.length,4);
 for(const c of sliding)assert.deepEqual(c.native.objectInputs,[]);
});

test('inclusive vehicle point predicate matches original next-float boundaries, uses base Y and ignores enabled',()=>{
 for(const c of evidence.cases.filter(c=>c.model==='decha'&&(c.name.startsWith('axis')||['interior','disabled-zone','no-type-bit','empty','later-zone-matches','earlier-zone-matches','all-outside'].includes(c.name)))){
  const p={x:c.position[0],y:c.position[1],z:c.position[2]};assert.equal(nativeVehicleFireAllowed(p,c.zones),c.native.objectInputs[0].fire,c.name);
 }
 const zone={type:32,enabled:false,min:[-1,-20,-1],max:[1,20,1]};
 assert.equal(nativeVehicleFireAllowed({x:0,y:20,z:0},[zone]),false);
 assert.equal(nativeVehicleFireAllowed({x:0,y:21,z:0},[zone]),true,'no body radius or +64 script predicate offset');
});

test('all shipped name-derived zones are inventoried; exactly two raw-type-zero no-jump zones exist',()=>{
 const inventory=evidence.inventory.flatMap(s=>s.zones.map(z=>({scene:s.scene,...z}))),nojump=inventory.filter(z=>z.name.toLowerCase().startsWith('zone_nojump'));
 assert.equal(nojump.length,2);assert.deepEqual(nojump.map(z=>z.scene),['extra','level.10']);assert.ok(nojump.every(z=>z.type===0));
 assert.equal(inventory.filter(z=>z.name.toLowerCase().startsWith('zone_hole')).length,54);
 assert.equal(inventory.filter(z=>z.name.toLowerCase().startsWith('zone_kill')).length,2);
 assert.equal(inventory.filter(z=>z.name.toLowerCase().startsWith('zone_nochkpnt')).length,0);
 for(const {scene,zones} of evidence.inventory)assert.deepEqual(json(`public/assets/scenes/${scene}.json`).zones.filter(z=>/^(zone_nojump|zone_kill|zone_nochkpnt|zone_hole)/i.test(z.name)),zones);
});

test('real SceneEvents normalization and scripted enable state feed actual NativeVehicles at the player quarter tail',()=>{
 for(const coordinateZ of [1,-1]){
  const zone={name:'ZoNe_NoJuMp00',type:0,min:[-1000,-1000,-1000],max:[1000,1000,1000]},scene={difficulty:2,proxyActors:new Map(),enemies:{random:new EnemyRandom(),resolve:()=>undefined},scene:new THREE.Scene(),data:{zones:[zone],motionObjects:[],scripts:{particle:'',prog_ini:'',prog_run:''}}};
  const events=new SceneEvents(scene),p=new NativePlayer(hero,definition,{initialAnimation:'stop',coordinateZ});
  const placement={model:'decha',name:'ride',sourceOffset:1,flags:0x2000,position:[0,0,0],rotationRaw:[0,0,0],scale:1};
  const v=new NativeVehicles(p,[placement],{models:{decha:board},definitions:{decha:control},zones:()=>events.zones.values(),floorAt:q=>({height:q.y,surfaceFlags:12,normal:{x:0,y:1,z:0}}),sphereContacts:()=>[]});scene.vehicles=v;
  const runtimeZone=events.zones.get('zone_nojump00');assert.equal(runtimeZone.type,32);assert.equal(zone.type,0,'prepared source stays unchanged');
  events.resolve({object:'z_zone_nojump00',method:'venable',args:[false]})();assert.equal(runtimeZone.enabled,false);
  v.attach(1);unlocked(v);p.phase=4;p.tick=200;p.update({held:new Set(['punch'])});
  assert.ok(p.sampledFlags.has('FIRE1'),'ordinary input remains admitted');assert.equal(v.control.fire,false);assert.equal(v.active.animation.state,3);assert.equal(v.active.heroAnimation.state,3);
  //Current scene bounds are observed on the next local wrap. No stale copied
  //membership or enabled flag may substitute for the native current point.
  runtimeZone.max[0]=-100;unlocked(v);p.phase=4;p.update({held:new Set(['punch'])});
  assert.equal(v.control.fire,true);assert.equal(v.active.animation.state,14);assert.equal(v.active.heroAnimation.state,14);
 }
});
