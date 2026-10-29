/** Offline exercise of the exact trusted-key harness controller.
 * No browser connection or writes to a real player/profile. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {ObservedSlideController} from './observed_slide_controller.mjs';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
const json=p=>JSON.parse(fs.readFileSync(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');
const source='evidence/browser/level05-course1-plateau-state.json',observed=json(source),data=json(base+'scenes/level.05.json');
const model=json(base+'models/charact/denis.win/output.bin.json'),definition=fs.readFileSync(base+'text/charact/denis.win/anim3.def','utf8');
const path=[[observed.state.x,observed.state.z],...data.enemies.find(e=>e.enemyname==='ENEMY0').path.map(p=>[p[0],p[2]]),[-400,-9970],[0,-10100],[450,-10250],[750,-10250]];
const finishBox=data.zones.find(z=>z.name==='zone_the_end'),map={ArrowLeft:'turnLeft',ArrowRight:'turnRight',ArrowUp:'forward',ArrowDown:'backward'};
const results=[];
for(const intervals of[[4],[8],[16],[24],[5,7,9,12]]){
 const objects=new NativeObjectStates(data);objects.restore(observed.objects);const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
 const p=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:observed.state.x,y:observed.state.y,z:observed.state.z},yawUnits:observed.state.yawUnits,coordinateZ:-1});
 Object.assign(p,structuredClone(observed.playerPhysics));p.restorePhase(observed.playerPhase);p.rootScale=1;p.health=observed.state.health;
 const sliding=new NativePlayerSliding(p);sliding.restore(observed.sliding);const effects=new NativePlayerEffects(p);
 const controller=new ObservedSlideController(path,{lookahead:300,finishBox,maxSampleGap:32});
 let held=new Set(),nextObservation=0,index=0,maxCrossTrack=0,last=null,observations=0;
 for(let tick=0;tick<18000;tick++){
  if(tick>=nextObservation){
   // Exact externally observable fields consumed by the browser harness.
   last=controller.update({...p.position,tick:p.tick,animation:p.animation,yawUnits:p.yawUnits,health:p.health,fallTicks:p.fallTicks});
   maxCrossTrack=Math.max(maxCrossTrack,last.crossTrack);observations++;
   if(last.done)break;
   held=new Set(last.keys.map(k=>map[k]));nextObservation=tick+intervals[index++%intervals.length];
  }
  p.update({held},{move:(from,to,player,context)=>world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}})});
 }
 results.push({intervals,observations,reason:last?.reason,maxCrossTrack,end:{tick:p.tick,position:p.position,animation:p.animation,health:p.health},completed:last?.reason==='inside requested finish volume'});
}
// The observational controller must release keys when feedback is stale or a
// retry rewinds time, even if the route goal has not been reached.
const guard=(tick,extra={})=>({tick,x:0,y:0,z:0,yawUnits:0,animation:'snowbord',health:100,fallTicks:0,...extra});
const guards=[];
for(const [name,next]of[['rewind',guard(90)],['cadence',guard(140)],['fall',guard(108,{fallTicks:4})]]){
 const c=new ObservedSlideController([[0,0],[0,1000]]);c.update(guard(100));const result=c.update(next);assert.equal(result.done,true);assert.deepEqual(result.keys,[]);guards.push({name,reason:result.reason});
}
const files=[source,base+'scenes/level.05.json','tools/observed_slide_controller.mjs','tools/verify_observed_slide_controller.mjs','src/game/player.js','src/game/player-effects.js','src/game/sliding.js','src/game/vehicles.js'];
const report={scope:'Exact harness controller, five sampled-pose schedules in isolated static CPU reconstruction. Uses XYZ/yaw/animation only; animation snowbord is the external sliding classifier. No internal velocity, native runtime, camera/particles/scripts/AI, saved progress, or live injection. Geometric exit membership is not campaign completion.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),path,finishBox,results,guards};
fs.writeFileSync('evidence/browser/level05-harness-slide-verification.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({results,guards},null,2));
assert(results.every(r=>r.completed&&r.end.health===100),'An observational route did not reach the bounded geometric exit');
