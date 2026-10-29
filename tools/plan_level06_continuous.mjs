/** Bounded CPU candidates. This never connects to a browser or changes saves. */
import fs from 'node:fs';
import crypto from 'node:crypto';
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
import {NativeEnemies} from '../src/game/enemies.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat,findWorldMeleeTargets} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');

const route='continuous', cadence=(process.argv[3]||'5,7,9,12').split(',').map(Number), planningSeed=Number(process.argv[4]||1); if(cadence.some(v=>!Number.isInteger(v)||v<1||v>32)) throw Error('Invalid cadence');
const observedPath=process.argv[5]||'evidence/browser/level06-course1-grate-retry-state.json',observed=json(observedPath);
const data=json(base+'scenes/level.06.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(base+`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(base+`text/charact/${e.id}/enemy.def`));
}
const results=[];
for(const variant of [route]){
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
  const events=new SceneEvents(scene,{deferStart:true});if(planningSeed!==null)events.random.state=planningSeed>>>0;const initialPlanningRandom=events.random.state;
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
  const samples=[],milestones=[],changes=[];let lastHealth=p.health,minY=p.position.y,exitRequest=null;
  function sample(tag){return {tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,frame:p.targetFrame,health:p.health,coins:p.coins,lives:p.lives,phase:p.capturePhase(),slide:sliding.snapshot(),grateFrame:events.moving.get('krata').motion.frame,rollingFrame:scene.proxyActors.get('kula_1').frame,wypustFrame:events.moving.get('wypust').motion.frame,requests:[...events.requests]};}
  function step(held=new Set()){
    const tick=p.tick;
    // Full source event programs and particle group order, with all groups
    // visible. This is intentionally not a native-camera/RNG parity claim.
    events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);if(events.requests.length){exitRequest={tick,position:{...p.position},health:p.health,requests:structuredClone(events.requests)};return;}scene.updateCollisionWorld();
    combat.beginTick();pickups.beginTick({tick,held,sceneId:'level.06'});
    p.update({held},{move:(from,to,player,context)=>{
      const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
      contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    if(p.grounded)objects.markHeroStand(p.groundObject);
    combat.finishTick();pickups.finishTick();camera.update({held},p);enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:2048});events.particleScheduler.updateRender(tick,p,enemies.actors);
    minY=Math.min(minY,p.position.y);
    if(p.health!==lastHealth){changes.push({...sample('change'),playerEvents:p.events,enemies:enemies.events.map(e=>({type:e.type,actor:e.actor?.name,power:e.power,applied:e.applied}))});lastHealth=p.health;}
    if(!(tick&7))samples.push({...sample('sample'),held:[...held]});
  }
  enemies.initialize(p);events.start();
  // Reconstruction in a new CPU process only. No browser or save is modified.
  // The observation did not include script queues, AI or RNG state: these are
  // explicitly approximate initial conditions, not checkpoint replay.
  objects.restore(observed.objects);
  for(const q of observed.proxies){const a=scene.proxyActors.get(q.name);if(!a)continue;
    if(a.data.motions.length)a.animation.set(q.motion);Object.assign(a,{frame:q.frame,playing:q.playing,reverse:q.reverse,complete:false});a.mesh.visible=q.visible;
  }
  for(const q of observed.moving){const a=events.moving.get(q.name);if(a){Object.assign(a.motion,q.motion);a.visible=q.visible;}}
  for(const q of observed.zones)if(events.zones.has(q.name))Object.assign(events.zones.get(q.name),q);
  events.events.variables=new Map(observed.variables);events.events.tick=observed.tick-1;events.events.queue=[];
  Object.assign(p,observed.playerPhysics);p.position={...observed.playerPhysics.position};p.previousPosition={...p.position};p.sampledFlags=new Set(observed.playerPhysics.sampledFlags);
  for(const k of ['health','coins','gloves','lives','checkpoints'])p[k]=observed.state[k];p.yawUnits=observed.state.yawUnits;p.restorePhase(observed.playerPhase);sliding.restore(observed.sliding);
  for(const q of observed.pickups)if(pickups.items[q.index])Object.assign(pickups.items[q.index],q);
  events.render(p.tick-1);scene.updateCollisionWorld();lastHealth=p.health;minY=p.position.y;
  milestones.push(sample('observed-pose-cpu-reconstruction'));
  const legs=json('tools/routes/level06-corridor-candidate.json').sections['grate-to-camera-reset'].filter(q=>q.kind==='walk');
  let index=0,nextObservation=p.tick,observation=0,h=new Set(),ok=false; const startTick=p.tick;
  for(let t=0;t<5000&&!exitRequest&&p.health>0&&p.position.y>1400;t++){
    if(p.tick>=nextObservation){
      while(index<legs.length&&Math.hypot(legs[index].target[0]-p.position.x,legs[index].target[1]-p.position.z)<legs[index].radius){milestones.push({...sample('reached'),target:legs[index].target,index});index++;}
      if(index>=legs.length){ok=true;break;}
      const leg=legs[index],dx=leg.target[0]-p.position.x,dz=leg.target[1]-p.position.z;
      const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;h=new Set();
      if(Math.abs(delta)<4096)h.add('forward');if(delta<-650)h.add('turnLeft');if(delta>650)h.add('turnRight');if(leg.jump)h.add('jump');if(leg.attack)h.add('punch');
      nextObservation=p.tick+cadence[observation++%cadence.length];
    }
    step(h);
  }
  results.push({cadence,planningSeed,initialPlanningRandom,startTick,observations:observation,ok,index,minY,end:sample('end'),milestones,changes,samples,unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending]});
}
const files=[base+'scenes/level.06.json','src/game/player.js','src/game/enemies.js','src/game/sliding.js','src/scene-events.js','tools/plan_level06_continuous.mjs',observedPath];
const report={scope:'CPU-only reconstruction from observed grate pose/object state; original programs, dynamic geometry, enemy AI/combat and pickups run. Continuous coordinate steering retains keys across waypoints and samples at stated logical-tick cadence. Historical enemy/particle/RNG/script queue/camera state and asynchronous browser key dispatch are not fully captured. No browser or save writes, no earned success or native playthrough claim.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
const out=`evidence/browser/level06-continuous-${cadence.join('-')}-seed${planningSeed}-tick${observed.tick}.json`;
fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({out,...results[0],milestones:results[0].milestones.map(q=>({tick:q.tick,index:q.index,position:q.position})),samples:undefined},null,2));
