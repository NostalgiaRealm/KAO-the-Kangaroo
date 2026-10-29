/** One bounded CPU-only candidate from the unmodified authored Level09 spawn.
 * Execute with run_frozen_planner.py; no browser, Wine or save access. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {Scene,Object3D,Color,Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial,Box3,Vector3} from 'three';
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
import {NativeFallRecovery} from '../src/game/fall-recovery.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat,findWorldMeleeTargets} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {LEVEL09_SOURCE_BUNDLE,LEVEL09_HAS_CAMERA_POLICY,LEVEL09_HAS_ACTION_AUDIO,captureLevel09Player} from './plan_level09_state.mjs';

const mode=process.argv[3]||'survey',base=path.resolve(process.argv[2]||'public/assets');
if(!['survey','candidate'].includes(mode))throw Error('Mode must be survey or candidate');
if(process.env.KAO_PLANNING_SOURCE_BUNDLE!==LEVEL09_SOURCE_BUNDLE||!process.env.KAO_PLANNING_MANIFEST)
  throw Error(`Run through run_frozen_planner.py --bundle ${LEVEL09_SOURCE_BUNDLE}`);
const tag=LEVEL09_SOURCE_BUNDLE.slice(6,-3);
if(!base.endsWith(`/validated-${tag}-site/assets`))throw Error(`Use the immutable ${tag} site assets`);
const output=`evidence/browser/level09-opening-${mode}-${tag}.json`;
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex');
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name);sources[name]=sha(bytes);return bytes.toString();}
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/level.09.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
}
// This initial section has no rideable object. Do not silently omit boarding
// if a different scene or asset revision is supplied later.
if(data.proxies.some(p=>p.flags&0x2000))throw Error('Rideable objects require a full vehicle adapter');
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,
  collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{enabled:false,active:true,height:0}};
scene.scene.background=new Color(0);
scene.objectBounds=state=>{
  if(state.kind==='proxy'){
    const mesh=scene.proxyActors.get(state.name.toLowerCase())?.mesh;if(!mesh)return null;
    const box=new Box3().setFromObject(mesh,true);return {min:box.min.toArray(),max:box.max.toArray()};
  }
  if(!state.local)return state.bounds;
  const record=scene.events?.transforms.get(state.id);if(!state.bounds||!record)return null;
  const box=new Box3(new Vector3(...state.bounds.min),new Vector3(...state.bounds.max)).applyMatrix4(record.matrix);
  return {min:box.min.toArray(),max:box.max.toArray()};
};
objects.getBounds=state=>scene.objectBounds(state);
objects.enableEnemiesInZone=(zone,enabled)=>enemies.enableInZone(zone,enabled);
const colliders=[];
for(const placement of data.proxies){
  const d=json(`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();
  geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
  const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);
  applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
  const animation=new ModelAnimation(d,mesh);animation.apply();
  const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};
  scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);
  colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
}
scene.updateCollisionWorld=()=>{
  world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);
  for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));
};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;
const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,
  intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});
scene.followCamera=camera;
const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
const fallRecovery=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].flatMap(state=>{
  const bounds=scene.objectBounds(state);return bounds?[{id:state.id,...bounds}]:[];
})});
const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;
Object.assign(enemies,nativeEnemyGeometry(world,p));
enemies.spawnParticle=record=>events.spawnNativeParticle(record);
const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onWorldAttack:()=>{
  for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
    if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
  }
}});
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:0,lives:3,gloves:0}});
enemies.initialize(p);events.start();scene.updateCollisionWorld();

// First authored coin; stop before extending into the enemy's patrol area.
const coin=data.bonuses.find(b=>b.type===0&&Math.abs(b.position[0]+2519.280029296875)<.01);
if(!coin)throw Error('Authored first coin changed');
const target=[coin.position[0],coin.position[2]],origin=[p.position.x,p.position.z];
const dx=target[0]-origin[0],dz=target[1]-origin[1],length=Math.hypot(dx,dz),normal=[-dz/length,dx/length];
const floorSamples=[];
for(let i=0;i<=16;i++)for(const lateral of [-30,0,30]){
  const x=origin[0]+dx*i/16+normal[0]*lateral,z=origin[1]+dz*i/16+normal[1]*lateral;
  const hit=world.floorAt({x,y:p.position.y+50,z},{above:0,objectMask:9});
  floorSamples.push({i,lateral,position:[x,z],floor:hit?{y:hit.y,normalY:hit.normalY,material:(hit.surfaceFlags&60)>>2,owner:hit.object,category:hit.category}:null});
}
const geometrySupported=floorSamples.every(s=>s.floor&&s.floor.normalY>.9&&s.floor.material===0&&Math.abs(s.floor.y-p.position.y)<20);
const milestones=[],samples=[],keyChanges=[];let minimumHealth=p.health,maximumFall=0,minimumEnemyDistance=Infinity,stopReason=null;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,sourceAnimation:p.sourceAnimation,
  sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,phase:p.capturePhase(),grounded:p.grounded,groundObject:p.groundObject,
  health:p.health,coins:p.coins,fallTicks:p.fallTicks,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},
  inputState:{...p.inputState},surfaceMaterial:p.surfaceMaterial,iceInertia:[...p.iceInertia],rootScale:p.rootScale,
  ...(LEVEL09_HAS_CAMERA_POLICY?{floorQueryFound:p.floorQueryFound,cameraKillLatched:p.cameraKillLatched,cameraKill2Latched:p.cameraKill2Latched}:{}),
  nearestEnemy:enemies.actors.filter(a=>a.flags&1).map(a=>({name:a.name,state:a.state,position:{...a.position},distance:Math.hypot(a.position.x-p.position.x,a.position.z-p.position.z)})).sort((a,b)=>a.distance-b.distance)[0]});
function step(held){
  const tick=p.tick;
  events.particleScheduler.updateSimulation(tick,p,enemies.actors);
  events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
  events.update(tick,p);scene.updateCollisionWorld();
  combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
  p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
    // Preserve the older adapter contract for historical source versions.
    // BJ moved the probe after floor/water/sliding and commits in player tail.
    if(!LEVEL09_HAS_ACTION_AUDIO)contacts.beforeMove(to);
    const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
      effects.applySurface({...surface,position});surface.floorVehicleCandidate=null;context.beforeFloorTail?.(position,surface);
    },...(LEVEL09_HAS_ACTION_AUDIO?{afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);contacts.beforeMove(position);}}:{})});
    fallRecovery.update({position:result.floorProbePosition,floorFound:Object.hasOwn(result,'floorQueryFound')?result.floorQueryFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
    const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});
    result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
  },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
  if(p.grounded)objects.markHeroStand(p.groundObject);
  effects.applyRecentObjects([...objects.records.values()].filter(o=>o.activatedTick>=0&&o.damage).map(o=>({...o,bounds:scene.objectBounds(o)})).filter(o=>o.bounds),{tick});
  combat.finishTick();pickups.finishTick();camera.update({held},p);
  enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:Number(data.config['fog.max'])});
  events.electricity.consume(enemies.events,p);events.particleScheduler.updateRender(tick,p,enemies.actors);
  minimumHealth=Math.min(minimumHealth,p.health);maximumFall=Math.max(maximumFall,p.fallTicks);
  const current=sample('tick');minimumEnemyDistance=Math.min(minimumEnemyDistance,current.nearestEnemy?.distance??Infinity);
  if(!(tick&7))samples.push(current);
  if(p.health<100)stopReason='damage';else if(p.fallTicks>0)stopReason='fall counter';
  else if(contacts.pending.size)stopReason='unsupported contact context';
  else if(events.requests.length)stopReason='scene transition request';
  else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite pose';
  return !stopReason;
}
const authoredEntry=sample('authored-entry-before-first-dispatch');let reached=false;
if(mode==='candidate'){
  if(!geometrySupported)throw Error('Geometric support precondition failed; no candidate executed');
  for(let i=0;i<400&&!stopReason&&(i===0||p.animation!=='stop'||!p.grounded);i++)step(new Set());
  milestones.push(sample('settled-entry'));
  if(p.animation!=='stop'||!p.grounded)stopReason||='entry did not settle';
  let held=new Set();
  for(let elapsed=0;elapsed<600&&!stopReason;elapsed++){
    if(elapsed%5===0){
      const x=target[0]-p.position.x,z=target[1]-p.position.z,distance=Math.hypot(x,z);
      if(distance<12&&p.grounded){reached=true;break;}
      const desired=Math.round(Math.atan2(-x,z)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;
      const next=new Set();if(Math.abs(delta)<4096)next.add('forward');if(delta<-650)next.add('turnLeft');if(delta>650)next.add('turnRight');
      if([...next].join()!==[...held].join())keyChanges.push({tick:p.tick,held:[...next]});held=next;
    }
    step(held);
  }
  if(!reached&&!stopReason)stopReason='approach timeout';
  milestones.push(sample('approach-end'));
  keyChanges.push({tick:p.tick,held:[]});
  for(let i=0;i<32&&!stopReason;i++)step(new Set());
  milestones.push(sample('released-and-settled'));
}
for(const file of ['tools/plan_level09_opening.mjs','tools/plan_level09_state.mjs'])sources[file]=sha(fs.readFileSync(file));
const manifest=process.env.KAO_PLANNING_MANIFEST;
const report={scope:'One fixed-seed hypothetical CPU Level09 opening from unmodified authored entry. No browser, Wine, saved-state mutation or earned traversal. Exact archived source identified by bundle; scene scripts, posed moving/proxy collision, local player phases, persistent controls, surface/ice, fall recovery, camera, enemy AI/geometry, combat and pickups. All particle groups treated visible; audio, real input delivery, process-global history, complete world archive/reset, viewport-dependent visibility, and full death/retry are outside this bounded model. Damage/fall/transition stop immediately. Future state helper restores player values only and requires complete world/context restoration by its caller.',
  bundle:LEVEL09_SOURCE_BUNDLE,sourceManifest:manifest,sourceManifestSha256:sha(fs.readFileSync(manifest)),sources,
  syntheticInventory:{coins:0,lives:3,gloves:0,checkpoints:0},planningSeed:1,difficulty:'Normal',coordinates:'prepared world X,Y,-nativeZ; native yaw retained',
  audio:{included:false,fallVoiceConstructed:false,fallVoiceStateRestored:false,playerActionAudioConstructed:false,playerActionAudioStateRestored:false,actionAudioAvailableInSource:LEVEL09_HAS_ACTION_AUDIO,scope:'No NativeSoundEvents, NativePlayerFallVoice, NativePlayerActionAudio or physical sound pool. Voice handles, attempted latch, audio RNG effects and audible output are not simulated or validated.'},
  push:{activeOwner:p.pushables?.active?.id??null,authoredOwners:data.collisions.filter(c=>c.kind==='pushable').map(c=>({name:c.name,sourceOffset:c.sourceOffset})),included:false,scope:'No active push in this opening. Static pushable geometry remains in the world; object translation, push admission and push audio are not simulated. A requested push acquisition aborts this candidate.'},
  mode,target,authoredEntry,geometrySupported,floorSamples,controls:{observationTicks:5,turnDeadband:650,forwardCone:4096,arrivalRadius:12,maximumApproachTicks:600,finalNeutralTicks:32},
  result:{executed:mode==='candidate',reached,ok:mode==='candidate'&&reached&&!stopReason&&p.health===100&&p.fallTicks===0,stopReason,minimumHealth,maximumFall,minimumEnemyDistance:Number.isFinite(minimumEnemyDistance)?minimumEnemyDistance:null,end:sample('end')},
  milestones,keyChanges,samples,finalPlayer:captureLevel09Player(p),unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],pendingContacts:[...contacts.pending],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,mode,geometrySupported,probes:floorSamples.length,result:report.result,unsupported:report.unsupported},null,2));
