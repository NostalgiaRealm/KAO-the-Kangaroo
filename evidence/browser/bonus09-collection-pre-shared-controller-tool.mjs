/** One ordinary-input Bonus09 candidate, from unchanged authored spawn.
 * Run only via the frozen BJ planner. No browser, profile, save or earned writes. */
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
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import assert from 'node:assert/strict';
import {NativeObjectExplosionParticles,nativeExplosionParticleDescriptors} from '../src/game/object-explosion-particles.js';
import {objectExplosionFaces} from '../src/explosion-particle-visuals.js';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {parseContinuousRoute,createObservedRouteController} from './observed_route_controller.mjs';
import {captureLevel09Player,restoreLevel09Player} from './plan_level09_state.mjs';

// An optional, explicit external input substep for an observed ledge hang.
// It changes only keys/controller progress, never the detached observation or
// game state. Unmarked waypoints still use the shared controller unchanged.
function createBonus09Controller(config,route,before){
 let offset=0,inner=createObservedRouteController(config,before),climb=null;
 const map=d=>({...d,index:d.index+offset,milestones:d.milestones.map(m=>({...m,waypoint:m.waypoint+offset}))});
 return {update(observation){
  let d=map(inner.update(observation));if(d.done)return d;
  if(climb&&climb.index!==d.index)climb=null;
  if(!climb&&route.sections.collection[d.index]?.climbOnHang&&observation.animation==='hang')
   climb={index:d.index,startTick:observation.tick-d.elapsed};
  if(!climb)return d;
  if(observation.grounded&&observation.groundKind==='static'&&!['catch','hang','edgeup'].includes(observation.animation)){
   const milestone={waypoint:climb.index,kind:'ledge-climb',tick:observation.tick,state:{...observation.state},grounded:true,
    groundKind:observation.groundKind,elapsed:observation.tick-climb.startTick,acceptance:'observed static support after forward climb'};
   offset=climb.index+1;climb=null;inner=createObservedRouteController({...config,steps:config.steps.slice(offset)},observation);
   const next=map(inner.update(observation));return {...next,milestones:[...d.milestones,milestone,...next.milestones]};
  }
  return {...d,routeKeys:[...d.keys],keys:observation.animation==='hang'?['ArrowUp']:[],
   climbStage:observation.animation==='hang'?'ordinary-forward':'wait-for-static-support',animation:observation.animation};
 }};
}

const bundle='index-BJtlFwMf.js',tag='BJtlFwMf',base=path.resolve(process.argv[2]??'');
const routeFile=process.argv[3]??'tools/routes/bonus09-collection-candidate1.json',suffix=process.argv[4]??'candidate1';
const prefixWaypoint=process.argv[5]===undefined?null:Number(process.argv[5]);
// Optional saved, read-only entry observations. This never connects to a live
// scene. A route must explicitly opt into a supported static continuation;
// otherwise the strict unchanged/uncollected authored-entry gate remains.
const contextPaths=process.argv.slice(6);
assert.ok(contextPaths.length===0||contextPaths.length===3,'Supply context, state and planning JSON together');
const actualContext=contextPaths.length?JSON.parse(fs.readFileSync(contextPaths[0])):null;
const actualState=contextPaths.length?JSON.parse(fs.readFileSync(contextPaths[1])):null;
const actualPlanning=contextPaths.length?JSON.parse(fs.readFileSync(contextPaths[2])):null;
assert.match(suffix,/^[a-z0-9-]+$/);
assert.equal(process.env.KAO_PLANNING_SOURCE_BUNDLE,bundle);assert.ok(process.env.KAO_PLANNING_MANIFEST);
assert.ok(base.endsWith(`/validated-${tag}-site/assets`));
const output=`evidence/browser/bonus09-collection-${suffix}-${tag}.json`;
assert.ok(!fs.existsSync(output),`Refusing to overwrite ${output}`);
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex'),cache=new Map();
const index=JSON.parse(fs.readFileSync(`evidence/browser/${tag}-validation-index.json`));
const archived=new Map(index.runtime.files.map(row=>[row.archive.split('/assets/')[1],row]));
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name),hash=sha(bytes);assert.equal(hash,archived.get(relative)?.sha256,`Changed archived asset ${relative}`);sources[name]=hash;return bytes.toString();}
function json(relative){if(!cache.has(relative))cache.set(relative,JSON.parse(read(relative)));return cache.get(relative);}
const route=JSON.parse(fs.readFileSync(routeFile)),config=parseContinuousRoute(route,'collection');
assert.equal(config.scene,'bonus.09');
assert.ok(prefixWaypoint===null||(Number.isInteger(prefixWaypoint)&&prefixWaypoint>=0&&prefixWaypoint<route.sections.collection.length));
const topologyPath='evidence/browser/bonus09-support-topology.json',topology=JSON.parse(fs.readFileSync(topologyPath));
const data=json('scenes/bonus.09.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
assert.equal(sha(fs.readFileSync(path.join(base,'scenes/bonus.09.json'))),topology.sources['public/assets/scenes/bonus.09.json']);
assert.equal(data.bonuses.length,60);assert.ok(data.bonuses.every(b=>b.type===0&&(b.difficulty&2)));assert.equal(data.motionObjects.length,9);assert.equal(data.enemies.filter(a=>a.enabledWin).length,0);
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
}
// This initial section has no rideable object. Do not silently omit boarding
// if a different scene or asset revision is supplied later.
if(data.proxies.some(p=>p.flags&0x2000))throw Error('Rideable objects require a full vehicle adapter');
const objects=new NativeObjectStates(data,{difficulty:2}),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,
  collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{enabled:false,active:true,height:0}};
scene.scene.background=new Color(0);
// Original metadata/resolver handles authored trap sounds without a device.
scene.sounds=new NativeSoundEvents(json('manifest.json').audio,{difficulty:2});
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
objects.getMeshes=state=>state.kind==='proxy'?[scene.proxyActors.get(state.name.toLowerCase())?.mesh].filter(Boolean):[];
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
objects.apply();
scene.proxyColliders=new Map(colliders.map(entry=>[entry.actor.sourceOffset,entry]));
const explosionState=new NativeObjectExplosionParticles({next:()=>scene.events.random.next()});
scene.explosionParticles={state:explosionState,capture:()=>explosionState.capture(),restore:s=>explosionState.restore(s),
 spawnForObject(state){const bounds=scene.objectBounds(state);if(bounds)explosionState.spawn(nativeExplosionParticleDescriptors(state,bounds,objectExplosionFaces(scene,state)));}};
objects.onActivate=state=>{const actor=scene.proxyActors.get(state.name.toLowerCase()),moving=scene.events?.moving.get(state.name.toLowerCase());
 if(actor)actor.playing=false;if(moving)moving.motion.playing=false;scene.explosionParticles.spawnForObject(state);};
scene.sounds.setScene(data,{getPosition:name=>{const state=objects.get(name);const bounds=state&&scene.objectBounds(state);return bounds&&bounds.min.map((v,i)=>(v+bounds.max[i])/2);}});
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;
p.bonePresentation=scene.playerBonePresentation=new NativePlayerBonePresentation(p,model,{random:events.random});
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
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,popups:events.pickupPopups,spawnEffect:effect=>events.spawnEffect(effect),campaign:{coins:0,lives:3,gloves:0}});
scene.pickups=pickups;
enemies.initialize(p);events.start();scene.updateCollisionWorld();

let restoration=null;
if(actualContext){
 assert.equal(actualContext.bundle,bundle);assert.equal(actualContext.scene,data.id);
 assert.equal(actualContext.before.mode,'paused');assert.equal(actualContext.after.mode,'paused');
 assert.equal(actualContext.tick,actualState.tick);assert.equal(actualContext.tick,actualPlanning.tick);
 assert.deepEqual(actualContext.before.state,actualContext.after.state);
 const continuationKind=route.detachedContext?.kind;
 const continuation=['static-prefix','trap-crossing'].includes(continuationKind);
 if(continuation){
  assert.equal(route.detachedContext.context,contextPaths[0]);
  assert.equal(objects.get(actualContext.player.fields.groundObject)?.kind,'static');
  assert.equal(actualContext.player.fields.fallTicks,0);assert.equal(actualContext.player.fields.deathTicks,0);
  assert.ok(actualContext.player.fields.health>0);
  if(continuationKind==='static-prefix')assert.ok(route.sections.collection.every(s=>!s.jump&&!s.climbOnHang),'Static-prefix adapter must not hide a trap/jump control extension');
  else {assert.ok(Array.isArray(route.detachedContext.allowedMoving)&&route.detachedContext.allowedMoving.length>0);
   assert.ok(route.sections.collection.every(s=>!s.climbOnHang),'This captured-context crossing does not include the optional hang controller');}
 }else{
  assert.deepEqual(Object.values(actualContext.player.fields.position),data.spawn.position);
  assert.equal(actualContext.player.fields.yawUnits,data.spawn.rotationRaw[1]);
  assert.ok(actualState.pickups.every(i=>!i.collected),'Authored-entry context must be uncollected');
 }
 assert.equal(actualContext.player.fields.animation,'stop');assert.equal(actualContext.player.fields.grounded,true);
 assert.equal(actualContext.runtimeCombat?.gloveInFlight,false);
 assert.equal(actualContext.runtimePickups?.pendingCheckpoint,false);
 assert.equal(actualContext.runtimePickups?.freezeTicks,0);
 assert.equal(actualState.sliding.mode,0);assert.equal(actualState.pickups.length,data.bonuses.length);
 assert.equal(new Set(actualState.pickups.map(i=>i.index)).size,data.bonuses.length);
 for(const item of actualState.pickups){assert.deepEqual(item.position,data.bonuses[item.index].position);assert.equal(item.type,data.bonuses[item.index].type);}
 for(const item of actualContext.events.particleScheduler.slots)if(item)
  assert.ok(events.particleScheduler.managers.has(item.name),`Missing captured pool owner ${item.name}`);
 scene.playerLeave=p.leave;
 events.restore(actualContext.events,actualContext.tick-1);
 restoreLevel09Player(p,actualContext.player);
 sliding.restore(actualState.sliding);camera.restore(actualPlanning.camera);
 for(const item of actualState.pickups)Object.assign(pickups.items[item.index],structuredClone(item));
 pickups.freezeTicks=actualContext.runtimePickups.freezeTicks;
 scene.updateCollisionWorld();
 const restored=captureLevel09Player(p);assert.deepEqual(restored,actualContext.player);
 assert.deepEqual(camera.snapshot(),actualPlanning.camera);
 assert.equal(events.random.state,actualContext.events.random);
 restoration={scope:'Saved actual values restored only into newly constructed detached CPU instances; no live scene/profile access.',kind:continuation?continuationKind:'authored-entry',tick:p.tick,
  playerFields:Object.keys(restored.fields),playerExact:true,cameraExact:true,randomState:events.random.state,
  omitted:['physical sound/runtime/action-audio/fall-voice handles','renderer-derived billboard/environment/reflection state','campaign/archive/return lifecycle','external process histories'],
  contextPaths};
}
const initialHealth=p.health;


const trapRows=()=>[...events.moving].map(([name,r])=>({name,id:r.id,frame:r.motion.frame,playing:r.motion.playing,
 armed:!!events.events.variables.get(`b_${name}`),activatedTick:objects.get(r.id).activatedTick,
 flags:objects.get(r.id).flags,runtimeFlags:objects.get(r.id).runtimeFlags}));
const cameraState=()=>camera.snapshot();
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,sourceAnimation:p.sourceAnimation,
 sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,phase:p.capturePhase(),grounded:p.grounded,groundObject:p.groundObject,
 health:p.health,coins:p.coins,lives:p.lives,fallTicks:p.fallTicks,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},
 inputState:{...p.inputState},surfaceMaterial:p.surfaceMaterial,iceInertia:[...p.iceInertia],floorQueryFound:p.floorQueryFound,
 cameraKillLatched:p.cameraKillLatched,cameraKill2Latched:p.cameraKill2Latched,rootScale:p.rootScale,
 collected:pickups.items.filter(i=>i.collected).map(i=>i.index),camera:cameraState()});
const floorAt=(x,z)=>{const h=world.floorAt({x,y:100,z},{above:0,objectMask:9});if(!h)return null;
 const o=objects.get(h.object);return {owner:h.object,name:o.name,kind:o.kind,y:h.y,normalY:h.normalY,material:(h.surfaceFlags&60)>>2};};
const initialGeometry=[];let previous=[p.position.x,p.position.z];
for(const [i,s]of route.sections.collection.entries())if(s.target){const distance=Math.hypot(s.target[0]-previous[0],s.target[1]-previous[1]),n=Math.ceil(distance/25),rows=[];
 for(let j=0;j<=n;j++){const x=previous[0]+(s.target[0]-previous[0])*j/n,z=previous[1]+(s.target[1]-previous[1])*j/n;rows.push({position:[x,z],floor:floorAt(x,z)});}
 initialGeometry.push({index:i,from:previous,target:s.target,distance,rows,unsupported:rows.filter(r=>!r.floor||r.floor.y< -2||r.floor.normalY<.8).length});previous=s.target;}
const geometrySupported=initialGeometry.every(g=>!g.unsupported);
if(restoration?.kind==='static-prefix')assert.ok(initialGeometry.every(g=>g.rows.every(r=>r.floor?.kind==='static')),'Static-prefix chord touches nonstatic support');
if(restoration?.kind==='trap-crossing')assert.ok(initialGeometry.every(g=>g.rows.every(r=>r.floor?.kind==='static'||route.detachedContext.allowedMoving.includes(r.floor?.owner))),'Crossing chord touches an undeclared moving owner');
const soundEvents=[],samples=[],milestones=[],controls=[],keyChanges=[],collection=[],trapChanges=[],groundChanges=[];
let stopReason=null,minimumHealth=p.health,maximumFall=0,lastHeld=new Set(),lastTrap=JSON.stringify(trapRows()),lastGround=p.groundObject;
function step(held){
 const tick=p.tick;
 events.particleScheduler.updateSimulation(tick,p,enemies);
 events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
 events.update(tick,p);scene.updateCollisionWorld();scene.sounds.update(tick);
 combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
 p.update({held,pressed:new Set([...held].filter(v=>!lastHeld.has(v))),released:new Set([...lastHeld].filter(v=>!held.has(v)))},{move:(from,to,player,context)=>{
  const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
   effects.applySurface({...surface,position});surface.floorVehicleCandidate=null;context.beforeFloorTail?.(position,surface);
  },afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);contacts.beforeMove(position);}});
  fallRecovery.update({position:result.floorProbePosition,floorFound:result.floorQueryFound,noGravity:context.noGravity});
  const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});
  result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
 },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
 if(p.grounded)objects.markHeroStand(p.groundObject);
 effects.applyRecentObjects([...objects.records.values()].filter(o=>o.activatedTick>=0&&o.damage).map(o=>({...o,bounds:scene.objectBounds(o)})).filter(o=>o.bounds),{tick});
 combat.finishTick();pickups.finishTick();camera.update({held},p);
 enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:Number(data.config['fog.enable']||0)!==0,farClip:Number(data.config['fog.max']??2048)});
 events.electricity.consume(enemies.events.splice(0),p);events.particleScheduler.updateRender(tick,p,enemies);
 lastHeld=new Set(held);soundEvents.push(...scene.sounds.drain());
 for(const e of pickups.events)if(e.type==='pickup')collection.push({...e,position:{...p.position},groundObject:p.groundObject,grounded:p.grounded,traps:trapRows()});
 const traps=trapRows(),signature=JSON.stringify(traps.map(t=>({...t,frame:undefined})));
 if(signature!==lastTrap){trapChanges.push({tick,position:{...p.position},traps,queue:structuredClone(events.events.queue)});lastTrap=signature;}
 if(p.groundObject!==lastGround){groundChanges.push({tick,owner:p.groundObject,name:objects.get(p.groundObject)?.name,position:{...p.position},grounded:p.grounded});lastGround=p.groundObject;}
 minimumHealth=Math.min(minimumHealth,p.health);maximumFall=Math.max(maximumFall,p.fallTicks);
 if(!(tick&7))samples.push(sample('tick'));
 if(p.health<initialHealth)stopReason='damage';else if(p.fallTicks>0)stopReason='fall counter';
 else if(contacts.pending.size)stopReason='unsupported contact context';
 else if(p.pushables?.active)stopReason='unexpected active push';
 else if(events.events.unsupported.size)stopReason='unsupported script';
 else if(events.requests.length)stopReason=pickups.items.every(i=>i.collected)?'all coins then finish request':'premature scene request';
 else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite pose';
}
const authoredEntry=sample(actualContext?'restored-actual-entry':'authored-entry'),startAt=performance.now();
// Match a fresh source entry's initial dispatch; subsequent neutral updates
// merely wait for the ordinary entry graph, without changing its local phase.
if(geometrySupported&&!actualContext){
 step(new Set());for(let i=0;i<400&&!stopReason&&(p.animation!=='stop'||!p.grounded);i++)step(new Set());
 if(p.animation!=='stop'||!p.grounded)stopReason||='entry did not settle';
}else if(!geometrySupported)stopReason='initial connector floor precondition failed';
const settledEntry=sample('settled-entry');
const detached=()=>({tick:p.tick,mode:'playing',scene:data.id,grounded:p.grounded,groundKind:objects.get(p.groundObject)?.kind,animation:p.animation,
 state:{x:p.position.x,y:p.position.y,z:p.position.z,yawUnits:p.yawUnits,health:p.health,fallTicks:p.fallTicks}});
const controller=createBonus09Controller(config,route,detached());
const keyMap={ArrowUp:'forward',ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight',Space:'jump',ControlLeft:'punch'};
let held=new Set(),terminal=null;
for(let elapsed=0;elapsed<16000&&!stopReason;elapsed++){
 if(elapsed%5===0){const d=controller.update(detached());controls.push({...d,tick:p.tick,position:{...p.position},yaw:p.yawUnits,grounded:p.grounded,groundObject:p.groundObject});
  milestones.push(...d.milestones.map(m=>({...m,collected:pickups.items.filter(i=>i.collected).map(i=>i.index)})));
  for(const m of d.milestones){const ids=route.sections.collection[m.waypoint].coinIndices??[];if(ids.some(i=>!pickups.items[i].collected)){stopReason=`missed required coin at waypoint${m.waypoint}`;break;}
   if(m.waypoint===prefixWaypoint){stopReason='audited prefix endpoint';break;}}
  if(stopReason)break;if(d.done){terminal=d;break;}
  const next=new Set(d.keys.map(k=>keyMap[k]));if([...next].join()!==[...held].join())keyChanges.push({tick:p.tick,held:[...next]});held=next;
 }
 step(held);
}
if(!stopReason&&!terminal)stopReason='bounded16000tick limit';
for(const file of ['tools/plan_bonus09_collection.mjs','tools/observed_route_controller.mjs','tools/plan_level09_state.mjs',routeFile,topologyPath,'evidence/browser/bonus09-source-survey.json',...contextPaths])sources[file]=sha(fs.readFileSync(file));
const manifest=process.env.KAO_PLANNING_MANIFEST;
const report={scope:'One detached hypothetical ordinary-input Bonus09 collection candidate. Exact archived BJ source and assets, unchanged authored spawn/prog_ini. Full relevant player/local phase/control cache/surface/fall/camera/collision/contacts/pickups/script queue/moving/proxy/object activation and shared explosion managers are included. No browser, Wine, save, profile, earned-state writes or actual Bonus09 visit. All particle groups are treated visible. Synthetic inventory and RNG; physical sound pool/action audio/fall voice, audible/visual output, process-global histories, native world archive/reset, mask/leave and actual bonus return are excluded. Stop at first damage/fall/missing pickup/unimplemented context or finish request. No route sweep or parameter fitting.',
 bundle,sourceManifest:manifest,sourceManifestSha256:sha(fs.readFileSync(manifest)),sources,routeFile,coordinates:'Prepared XYZ with reflected native Z; native yaw unchanged',difficulty:'Normal',planningSeed:actualContext?null:1,syntheticInventory:actualContext?null:{coins:0,lives:3,gloves:0,checkpoints:0},restoration,
 model:{enemies:enemies.actors.length,rideables:0,proxyCount:colliders.length,trapCount:events.moving.size,explosionManager:true,bonePresentation:true,playerActionAudio:false,fallVoice:false,soundOwner:'NativeSoundEvents metadata only, no physical runtime/backend',particleVisibility:'all visible; no camera culling'},
 controls:{observationTicks:5,maximumTicks:16000,turnDeadband:650,forwardCone:4096,continuousKeysAcrossTargets:true,prefixWaypoint},authoredEntry,settledEntry,
 geometrySupported,initialGeometry,result:{ok:stopReason==='all coins then finish request',boundedPrefixComplete:stopReason==='audited prefix endpoint',stopReason:stopReason??terminal?.reason,terminal,minimumHealth,maximumFall,elapsedWallMilliseconds:performance.now()-startAt,collected:pickups.items.filter(i=>i.collected).map(i=>i.index),missing:pickups.items.filter(i=>!i.collected).map(i=>i.index),end:sample('end')},
 milestones,soundEvents,collection,trapChanges,groundChanges,keyChanges,controls,samples,finalTraps:trapRows(),requests:events.requests,unsupported:[...events.events.unsupported],pendingContacts:[...contacts.pending],finalEvents:events.capture({mode:'replay'})};
if(actualContext)report.scope='One detached prediction from saved genuine Bonus09 observations, using exact archived BJ source/assets. Player values, persistent controls/local phase, scene scripts/moving/proxies/object states/shared RNG/particle components, pickups, sliding and camera are restored into new CPU objects. No browser/Wine/save/profile/earned-state writes; predicted keys are not actual executed controls. Physical sound/runtime/action-audio/fall-voice, rendered output, campaign/archive/return lifecycle and external process histories remain excluded; all particles are treated visible. Stops on any decrease from the captured health, fall, missed pickup, unimplemented context or scene request. No route sweep or parameter fitting.';
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,geometrySupported,unsupportedChords:initialGeometry.filter(g=>g.unsupported).map(g=>({index:g.index,count:g.unsupported})),result:report.result},null,2));
