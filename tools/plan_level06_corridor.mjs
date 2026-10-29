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

const route=process.argv[3]||'run',waitTicks=Number(process.argv[4]||0),controlCadence=Math.max(1,Number(process.argv[5]||1)),planningSeed=process.argv[6]===undefined?null:Number(process.argv[6]);
const observedPath='evidence/browser/level06-course1-grate-state.json',observed=json(observedPath);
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
  function walk(target,{jump=false,punch=false,maxTicks=800,radius=18}={}){
    let reached=false,t=0,h=new Set();
    for(;t<maxTicks&&!exitRequest&&p.health>0&&p.position.y>1400;t++){
      if(t%controlCadence===0){const dx=target[0]-p.position.x,dz=target[1]-p.position.z;if(Math.hypot(dx,dz)<radius){reached=true;break;}
      const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;h=new Set();
      if(Math.abs(delta)<4096)h.add('forward');if(delta<-650)h.add('turnLeft');if(delta>650)h.add('turnRight');if(jump)h.add('jump');if(punch)h.add('punch');}step(h);
    }
    milestones.push({...sample('walk'),target,reached,elapsed:t});return reached;
  }
  function face(target){for(let t=0;t<240;t++){const desired=Math.round(Math.atan2(-(target[0]-p.position.x),target[1]-p.position.z)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;if(Math.abs(delta)<700)break;step(new Set([delta>0?'turnRight':'turnLeft']));}for(let t=0;t<40;t++)step();}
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
  let ok=true;
  const path=[[550,-650],[550,-950],[490,-1200],[410,-1340],[196,-1614],[70,-1800],[0,-2060],[-90,-2225],[-290,-2320],[-340,-2535],[-280,-2760],[-200,-3120],[-355,-3410],[-485,-3650],[-510,-3820]];
  if(['latejump','lateboth','rightland','rightpunch','rightjump','lower','lowerpunch','pool','poolpunch','poolguard'].includes(route)){path.splice(4,0,[350,-1405]);}
  if(['lateboth','rightland','rightpunch','rightjump','lower','lowerpunch','pool','poolpunch','poolguard'].includes(route))path.splice(12,0,[-270,-2840]);
  if(['rightland','rightpunch','rightjump','lower','lowerpunch','pool','poolpunch','poolguard'].includes(route))path.splice(13,0,[-150,-3070]);
  if(['lower','lowerpunch','pool','poolpunch','poolguard'].includes(route))path.push([-600,-4000],[-680,-4240],[-720,-4490],[-750,-4600],[-845,-4720],[-960,-4780],[-960,-4900],[-900,-5000],[-725,-5200],[-550,-5440],[-400,-5700],[-300,-6000]);
  if(['pool','poolpunch','poolguard'].includes(route))path.push([-300,-6400],[-100,-6500],[150,-6600],[150,-6750],[150,-7000],[150,-7250],[500,-7420]);
  for(let i=0;i<path.length;i++){
    const jump=['pool','poolpunch','poolguard'].includes(route)&&i===36||route==='rightjump'&&i>=15||['lateboth','rightland','rightpunch','rightjump','lower','lowerpunch','pool','poolpunch','poolguard'].includes(route)&&(i===5||i===13)||route==='latejump'&&(i===5||i===12)||route==='jump'||route==='jumpgaps'&&(i===4||i===11);
    if(!walk(path[i],{jump,punch:route==='poolguard'&&i>=25&&i<=27||['poolpunch','poolguard'].includes(route)&&i===30||route==='punch'||['rightpunch','lower'].includes(route)&&i>=15&&i<=17||['lowerpunch','pool','poolpunch','poolguard'].includes(route)&&i>=15&&i<=19,maxTicks:1000})){ok=!!exitRequest;break;}
    if(i===17&&['lowerpunch','pool','poolpunch','poolguard'].includes(route))for(let t=0;t<60;t++)step();
    if(i===29&&['pool','poolpunch','poolguard'].includes(route))for(let t=0;t<60;t++)step();
    if(i===0&&waitTicks)for(let t=0;t<waitTicks&&p.health>0;t++)step();
  }
  for(let t=0;t<60&&!exitRequest&&p.health>0&&p.position.y>1400;t++)step();
  results.push({route,waitTicks,controlCadence,planningSeed,initialPlanningRandom,exitRequest,ok,minY,end:sample('end'),actors:enemies.snapshot(),milestones,changes,samples,unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],variables:[...events.events.variables]});
}
const files=[base+'scenes/level.06.json','src/game/player.js','src/game/enemies.js','src/game/sliding.js','src/scene-events.js','tools/plan_level06_corridor.mjs',observedPath];
const report={scope:'Separate CPU-only hypothetical continuation using an observed grate pose plus object/proxy/motion/zone state. The observation does not include pending script queues, enemy AI state, camera full state or RNG; these are reconstructed approximations, not a production archive replay. Source NativePlayer, independent capturePhase, sliding/ledge, contacts, enemy geometry/AI/combat, pickup collection, moving and model-proxy collision, source follow camera and complete original SceneEvents programs. Particle managers run in source slot order but all groups are treated visible; no GPU camera visibility, audio, historical global state, native timeGetTime seed, entry-T0 bootstrap or input latency parity is claimed. Stops before the player update at the first emitted scene request; accepting the exit, leave animation and campaign commit are not simulated. No browser connection, saved profile changes or live state writes. Candidates require observed new-build spawn and ordinary-input validation.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
fs.writeFileSync(`evidence/browser/level06-corridor-candidates-${route}-${waitTicks}-stand-requeststop${controlCadence===1?'':'-cadence'+controlCadence}${planningSeed===null?'':'-seed'+planningSeed}.json`,JSON.stringify(report,null,2)+'\n');
console.log(results.map(({samples,changes,variables,...r})=>({...r,milestones:r.milestones.map(({phase,slide,...m})=>m)})));
