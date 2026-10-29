/** Bounded CPU candidates. This never connects to a browser or changes saves. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {ObservedBoss01RepeatController} from './observed_boss01_repeat_controller.mjs';
import {ObservedBoss01Controller} from './observed_boss01_controller.mjs';
import {Scene,Object3D,Color,Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial} from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativeBosses} from '../src/game/bosses.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat,findWorldMeleeTargets} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');

const dodgeAt=Number(process.argv[3]||50),cadence=Number(process.argv[4]||5),seed=Number(process.argv[5]||1),stopAfterHits=Number(process.argv[6]||1),observedPath=process.argv[7],observed=observedPath?json(observedPath):null,repeat=process.argv[8]==='repeat';
const data=json(base+'scenes/boss.01.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(base+`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(base+`text/charact/${e.id}/enemy.def`));
}
const results=[];
for(const run of [0]){
  const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:false}};
  scene.scene.background=new Color(0);
  const colliders=[];
  for(const placement of data.proxies){const d=json(base+`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
    const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
    const animation=new ModelAnimation(d,mesh);animation.apply();const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
  }
  scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
  const events=new SceneEvents(scene,{deferStart:true});events.random.state=seed;
  const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
  events.player=p;const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});scene.followCamera=camera;p.coins=190;p.lives=2;p.gloves=0;
  const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
  const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  const bosses=new NativeBosses(enemies,p,{cameraPosition:()=>camera.fromNative(camera.smooth),floorAt:position=>world.floorAt(position,{above:0,objectMask:0})?.y,onExit:target=>events.requests.push({kind:'next',target})});scene.bosses=bosses;
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onBossAttack:a=>bosses.attack(a),onWorldAttack:()=>{
    for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
      if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
    }
  }});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:190,lives:2,gloves:0}});
  const samples=[],milestones=[],changes=[],bossEvents=[];let lastHealth=p.health,minY=p.position.y;
  function sample(tag){return {tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,health:p.health,hits:bosses.hits,actors:enemies.actors.map(a=>({name:a.name,position:{...a.position},motion:a.model.motions[a.motion]?.name,frame:a.frame,state:a.state,slot:a.animationSlot,wait:a.anvilWait,fade:a.anvilFade,alpha:a.alpha,attackPower:a.attackPower})),requests:[...events.requests]};}
  function step(held=new Set()){
    const tick=p.tick;
    // Full source event programs and particle group order, with all groups
    // visible. This is intentionally not a native-camera/RNG parity claim.
    events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
    combat.beginTick();pickups.beginTick({tick,held,sceneId:'boss.01'});
    p.update({held},{move:(from,to,player,context)=>{
      const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
      contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    combat.finishTick();pickups.finishTick();camera.update({held},p);enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:3500});events.particleScheduler.updateRender(tick,p,enemies.actors);
    minY=Math.min(minY,p.position.y);for(const e of enemies.events)if(e.type.startsWith('boss-')||e.type.startsWith('anvil-'))bossEvents.push({tick,type:e.type,actor:e.actor?.name,hits:bosses.hits,position:{...p.position},health:p.health});
    if(p.health!==lastHealth){changes.push({...sample('change'),playerEvents:p.events,enemies:enemies.events.map(e=>({type:e.type,actor:e.actor?.name,power:e.power,applied:e.applied}))});lastHealth=p.health;}
    if(!(tick&7))samples.push(sample('sample'));
  }
  enemies.initialize(p);events.start();scene.updateCollisionWorld();
  if(observed){
    // Separate CPU reconstruction only. No browser connection or saved state write.
    objects.restore(observed.objects);enemies.restore(observed.enemies);bosses.restore(observed.bosses);
    Object.assign(p,observed.playerPhysics);p.position={...observed.playerPhysics.position};p.previousPosition={...p.position};p.sampledFlags=new Set(observed.playerPhysics.sampledFlags);
    for(const k of ['health','coins','gloves','lives','checkpoints'])p[k]=observed.state[k];p.yawUnits=observed.state.yawUnits;p.restorePhase(observed.playerPhase);sliding.restore(observed.sliding);
    for(const q of observed.proxies){const a=scene.proxyActors.get(q.name);if(!a)continue;if(a.data.motions.length)a.animation.set(q.motion);Object.assign(a,{frame:q.frame,playing:q.playing,reverse:q.reverse,complete:false});a.mesh.visible=q.visible;}
    for(const q of observed.moving){const a=events.moving.get(q.name);if(a){Object.assign(a.motion,q.motion);a.visible=q.visible;}}
    for(const q of observed.zones)if(events.zones.has(q.name))Object.assign(events.zones.get(q.name),q);
    events.events.variables=new Map(observed.variables);events.events.tick=observed.tick-1;events.events.queue=[];
    camera.reset(p);camera.smooth=camera.toNative(observed.camera.position);camera.smoothYaw=observed.camera.angles[1];camera.compose(p);
    events.render(p.tick-1);scene.updateCollisionWorld();lastHealth=p.health;minY=p.position.y;
  }
  const anvil=enemies.actors.find(a=>a.specialType===5),boss=bosses.firstBoss;
  const floorProbes=[];for(let x=-600;x<=500;x+=50)for(let z=-500;z<=400;z+=50){const q=world.floorAt({x,y:-250,z},{above:0});floorProbes.push({x,z,y:q?.y,material:q?((q.surfaceFlags&60)>>2):null});}
  const entry=sample('entry'),motions=boss.model.motions.map(m=>({name:m.name,frames:m.frameCount}));
  for(let t=0;t<800&&p.animation!=='stop';t++)step();milestones.push(sample('settled'));
  let phase='lure',target=null,dodge=null,lastHits=0,h=new Set(),controllerStop=null;const observedController=repeat?new ObservedBoss01RepeatController({targetHits:stopAfterHits,radius:Number(process.argv[9]||180),retreat:Number(process.argv[10]||300)}):stopAfterHits===1?new ObservedBoss01Controller({targetHits:1,dodgeAt}):null;
  for(let t=0;t<12000&&p.health>0&&!events.requests.length&&bosses.hits<stopAfterHits;t++){
    if(t%cadence===0&&observedController){
      const decision=observedController.observe({tick:p.tick,state:{x:p.position.x,y:p.position.y,z:p.position.z,yawUnits:p.yawUnits,health:p.health},enemies,bosses});
      if(decision.done){controllerStop=decision;break;}phase=decision.phase;target=decision.target;h=new Set(decision.held);
    }else if(t%cadence===0){
      const origin=anvil.anvilOrigin,bx=boss.position.x-origin.x,bz=boss.position.z-origin.z,len=Math.hypot(bx,bz)||1;
      if(bosses.hits!==lastHits){lastHits=bosses.hits;phase='retreat';target=[origin.x-bx/len*250,origin.z-bz/len*250];}
      if(phase==='retreat'&&anvil.state===8)phase='lure';
      if(phase==='lure'){target=[origin.x+bx/len*140,origin.z+bz/len*140];if([2,4].includes(boss.state)){phase='trap';target=[origin.x,origin.z];}}
      if(phase==='trap'&&anvil.state===0x40&&anvil.anvilWait<dodgeAt){phase='dodge';dodge=[origin.x-bx/len*120,origin.z-bz/len*120];}
      if(phase==='dodge'){target=dodge;if(anvil.state===8)phase='lure';}
      const attacking=boss.state===0x41&&boss.animationSlot!==4;
      if(attacking)target=[boss.position.x,boss.position.z];
      const dx=target[0]-p.position.x,dz=target[1]-p.position.z,dist=Math.hypot(dx,dz),desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;h=new Set();
      if(Math.abs(delta)>650&&dist>10)h.add(delta<0?'turnLeft':'turnRight');
      if(dist>(attacking?55:18)&&Math.abs(delta)<4096)h.add('forward');
      if(attacking&&dist<100&&Math.abs(delta)<4096)h.add('punch');
    }
    step(h);if(!(p.tick&31))milestones.push({...sample('decision'),phase,target,held:[...h]});
  }
  results.push({dodgeAt,cadence,seed,stopAfterHits,controllerStop,entry,motions,firstHitReached:bosses.hits>=1,requestedHitsReached:bosses.hits>=stopAfterHits,ok:bosses.exited,end:sample('end'),changes,bossEvents,milestones,samples,floorProbes,pendingBosses:[...bosses.pending],pendingEnemies:[...enemies.pending]});
}
const files=[...(observedPath?[observedPath]:[]),base+'scenes/boss.01.json','src/game/player.js','src/game/enemies.js','src/game/bosses.js','src/scene-events.js','tools/plan_boss01_fight.mjs','tools/observed_boss01_controller.mjs','tools/observed_boss01_repeat_controller.mjs'];
const report={scope:'Bounded CPU-only hypothetical normal entry or explicitly identified observation reconstruction and trusted-key-equivalent steering. Real authored geometry, player root-motion/controls/collision, boss and anvil controllers, enemy AI/contact and scene scripts. Fixed explicit shared RNG seed, all particle groups visible; omits audio, render/camera visibility, historical process globals, full camera/particle snapshots, lifecycle retries and live input latency. Controller reads actor states in this separate simulation and supplies only ordinary held controls. Not a native input replay, earned fight or guaranteed strategy.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
const out=`evidence/browser/boss01-fight-candidate-dodge${dodgeAt}-cadence${cadence}-seed${seed}-stop${stopAfterHits}${observed?'-observed'+observed.tick:''}${repeat?'-repeat-r'+(process.argv[9]||180)+'-retreat'+(process.argv[10]||300):''}.json`;fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({out,ok:results[0].ok,end:results[0].end,changes:results[0].changes,bossEvents:results[0].bossEvents},null,2));
