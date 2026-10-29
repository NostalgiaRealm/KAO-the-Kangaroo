import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeFallCounter,NativeFallRecovery} from '../src/game/fall-recovery.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/fall-recovery-emulated.json',import.meta.url)));
test('abyss and sea timer matches73 original-code boundary/array/phase cases',()=>{
 for(const c of evidence.cases){const objects=(c.objects||[]).map((o,i)=>({...o,id:i})),attachedId=objects.find(o=>o.attached)?.id??null;
  assert.equal(nativeFallCounter(c.counter??0,{position:c.position||[0,0,0],floorFound:!!c.floorFound,objects,attachedId,subframe:c.subframe??0,sea:{enabled:c.seaEnabled??false,active:c.seaActive??true,height:c.seaHeight??0,tick:c.tick??0}}),c.native.counter,c.name);
 }
});
test('fall recovery retries with health still positive, consumes one life and preserves collected inventory',()=>{
 const p={position:{x:0,y:0,z:0},yawUnits:0,tick:0,health:100,lives:3,coins:59,gloves:1,checkpoints:0,deathTicks:0,
  reset(position,yaw){this.position={...position};this.yawUnits=yaw;this.health=100;this.deathTicks=0;this.fallRecovery.reset();}};
 const fall=new NativeFallRecovery(p),pickups={items:[],freezeTicks:0,checkpoint:null,getCollectedWords:()=>[],applyCollectedState:()=>{}},life=new NativeLifecycle(p,pickups,{sceneId:'level.02'});life.captureInitial();
 let fades=0,respawn=null;
 for(let tick=0;tick<504;tick++){
  p.tick=tick;p.phase=tick&3;fall.update();const events=life.update({tick});fades+=events.filter(e=>e.type==='death-fade').length;
  if(events.some(e=>e.type==='death-fade'))assert.deepEqual(events[0],{type:'death-fade',color:0xff000000,durationTicks:125,startTick:tick,mask:null});
  if(events.some(e=>e.type==='respawn')){respawn=tick;break;}
 }
 assert.equal(fades,1);assert.equal(respawn,500);assert.equal(p.health,100);assert.equal(p.lives,2);assert.equal(p.coins,59);assert.equal(p.fallTicks,0);
});
