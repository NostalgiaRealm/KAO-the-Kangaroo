/** Bounded detached Bonus11 continuation. No browser, Wine, save or runtime writes. */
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
import {NativeObjectExplosionParticles,nativeExplosionParticleDescriptors} from '../src/game/object-explosion-particles.js';
import {objectExplosionFaces} from '../src/explosion-particle-visuals.js';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {LEVEL11_SOURCE_BUNDLE,LEVEL11_HAS_CAMERA_POLICY,LEVEL11_HAS_ACTION_AUDIO,captureLevel11Player,restoreLevel11Player} from './plan_level11_state.mjs';
import {validateCampaignProxyAudioContext} from './campaign_proxy_audio_context.mjs';

import {ObservedSlideController} from './observed_slide_controller.mjs';

const [assetRoot,observation,routeFile,section,cadenceText='5',contextObservation=observation]=process.argv.slice(2);
if(!/^[a-z0-9-]+$/.test(observation??'')||!section)throw Error('Observation, route JSON and section required');
const base=path.resolve(assetRoot),cadence=Number(cadenceText);
if(!Number.isInteger(cadence)||cadence<1||cadence>16)throw Error('Cadence must be1..16');
if(!['index-D7-wt8RR.js','index-CcNev4b6.js'].includes(LEVEL11_SOURCE_BUNDLE)||!process.env.KAO_PLANNING_MANIFEST)throw Error('Use a supported exact frozen Bonus11 runner');
const tag=LEVEL11_SOURCE_BUNDLE.slice(6,-3);
if(!base.endsWith(`/validated-${tag}-site/assets`))throw Error('Use immutable matching site assets');
const runLabel=process.env.KAO_LEVEL11_RUN_LABEL??'earned-level11-course1-crp';
if(!/^earned-level11-[a-zA-Z0-9_-]+$/.test(runLabel))throw Error('Invalid actual run label');
const runStem=runLabel.replace(/^earned-level11-/,'bonus11-');
const prefix=`evidence/browser/${runStem}-${observation}`;
if(!/^[a-z0-9-]+$/.test(contextObservation))throw Error('Invalid context observation');
const contextFile=`evidence/browser/${runStem}-${contextObservation}-context.json`;
const context=JSON.parse(fs.readFileSync(contextFile));
const observed=JSON.parse(fs.readFileSync(prefix+'-state.json'));
const planning=JSON.parse(fs.readFileSync(prefix+'-planning-state.json'));
if(context.bundle!==LEVEL11_SOURCE_BUNDLE||context.tick!==observed.tick||context.tick!==planning.tick||context.before.mode!=='paused'||context.scene!=='bonus.11'||context.before.scene!=='bonus.11')throw Error('Mismatched actual context');
const route=JSON.parse(fs.readFileSync(routeFile)),commands=route.sections?.[section];
if(!Array.isArray(commands)||commands.filter(c=>c.kind==='slide').length!==1||commands.some(c=>!['slide','ui'].includes(c.kind)))throw Error('Expected exactly one Bonus11 slide command');
const config={...commands.find(c=>c.kind==='slide'),scene:route.scene};
if(!Number.isInteger(config.maxTicks)||config.maxTicks<1||config.maxTicks>30000)throw Error('Slide maxTicks must be1..30000');
if(config.scene!=='bonus.11')throw Error('Wrong route scene');
const output=`evidence/browser/bonus11-continuation-${runLabel==='earned-level11-course1'?'':runStem.replace(/^bonus11-/,'')+'-'}${observation}-${section}-${tag}${cadence===5?'':`-cadence${cadence}`}.json`;
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex');
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name);sources[name]=sha(bytes);return bytes.toString();}
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/bonus.11.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
}
// This initial section has no rideable object. Do not silently omit boarding
// if a different scene or asset revision is supplied later.
if(data.proxies.some(p=>p.flags&0x2000))throw Error('Rideable objects require a full vehicle adapter');
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
if(enemies.actors.some(a=>String(a.config['particle class']).toLowerCase()==='class_swietlik'))throw Error('Character attachment context requires separate restoration');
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
// Use the shipped logical sound resolver for queued vPlaySound commands.
// Captured physical voices/history are deliberately outside this route model.
scene.sounds=new NativeSoundEvents(json('manifest.json').audio,{difficulty:2});
scene.sounds.setScene(data,{getPosition:(name,descriptor)=>{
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
scene.updateCollisionWorld=()=>{
  world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);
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
const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;scene.playerLeave=p.leave;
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
const combat=new NativeCombat(p,enemies,{coordinateZ:-1,gloveParticles:events.gloveSmoke,projectileBlocked:(position,radius)=>world.sphereBlocked(position,radius),onWorldAttack:()=>{
  for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{getBounds:o=>scene.objectBounds(o),extraRadius:p.attackExplodeRange})){
    if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
  }
  const point=[p.position.x,p.position.y+64,p.position.z];
  for(const zone of events.zones.values())if(zone.enabled&&point.every((v,i)=>v>=zone.min[i]&&v<=zone.max[i]))zone.heroHit=true;
}});
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,popups:events.pickupPopups,spawnEffect:effect=>events.spawnEffect(effect),campaign:{coins:0,lives:3,gloves:0}});
enemies.initialize(p);events.start();
scene.pickups=pickups;
for(const item of context.events.particleScheduler.slots)if(item&&!events.particleScheduler.managers.has(item.name))throw Error(`Missing captured pool owner ${item.name}`);
validateCampaignProxyAudioContext(events,context.events);
events.restore(context.events,context.tick-1);
restoreLevel11Player(p,context.player);
if(!context.bonePresentation||!['eyeFrame','eyeInterval'].every(key=>Number.isInteger(context.bonePresentation[key])&&context.bonePresentation[key]>=0))throw Error('Actual blink/RNG context required');
if(JSON.stringify(context.events.playerBones)!==JSON.stringify(context.bonePresentation))throw Error('Nested and explicit bone observations disagree');
p.bonePresentation.restore(context.bonePresentation);
if(!['FIRE1','FIRE2','FIRE3'].every(key=>typeof context.playerTransient?.attackAvailability?.[key]==='boolean')||!Number.isFinite(context.playerTransient?.attackExplodeRange)||!(context.playerTransient?.cameraYawOverride===null||Number.isInteger(context.playerTransient?.cameraYawOverride)))throw Error('Fresh actual attack/camera transient state required');
Object.assign(p,structuredClone(context.playerTransient));
if(!Number.isInteger(context.before.lifecycle?.lastLoadTick))throw Error('Fresh actual checkpoint-suspension observation required');
const loadedElapsed=(context.tick-context.before.lifecycle.lastLoadTick)|0;
if(loadedElapsed>=0&&loadedElapsed<=186)throw Error('Observe after checkpoint/bonus suspension ends; this bounded planner does not replay that window');
sliding.restore(observed.sliding);
enemies.restore(observed.enemies);
camera.restore(planning.camera);
for(const item of observed.pickups)if(pickups.items[item.index])Object.assign(pickups.items[item.index],item);
if(context.runtimePickups){
  if(!Number.isInteger(context.runtimePickups.freezeTicks)||context.runtimePickups.freezeTicks<0||context.runtimePickups.pendingCheckpoint)throw Error('Invalid or pending actual pickup runtime context');
  pickups.freezeTicks=context.runtimePickups.freezeTicks;
}else if(observed.pickups.some(item=>item.type===7&&item.collected))throw Error('Collected freeze pickup requires actual runtimePickups counter');
if(context.runtimeCombat?.gloveInFlight)throw Error('Active glove flight requires a complete detached combat replay context');
if(!context.runtimeCombat&&p.gloves>0)throw Error('Carried glove requires an actual glove-in-flight observation');
scene.updateCollisionWorld();
let previousHealth=p.health;
const soundInitializationEvents=scene.sounds.drain(),soundEvents=[];

const milestones=[],samples=[],keyChanges=[];let minimumHealth=p.health,maximumFall=0,minimumEnemyDistance=Infinity,stopReason=null;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,sourceAnimation:p.sourceAnimation,
  sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,phase:p.capturePhase(),grounded:p.grounded,groundObject:p.groundObject,
  health:p.health,coins:p.coins,lives:p.lives,gloves:p.gloves,gloveInFlight:!!p.gloveInFlight,sliding:sliding.snapshot(),checkpoints:p.checkpoints,freezeTicks:pickups.freezeTicks,fallTicks:p.fallTicks,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},
  inputState:{...p.inputState},surfaceMaterial:p.surfaceMaterial,iceInertia:[...p.iceInertia],rootScale:p.rootScale,
  ...(LEVEL11_HAS_CAMERA_POLICY?{floorQueryFound:p.floorQueryFound,cameraKillLatched:p.cameraKillLatched,cameraKill2Latched:p.cameraKill2Latched}:{}),
  nearestEnemy:enemies.actors.filter(a=>a.flags&1).map(a=>({name:a.name,state:a.state,position:{...a.position},distance:Math.hypot(a.position.x-p.position.x,a.position.z-p.position.z)})).sort((a,b)=>a.distance-b.distance)[0]});
function step(held){
  const tick=p.tick;
  events.particleScheduler.updateSimulation(tick,p,enemies,{visible:item=>events.particleVisibility.visible(item)});
  events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
  events.update(tick,p);scene.sounds.update(tick);scene.updateCollisionWorld();
  combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
  p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
    // Preserve the older adapter contract for historical source versions.
    // BJ moved the probe after floor/water/sliding and commits in player tail.
    if(!LEVEL11_HAS_ACTION_AUDIO)contacts.beforeMove(to);
    const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
      effects.applySurface({...surface,position});surface.floorVehicleCandidate=null;context.beforeFloorTail?.(position,surface);
    },...(LEVEL11_HAS_ACTION_AUDIO?{afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);contacts.beforeMove(position);}}:{})});
    fallRecovery.update({position:result.floorProbePosition,floorFound:Object.hasOwn(result,'floorQueryFound')?result.floorQueryFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
    const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});
    result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
  },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
  if(p.grounded)objects.markHeroStand(p.groundObject);
  effects.applyRecentObjects([...objects.records.values()].filter(o=>o.activatedTick>=0&&o.damage).map(o=>({...o,bounds:scene.objectBounds(o)})).filter(o=>o.bounds),{tick});
  combat.finishTick();events.electricity.consume([...combat.events,...enemies.events.splice(0)],p);pickups.finishTick();camera.update({held},p);
  enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:Number(data.config['fog.enable']||0)!==0,farClip:Number(data.config['fog.max']??2048)});
  events.electricity.consume(enemies.events.splice(0),p);events.particleScheduler.updateRender(tick,p,enemies,{visible:item=>events.particleVisibility.visible(item)});
  soundEvents.push(...scene.sounds.drain());
  minimumHealth=Math.min(minimumHealth,p.health);maximumFall=Math.max(maximumFall,p.fallTicks);
  const current=sample('tick');minimumEnemyDistance=Math.min(minimumEnemyDistance,current.nearestEnemy?.distance??Infinity);
  if(!(tick&7))samples.push(current);
  if(p.health<previousHealth)stopReason='damage';else if(p.health<=0||p.deathTicks>0)stopReason='death state';else if(p.fallTicks>0)stopReason='fall counter';
  else if(contacts.pending.size)stopReason='unsupported contact context';
  else if(events.events.unsupported.size)stopReason='unsupported script callback';
  else if(enemies.pending.size)stopReason='unsupported enemy callback';
  else if(events.requests.length)stopReason='scene transition request';
  else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite pose';
  previousHealth=p.health;
  return !stopReason;
}

const start=sample('restored-actual-context'),controller=new ObservedSlideController(config.path,config);
const slideObservation=()=>({...p.position,tick:p.tick,yawUnits:p.yawUnits,animation:p.animation,fallTicks:p.fallTicks});
const keyMap={ArrowUp:'forward',ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight',Space:'jump',ControlLeft:'punch',ShiftRight:'glove'};
const controls=[];let held=new Set(),terminal=null;
for(let elapsed=0;elapsed<config.maxTicks&&!stopReason;elapsed++){
  if(elapsed%cadence===0){
    const decision=controller.update(slideObservation());controls.push({...decision,tick:p.tick,position:{...p.position},yaw:p.yawUnits,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},grounded:p.grounded});
    if(!controls.length||controls.at(-2)?.index!==decision.index)milestones.push({tick:p.tick,index:decision.index,position:{...p.position}});
    if(decision.done){terminal={...decision,success:['section boundary reached','inside requested finish volume','path endpoint reached'].includes(decision.reason)};break;}
    const next=new Set(decision.keys.map(key=>keyMap[key]));
    if([...next].join()!==[...held].join())keyChanges.push({tick:p.tick,held:[...next]});held=next;
  }
  step(held);
}
if(!terminal&&!stopReason)stopReason='bounded slide tick limit';
for(const file of ['tools/plan_bonus11_continuation.mjs','tools/plan_level11_state.mjs','tools/campaign_proxy_audio_context.mjs','tools/observed_slide_controller.mjs',contextFile,prefix+'-state.json',prefix+'-planning-state.json',routeFile])sources[file]=sha(fs.readFileSync(file));
const manifest=process.env.KAO_PLANNING_MANIFEST;
const finalComponents=events.capture();
const report={scope:'One bounded CPU-only hypothetical continuation from detached actual paused Bonus11 observation. Exact archived product source and immutable assets. Restores captured SceneEvents gameplay components (including particles/scheduler, explosion groups, script queue, RNG, proxies/moving/objects), exact player cache/phase/input/surface/blink contract, observed enemies, pickups, sliding and camera. Uses original NativeSoundEvents metadata/resolver and current object centers for script cues; soundInitializationEvents distinguish reconstruction emissions from subsequent soundEvents. Physical voice history, native audio admission/lifetime and action-audio are not reconstructed. This is not a native or earned run, nor a complete runtime archive replay: omitted process-global/visual component history, push context, viewport-derived particle visibility updates, real input delivery and full death/retry are excluded. Existing visibility snapshot is restored but later visibility is not recalculated. Stops on damage/fall/push/unsupported callback/scene request. ObservedSlideController uses the same animation-based sliding detection as the ordinary live command driver. No health, phase, counter or timing overrides.',
 bundle:LEVEL11_SOURCE_BUNDLE,sourceManifest:manifest,sourceManifestSha256:sha(fs.readFileSync(manifest)),sources,observation,contextObservation,routeFile,route,config,section,cadence,
 start,result:{ok:!!terminal?.success&&!stopReason,stopReason:stopReason??terminal?.reason,minimumHealth,maximumFall,minimumEnemyDistance:Number.isFinite(minimumEnemyDistance)?minimumEnemyDistance:null,end:sample('end')},
 milestones,keyChanges,controls,samples,soundInitializationEvents,soundEvents,finalPlayer:captureLevel11Player(p),finalBonePresentation:p.bonePresentation.capture(),finalRandom:events.random.state,enemies:enemies.snapshot(),
 finalWorld:{moving:finalComponents.moving,objectStates:finalComponents.objectStates,scripts:finalComponents.events},
 unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,result:report.result,unsupported:report.unsupported},null,2));
