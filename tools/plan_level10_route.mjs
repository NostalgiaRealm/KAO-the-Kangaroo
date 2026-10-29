/** One bounded detached continuation from an actual owned paused Level10 snapshot. */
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
import {NativeCombat} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {floorVehicleCandidate} from '../src/vehicle-visuals.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {restoreLevel09Player} from './plan_level09_state.mjs';
import {createLevel10RouteController} from './level10_route_controller.mjs';

const bundle='index-CRP2wjzP.js',base=path.resolve(process.argv[2]??''),observation=process.argv[3],routeFile=process.argv[4],routeBytes=fs.readFileSync(routeFile),route=JSON.parse(routeBytes);
if(!/^[a-z0-9-]+$/.test(route.tag??''))throw Error('Named bounded route required');
if(!/^[a-z0-9-]+$/.test(observation??''))throw Error('Actual observation name required');
const contextFile=`evidence/browser/level10-course1-crp-${observation}-context.json`,context=JSON.parse(fs.readFileSync(contextFile));
if(context.bundle!==bundle||context.scene!=='level.10'||context.before.mode!=='paused'||JSON.stringify(context.before)!==JSON.stringify(context.after)||context.vehicles.activeId===null)throw Error('Expected unchanged actual paused attached Level10 context');
const initialCoins=context.player.fields.coins,initialHealth=context.player.fields.health;
if(process.env.KAO_PLANNING_SOURCE_BUNDLE!==bundle||!process.env.KAO_PLANNING_MANIFEST)throw Error('Use CRP frozen source runner');
if(!base.endsWith('/validated-CRP2wjzP-site/assets'))throw Error('Use exact immutable CRP assets');
const output=`evidence/browser/level10-continuation-course1-crp-${observation}-${route.tag}-CRP2wjzP.json`;
if(fs.existsSync(output))throw Error('Refusing to overwrite evidence');
const sources={},sha=b=>crypto.createHash('sha256').update(b).digest('hex'),cache=new Map();
function read(relative){const name=path.join(base,relative),b=fs.readFileSync(name);sources[name]=sha(b);return b.toString();}
const json=relative=>{if(!cache.has(relative))cache.set(relative,JSON.parse(read(relative)));return cache.get(relative);};
const data=json('scenes/level.10.json'),hero=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
if(data.enemies.some(e=>e.enabledWin))throw Error('Adapter does not simulate active enemy AI');
if(data.collisions.some(c=>c.kind==='pushable'||c.kind==='moving'))throw Error('Unexpected moving or pushable track');
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models:new Map(),definitions:new Map(),coordinateZ:-1,difficulty:2});
const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,
  sky:{object:new Object3D()},props:{...data.config},sea:{enabled:false,active:true,height:0}};
scene.scene.background=new Color(0);
scene.objectBounds=state=>{
  if(state.kind!=='proxy')return state.bounds;
  const mesh=scene.proxyActors.get(state.name.toLowerCase())?.mesh;if(!mesh)return null;
  const box=new Box3().setFromObject(mesh,true);return {min:box.min.toArray(),max:box.max.toArray()};
};
objects.getBounds=state=>scene.objectBounds(state);
objects.getMeshes=state=>state.kind==='proxy'?[scene.proxyActors.get(state.name.toLowerCase())?.mesh].filter(Boolean):[];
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
objects.apply();
scene.updateCollisionWorld=()=>{
  world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);
  for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));
};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(hero,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:1,nextCheckpointTick:125});p.world=world;events.player=p;
const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
const recovery=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].flatMap(s=>{const b=scene.objectBounds(s);return b?[{id:s.id,...b}]:[];})});
const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
const combat=new NativeCombat(p,enemies,{coordinateZ:-1});
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:0,lives:3,gloves:0}});
const models=new Map(),definitions=new Map();
for(const placement of data.proxies)if(placement.flags&0x2000){const id=placement.model.toLowerCase();models.set(id,json(`models/objects/${id}/output.bin.json`));definitions.set(id,read(`text/objects/${id}/control.def`));}
const angle=units=>(units&65535&~7)*Math.PI/32768;
function renderVehicle(record){
  const actor=scene.proxyActors.get(record.name.toLowerCase());
  const visual=vehicles.active===record?vehicles.visualState:{...record.animation.visualState(p.tick),position:record.position,yawUnits:record.yawUnits,pitchUnits:0,rollUnits:0};
  actor.mesh.position.set(visual.position.x,visual.position.y,visual.position.z);
  actor.mesh.rotation.set(-angle(visual.pitchUnits),-angle(visual.yawUnits),angle(visual.rollUnits),'ZYX');
  if(visual.source&&visual.target)actor.animation.blend(visual.source,visual.sourceFrame,visual.target,visual.targetFrame,visual.blend);
}
const vehicles=new NativeVehicles(p,data.proxies,{models,definitions,difficulty:2,sceneId:data.id,zones:()=>events.zones.values(),
  floorAt:(point,options)=>world.floorAt(point,options),sphereContacts:(point,radius,options)=>world.sphereQuery(point,radius,options),
  onSurface:result=>effects.applySurface(result),onObstacle:contact=>objects.activate(contact.sourceOffset,{flags:0x8000}),
  onObjectState:(record,event)=>{if(event==='destroy'){const state=objects.get(record.sourceOffset);objects.activate(state,{flags:0});state.visible=false;objects.apply(state);}if(event==='update'||event==='attach')renderVehicle(record);}});
scene.vehicles=vehicles;
const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,
  intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});
scene.followCamera=camera;
enemies.initialize(p);events.start();scene.pickups=pickups;
for(const slot of context.events.particleScheduler.slots)if(slot&&!events.particleScheduler.managers.has(slot.name))throw Error(`Missing captured particle pool ${slot.name}`);
events.restore(context.events,context.tick-1);restoreLevel09Player(p,context.player);
for(const key of ['pitchUnits','rollUnits','vehicleDeath'])if(Object.hasOwn(context.player.fields,key))p[key]=structuredClone(context.player.fields[key]);
sliding.restore(context.sliding);vehicles.restore(context.vehicles);camera.restore(context.camera);
for(const item of context.pickups)Object.assign(pickups.items[item.index],structuredClone(item));
if(context.runtimePickups.pendingCheckpoint||context.runtimeCombat.gloveInFlight)throw Error('Unsupported pending checkpoint or glove flight');
pickups.freezeTicks=context.runtimePickups.freezeTicks;
for(const record of vehicles.records)if(!record.dead)renderVehicle(record);
scene.updateCollisionWorld();sources[contextFile]=sha(fs.readFileSync(contextFile));
const samples=[],milestones=[],keyChanges=[];let reason=null,attachedAt=context.tick,minHealth=initialHealth,maxFall=0;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,sourceAnimation:p.sourceAnimation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,
  phase:p.capturePhase(),grounded:p.grounded,groundObject:p.groundObject,surfaceMaterial:p.surfaceMaterial,health:p.health,coins:p.coins,lives:p.lives,fallTicks:p.fallTicks,
  airFrames:p.airFrames,groundNormal:p.groundNormal,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},vehicle:vehicles.snapshot()});
function step(held){
  const tick=p.tick;events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
  vehicles.stepCountdown(tick);events.update(tick,p);vehicles.stepInactive(tick);for(const r of vehicles.records)if(!r.dead)renderVehicle(r);scene.updateCollisionWorld();
  combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
  p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
    const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
      effects.applySurface({...surface,position});surface.floorVehicleCandidate=floorVehicleCandidate(p,surface,objects,world);context.beforeFloorTail?.(position,surface);
    },afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);contacts.beforeMove(position);}});
    recovery.update({position:result.floorProbePosition,floorFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
    const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
  },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter({inVehicle:!!vehicles.active});}});
  if(p.grounded)objects.markHeroStand(p.groundObject);combat.finishTick();pickups.finishTick();camera.update({held},p);
  events.particleScheduler.updateRender(tick,p,enemies.actors);
  minHealth=Math.min(minHealth,p.health);maxFall=Math.max(maxFall,p.fallTicks);
  if(vehicles.active&&attachedAt===null){attachedAt=tick;milestones.push(sample('attached'));}
  if(!(tick&3))samples.push(sample('tick'));
  if(p.health<initialHealth)reason='damage';else if(p.fallTicks)reason='fall counter';else if(vehicles.lastDetach)reason='vehicle detached';
  else if(vehicles.pending.size||contacts.pending.size||events.events.unsupported.size)reason='unsupported system';
  else if(events.requests.length)reason='scene transition requested';else if(!Object.values(p.position).every(Number.isFinite))reason='nonfinite pose';
}
const actualStart=sample('restored-actual-context');milestones.push(actualStart);
const detached=()=>({tick:p.tick,mode:'playing',scene:'level.10',state:{...p.position,yawUnits:p.yawUnits,health:p.health,coins:p.coins,fallTicks:p.fallTicks},vehicle:vehicles.snapshot()});
const controller=createLevel10RouteController(route,detached());let terminal=null,held=new Set(),lastPhysical='';
const keyMap={ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight',Space:'jump'};
for(let elapsed=0;elapsed<=route.maxTicks&&!reason;elapsed++){
 if(elapsed%4===0){const decision=controller.update(detached());
  milestones.push(...decision.milestones.map(m=>({...sample('waypoint'),...m})));
  if(decision.done){terminal=decision;if(!decision.success)reason=decision.reason;break;}
  const signature=decision.keys.join();if(signature!==lastPhysical){keyChanges.push({tick:p.tick,held:decision.keys.map(k=>keyMap[k]),decision});lastPhysical=signature;}
  held=new Set(decision.keys.map(k=>keyMap[k]));
 }
 step(held);
}
if(!reason&&!terminal?.success)reason='bounded route duration exceeded';
sources[routeFile]=sha(routeBytes);for(const file of ['tools/plan_level10_route.mjs','tools/level10_route_controller.mjs'])sources[file]=sha(fs.readFileSync(file));
const report={scope:'Bounded exact-CRP detached continuation from an observed earned pause. Shared external controller sends only hypothetical ordinary keys in a separate CPU world. Player/vehicle/events/RNG/camera/pickups/sliding restored from read-only context. Physical input delivery, audio/visual history, viewport visibility refresh, effect-emitter histories and full death/retry remain excluded. No browser or save writes; prediction is not earned traversal.',bundle,observation,routeFile,controllerConfig:route,manifest:process.env.KAO_PLANNING_MANIFEST,manifestSha256:sha(fs.readFileSync(process.env.KAO_PLANNING_MANIFEST)),sources,actualStart,milestones,keyChanges,samples,
 result:{ok:!!terminal?.success&&!reason,reason,minHealth,maxFall,end:sample('end')},collectedPickupIndices:pickups.items.filter(i=>i.collected).map(i=>i.index),pending:[...vehicles.pending,...contacts.pending],unsupported:[...events.events.unsupported],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,result:report.result,pending:report.pending,unsupported:report.unsupported},null,2));
