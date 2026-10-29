import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeStunParticles} from '../src/game/stun-particles.js';
import {NativeGloveSmokeParticles} from '../src/game/glove-smoke-particles.js';
const read=p=>JSON.parse(fs.readFileSync(new URL(p,import.meta.url)));
const original=read('../evidence/native/PD030-post-pool-original-before-20261026.json');
const hero=read('../public/assets/models/charact/denis.win/output.bin.json');
const text=fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def',import.meta.url),'utf8');
const config=Object.fromEntries([...text.matchAll(/^(\w+)\s*=\s*([^;\r\n]+)/gm)].map(m=>[m[1],m[2].trim()]));

test('PD030 matches192 original post-pool reads and16 captured smoke requests without child execution',()=>{
 assert.equal(original.status,'complete');let rows=0,requests=0;
 for(const c of original.cases){
  let player,captures=[];
  const stun=new NativeStunParticles({coordinateZ:-1,getPlayer:()=>player});
  const smoke=new NativeGloveSmokeParticles({coordinateZ:-1,getPlayer:()=>player,sharedState:{runSmokeCount:0,glovePosition:[0,0,0]}});
  const capture=r=>{
   const defined={classId:r.classId};assert.ok([45,46,51].includes(r.classId));
   if(r.classId===45){Object.assign(defined,{flags:r.flags,param2:r.param2});stun.latch=1;}
   else{defined.position=r.position.slice();for(let i=1;i<=4;i++)defined[`param${i}`]=r[`param${i}`]??0;if(r.classId===51)defined.flags=r.flags??0;}
   captures.push({defined,liveConstructorInputs:{position:[player.position.x,player.position.y,-player.position.z],yaw:player.yawUnits}});return captures.length-1;
  };
  stun.spawnEmitter=capture;smoke.spawnEmitter=capture;
  for(const row of c.rows){
   const s=row.input;player={enabled:true,sourceAnimation:s.sourceAnimation,sourceFrame:s.sourceFrame,completedDraw:structuredClone(s.completedDraw),config,
    motions:new Map(hero.motions.map(m=>[m.name.toLowerCase(),m])),position:{x:s.positionNative[0],y:s.positionNative[1],z:-s.positionNative[2]},yawUnits:s.yawUnits};
   captures=[];stun.afterSimulationBatch(row.tick,player,{gameplay:true,spawnParticle:capture});smoke.afterSimulationBatch(row.tick,player);
   assert.deepEqual(captures,row.captures.map(({defined,liveConstructorInputs})=>({defined,liveConstructorInputs})),`${c.scene}/${c.branch}/${row.tick}`);
   assert.deepEqual({runSmokeCount:smoke.runSmokeCount,stunLatch:stun.latch},row.after,`${c.scene}/${c.branch}/${row.tick} counters`);
   assert.equal(smoke.groups.size+stun.groups.size,0);rows++;requests+=captures.length;
  }
 }
 assert.equal(rows,192);assert.equal(requests,16);
});

test('PD030 retained stun keys match34 native predicate controls while position and yaw remain live',()=>{
 const source=read('../evidence/native/stun-producers-emulated.json');assert.equal(source.cases.length,34);
 for(const c of source.cases){
  const events=[],player={position:{x:12.5,y:40,z:33.75},yawUnits:33051,sourceAnimation:14,sourceFrame:99,
   completedDraw:{sourceAnimation:c.source,sourceFrame:c.frame,position:{x:999,y:999,z:999},yawUnits:0},retryDraw:{sourceAnimation:14,sourceFrame:99},
   motions:new Map(),config:{SplashAni:10,PainBAni:11,PainFAni:12}};
  const m=new NativeStunParticles({getPlayer:()=>player});
  m.spawnEmitter=r=>{events.push({classId:r.classId,param2:r.param2,flags:r.flags});m.latch=1;return 0;};m.latch=c.latch;
  m.afterSimulationBatch(4,player,{gameplay:!!c.gameplay,spawnParticle:r=>{const{classId,position,param1,param2,param3,param4}=r;events.push({classId,position,param1,param2,param3,param4});}});
  assert.deepEqual({events,latch:m.latch},c.native,JSON.stringify(c));assert.equal(m.groups.size,0);
 }
});

test('PD030 source fallback and literalindex2 reset ignore retryDraw without changing producer gates',()=>{
 function setup(completedDraw){
  const player={enabled:true,position:{x:1,y:2,z:3},yawUnits:0,sourceAnimation:3,sourceFrame:0,completedDraw,
   retryDraw:{sourceAnimation:2,sourceFrame:0},motions:new Map(),config:{RunAni:3,SplashAni:10,PainFAni:11,PainBAni:12}};
  const smoke=new NativeGloveSmokeParticles({getPlayer:()=>player}),events=[];smoke.spawnEmitter=r=>{events.push(r);return 0;};smoke.runSmokeCount=5;
  return{player,smoke,events};
 }
 for(const absent of[undefined,null]){const{player,smoke,events}=setup(absent);smoke.afterSimulationBatch(8,player);assert.equal(events.length,1);assert.equal(smoke.runSmokeCount,6);}
 {const{player,smoke,events}=setup({sourceAnimation:2,sourceFrame:0});smoke.afterSimulationBatch(8,player);assert.equal(events.length,0);assert.equal(smoke.runSmokeCount,0);}
 {const{player,smoke,events}=setup({sourceAnimation:3,sourceFrame:7});player.sourceAnimation=2;smoke.afterSimulationBatch(8,player);assert.equal(events.length,1);assert.equal(smoke.runSmokeCount,6);}
 for(const setting of['disabled','nonquarter']){const{player,smoke,events}=setup({sourceAnimation:2,sourceFrame:0});if(setting==='disabled')player.enabled=false;smoke.afterSimulationBatch(setting==='nonquarter'?1:8,player);assert.equal(events.length,0);assert.equal(smoke.runSmokeCount,5);}
 for(const absent of[undefined,null]){const{player}=setup(absent),m=new NativeStunParticles();player.sourceAnimation=11;player.sourceFrame=6;const events=[];
  m.afterSimulationBatch(4,player,{spawnParticle:r=>events.push(r)});assert.equal(events.length,1);assert.equal(events[0].classId,46);assert.equal(m.latch,0);}
});
