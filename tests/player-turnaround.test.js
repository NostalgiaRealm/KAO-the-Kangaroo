import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {replayTurnaround} from '../tools/compare_player_turnaround.mjs';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/player-turnaround-emulated.json',import.meta.url)));
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
test('40 original dispatcher calls rotate Turn180 after root, floor and body collision',()=>{
 assert.equal(evidence.cases.length,40);
 for(const c of evidence.cases){
  const trace=c.native.trace,root=trace.findIndex(t=>t.call==='root'),floor=trace.findIndex(t=>t.call==='floor'),body=trace.findIndex(t=>t.call==='body'),draw=trace.findIndex(t=>t.call==='draw-snapshot');
  assert.ok(root>=0&&floor>root&&draw>floor,c.name);if(!c.noCollision)assert.ok(body>floor&&draw>body,c.name);
  const oldYaw=(c.yaw+(c.cachedTurn??0))&65535;
  for(const row of trace.filter(t=>['root','floor','body'].includes(t.call)))assert.equal(row.yaw,oldYaw,c.name+row.call);
  const turn=['run180','stp180'].includes(c.target)&&(c.targetCount??11)>1?Math.trunc(32768/((c.targetCount??11)*4-4)):0;
  assert.equal(c.native.yaw,((c.collisionYaw??oldYaw)+turn)&65535,c.name);
  assert.equal(trace[draw].yaw,c.native.yaw,c.name);assert.equal(c.native.phase,c.phase+1,c.name);
 }
});
test('real player turnaround preserves old movement yaw and applies rotation after callback corrections',()=>{
 for(const c of evidence.cases)for(const coordinateZ of [1,-1]){
  const actual=replayTurnaround(c,coordinateZ),body=c.native.trace.find(t=>t.call==='body');
  assert.equal(actual.bodyYaw,body?.yaw??null,`${c.name}/z${coordinateZ} collision yaw`);
  assert.equal(actual.yaw,c.native.yaw,`${c.name}/z${coordinateZ} final yaw`);
  //The later native-table correction covers every existing position row,
  //including cardinal/noncardinal headings and the original blends.
  assert.deepEqual(actual.position,c.native.position,`${c.name}/z${coordinateZ} position`);
  assert.equal(actual.phase,c.native.phase);
 }
});
test('the turnaround target before the quarter graph owns this tick, including death and attachment paths',()=>{
 for(const branch of ['ordinary','dead','attached','fatal-attachment'])for(const phase of [1,4]){
  const p=new NativePlayer(model,definition,{initialAnimation:'run180',position:{x:0,y:100,z:0}});p.tick=100;p.phase=phase;p.yawUnits=0;
  if(branch.includes('attach')){
   const v=new NativeVehicles(p,json('public/assets/scenes/level.10.json').proxies,{models:{decha:json('public/assets/models/objects/decha/output.bin.json')},definitions:{decha:read('decoded/objects/decha/control.def')},floorAt:q=>({height:q.y,surfaceFlags:12,normal:{x:0,y:1,z:0}}),sphereContacts:()=>[]});
   v.attach(v.records[0].sourceOffset);p.yawUnits=0;v.motion.yaw=0;v.motion.velocity={x:0,y:0,z:-1};
  }
  if(branch==='dead'||branch==='fatal-attachment')p.health=0;
  let atInput;p.update({held:new Set()},{beforeInput:()=>{atInput=p.yawUnits;},move:(_from,to)=>({position:to,floorHeight:100})});
  assert.equal(p.yawUnits,819,`${branch} phase${phase}`);if(phase===4)assert.equal(atInput,819,`${branch} input sees completed turnaround`);
 }
 const p=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:0,y:100,z:0}});p.phase=4;p.tick=100;
 const floor={move:(_from,to)=>({position:to,floorHeight:100,normal:{x:0,y:1,z:0}})};
 p.update({held:new Set(['turnAround'])},floor);assert.equal(p.animation,'stp180');assert.equal(p.yawUnits,0,'graph admission does not rotate before its first movement');
 p.update({held:new Set(['turnAround'])},floor);assert.equal(p.yawUnits,819);
});
