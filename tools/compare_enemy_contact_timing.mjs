/** Compare actual NativeEnemies.stepActor with bounded original40b420 calls.
 * Positions are converted at the component boundary, never by modifying the
 * original model's local frame bounds. Controlled movement/floor leaves match
 * the emulator; real contact geometry and damagePlayer remain in use. */
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import crypto from 'node:crypto';
import {isDeepStrictEqual} from 'node:util';
import {NativeEnemies} from '../src/game/enemies.js';

const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const read=p=>JSON.parse(fs.readFileSync(path.join(root,p),'utf8'));
const f=Math.fround;
const keys=['frame','state','scale','cooldown','contactCooldown','contactTicks','health','lastDamageTick','tick','flags','sourceFrame','motion','hurtDirection','position'];
export function compareEnemyContactTiming(fixture=read('evidence/native/enemy-contact-timing-emulated.json')){
 const sourceModel=read('public/assets/models/charact/eskimos/output.bin.json');
 const definition=fs.readFileSync(path.join(root,'public/assets/text/charact/eskimos/enemy.def'),'utf8');
 const rows=[];
 for(const coordinateZ of[1,-1])for(const c of fixture.cases){
  const prepared=fixture.placements.find(a=>a.enemyname===c.actor);
  const placement={...prepared,position:[prepared.position[0],prepared.position[1],-prepared.position[2]*coordinateZ],
   path:prepared.path.map(p=>[p[0],p[1],-p[2]*coordinateZ])};
  const model=structuredClone(sourceModel);
  let a,p,tick=c.tick,events=[],boundsQueries=[],capture=false,damage=null;
  const contactState=()=>({frame:a.frame,state:a.state,scale:a.scale,cooldown:a.cooldown,contactCooldown:a.contactCooldown,
   contactTicks:Math.max(0,(p.enemyContactUntil??0)-tick),health:p.health,lastDamageTick:p.lastDamageTick});
  const e=new NativeEnemies([placement],{models:{eskimos:model},definitions:{eskimos:definition},coordinateZ,
   floorAt:()=>null,canSeePlayer:()=>false,spawnParticle:record=>events.push({type:'particle',classId:record.classId,position:record.position,at:contactState()})});
  a=e.actors[0];
  Object.assign(a,{position:{x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ},
   center:{x:c.center[0],y:c.center[1],z:c.center[2]*coordinateZ},range:c.range,yawDegrees:c.yawDegrees,yawIndex:c.yawIndex,
   state:c.state,motion:a.motions[c.slot],sourceMotion:a.motions[c.slot],animationSlot:c.slot,sourceSlot:c.slot,
   frame:c.frame,sourceFrame:c.frame,scale:c.scale,flags:c.flags,cooldown:c.cooldown,contactCooldown:c.contactCooldown,
   attackPower:c.attackPower,speed:a.speeds[c.slot],blendFrames:0,blendProgress:0,speedDelta:0,randomReady:true,bobScale:1,
   noRespawn:c.state===6,pendingMotion:null});
  p={position:{x:c.playerPosition[0],y:c.playerPosition[1],z:c.playerPosition[2]*coordinateZ},yawUnits:c.playerYaw,
   health:100,lastDamageTick:c.lastDamageTick,hurtDirection:0,releaseVersion:1,coordinateZ,config:{NoHurtTime:62},
   onDamage:()=>{if(damage)damage.result=1;}};
  let contactUntil=c.tick+c.contactTicks;
  Object.defineProperty(p,'enemyContactUntil',{get:()=>contactUntil,set:value=>{
   contactUntil=value;
   if(capture){damage={type:'damage',direction:(a.yawIndex<<3)&65535,power:a.attackPower,mode:0,before:contactState(),result:0};events.push(damage);}
  }});
  e.bosses={supports:()=>false,beforeState:()=>{},contactSound:()=>{if(damage)damage.after=contactState();events.push({type:'contact-sound-check',at:contactState()});}};
  e.patrol=()=>{};e.chase=()=>{};
  for(let motion=0;motion<model.motions.length;motion++){
   const original=model.motions[motion].frameBoundsRaw;
   model.motions[motion].frameBoundsRaw=new Proxy(original,{get(target,key){
    if(capture&&typeof key==='string'&&/^\d+$/.test(key)&&target[key])boundsQueries.push({motion,frame:Number(key),scale:a.scale,bounds:target[key].slice(0,6)});
    return Reflect.get(target,key);
   }});
  }
  const actual=[];
  for(let step=0;step<c.steps;step++){
   tick=c.tick+step;p.tick=tick;events=[];boundsQueries=[];damage=null;capture=true;
   e.stepActor(a,p,tick,(c.subtick+step)&3);capture=false;
   actual.push({...contactState(),tick,flags:a.flags,sourceFrame:a.sourceFrame,motion:a.motion,hurtDirection:p.hurtDirection,
    position:[a.position.x,a.position.y,f(a.position.z*coordinateZ)],events,boundsQueries});
  }
  for(let i=0;i<actual.length;i++){
   const expected=c.native[i],got=actual[i],differences=[];
   for(const key of keys)if(!isDeepStrictEqual(got[key],expected[key]))differences.push({field:key,expected:expected[key],actual:got[key]});
   const expectedEvents=expected.events.filter(x=>['particle','damage','contact-sound-check'].includes(x.type));
   if(!isDeepStrictEqual(got.events,expectedEvents))differences.push({field:'contactEvents',expected:expectedEvents,actual:got.events});
   // Original407b50 queries the same bounds again for its second height;
   // the port caches them once. Compare the sampled model/frame/scale/box.
   const unique=items=>items.filter((x,n)=>!n||!isDeepStrictEqual(x,items[n-1]));
   if(!isDeepStrictEqual(unique(got.boundsQueries),unique(expected.boundsQueries)))differences.push({field:'boundsSamples',expected:unique(expected.boundsQueries),actual:unique(got.boundsQueries)});
   rows.push({name:c.name,coordinateZ,step:i,exact:!differences.length,differences,actual:got});
  }
 }
 const sources=['src/game/enemies.js','src/game/combat.js','src/game/pickups.js','src/game/enemy-particles.js','tools/compare_enemy_contact_timing.mjs'];
 return{schema:1,cases:fixture.cases.length,nativeUpdates:fixture.cases.reduce((n,c)=>n+c.native.length,0),comparisons:rows.length,
  exact:rows.filter(r=>r.exact).length,mismatches:rows.filter(r=>!r.exact).length,
  scope:'Both Z conventions; actual stepActor contact/animation/lifecycle and damagePlayer, shipped ESKIMOS bounds. Movement, visibility and floor leaves controlled to match original fixture. Contact event snapshots observe before/after actual damage through the shared counter setter and contactSound callback.',
  sourceHashes:Object.fromEntries(sources.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(path.join(root,p))).digest('hex')])),rows};
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 const result=compareEnemyContactTiming();
 const output=process.argv[2]||'evidence/native/enemy-contact-timing-comparison.json';
 fs.writeFileSync(path.resolve(root,output),JSON.stringify(result,null,2)+'\n');
 console.log(JSON.stringify({output,cases:result.cases,nativeUpdates:result.nativeUpdates,comparisons:result.comparisons,exact:result.exact,mismatches:result.mismatches}));
}
