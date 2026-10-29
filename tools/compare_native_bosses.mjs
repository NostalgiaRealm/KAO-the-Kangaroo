/** Seeded boss1 component replay. Recorded external poses are interpolated only
 * to drive contacts; this is not a replay of player physics/input. */
import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativeBosses} from '../src/game/bosses.js';
const file=process.argv[2]||'evidence/reference/boss1-lure-anvil.json';
const trace=JSON.parse(fs.readFileSync(file)),samples=trace.samples.filter(s=>s.tick>=1732&&s.tick<=2186),first=samples[0];
const scene=JSON.parse(fs.readFileSync('public/assets/scenes/boss.01.json')),models={},definitions={};
for(const p of scene.enemies){models[p.id]=JSON.parse(fs.readFileSync(`public/assets/models/charact/${p.id}/output.bin.json`));definitions[p.id]=fs.readFileSync(`decoded/charact/${p.id}/enemy.def`,'utf8');}
const flip=a=>a.map((v,i)=>i===2?-v:v),vec=a=>({x:a[0],y:a[1],z:a[2]});
const placements=scene.enemies.map(p=>({...p,position:flip(p.position),path:p.path.map(flip)}));
let current=first,camera=vec(first.boss.cameraSmoothPosition);
const player={position:vec(first.playerPosition),yawUnits:first.playerYaw,health:first.health,enemyContactUntil:first.tick+first.contactCounter,config:{}};
const enemies=new NativeEnemies(placements,{models,definitions,floorAt:()=>-350.0894775390625,traceRay:()=>true,patrolBlocked:()=>false,chaseBlocked:()=>0});
const bosses=new NativeBosses(enemies,player,{cameraPosition:()=>camera,floorAt:()=>-350.0894775390625});
const aliases={slot:'animationSlot',blockedTimer:'pathBlockedTicks',bossFade:'anvilFade',bossFadeStart:'anvilFadeStart'};
for(const raw of first.enemies){const a=enemies.actors[raw.index];for(const[k,v]of Object.entries(raw))if(k!=='index'&&k!=='position'&&k!=='anvilDirection')a[aliases[k]||k]=v;a.position=vec(raw.position);a.anvilDirection=vec(raw.anvilDirection);a.pendingMotion=raw.pendingFlag?{slot:raw.pendingSlot,frame:raw.pendingFrame}:null;}
Object.assign(bosses,{hits:first.boss.hits,anvilHitLock:!!first.boss.anvilHitLock,winLock:!!first.boss.winLock});enemies.random.state=first.rngState;enemies.tick=first.tick+1;
const events=[],history=new Map(),results=enemies.actors.map(a=>({id:a.id,maxPosition:0,mismatches:{},firstMismatch:{}}));let inputIndex=0;
const fields=['motion','frame','sourceMotion','sourceFrame','blendFrames','blendProgress','state','clock','slot','sourceSlot','cooldown','bossFade','anvilWait','anvilVelocity','anvilPush'];
for(const s of samples.slice(1)){
 const prev=current;current=s;
 while(enemies.tick<=s.tick){const tick=enemies.tick,t=(tick-prev.tick)/(s.tick-prev.tick);player.tick=tick;player.position=vec(prev.playerPosition.map((v,i)=>v+(s.playerPosition[i]-v)*t));player.yawUnits=prev.playerYaw;
  camera=vec(prev.boss.cameraSmoothPosition.map((v,i)=>v+(s.boss.cameraSmoothPosition[i]-v)*t));
  // Native first observed successful hit is1815, frame1 from boundary1812.
  if(tick===1812){const hit=bosses.attack(enemies.actors[1]);events.push({tick,type:'recorded-melee-window',accepted:hit});}
  enemies.update(player,{tick,culling:true,farClip:first.farClip});for(const e of enemies.events)events.push({tick,type:e.type,index:e.actor?.index});
  history.set(tick,{actors:enemies.snapshot().actors,boss:bosses.snapshot()});
 }
 for(const raw of s.enemies){let a=enemies.actors[raw.index],aligned=0;for(let dt=0;dt<=2;dt++){const old=history.get(s.tick-dt)?.actors[raw.index];if(old?.clock===raw.clock){a=old;aligned=dt;break;}}
  const r=results[raw.index];r.maxPosition=Math.max(r.maxPosition,Math.hypot(a.position.x-raw.position[0],a.position.y-raw.position[1],a.position.z-raw.position[2]));
  for(const k of fields){const actual=a[aliases[k]||k],expected=raw[k];if(actual!==expected){r.mismatches[k]=(r.mismatches[k]||0)+1;r.firstMismatch[k]??={tick:s.tick,aligned,actual,expected};}}
 }
}
const report={trace:file,firstTick:first.tick,lastTick:samples.at(-1).tick,samples:samples.length,results,events,scope:'Seeded component replay. Captured player/camera positions are linearly interpolated across observed gaps, and the observed successful melee window is supplied at1812; neither player input nor camera is replayed. Flat native arena floor supplied. Actor clock permits preceding2 snapshots for non-atomic capture. Externally supplied and interpolated poses limit collision timing parity.'};fs.writeFileSync('evidence/native/boss1-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
