/** Isolated CPU-only descent candidates, derived from plan_level05_opening.mjs.
 * Replays its hypothetical full opening before continuation. Never connects to
 * a browser, changes saves, or represents earned completion. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Scene,Object3D,Color} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat,findWorldMeleeTargets} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');
const data=json(base+'scenes/level.05.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(base+`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(base+`text/charact/${e.id}/enemy.def`));
}
const results=[];
for(const strategy of (process.argv[3]?process.argv[3].split(','):['steer','brake','neutral'])){
  const jumpRiver=true;
  const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:false}};
  scene.scene.background=new Color(0);
  scene.updateCollisionWorld=()=>world.setMotionTransforms(scene.events.transforms,2);
  const events=new SceneEvents(scene);
  const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
  events.player=p;const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});scene.followCamera=camera;p.coins=190;p.lives=2;p.gloves=0;
  const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
  const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onWorldAttack:()=>{
    for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
      if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
    }
  }});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:190,lives:2,gloves:0}});
  const samples=[],milestones=[],changes=[];let lastHealth=p.health,lastWindmill=-1,lastBridge=-1,minY=p.position.y;
  function sample(tag){return {tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,frame:p.targetFrame,health:p.health,coins:p.coins,lives:p.lives,phase:p.capturePhase(),slide:sliding.snapshot(),windmill:objects.get('x_wiatrak').activatedTick,bridge:objects.get('x_most').activatedTick,windmillExploded:objects.get('x_wiatrak').exploded,bridgeRemoved:objects.get('x_most').removed,deathZoneEnabled:events.zones.get('zone_death').enabled,surfaceMaterial:p.surfaceMaterial,grounded:p.grounded,airFrames:p.airFrames,verticalVelocity:p.verticalVelocity,floorHeight:p.floorHeight};}
  function step(held=new Set()){
    const tick=p.tick;
    // Full source event programs and particle group order, with all groups
    // visible. This is intentionally not a native-camera/RNG parity claim.
    events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
    combat.beginTick();pickups.beginTick({tick,held,sceneId:'level.05'});
    p.update({held},{move:(from,to,player,context)=>{
      const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
      contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    combat.finishTick();pickups.finishTick();camera.update({held},p);enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:2048});events.particleScheduler.updateRender(tick,p,enemies.actors);
    minY=Math.min(minY,p.position.y);
    if(p.health!==lastHealth||objects.get('x_wiatrak').activatedTick!==lastWindmill||objects.get('x_most').activatedTick!==lastBridge){changes.push(sample('change'));lastHealth=p.health;lastWindmill=objects.get('x_wiatrak').activatedTick;lastBridge=objects.get('x_most').activatedTick;}
    if(!(tick&15))samples.push(sample('sample'));
  }
  function walk(target,{jump=false,punch=false,maxTicks=800,radius=18}={}){
    let reached=false,t=0;
    for(;t<maxTicks&&p.health>0;t++){
      const dx=target[0]-p.position.x,dz=target[1]-p.position.z;if(Math.hypot(dx,dz)<radius){reached=true;break;}
      const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16,h=new Set();
      if(Math.abs(delta)<4096)h.add('forward');if(delta<-650)h.add('turnLeft');if(delta>650)h.add('turnRight');if(jump)h.add('jump');if(punch)h.add('punch');step(h);
    }
    milestones.push({...sample('walk'),target,reached,elapsed:t});return reached;
  }
  function face(target){for(let t=0;t<240;t++){const desired=Math.round(Math.atan2(-(target[0]-p.position.x),target[1]-p.position.z)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;if(Math.abs(delta)<700)break;step(new Set([delta>0?'turnRight':'turnLeft']));}for(let t=0;t<40;t++)step();}
  for(let t=0;t<800&&p.animation!=='stop';t++)step();milestones.push(sample('hypothetical-entry-settled'));
  let ok=true;for(const target of[[850,-2800],[700,-2650],[510,-2460],[485,-2460]]){if(!walk(target)){ok=false;break;}}
  if(ok){face([425,-2470]);for(let t=0;t<180&&p.health>0;t++)step(new Set(['punch']));milestones.push(sample('windmill-punch'));}
  if(objects.get('x_wiatrak').activatedTick>=0){
    for(const target of[[500,-2700],[150,-2700],[-300,-2700],[-650,-2720],[-700,-3000],[-1180,-2993],[-1820,-2993]]){
      if(!walk(target,{jump:jumpRiver&&target[0]===-300,punch:target[0]<=-700&&target[0]>=-1180,maxTicks:1000})){ok=false;break;}
    }
  }
  if(jumpRiver&&objects.get('x_most').activatedTick>=0)ok=walk([-2040,-2993],{jump:true,maxTicks:500});
  for(let t=0;t<200&&p.health>0;t++)step();
  const openingEnd=sample('opening-end'),descentCommands=[],guide=data.enemies.find(e=>e.enemyname==='ENEMY0').path;
  const targets=[[...guide[0]],...guide.slice(1,10)];
  let descentReached=0,lastHeld='',lastCommand=null;
  for(let index=0;index<targets.length&&p.health>0;index++){
    const target=targets[index],radius=index===0?35:150;let reached=false,elapsed=0;
    for(;elapsed<2200&&p.health>0;elapsed++){
      const dx=target[0]-p.position.x,dz=target[2]-p.position.z,distance=Math.hypot(dx,dz);
      if(distance<radius){reached=true;break;}
      if(p.position.y< -9000)break;
      const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535;
      const delta=((desired-p.yawUnits)<<16)>>16,h=new Set();
      if(sliding.mode===0){if(Math.abs(delta)<4096)h.add('forward');if(delta<-650)h.add('turnLeft');if(delta>650)h.add('turnRight');if(strategy.startsWith('jump-')&&index===1)h.add('jump');}
      else if(strategy!=='neutral'){
        if(delta<-800)h.add('turnLeft');if(delta>800)h.add('turnRight');
        if(strategy.endsWith('brake'))h.add('backward');else if(Math.abs(delta)<4096)h.add('forward');
      }
      const label=[...h].sort().join('+');
      if(label!==lastHeld||!lastCommand){lastCommand={tick:p.tick,held:[...h],ticks:1,position:{...p.position},target:index};descentCommands.push(lastCommand);lastHeld=label;}else lastCommand.ticks++;
      step(h);
    }
    milestones.push({...sample('descent-waypoint'),target,reached,elapsed,index});
    if(!reached)break;descentReached++;
  }
  results.push({strategy,jumpRiver,ok,minY,openingEnd,descentReached,end:sample('end'),milestones,changes,samples,descentCommands,unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending]});
}
const files=[base+'scenes/level.05.json','src/game/player.js','src/game/enemies.js','src/game/sliding.js','src/scene-events.js','tools/plan_level05_opening.mjs','tools/plan_level05_descent.mjs'];
const report={scope:'Separate CPU-only hypothetical descent after replaying the opening candidate from authored spawn; disabled ENEMY0 XZ supplies candidate targets, but source Y is deliberately ignored and real floor/collision governs motion. Source NativePlayer, independent capturePhase, sliding/ledge, contacts, enemy geometry/AI/combat, pickup collection, moving wing, source follow camera and complete original SceneEvents programs. Particle managers run in source slot order but all groups are treated visible; no GPU camera visibility, audio, historical global state, native timeGetTime seed, entry-T0 bootstrap or input latency parity is claimed. No browser connection, saved profile changes or live state writes. Candidates require observed new-build spawn and ordinary-input validation.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
fs.writeFileSync('evidence/browser/level05-descent-candidates'+(process.argv[3]?'-'+process.argv[3].replaceAll(',','-'):'')+'.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify(results.map(({samples,changes,descentCommands,...r})=>({...r,milestones:r.milestones.filter(m=>m.tag==='descent-waypoint').map(({phase,slide,...m})=>m)})),null,2));
