import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import crypto from 'node:crypto';
import {NativePlayer} from '../src/game/player.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';
import {SimulationClock} from '../src/platform/clock.js';
import {renderSchedule} from '../tools/validate_timing.mjs';
const data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def',import.meta.url),'utf8');
function player(){const random=new NativeRandom(0x7139),p=new NativePlayer(data,definition,{random,initialAnimation:'stop'});p.bonePresentation=new NativePlayerBonePresentation(p,data);return p;}
test('integrated blink, death and reset retain identical shared RNG across all seven rendering schedules',()=>{
 function replay(schedule){const p=player(),clock=new SimulationClock(.008),rows=[];
  for(const time of schedule)clock.frame(time,(_dt,elapsed)=>{
   if(elapsed===300){p.underwater=true;p.waterHeight=100;}
   if(elapsed===650)p.health=0;
   if(elapsed===1300){p.reset({x:0,y:0,z:0},0,'stop');p.underwater=false;}
   p.update({held:new Set(elapsed>30&&elapsed<200?['forward']:[]),pressed:new Set()},{move:(_from,to)=>({position:{...to,y:0},floorHeight:0,grounded:true})});
   rows.push([p.tick,p.animation,p.sourceAnimation,p.health,p.bonePresentation.capture(),p.random.state]);
  });
  return{ticks:rows.length,hash:crypto.createHash('sha256').update(JSON.stringify(rows)).digest('hex'),states:new Set(rows.map(r=>r[4].presentation.headActive)),final:p.bonePresentation.capture()};
 }
 const baseline=replay(renderSchedule(125));assert.equal(baseline.ticks,2000);assert.deepEqual([...baseline.states],[false,true]);
 for(const fps of[30,60,120,144,240,'irregular'])assert.deepEqual(replay(renderSchedule(fps)),baseline,String(fps));
});
test('vehicle branch advances blink once on the original pre-increment quarter tick',()=>{
 const p=player(),expected=player(),input={held:new Set(),pressed:new Set()};
 p.vehicles={active:{profile:{forw:1,back:1,strx:1,trnx:1},definition:{}},update(){}}; //production rides carry vehicleProfile (465740 cache)
 for(let tick=0;tick<24;tick++){p.update(input);expected.beginPhase();expected.bonePresentation.advance();expected.bonePresentation.snapshot();expected.finishPhase();assert.deepEqual(p.bonePresentation.capture(),expected.bonePresentation.capture());assert.equal(p.random.state,expected.random.state);}
});
test('native player archive resets eye clocks without archiving them or drawing extra eye RNG',()=>{
 const p=player();for(let i=0;i<20;i++)p.update();const saved=captureNativePlayerArchive(p),cached=structuredClone(p.bonePresentation.presentation),expected=player();
 expected.random.state=p.random.state;expected.reset(saved.position,saved.angles[1]);
 restoreNativePlayerArchive(p,saved);assert.equal(p.random.state,expected.random.state);assert.equal(p.bonePresentation.eyeFrame,0);assert.equal(p.bonePresentation.eyeInterval,0);assert.deepEqual(p.bonePresentation.presentation,cached);assert.equal(Object.hasOwn(saved,'eyeFrame'),false);
});
