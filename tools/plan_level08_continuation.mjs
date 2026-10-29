/** Bounded CPU candidates. This never connects to a browser or changes saves. */
import fs from 'node:fs';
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

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');

const variant=process.argv[3]||'survey',cadence=Number(process.argv[4]||5);
const observation=process.argv[5]||'kra00';if(!/^[a-z0-9-]+$/.test(observation))throw Error('Invalid observation label');
const observedPath=`evidence/browser/level08-course1-${observation}-state.json`,planningPath=`evidence/browser/level08-course1-${observation}-planning-state.json`,observed=json(observedPath),planning=json(planningPath);
const planningSeed=planning.randomState;
if(!Number.isInteger(cadence)||cadence<1||cadence>32)throw Error('cadence must be 1..32');
const data=json(base+'scenes/level.08.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(base+`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(base+`text/charact/${e.id}/enemy.def`));
}
const results=[];
for(const run of [0]){
  const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{enabled:true,active:true,height:-780}};
  scene.scene.background=new Color(0);
  scene.objectBounds=state=>{
    if(state.kind==='proxy'){const mesh=scene.proxyActors.get(state.name.toLowerCase())?.mesh;if(!mesh)return null;const box=new Box3().setFromObject(mesh,true);return {min:box.min.toArray(),max:box.max.toArray()};}
    if(!state.local)return state.bounds;
    const record=scene.events?.transforms.get(state.id);if(!state.bounds||!record)return null;
    const box=new Box3(new Vector3(...state.bounds.min),new Vector3(...state.bounds.max)).applyMatrix4(record.matrix);return {min:box.min.toArray(),max:box.max.toArray()};
  };
  objects.getBounds=state=>scene.objectBounds(state);objects.enableEnemiesInZone=(zone,enabled)=>enemies.enableInZone(zone,enabled);
  const colliders=[];
  for(const placement of data.proxies){const d=json(base+`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
    const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
    const animation=new ModelAnimation(d,mesh);animation.apply();const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
  }
  scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
  const events=new SceneEvents(scene,{deferStart:true});events.random.state=planningSeed>>>0;
  const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
  events.player=p;const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});scene.followCamera=camera;p.coins=246;p.lives=2;p.gloves=0;
  const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
  const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
  const fallRecovery=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].flatMap(state=>{const bounds=scene.objectBounds(state);return bounds?[{id:state.id,...bounds}]:[];})});
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onWorldAttack:()=>{
    for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
      if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
    }
  }});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:246,lives:2,gloves:0}});
  const samples=[],milestones=[],changes=[],floorSamples=[],controlSamples=[];let lastHealth=p.health,minY=p.position.y;
  function sample(tag){return {tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,frame:p.targetFrame,fallTicks:p.fallTicks,health:p.health,coins:p.coins,lives:p.lives,checkpoints:p.checkpoints,phase:p.capturePhase(),slide:sliding.snapshot(),grounded:p.grounded,groundObject:p.groundObject,groundMotion:p.groundMotion,inputState:{...p.inputState},directionDelay:{...p.directionDelay},rootScale:p.rootScale,variables:[...events.events.variables].filter(([k])=>k.includes('boom')||k.includes('kra_02')),platforms:['kra_00','kra_05','kra_09','kra_13','kra_20','kra_14','stopien_1','stopien_2'].map(name=>({name,frame:events.moving.get(name).motion.frame,active:objects.get(events.moving.get(name).id)?.activatedTick})),requests:[...events.requests]};}
  function step(held=new Set()){
    const tick=p.tick;
    // Full source event programs and particle group order, with all groups
    // visible. This is intentionally not a native-camera/RNG parity claim.
    events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
    combat.beginTick();pickups.beginTick({tick,held,sceneId:'level.08'});
    p.update({held},{move:(from,to,player,context)=>{
      const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
      fallRecovery.update({position:r.floorProbePosition,floorFound:Number.isFinite(r.floorHeight),noGravity:context.noGravity});
      contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    if(p.grounded)objects.markHeroStand(p.groundObject);
    combat.finishTick();pickups.finishTick();camera.update({held},p);enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:5500});events.particleScheduler.updateRender(tick,p,enemies.actors);
    minY=Math.min(minY,p.position.y);
    if(p.health!==lastHealth){changes.push({...sample('change'),playerEvents:p.events,enemies:enemies.events.map(e=>({type:e.type,actor:e.actor?.name,power:e.power,applied:e.applied}))});lastHealth=p.health;}
    if(!(tick&7))samples.push(sample('sample'));
  }
  function wait(ticks){for(let t=0;t<ticks&&p.health>0&&p.fallTicks===0&&p.position.y>-920;t++)step();}
  function face(target,{tolerance=650,maxTicks=300}={}){
    let reached=false,t=0,h=new Set(),headingError=null,reason=null;
    for(;p.health>0&&p.fallTicks===0&&p.position.y>-920;t++){
      if(t%cadence===0){
        if(!p.grounded){reason='ground support lost during alignment';break;}
        const dx=target[0]-p.position.x,dz=target[1]-p.position.z;
        if(Math.hypot(dx,dz)<.001){reason='alignment target coincides with player';break;}
        const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535;headingError=((desired-p.yawUnits)<<16)>>16;
        if(Math.abs(headingError)<=tolerance){reached=true;break;}
        if(t>maxTicks){reason='alignment duration exceeded';break;}
        h=new Set([headingError<0?'turnLeft':'turnRight']);
        controlSamples.push({tick:p.tick,kind:'face',target,headingError,grounded:p.grounded,keys:[...h],forwardCounter:p.directionDelay.forward});
      }
      step(h);
    }
    milestones.push({...sample('face'),target,tolerance,reached,elapsed:t,headingError,reason});return reached;
  }
  function walk(target,{jump=false,jumpTicks=72,punch=false,maxTicks=800,radius=22,land=false}={}){
    let reached=false,t=0,h=new Set();
    for(;t<maxTicks&&p.health>0&&p.fallTicks===0&&p.position.y>-920;t++){
      if(t%cadence===0){
        const dx=target[0]-p.position.x,dz=target[1]-p.position.z,distance=Math.hypot(dx,dz);
        if(distance<radius&&(!land||p.grounded)){reached=true;break;}
        const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;h=new Set();
        if(distance>=radius&&Math.abs(delta)<4096)h.add('forward');if(distance>=radius&&delta<-650)h.add('turnLeft');if(distance>=radius&&delta>650)h.add('turnRight');if(jump&&t<jumpTicks)h.add('jump');if(punch)h.add('punch');controlSamples.push({tick:p.tick,kind:'walk',target,distance,headingError:delta,grounded:p.grounded,keys:[...h],forwardCounter:p.directionDelay.forward,position:{...p.position},yaw:p.yawUnits});
      }
      step(h);
    }
    milestones.push({...sample('walk'),target,jump,land,reached,elapsed:t});return reached;
  }
  enemies.initialize(p);events.start();
  // Reconstruct detached observations in this new CPU instance only.
  objects.restore(observed.objects);
  for(const q of observed.proxies){const a=scene.proxyActors.get(q.name);if(!a)continue;if(a.data.motions.length)a.animation.set(q.motion);Object.assign(a,{frame:q.frame,playing:q.playing,reverse:q.reverse,complete:false});a.mesh.visible=q.visible;}
  for(const q of observed.moving){const a=events.moving.get(q.name);if(a){Object.assign(a.motion,q.motion);a.visible=q.visible;}}
  for(const q of observed.zones)if(events.zones.has(q.name))Object.assign(events.zones.get(q.name),q);
  events.events.variables=new Map(planning.scriptState.variables);events.events.tick=planning.scriptState.tick;events.events.queue=structuredClone(planning.scriptState.queue);events.random.state=planningSeed;
  Object.assign(p,observed.playerPhysics,planning.playerAnimation,planning.playerMovement);
  p.position={...observed.playerPhysics.position};p.previousPosition={...p.position};p.sampledFlags=new Set(observed.playerPhysics.sampledFlags);
  p.inputState=structuredClone(planning.playerInput.state);p.inputPreviousPosition={...planning.playerInput.previousPosition};p.directionDelay={...planning.playerInput.directionDelay};p.stationary=planning.playerInput.stationary;p.animationBreak=planning.playerInput.animationBreak;
  p.surfaceFlags=planning.playerInput.surfaceFlags;
  for(const k of ['health','coins','gloves','lives','checkpoints','deathTicks','fallTicks'])p[k]=observed.state[k];p.yawUnits=observed.state.yawUnits;p.restorePhase(observed.playerPhase);sliding.restore(observed.sliding);
  for(const q of observed.pickups)if(pickups.items[q.index])Object.assign(pickups.items[q.index],q);
  enemies.restore(observed.enemies);camera.restore(planning.camera);
  const extraPath=`evidence/browser/level08-course1-${observation}-extra-state.json`;let extra=null;if(fs.existsSync(extraPath)){extra=json(extraPath);Object.assign(p,extra.playerMovement);}
  events.render(p.tick-1);scene.updateCollisionWorld();lastHealth=p.health;minY=p.position.y;
  milestones.push(sample('observed-pose-cpu-reconstruction'));
  const targets=[[-104,600],[-200,800],[-200,900],[-239,1120],[-239,1250],[-455,1450],[-455,1521],[-455,1610],[-554,1840],[-554,1946],[-554,2050],[-665,2300],[-700,2480],[-700,2700],[94,1587],[1184,2202]];
  for(const [x,z] of targets){const f=world.floorAt({x,y:2000,z},{above:0,objectMask:0});floorSamples.push({x,z,y:f?.y,owner:f?.object,normal:f?.normal});}
  let legs=['west','westedge','edgelate','bank','bankstairs'].includes(variant)?[
    {target:[-180,600],punch:true,radius:14},{target:[-200,825],jump:true,land:true},{wait:24},
    {target:[-239,1170],jump:true,land:true},{wait:24},{target:[-455,1521],jump:true,land:true},{wait:24},
    {target:[-554,1946],jump:true,land:true},{wait:24},{target:[-665,2320],jump:true,land:true}
  ]:[];
  if(['westedge','edgelate','bank','bankstairs'].includes(variant)){legs.splice(3,0,{target:[-210,920],radius:10});legs.splice(6,0,{target:[-285,1275],radius:10});legs.splice(9,0,{target:[-485,1625],radius:10});legs.splice(12,0,{target:[-590,2065],radius:10});}
  if(['edgelate','bank','bankstairs'].includes(variant))legs[3].target=[-210,960];
  if(observation==='kra05')legs.splice(0,3);
  if(variant==='bankstairs')legs.push({target:[-660,2410],radius:10},{target:[-700,2520],jump:true,land:true},{wait:24},{target:[-700,2720],jump:true,land:true},{wait:24});
  if(observation==='westbank'){legs=variant==='ramp'?[{target:[-620,2420],radius:12},{target:[-600,2510],radius:12},{target:[-600,2580],radius:12},{target:[-600,2680],radius:12}]:[{target:[-660,2420],radius:10},{target:[-700,2520],jump:true,land:true},{wait:24},{target:[-700,2720],jump:true,land:true},{wait:24}];}
  if(observation==='upperbank')legs=[[-700,2795],[-642,2972],[-515,3180],[-400,3300],[-230,3309],[-27,3292],[98,3208],[264,3070],[346,2944],[500,2900],[700,2850],[850,2750],[1000,2600],[1050,2500]].map((target,i)=>({target,punch:i<9,radius:18}));
  if(observation==='upperbank'&&['islandsouth','maingate'].includes(variant))legs.splice(9,4,...[[350,2800],[500,2750],[700,2750],[850,2700],[1000,2600]].map(target=>({target,radius:18})));
  if(variant==='maingate')legs.push({target:[1184,2280],jump:true,land:true},{wait:24},{target:[1300,2070],radius:10},{target:[1440,1900],jump:true,land:true},{wait:24},{target:[1500,1810],radius:10},{target:[1670,1650],jump:true,land:true},{wait:24},{target:[1770,1610],radius:10},{target:[1925,1485],jump:true,land:true},{wait:24},{target:[2080,1475],radius:18});
  if(observation==='maingate')legs=[{target:[2190,1475],radius:10},{target:[2380,1470],jump:true,land:true},{wait:24},{target:[2420,1510],radius:10},{target:[2670,1555],jump:true,land:true},{wait:24},{target:[2815,1590],radius:10},{target:[3055,1640],jump:true,land:true},{wait:24},{target:[3230,1670],radius:10},{target:[3490,1715],jump:true,land:true},{wait:24},{target:[3540,1720],radius:10},{target:[3740,1725],jump:true,land:true},{wait:24},{target:[3830,1755],radius:10},{target:[3980,1810],jump:true,land:true},{target:[4130,1840],punch:true},{target:[4230,1940],punch:true,radius:10},{target:[4430,2020],jump:true,land:true},{wait:24},{target:[4510,2100],radius:10},{target:[4710,2190],jump:true,land:true},{target:[4790,2280],punch:true}];
  if(observation==='kra27')legs=[{target:[3830,1755],radius:10},{target:[3945,1680],jump:true,land:true},{target:[4050,1700],punch:true},{target:[4130,1840],punch:true},{target:[4230,1940],punch:true,radius:10}];
  if(observation==='kra27'&&variant==='penguinfist')legs=[{target:[3830,1755],radius:10},{target:[3925,1825],jump:true,land:false,radius:8},{target:[4070,1830],punch:true},{target:[4230,1940],punch:true,radius:10}];
  if(observation==='kra26')legs=[{target:[4430,2020],jump:true,land:true},{target:[4500,2090],radius:10},{target:[4620,2160],jump:true,land:false,radius:10},{target:[4780,2225],punch:true},{target:[4800,2340],punch:true}];
  if(observation==='easternshore')legs=[[4840,2460],[4915,2630],[5120,2810],[5200,2920],[5350,3040],[5470,3206],[5572,3383],[5698,3544],[5845,3687],[5900,3910],[6120,4050],[6200,4130],[6410,4280],[6555,4320],[6710,4340]].map(target=>({target,punch:true,radius:20}));
  if(observation==='gap')legs=[{target:[6410,4280],jump:true,land:true},{target:[6670,4340],radius:12},{target:[6775,4350],radius:10},{target:[7065,4540],jump:true,land:true},{wait:24}];
  if(observation==='gap'&&variant==='stepjump')legs=[{target:[6410,4280],jump:true,land:true},{target:[6530,4330],radius:10},{target:[6790,4350],jump:true,land:true},{target:[6860,4420],radius:10},{target:[7065,4540],jump:true,land:true},{wait:24}];
  if(observation==='gap'&&variant==='stepclimb')legs=[{target:[6410,4280],jump:true,land:true},{target:[6530,4330],radius:10},{target:[6790,4350],jump:true,land:true},{target:[6860,4420],radius:10},{target:[7070,4600],jump:true,land:true},{wait:24}];
  if(variant==='stepmargin')legs=[{target:[6575,4330],radius:8},{target:[6860,4420],jump:true,land:true,radius:10},{target:[7070,4600],jump:true,land:true},{wait:24}];
  if(variant==='pillars')legs=[{target:[7150,4660],radius:8},{target:[7160,4860],jump:true,land:true},{target:[7190,4960],radius:8},{target:[7290,5190],jump:true,land:true},{wait:24}];
  if(variant==='step2')legs=[{target:[7240,5300],radius:8},{target:[7110,5560],jump:true,land:true,radius:10},{target:[6970,5790],jump:true,land:true},{target:[6970,5870],radius:8},{target:[6970,6060],jump:true,land:true},{wait:24}];
  if(variant==='stalactites')legs=[[6900,6250],[6820,6520],[6780,6675],[6740,6820],[6700,6970],[6655,7110],[6610,7255],[6560,7400],[6505,7560]].map(target=>({target,punch:true,radius:18}));
  if(variant==='stal2')legs=[[6700,6970],[6655,7110],[6610,7255],[6560,7400],[6505,7560],[6460,7760],[6400,8000],[6360,8210]].map(target=>({target,punch:true,radius:18}));
  if(variant==='stalgap')legs=[{target:[6400,7980],radius:8},{target:[6360,8235],jump:true,land:true,radius:18},{wait:24}];
  if(variant==='bonusapproach')legs=[{target:[6280,8500],radius:12},{target:[6192,8528],radius:6},{target:[5870,8528],jump:true,land:true,radius:12}];
  if(variant==='bonuslate')legs=[{target:[6280,8500],radius:12},{target:[6187,8528],radius:4},{target:[5870,8528],jump:true,land:true,radius:12}];
  if(variant==='bonussouth')legs=[{target:[6300,8380],radius:14},{target:[6260,8530],radius:14},{target:[6190,8750],radius:14},{target:[6180,8835],radius:8},{target:[6150,9020],jump:true,land:true,radius:16},{target:[5970,9020],radius:12},{target:[5780,8940],jump:true,land:true,radius:12},{target:[5735,8840],radius:8},{target:[5850,8620],jump:true,land:true,radius:12},{target:[5870,8528],radius:12}];
  if(variant==='bonusaligned')legs=[{target:[6300,8380],radius:14},{target:[6260,8530],radius:14},{target:[6190,8750],radius:14},{target:[6180,8835],radius:8},{target:[6150,9020],jump:true,land:true,radius:16},{target:[5970,9020],radius:12},{target:[5780,8940],jump:true,land:true,radius:12},{target:[5725,8895],radius:8},{target:[5745,8845],radius:8},{target:[5850,8620],jump:true,land:true,radius:12},{target:[5870,8528],radius:12}];
  if(variant==='bonustip16')legs=[{target:[5780,8940],jump:true,land:true,radius:12},{target:[5720,8875],radius:8},{target:[5732,8827],radius:4},{target:[5840,8615],jump:true,land:true,radius:12,lowerForwardCounter:16},{target:[5870,8528],radius:12}];
  if(variant==='returnmain')legs=[{target:[5950,8528],radius:10},{target:[6230,8540],jump:true,land:true,radius:18},{target:[6190,8750],radius:14},{target:[6180,8835],radius:8},{target:[6150,9020],jump:true,land:true,radius:16},{target:[6190,9170],punch:true,radius:18},{target:[6235,9340],punch:true,radius:18}];
  if(variant==='finalbridge')legs=[{target:[6100,9125],punch:true,radius:18},{target:[6080,9250],punch:true,radius:18},{target:[6180,9350],punch:true,radius:18},{target:[6330,9350],radius:10},{target:[6550,9410],jump:true,land:true,radius:18},{target:[6570,9420],radius:8},{target:[6830,9470],jump:true,land:true,radius:18},{target:[6890,9480],radius:8},{target:[7140,9535],jump:true,land:true,radius:18},{target:[7235,9545],radius:8},{target:[7485,9605],jump:true,land:true,radius:18},{target:[7620,9660],punch:true,radius:18}];
  if(variant==='secondspan')legs=[{target:[6970,9498],radius:6},{target:[7160,9535],jump:true,land:true,radius:18},{target:[7235,9545],radius:8},{target:[7485,9605],jump:true,land:true,radius:18},{target:[7620,9660],punch:true,radius:18}];
  if(variant==='lastregion')legs=[[7757,9735],[7953,9824],[8143,9925],[8324,10041],[8509,10151],[8595,10063],[8540,9857],[8625,9662],[8788,9524],[8984,9437],[9147,9297],[9304,9150],[9445,8990],[9646,8923],[9872,8581],[9861,8395],[9867,8207],[9896,8023],[10033,7676],[10163,7544],[10504,7390],[10838,7235],[10996,7136],[11182,7122]].map(target=>({target,punch:true,radius:18}));
  if(variant==='northjump')legs=[{target:[9710,8770],radius:8},{target:[9790,8610],jump:true,land:true,radius:14},...[[9872,8581],[9861,8395],[9867,8207],[9896,8023],[10033,7676],[10163,7544],[10504,7390],[10838,7235],[10996,7136],[11182,7122]].map(target=>({target,punch:true,radius:18}))];
  if(variant==='swingrun')legs=[{target:[9896,8023],radius:16},{target:[10033,7676],radius:18},...[[10163,7544],[10504,7390],[10838,7235],[10996,7136],[11182,7122]].map(target=>({target,punch:true,radius:18}))];
  if(variant==='swingjump')legs=[{target:[9896,8085],radius:10},{target:[10000,7830],jump:true,land:true,radius:18},{target:[10033,7676],radius:18},...[[10163,7544],[10504,7390],[10838,7235],[10996,7136],[11182,7122]].map(target=>({target,punch:true,radius:18}))];
  if(variant==='swing2jump')legs=[{target:[10230,7495],radius:8},{target:[10520,7390],jump:true,land:true,radius:18},{target:[10700,7315],radius:18}];
  if(variant==='swingescape')legs=[[10700,7315],[10838,7235],[10996,7136],[11182,7122]].map(target=>({target,radius:18}));
  if(variant==='swing1hitescape')legs=[{target:[10000,7830],land:true,radius:18},{target:[10033,7676],radius:18},{target:[10163,7544],radius:18}];
  if(variant==='swing2hitescape')legs=[{target:[10520,7390],land:true,radius:18},{target:[10700,7315],radius:18}];
  if(variant==='finalledge1')legs=[{target:[11380,7125],radius:10},{target:[11435,7110],radius:6},{target:[11670,7230],jump:true,land:true,radius:14},{target:[11850,7370],punch:true,radius:18},{target:[12000,7520],punch:true,radius:18},{target:[12100,7590],radius:8},{target:[12290,7810],jump:true,land:true,radius:14},{target:[12380,8040],punch:true,radius:18},{target:[12420,8300],punch:true,radius:18}];
  if(variant==='finalaligned')legs=[{target:[11320,7160],radius:10},{kind:'face',target:[11600,7315],tolerance:650,maxTicks:300},{target:[11390,7190],radius:6},{target:[11600,7315],jump:true,land:true,radius:14,lowerForwardCounter:16}];
  if(variant==='finalstage')legs=[{target:[11320,7160],radius:10},{kind:'face',target:[11600,7315],tolerance:650,maxTicks:300}];
  if(variant==='finalstagejump')legs=[{target:[11390,7190],radius:6},{target:[11600,7315],jump:true,land:true,radius:14,lowerForwardCounter:16}];
  if(variant==='sealbank')legs=[{target:[11850,7370],punch:true,radius:18},{target:[12000,7520],punch:true,radius:18},{target:[12100,7590],radius:8}];
  if(variant==='collapse1late')legs=[{kind:'face',target:[12360,7800],tolerance:650,maxTicks:300},{target:[12210,7655],radius:6},{target:[12360,7800],jump:true,land:true,radius:10,lowerForwardCounter:16}];
  if(variant==='collapse2bank')legs=[{target:[12400,7950],punch:true,radius:14},{target:[12430,8130],punch:true,radius:16},{target:[12470,8340],punch:true,radius:14}];
  if(variant==='collapse2recovery')legs=[{target:[12470,8340],punch:true,radius:14}];
  if(variant==='collapse2late')legs=[{kind:'face',target:[12640,8570],tolerance:650,maxTicks:300},{target:[12530,8400],radius:6},{target:[12640,8570],jump:true,land:true,radius:14,lowerForwardCounter:16}];
  if(variant==='collapse2walkrecovery')legs=[{target:[12530,8400],radius:6},{target:[12640,8570],radius:14}];
  if(variant==='lastsealapproach')legs=[{target:[12720,8800],radius:18},{target:[12820,9000],radius:18},{target:[12900,9160],punch:true,radius:18}];
  if(variant==='lastsealexit')legs=[{target:[12810,9350],punch:true,radius:18},{target:[12840,9600],punch:true,radius:18},{target:[12880,9820],punch:true,radius:18},{target:[12880,10090],radius:14}];
  if(variant==='penguinescape')legs=[{target:[4070,1830],punch:true},{target:[4230,1940],punch:true,radius:10}];
  if(variant==='eskimoescape')legs=[{target:[5120,2810],radius:20}];
  if(variant==='eskimojumpescape')legs=[{target:[5120,2810],jump:true,jumpTicks:72,land:true,radius:20},{target:[5200,2920],radius:20},{target:[5350,3040],radius:20},{target:[5470,3206],radius:20}];
  if(variant==='eskimoclear')legs=[[5120,2810],[5200,2920],[5350,3040],[5470,3206]].map(target=>({target,radius:20}));
  if(variant==='checkpoint9')legs=[{target:[1184,2280],jump:true,land:true,radius:18},{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300},{target:[1325,2335],radius:6},{target:[1484,2390],jump:true,land:true,radius:8},{target:[1644,2502],jump:true,land:true,radius:14},{target:[1715,2550],radius:6},{target:[1910,2655],jump:true,land:true,radius:14},{target:[2008,2679],radius:14},{wait:24}];
  if(variant==='checkpoint9geometry')legs=[{target:[1184,2280],jump:true,land:true,radius:18},{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300}];
  if(variant==='checkpoint9aligned')legs=[{target:[1184,2280],jump:true,land:true,radius:18},{target:[1260,2200],radius:10},{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300},{target:[1338,2265],radius:6},{target:[1484,2390],jump:true,land:true,radius:8},{target:[1644,2502],jump:true,land:true,radius:14},{target:[1700,2530],radius:6},{target:[1910,2655],jump:true,land:true,radius:14},{target:[2008,2679],radius:14},{wait:24}];
  if(variant==='checkpoint9small')legs=[{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300},{target:[1338,2265],radius:6},{target:[1484,2390],jump:true,land:true,radius:8}];
  if(variant==='checkpoint9medium')legs=[{kind:'face',target:[1644,2502],tolerance:650,maxTicks:300},{target:[1504,2404],radius:4},{target:[1644,2502],jump:true,land:true,radius:18}];
  if(variant==='checkpoint9collect')legs=[{kind:'face',target:[1910,2655],tolerance:650,maxTicks:300},{target:[1700,2530],radius:6},{target:[1910,2655],jump:true,land:true,radius:18},{target:[2008,2679],radius:14}];
  if(variant==='checkpoint9return')legs=[{kind:'face',target:[1644,2502],tolerance:650,maxTicks:300},{target:[1850,2620],radius:6},{target:[1644,2502],jump:true,land:true,radius:18},{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300},{target:[1590,2470],radius:6},{target:[1484,2390],jump:true,land:true,radius:8}];
  if(variant==='checkpoint9returnsmall')legs=[{target:[1700,2520],radius:6},{kind:'face',target:[1484,2390],tolerance:650,maxTicks:300},{target:[1680,2510],radius:4},{target:[1484,2390],jump:true,land:true,radius:8}];
  if(variant==='checkpoint9rejoin')legs=[{kind:'face',target:[1280,2220],tolerance:650,maxTicks:300},{target:[1468,2380],radius:4},{target:[1280,2220],jump:true,land:true,radius:18},{target:[1300,2070],radius:10},{target:[1440,1900],jump:true,land:true},{wait:24},{target:[1500,1810],radius:10},{target:[1670,1650],jump:true,land:true},{wait:24},{target:[1770,1610],radius:10},{target:[1925,1485],jump:true,land:true},{wait:24},{target:[2080,1475],radius:18}];
  const sensitivity=[];
  let ok=true;for(const leg of legs){if(leg.wait){wait(leg.wait);milestones.push(sample('wait'));continue;}if(leg.kind==='face'){if(!face(leg.target,leg)){ok=false;break;}continue;}if(leg.lowerForwardCounter!==undefined){const before=p.directionDelay.forward;p.directionDelay.forward=Math.min(before,leg.lowerForwardCounter);sensitivity.push({scope:'CPU-only controlled lower-speed operand sensitivity; not a live state change or exact-input replay',tick:p.tick,before,after:p.directionDelay.forward,target:leg.target});}if(!walk(leg.target,leg)){ok=false;break;}}
  const endFloor=[];for(let z=850;z<=1450;z+=25){const f=world.floorAt({x:-239,y:100,z},{above:0,objectMask:0});if(f)endFloor.push({x:-239,z,y:f.y,owner:f.object});}
  const floorGrid=[];if(variant==='checkpoint9geometry')for(let z=2180;z<=2360;z+=20)for(let x=1160;x<=1380;x+=20){const f=world.floorAt({x,y:-400,z},{above:0,objectMask:0});if(f)floorGrid.push([x,z,f.y,f.object]);}if(variant==='survey')for(let z=400;z<=4500;z+=50)for(let x=-1200;x<=5000;x+=50){const f=world.floorAt({x,y:100,z},{above:0,objectMask:0});if(f&&f.y>-780)floorGrid.push([x,z,f.y,f.object]);}
  results.push({floorGrid,endFloor,variant,cadence,planningSeed,extra,legs,sensitivity,controlSamples,controls:{turnDeadband:650,forwardCone:4096,arrivalDefault:22,jumpHeldTicks:72},ok,minY,end:sample('end'),floorSamples,actors:enemies.snapshot(),milestones,changes,samples,unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],zones:[...events.zones].map(([name,z])=>({name,enabled:z.enabled})),objectCount:[...objects.records.values()].filter(x=>x.visible&&!x.zoneHidden).length,variables:[...events.events.variables]});

}
const files=[base+'scenes/level.08.json','src/game/player.js','src/game/player-input-state.js','src/game/player-direction-delay.js','src/game/player-effects.js','src/game/collision.js','src/game/enemies.js','src/game/sliding.js','src/game/fall-recovery.js','src/scene-events.js','tools/plan_level08_continuation.mjs',observedPath,planningPath];
const report={scope:`Separate CPU-only hypothetical continuation from observed paused earned Level08 ${observation} tick${observed.tick},${observed.state.health}health. Full observed enemy AI/proxy/moving/object/zone state, player phase/animation/input and script queue are reconstructed in a new process. Particle states, GPU visibility, audio, some historical player/global state and browser input delivery are not an exact archive replay. Source groups run but all treated visible. NativeFallRecovery runs at the original local phase with scene sea and owner bounds. The planner stops on any positive fall counter or safety Y below-920; it does not simulate fade/retry. Dynamic region enable uses posed owner bounds and enemy zone callbacks. Earlier reports using Y-780 remain immutable conservative trials. No browser/GPU/save changes, no native playthrough or earned continuation claim.`,sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
const sourceBundle=process.env.KAO_PLANNING_SOURCE_BUNDLE??null,planningManifest=process.env.KAO_PLANNING_MANIFEST??null;
report.sourceBundle=sourceBundle;report.planningManifest=planningManifest;
const planningTag=process.env.KAO_PLANNING_TAG||sourceBundle?.replace(/^index-/,'').replace(/\.js$/,'')||'';if(planningTag&&!/^[A-Za-z0-9_-]+$/.test(planningTag))throw Error('Invalid planning tag');
report.planningTag=planningTag||null;
const out=`evidence/browser/level08-continuation-${observation}-${variant}-cadence${cadence}${planningTag?'-'+planningTag:''}.json`;
fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({out,...results[0],samples:undefined,actors:undefined,variables:undefined},null,2));
