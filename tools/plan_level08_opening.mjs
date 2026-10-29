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

const variant=process.argv[3]||'west',cadence=Number(process.argv[4]||5),planningSeed=Number(process.argv[5]||1),launchZ=Number(process.argv[6]||-600),launchX=Number(process.argv[7]||120);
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
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onWorldAttack:()=>{
    for(const o of findWorldMeleeTargets(p,[...objects.records.values()],{extraRadius:p.attackExplodeRange})){
      if(!(o.runtimeFlags&1))objects.activate(o,{flags:0x200,tick:p.tick});o.heroHit=true;
    }
  }});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:246,lives:2,gloves:0}});
  const samples=[],milestones=[],changes=[];let lastHealth=p.health,minY=p.position.y;
  function sample(tag){return {tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,frame:p.targetFrame,health:p.health,coins:p.coins,lives:p.lives,phase:p.capturePhase(),slide:sliding.snapshot(),grounded:p.grounded,groundObject:p.groundObject,groundMotion:p.groundMotion,inputState:{...p.inputState},variables:[...events.events.variables].filter(([k])=>k.includes('boom')||k.includes('kra_02')),platforms:['kladka_tnt_01','kladka_tnt_02','kra_00','kra_02','kra_05','kra_09'].map(name=>({name,frame:events.moving.get(name).motion.frame,active:objects.get(events.moving.get(name).id)?.activatedTick})),requests:[...events.requests]};}
  function step(held=new Set()){
    const tick=p.tick;
    // Full source event programs and particle group order, with all groups
    // visible. This is intentionally not a native-camera/RNG parity claim.
    events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
    combat.beginTick();pickups.beginTick({tick,held,sceneId:'level.08'});
    p.update({held},{move:(from,to,player,context)=>{
      const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
      contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    if(p.grounded)objects.markHeroStand(p.groundObject);
    combat.finishTick();pickups.finishTick();camera.update({held},p);enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:5500});events.particleScheduler.updateRender(tick,p,enemies.actors);
    minY=Math.min(minY,p.position.y);
    if(p.health!==lastHealth){changes.push({...sample('change'),playerEvents:p.events,enemies:enemies.events.map(e=>({type:e.type,actor:e.actor?.name,power:e.power,applied:e.applied}))});lastHealth=p.health;}
    if(!(tick&7))samples.push(sample('sample'));
  }
  function wait(ticks){for(let t=0;t<ticks&&p.health>0&&p.position.y>-780;t++)step();}
  function walk(target,{jump=false,jumpTicks=72,punch=false,maxTicks=800,radius=22,land=false}={}){
    let reached=false,t=0,h=new Set();
    for(;t<maxTicks&&p.health>0&&p.position.y>-780;t++){
      if(t%cadence===0){
        const dx=target[0]-p.position.x,dz=target[1]-p.position.z,distance=Math.hypot(dx,dz);
        if(distance<radius&&(!land||p.grounded)){reached=true;break;}
        const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16;h=new Set();
        if(distance>=radius&&Math.abs(delta)<4096)h.add('forward');if(distance>=radius&&delta<-650)h.add('turnLeft');if(distance>=radius&&delta>650)h.add('turnRight');if(jump&&t<jumpTicks)h.add('jump');if(punch)h.add('punch');
      }
      step(h);
    }
    milestones.push({...sample('walk'),target,jump,land,reached,elapsed:t});return reached;
  }
  enemies.initialize(p);events.start();scene.updateCollisionWorld();
  for(let t=0;t<800&&p.animation!=='stop';t++)step();milestones.push(sample('hypothetical-entry-settled'));
  const legs=variant==='east'?
    [{target:[launchX,launchZ],radius:8},{target:[100,-300],jump:true,land:true},{target:[296,116],jump:true,land:true},{target:[-104,450],jump:true,land:true}]:
    [{target:[launchX,launchZ],radius:8},{target:[100,-300],jump:true,land:true},{target:[0,-200],radius:6},{target:[-75,60],jump:true,land:true},{target:[-104,300],jump:true,land:true},{target:[-104,450]}];
  let ok=true;for(const leg of legs){if(!walk(leg.target,leg)){ok=false;break;}if(leg.jump)wait(24);}
  wait(60);
  results.push({variant,cadence,planningSeed,launchZ,launchX,legs,controls:{turnDeadband:650,forwardCone:4096,arrivalDefault:22,jumpHeldTicks:72,postJumpNeutralTicks:24,finalNeutralTicks:60},ok,minY,end:sample('end'),actors:enemies.snapshot(),milestones,changes,samples,unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],variables:[...events.events.variables]});

}
const files=[base+'scenes/level.08.json','src/game/player.js','src/game/player-input-state.js','src/game/player-direction-delay.js','src/game/player-effects.js','src/game/collision.js','src/game/enemies.js','src/game/sliding.js','src/scene-events.js','tools/plan_level08_opening.mjs'];
const report={scope:'Separate CPU-only hypothetical Level08 opening from authored spawn with current hashed runtime. Source player, independent phase, sliding/ledge, contacts, enemy geometry/AI/combat, pickup collection, moving/model-proxy collision, source camera and complete original SceneEvents programs. Source groups run but all treated visible. Fixed planning seed; historical process globals, GPU visibility, full initialization/reset archive, audio and browser key timing are not reproduced. Sea threshold -780 is a conservative planner stop, not simulated water death. No browser/GPU/save changes, no native playthrough or earned route claim.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),results};
const out=`evidence/browser/level08-opening-${variant}-cadence${cadence}-seed${planningSeed}-launch${launchX}_${launchZ}-pulse.json`;
fs.writeFileSync(out,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({out,...results[0],samples:undefined,actors:undefined,variables:undefined},null,2));
