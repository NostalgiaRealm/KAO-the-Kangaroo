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

const bundle='index-CRP2wjzP.js',base=path.resolve(process.argv[2]??''),observation=process.argv[3],mode=process.argv[4]??'first-descent-first-ten';
if(!/^[a-z0-9-]+$/.test(observation??''))throw Error('Actual observation name required');
const contextFile=`evidence/browser/level10-course1-crp-${observation}-context.json`,context=JSON.parse(fs.readFileSync(contextFile));
if(context.bundle!==bundle||context.scene!=='level.10'||context.before.mode!=='paused'||JSON.stringify(context.before)!==JSON.stringify(context.after)||context.vehicles.activeId===null)throw Error('Expected unchanged actual paused attached Level10 context');
const initialCoins=context.player.fields.coins,initialHealth=context.player.fields.health;
if(!['boarding','first-descent','first-descent-right-corridor','first-descent-first-ten','first-descent-two-tens','first-descent-first-gap-approach','first-descent-first-gap-crossing','first-descent-first-gap-smooth','first-descent-middle-approach','first-descent-middle-smooth','first-descent-third-pickup','first-descent-third-pickup-gate'].includes(mode))throw Error('Expected boarding or a named first-descent candidate');
if(process.env.KAO_PLANNING_SOURCE_BUNDLE!==bundle||!process.env.KAO_PLANNING_MANIFEST)throw Error('Use CRP frozen source runner');
if(!base.endsWith('/validated-CRP2wjzP-site/assets'))throw Error('Use exact immutable CRP assets');
const output=`evidence/browser/level10-continuation-course1-crp-${observation}-${mode}-CRP2wjzP.json`;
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
// A single new geometric candidate. Braking retains Normal minimum speed;
// velocity heading, not the lagging hero mesh yaw, supplies steering error.
const thirdPickupGate=mode==='first-descent-third-pickup-gate';
const thirdPickup=mode==='first-descent-third-pickup'||thirdPickupGate;
const smoothMiddle=mode==='first-descent-middle-smooth'||thirdPickup;
const middleApproach=mode==='first-descent-middle-approach'||smoothMiddle;
const smoothGap=mode==='first-descent-first-gap-smooth'||middleApproach;
const gapCrossing=mode==='first-descent-first-gap-crossing'||smoothGap;
const twoPickups=['first-descent-two-tens','first-descent-first-gap-approach'].includes(mode)||gapCrossing;
const firstGapApproach=mode==='first-descent-first-gap-approach'||gapCrossing;
const waypoints=['first-descent-right-corridor','first-descent-first-ten'].includes(mode)||twoPickups?[[6040,-4900],[6410,-5390],[6650,-5940],[7180,-6490],[7490,-6762]]:
  [[6040,-4900],[6010,-5670],[6530,-6100],[7110,-6300],[7490,-6762]];
if(twoPickups)waypoints.push([8150,-7250],[8950,-7450],[9950,-7450],[10800,-7900],[11030,-8900],[10800,-9500],[10506.38,-9978.01]);
if(firstGapApproach)waypoints.push([10200,-10480],[9500,-11000],[8700,-11600],[8050,-12300],[7650,-13300],[7600,-14300]);
let crossingRoute=null;
const crossingStart=waypoints.length;
if(gapCrossing){
  const routePath=smoothGap?'tools/routes/level10-first-gap-smooth-C4.json':'tools/routes/level10-first-gap-C4.json',bytes=fs.readFileSync(routePath);
  sources[routePath]=sha(bytes);crossingRoute=JSON.parse(bytes);
  if(middleApproach){
    const extensionPath=smoothMiddle?'tools/routes/level10-middle-smooth-C4.json':'tools/routes/level10-middle-approach-C4.json',extensionBytes=fs.readFileSync(extensionPath),extension=JSON.parse(extensionBytes);
    sources[extensionPath]=sha(extensionBytes);
    crossingRoute={scope:'First narrow line followed by a separately prepared middle approach',routes:[crossingRoute,extension],waypoints:[...crossingRoute.waypoints,...extension.waypoints]};
  }
  if(thirdPickup){
    const extensionPath=thirdPickupGate?'tools/routes/level10-third-pickup-gate-C4.json':'tools/routes/level10-third-pickup-C4.json',extensionBytes=fs.readFileSync(extensionPath),extension=JSON.parse(extensionBytes);
    sources[extensionPath]=sha(extensionBytes);
    crossingRoute={scope:'Passed narrow/middle prefix followed by a separately prepared third-pickup approach',routes:[crossingRoute,extension],waypoints:[...crossingRoute.waypoints,...extension.waypoints]};
  }
  if(!Array.isArray(crossingRoute.waypoints)||!crossingRoute.waypoints.length)throw Error('Missing prepared first-gap waypoints');
  for(const point of crossingRoute.waypoints){
    if(!Array.isArray(point.target)||point.target.length!==2||!point.target.every(Number.isFinite)||!(point.radius>=10&&point.radius<=50))throw Error('Invalid narrow-track route point');
    if(point.arrival&&(!Array.isArray(point.arrival)||point.arrival.length!==2||!point.arrival.every(Number.isFinite)))throw Error('Invalid separate arrival gate');
    if(point.requiredCoins!=null&&(!Number.isInteger(point.requiredCoins)||point.requiredCoins<0))throw Error('Invalid required pickup inventory');
    waypoints.push([...point.target]);
  }
}
const descentBudget=thirdPickup?7200:middleApproach?6000:gapCrossing?5000:firstGapApproach?4000:twoPickups?2600:1300;
let waypoint=0,nearestWaypoint=-1,nearestDistance=Infinity,nearestTick=0;
if(mode.startsWith('first-descent')&&!reason){
  let held=new Set();
  for(let elapsed=0;elapsed<descentBudget&&!reason&&waypoint<waypoints.length;elapsed++){
    if(!(elapsed&3)){
      let [x,z]=waypoints[waypoint];
      const routePoint=gapCrossing&&waypoint>=crossingStart?crossingRoute.waypoints[waypoint-crossingStart]:null;
      const requiredCoins=routePoint?.requiredCoins??(twoPickups?(waypoint===4?10:waypoint===11?20:null):mode==='first-descent-first-ten'&&waypoint===4?10:null);
      const radius=gapCrossing&&waypoint>=crossingStart?crossingRoute.waypoints[waypoint-crossingStart].radius:firstGapApproach&&waypoint===11?35:requiredCoins?20:100;
      const arrival=gapCrossing&&waypoint>=crossingStart?crossingRoute.waypoints[waypoint-crossingStart].arrival:null;
      const [arrivalX,arrivalZ]=arrival??[x,z];
      if(Math.hypot(arrivalX-p.position.x,arrivalZ-p.position.z)<radius&&(!requiredCoins||p.coins===initialCoins+requiredCoins)){milestones.push({...sample('waypoint'),waypoint,target:[x,z],...(arrival?{arrivalTarget:arrival}:{}),radius});if(++waypoint===waypoints.length)break;[x,z]=waypoints[waypoint];}
      if(smoothMiddle&&waypoint>=crossingStart){
        // Stop a rejected external route before circling for its entire budget.
        // This is a planner guard, not a change to game movement or damage.
        if(nearestWaypoint!==waypoint){nearestWaypoint=waypoint;nearestDistance=Infinity;}
        const distance=Math.hypot(x-p.position.x,z-p.position.z);
        if(distance<nearestDistance){nearestDistance=distance;nearestTick=p.tick;}
        else if(nearestDistance<180&&distance>nearestDistance+60&&p.tick-nearestTick>24){
          milestones.push({...sample('missed-waypoint'),waypoint,target:[x,z],distance,nearestDistance,nearestTick});reason='route waypoint receding';break;
        }
      }
      const desired=Math.round(Math.atan2(-(x-p.position.x),z-p.position.z)*32768/Math.PI)&65535,v=vehicles.motion.velocity;
      const heading=Math.round(Math.atan2(-v.x,-v.z)*32768/Math.PI)&65535;
      // External steering predicts the first-order residual turn after neutral
      // input: strafe decays0.9 every4ticks, displacement turns by0.02 eachtick.
      // This changes only chosen keys, never source motion/player state.
      const neutralTurnLead=smoothGap&&waypoint>=crossingStart?Math.round((4/(1-.9))*.02*vehicles.motion.strafe/Math.max(.1,Math.hypot(v.x,v.z))*32768/Math.PI):0;
      const predictedHeading=(heading+neutralTurnLead)&65535,delta=((desired-predictedHeading)<<16)>>16;
      const next=new Set(['backward']);if(delta<-650)next.add('turnLeft');if(delta>650)next.add('turnRight');
      if([...next].join()!==[...held].join())keyChanges.push({tick:p.tick,held:[...next],waypoint,velocityHeading:heading,...(smoothGap?{neutralTurnLead,predictedHeading}:{}),desired,delta});held=next;
    }
    step(held);
  }
  if(waypoint<waypoints.length)reason||='first descent time budget';
}
milestones.push(sample('end'));
sources['tools/plan_level10_continuation.mjs']=sha(fs.readFileSync('tools/plan_level10_continuation.mjs'));
const report={bundle,mode,observation,initialCoins,initialHealth,controls:{waypoints:mode.startsWith('first-descent')?waypoints:null,crossingRoute,crossingStart:gapCrossing?crossingStart:null,observationTicks:4,turnDeadband:650,arrivalRadius:100,lastPickupRadius:firstGapApproach?35:mode==='first-descent-first-ten'||twoPickups?20:null,requiredFinalCoins:thirdPickup?initialCoins+30:twoPickups?initialCoins+20:mode==='first-descent-first-ten'?initialCoins+10:null,descentBudget,descentBraking:true,recedingGuard:smoothMiddle?{nearestBelow:180,distanceIncrease:60,ticksSinceNearestAbove:24}:null},scope:'One bounded CPU-only continuation from actual owned paused Level10 context, exact archived CRP source/assets. Restores captured player input/cache/phase, SceneEvents gameplay pools/RNG/objects, vehicle motion/animation/countdown, camera, sliding and pickups. No live state writes, browser controls, synthetic inventory or clock override. Physical input delivery, audio, viewport-derived visibility refresh, vehicle effect emitter history and full death/retry/presentation remain excluded; not native or earned traversal parity',
  manifest:process.env.KAO_PLANNING_MANIFEST,manifestSha256:sha(fs.readFileSync(process.env.KAO_PLANNING_MANIFEST)),sources,actualStart,milestones,keyChanges,samples,
  result:{ok:attachedAt!==null&&!reason,reason,attachedAt,minHealth,maxFall,end:sample('end')},collectedPickupIndices:pickups.items.filter(item=>item.collected).map(item=>item.index),pending:[...vehicles.pending,...contacts.pending],unsupported:[...events.events.unsupported],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,result:report.result,pending:report.pending,unsupported:report.unsupported},null,2));
