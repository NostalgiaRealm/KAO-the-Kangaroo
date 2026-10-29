/** CPU-only ordinary scene adapter shared by route planning and bounded split checks.
 * Product components are imported from the wrapper's frozen source workspace.
 * Fresh construction requires an explicit synthetic-fixture marker. */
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
import {NativeObjectExplosionParticles,nativeExplosionParticleDescriptors} from '../src/game/object-explosion-particles.js';
import {objectExplosionFaces} from '../src/explosion-particle-visuals.js';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {replayIdentity,ordinaryAdmission,authoredSea,captureCampaignPlayer,restoreCampaignPlayer} from './campaign_contract.mjs';
import {NativePushables} from '../src/game/pushables.js';
import {captureCampaignPushContext,restoreCampaignPushContext,campaignPushTransforms} from './campaign_push_context.mjs';
import {NativePlayerWaterEffects} from '../src/game/player-water-effects.js';
import {NativePlayerEffectEmitters} from '../src/game/player-effect-emitters.js';

import {attachCampaignPushMechanics,validateCampaignPushOwner} from './campaign_push_mechanics.mjs';
import {validateCampaignProxyAudioContext} from './campaign_proxy_audio_context.mjs';

export function createCampaignEngine({data,model,definition,models,definitions,json,context,admission,experimentalPush=false,syntheticFixture=false}){
 if(!context?.events&&!syntheticFixture)throw Error('A detached component snapshot is required');
 if(typeof experimentalPush!=='boolean')throw Error('Experimental push option must be boolean');
 context??={props:{...data.config},sea:authoredSea(data.config)};
 const observed=context,planning=context;
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
if(enemies.actors.some(a=>String(a.config['particle class']).toLowerCase()==='class_swietlik'))throw Error('Character attachment context requires separate restoration');
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,
  collisionWorld:world,sky:{object:new Object3D()},props:{...context.props},sea:{...authoredSea(data.config),...context.sea}};
scene.scene.background=new Color(0);
scene.pushables=new NativePushables(data,{isCollidable:r=>objects.collisionEnabled(r.id),isBlocked:r=>world.pushableBlocked(r)});
scene.objectBounds=state=>{
  if(state.kind==='pushable')return scene.pushables.records.get(state.id)?.bounds??state.bounds;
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
// Use the shipped logical sound resolver for queued vPlaySound commands.
// Captured physical voices/history are deliberately outside this route model.
scene.sounds=new NativeSoundEvents(json('manifest.json').audio,{difficulty:2});
scene.sounds.setScene(data,{getPosition:(name,descriptor)=>{
  const push=scene.pushables.records.get(descriptor.id);if(push&&descriptor.center)return new Vector3(...descriptor.center).applyMatrix4(push.matrix).toArray();
  const moving=scene.events?.transforms.get(descriptor.id);
  if(moving&&descriptor.local)return new Vector3(...descriptor.center).applyMatrix4(moving.matrix).toArray();
  if(descriptor.center&&!descriptor.local)return descriptor.center;
  const state=objects.get(name),bounds=state&&scene.objectBounds(state);
  return bounds&&bounds.min.map((v,i)=>(v+bounds.max[i])/2);
}});
const colliders=[];
for(const placement of data.proxies){
  const d=json(`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();
  geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
  const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.name=placement.name;mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);
  applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
  const animation=new ModelAnimation(d,mesh);animation.apply();
  const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};
  scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);
  colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
}
scene.updateCollisionWorld=({advancePrevious=true}={})=>{
  world.setMotionTransforms(campaignPushTransforms(scene.events.transforms,scene.pushables,{advancePrevious}),2);scene.scene.updateMatrixWorld(true);
  for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));
};
// Restore external explosion groups with their original CPU manager; no mesh
// or texture allocation is needed. Missing pool owners are an adapter error.
scene.proxyColliders=new Map(colliders.map(entry=>[entry.actor.sourceOffset,entry]));
const explosionState=new NativeObjectExplosionParticles({next:()=>scene.events.random.next()});
scene.explosionParticles={state:explosionState,capture:()=>explosionState.capture(),restore:s=>explosionState.restore(s),
  spawnForObject(state){const bounds=scene.objectBounds(state);if(bounds)explosionState.spawn(nativeExplosionParticleDescriptors(state,bounds,objectExplosionFaces(scene,state)));}};
objects.onActivate=state=>{const bounds=scene.objectBounds(state),position=bounds?.min.map((v,i)=>(v+bounds.max[i])*.5);
  scene.sounds.play(state.nativeFlags&0x80000?'engine/xpld':'engine/wybuch',objects.tick||0,{position,near:512,far:700});
  const actor=scene.proxyActors.get(state.name.toLowerCase()),moving=scene.events?.moving.get(state.name.toLowerCase());
  if(actor)actor.playing=false;if(moving)moving.motion.playing=false;scene.explosionParticles.spawnForObject(state);};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
let camera;
const p=new NativePlayer(model,definition,{cameraFollow:admission.cameraFollow,isIdleBlocked:()=>!!camera?.lookTicks||!!p.idleVerticalBlocked,position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;scene.playerLeave=p.leave;
p.bonePresentation=scene.playerBonePresentation=new NativePlayerBonePresentation(p,model,{random:events.random});
camera=new NativeCamera(p,context.props,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,
  intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});
scene.followCamera=camera;
const sliding=new NativePlayerSliding(p);const ledge=new NativePlayerLedge(p,{world,objects});
const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
const water=new NativePlayerWaterEffects(p,{random:events.random,sea:scene.sea,floorAt:(position,options)=>world.floorAt(position,options),spawn:record=>events.particleManager(record.classId).spawnEmitter(record),sounds:scene.sounds});
const effectEmitters=new NativePlayerEffectEmitters(p,{difficulty:2,spawn:record=>events.particleManager(record.classId).spawnEmitter(record),remove:(id,classId,immediate)=>events.particleManager(classId).remove(id,immediate)});
const fallRecovery=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].flatMap(state=>{
  const bounds=scene.objectBounds(state);return bounds?[{id:state.id,...bounds}]:[];
})});
const contacts=experimentalPush?attachCampaignPushMechanics(scene,p,{hurt:(n,o)=>effects.hurt(n,o)}).contacts:new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;
Object.assign(enemies,nativeEnemyGeometry(world,p));
enemies.spawnParticle=record=>events.spawnNativeParticle(record);
const combat=new NativeCombat(p,enemies,{coordinateZ:-1,gloveParticles:events.gloveSmoke,projectileBlocked:(position,radius)=>world.sphereBlocked(position,radius),onWorldAttack:()=>{
  for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{getBounds:o=>scene.objectBounds(o),extraRadius:p.attackExplodeRange})){
    if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
  }
  const point=[p.position.x,p.position.y+64,p.position.z];
  for(const zone of events.zones.values())if(zone.enabled&&point.every((v,i)=>v>=zone.min[i]&&v<=zone.max[i]))zone.heroHit=true;
}});
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,cameraFollow:admission.cameraFollow,random:events.random,popups:events.pickupPopups,spawnEffect:effect=>events.spawnEffect(effect),campaign:{coins:0,lives:3,gloves:0}});
enemies.initialize(p);events.start();
scene.pickups=pickups;
Object.assign(scene,{playerSliding:sliding,playerLedge:ledge,playerWaterEffects:water,playerEffectEmitters:effectEmitters});
if(context.events){
for(const item of context.events.particleScheduler.slots)if(item&&!events.particleScheduler.managers.has(item.name))throw Error(`Missing captured pool owner ${item.name}`);
validateCampaignProxyAudioContext(events,context.events);
events.restore(context.events,context.tick-1);
restoreCampaignPushContext(scene,context.pushContext);
restoreCampaignPlayer(p,context.player);
p.bonePresentation.restore(context.bonePresentation);
water.restore(context.water);effectEmitters.restore(context.effectEmitters);
sliding.restore(observed.sliding);
enemies.restore(observed.enemies);
camera.restore(planning.camera);
const {sampledInput,...cameraRuntime}=context.cameraRuntime;Object.assign(camera,cameraRuntime);camera.sampledInput=new Set(sampledInput);ledge.restore(context.ledge);
for(const item of observed.pickups)if(pickups.items[item.index])Object.assign(pickups.items[item.index],item);
if(context.runtimePickups){
  if(!Number.isInteger(context.runtimePickups.freezeTicks)||context.runtimePickups.freezeTicks<0||context.runtimePickups.pendingCheckpoint)throw Error('Invalid or pending actual pickup runtime context');
  pickups.freezeTicks=context.runtimePickups.freezeTicks;
}else if(observed.pickups.some(item=>item.type===7&&item.collected))throw Error('Collected freeze pickup requires actual runtimePickups counter');
if(context.runtimeCombat?.gloveInFlight)throw Error('Active glove flight requires a complete detached combat replay context');
if(!context.runtimeCombat&&p.gloves>0)throw Error('Carried glove requires an actual glove-in-flight observation');
}
if(experimentalPush)validateCampaignPushOwner(scene,p);
scene.updateCollisionWorld({advancePrevious:false});
let previousHealth=p.health;
const soundInitializationEvents=scene.sounds.drain(),soundEvents=[];

const samples=[];let minimumHealth=p.health,maximumFall=0,minimumEnemyDistance=Infinity,stopReason=null;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,sourceAnimation:p.sourceAnimation,
  sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,phase:p.capturePhase(),grounded:p.grounded,groundObject:p.groundObject,
  health:p.health,coins:p.coins,lives:p.lives,gloves:p.gloves,gloveInFlight:!!p.gloveInFlight,checkpoints:p.checkpoints,freezeTicks:pickups.freezeTicks,fallTicks:p.fallTicks,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},
  inputState:{...p.inputState},surfaceMaterial:p.surfaceMaterial,iceInertia:[...p.iceInertia],rootScale:p.rootScale,
  floorQueryFound:p.floorQueryFound,cameraKillLatched:p.cameraKillLatched,cameraKill2Latched:p.cameraKill2Latched,
  push:experimentalPush?{active:structuredClone(scene.pushables.active),offsets:[...scene.pushables.records.values()].map(r=>[r.id,[...r.offset]])}:undefined,
  nearestEnemy:enemies.actors.filter(a=>a.flags&1).map(a=>({name:a.name,state:a.state,position:{...a.position},distance:Math.hypot(a.position.x-p.position.x,a.position.z-p.position.z)})).sort((a,b)=>a.distance-b.distance)[0]});
const pendingSystems=()=>[...contacts.pending,...events.events.unsupported,...enemies.pending,...objects.pending,...events.electricity.pending,...events.particleVisibility.pending,...events.vehicleSnowboardParticles.pending];
if(pendingSystems().length)throw Error('Unsupported reconstructed context: '+pendingSystems().join('; '));
function step(held){
  if(stopReason)return false;
  const tick=p.tick;
  events.particleScheduler.updateSimulation(tick,p,enemies,{visible:item=>events.particleVisibility.visible(item)});
  events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
  events.update(tick,p);
  if(events.requests.length){stopReason='scene transition request';return false;}
  scene.sounds.update(tick);scene.updateCollisionWorld();
  combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
  p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
    // Reviewed D7 order: floor/water/sliding, then contact probe, then player tail.
    const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
      effects.applySurface({...surface,position});surface.floorVehicleCandidate=null;context.beforeFloorTail?.(position,surface);
    },afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);if(!p.actionAudio?.pushProcessed)contacts.beforeMove(position);}});
    fallRecovery.update({position:result.floorProbePosition,floorFound:Object.hasOwn(result,'floorQueryFound')?result.floorQueryFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
    const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});
    result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
  },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
  if(p.grounded)objects.markHeroStand(p.groundObject);
  effects.applyRecentObjects([...objects.records.values()].filter(o=>o.activatedTick>=0&&o.damage).map(o=>({...o,bounds:scene.objectBounds(o)})).filter(o=>o.bounds),{tick});
  combat.finishTick();events.electricity.consume([...combat.events,...enemies.events.splice(0)],p);pickups.finishTick();camera.update({held},p);
  enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:Number(context.props['fog.enable']||0)!==0,farClip:Number(context.props['fog.max']??2048)});
  events.electricity.consume(enemies.events.splice(0),p);events.particleScheduler.updateRender(tick,p,enemies,{visible:item=>events.particleVisibility.visible(item)});
  soundEvents.push(...scene.sounds.drain());
  minimumHealth=Math.min(minimumHealth,p.health);maximumFall=Math.max(maximumFall,p.fallTicks);
  const current=sample('tick');minimumEnemyDistance=Math.min(minimumEnemyDistance,current.nearestEnemy?.distance??Infinity);
  if(!(tick&7))samples.push(current);
  if(p.health<previousHealth)stopReason='damage';else if(p.fallTicks>0)stopReason='fall counter';
  else if(contacts.pending.size)stopReason='unsupported contact context';
  else if(events.requests.length)stopReason='scene transition request';
  else if(pendingSystems().length)stopReason='unsupported runtime behavior';
  else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite pose';
  previousHealth=p.health;return !stopReason;
}


const capture=()=>({format:'kao-ordinary-component-snapshot-v1',scope:'Detached CPU component snapshot; not a live observation or earned progression.',scene:data.id,tick:p.tick,difficulty:2,
 player:captureCampaignPlayer(p),active:{push:!!scene.pushables.active,vehicle:false,boss:false},
 runtimePickups:{freezeTicks:pickups.freezeTicks,pendingCheckpoint:!!pickups.pendingCheckpoint},runtimeCombat:{gloveInFlight:!!p.gloveInFlight},
 events:events.capture(),enemies:enemies.snapshot(),pickups:structuredClone(pickups.items),sliding:sliding.snapshot(),camera:camera.snapshot(),
 cameraRuntime:{lookTicks:camera.lookTicks,lookPitch:camera.lookPitch,cameraRelativeControls:camera.cameraRelativeControls,playerEnabled:camera.playerEnabled,smoothing:camera.smoothing,sampledInput:[...camera.sampledInput]},ledge:ledge.snapshot(),
 pushContext:captureCampaignPushContext(scene),bonePresentation:p.bonePresentation.capture(),water:water.capture(),effectEmitters:effectEmitters.capture(),sea:structuredClone(scene.sea),props:structuredClone(scene.props),
 lifecycle:structuredClone(context.lifecycle??{lastLoadTick:-2147483648,suspended:false}),pendingSystems:pendingSystems(),unsupportedEvents:[...events.events.unsupported]});
return {scene,p,objects,world,events,enemies,pickups,contacts,water,effectEmitters,sliding,ledge,camera,combat,
 sample,step,capture,pendingSystems,samples,soundInitializationEvents,soundEvents,
 get stopReason(){return stopReason;},get minimumHealth(){return minimumHealth;},get maximumFall(){return maximumFall;},get minimumEnemyDistance(){return minimumEnemyDistance;}};
}
