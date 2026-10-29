/** Authored-entry CPU study only. Execute via boss02_hypothetical_frozen.mjs. */
import fs from 'node:fs';
import path from 'node:path';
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
import {NativePlayerWaterEffects} from '../src/game/player-water-effects.js';
import {NativePlayerEffectEmitters} from '../src/game/player-effect-emitters.js';
import {NativePlayerBonePresentation} from '../src/game/player-bone-presentation.js';
import {NativeFallRecovery} from '../src/game/fall-recovery.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativeBosses} from '../src/game/bosses.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeCombat} from '../src/game/combat.js';
import {NativePickups} from '../src/game/pickups.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {observeBoss02} from './observe_boss02.mjs';
import {ObservedBoss02Candidate} from './observed_boss02_candidate.mjs';

const manifest=JSON.parse(fs.readFileSync(process.argv[2]));
const sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
if(path.resolve(manifest.workspace)!==process.cwd()||manifest.bundle!=='index-D7-wt8RR.js'||!['arena','fight'].includes(manifest.mode))throw Error('Frozen hypothetical workspace required');
for(const row of [...manifest.productSources,...manifest.toolSources]){
  if(path.resolve(row.path).indexOf(process.cwd()+'/')!==0||sha(fs.readFileSync(row.path))!==row.sha256)throw Error('Frozen source changed');
}
const assets={},read=relative=>{const bytes=fs.readFileSync(path.join(manifest.assetRoot,relative));assets[relative]=sha(bytes);return bytes.toString();};
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/boss.02.json'),objects=new NativeObjectStates(data);
const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const support=(x,z,y=340)=>{
  const hit=world.floorAt({x,y,z},{above:0});
  return hit?{x,z,y:hit.y,owner:hit.object,normalY:hit.normalY,material:(hit.surfaceFlags&60)>>>2}: {x,z,y:null};
};
const deckOwners=[33884,35582,36948];
const onDeck=q=>q.y!==null&&q.y>225&&q.y<232&&q.normalY>.98&&deckOwners.includes(q.owner);
const probes=[];
for(let x=7000;x<=8100;x+=25)for(let z=0;z<=1150;z+=25)probes.push(support(x,z));
const footprint=(x,z,radius=30)=>[[0,0],[-radius,0],[radius,0],[0,-radius],[0,radius]].every(([dx,dz])=>onDeck(support(x+dx,z+dz)));
const output={scope:manifest.scope,bundle:manifest.bundle,seed:manifest.seed,mode:manifest.mode,
  earned:false,campaignCompletionVerified:false,assets,deckOwners,
  arena:{probes,spawn:support(data.spawn.position[0],data.spawn.position[2]),boss:support(...[data.enemies[0].position[0],data.enemies[0].position[2]])},
  limitations:['Authored spawn and explicit seed, not an earned observation.','No physical audio, UI/render masks, browser input latency, persisted global history or campaign save dispatcher.',
    'Particle groups deliberately all visible; camera render culling is not reconstructed.','No lifecycle retries: stop on damage/fall or unsupported context.','Static floor survey omits transformed moving objects; fight simulation updates those transforms.']};
if(manifest.mode==='arena'){
  fs.writeFileSync(manifest.output,JSON.stringify(output,null,2)+'\n');
  console.log(JSON.stringify({output:manifest.output,mode:'arena',probes:probes.length,deckProbes:probes.filter(onDeck).length}));
}else{
  const model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
  const models=new Map(),definitions=new Map();
  for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
    models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
  }
  const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const scene={id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,
    collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{enabled:true,active:true,height:0}};
  scene.scene.background=new Color(0);const colliders=[];
  for(const placement of data.proxies){
    const d=json(`models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();
    geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
    const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);
    applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
    const animation=new ModelAnimation(d,mesh);animation.apply();
    const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};
    scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
  }
  scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);
    for(const {actor,collider}of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
  const events=new SceneEvents(scene,{deferStart:true});events.random.state=manifest.seed;
  let camera;
  const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},
    yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random,cameraFollow:true,isIdleBlocked:()=>!!camera?.lookTicks||!!p.idleVerticalBlocked});
  Object.assign(p,{coins:0,gloves:0,lives:0,checkpoints:0,world});events.player=p;
  p.bonePresentation=scene.playerBonePresentation=new NativePlayerBonePresentation(p,model,{random:events.random});
  camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,
    intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});scene.followCamera=camera;
  const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
  const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
  new NativePlayerWaterEffects(p,{random:events.random,sea:scene.sea,floorAt:(position,options)=>world.floorAt(position,options),spawn:r=>events.particleManager(r.classId).spawnEmitter(r)});
  new NativePlayerEffectEmitters(p,{difficulty:2,spawn:r=>events.particleManager(r.classId).spawnEmitter(r),remove:(id,classId,immediate)=>events.particleManager(classId).remove(id,immediate)});
  const fall=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].filter(o=>o.bounds&&!o.local).map(o=>({id:o.id,...o.bounds}))});
  const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
  enemies.floorAt=(position,a)=>world.floorAt(position,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,p));
  enemies.spawnParticle=r=>events.spawnNativeParticle(r);
  const bosses=new NativeBosses(enemies,p,{cameraPosition:()=>camera.fromNative(camera.smooth),floorAt:position=>world.floorAt(position,{above:0,objectMask:0})?.y,
    spawnParticle:enemies.spawnParticle,bossParticles:events.bossParticles,stunParticles:events.stunParticles,onExit:target=>events.requests.push({kind:'next',target})});scene.bosses=bosses;
  const combat=new NativeCombat(p,enemies,{coordinateZ:-1,onBossAttack:a=>bosses.attack(a),projectileBlocked:(position,radius)=>world.sphereBlocked(position,radius),gloveParticles:events.gloveSmoke});
  const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:0,lives:0,gloves:0}});
  const pending=()=>[...contacts.pending,...events.events.unsupported,...enemies.pending,...bosses.pending,...objects.pending,...events.electricity.pending];
  const observe=()=>({...observeBoss02({tick:p.tick,scene:data.id,mode:'playing',player:p,enemies,bosses,pending:pending(),coordinateZ:-1}),
    support:support(p.position.x,p.position.z,p.position.y+30),sliding:sliding.mode});
  const changes=[],samples=[],decisions=[];let lastPhase=null,lastHits=0;
  function step(held){
    const tick=p.tick;
    events.particleScheduler.updateSimulation(tick,p,enemies,{visible:()=>true});
    events.stunParticles.afterSimulationBatch(tick,p,{gameplay:true});events.gloveSmoke.afterSimulationBatch(tick,p);
    events.update(tick,p);scene.updateCollisionWorld();combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
    p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
      const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
        effects.applySurface({...surface,position});surface.floorVehicleCandidate=null;context.beforeFloorTail?.(position,surface);
      },afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);contacts.beforeMove(position);}});
      fall.update({position:result.floorProbePosition,floorFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
      const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);return result;
    },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
    if(p.grounded)objects.markHeroStand(p.groundObject);
    combat.finishTick();pickups.finishTick();camera.update({held},p);
    enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:Number(data.config['fog.max'])});
    events.particleScheduler.updateRender(tick,p,enemies,{visible:()=>true});
    const o=observe();if(o.phase!==lastPhase||o.hits!==lastHits){changes.push(o);lastPhase=o.phase;lastHits=o.hits;}
    if(!(tick&7))samples.push(o);
  }
  enemies.initialize(p);events.start();scene.updateCollisionWorld();output.initial=observe();
  const controller=new ObservedBoss02Candidate();let held=new Set(),reason='tick limit';
  for(let t=0;t<manifest.maxTicks;t++){
    const o=observe();
    if(o.player.health<100||o.player.deathTicks>0||o.player.fallTicks>0){reason='damage or fall';break;}
    if(pending().length){reason='pending subsystem';break;}
    if(events.requests.length){reason='hypothetical exit request';break;}
    if(p.grounded&&!footprint(p.position.x,p.position.z)){reason='left conservative central deck footprint';break;}
    if(t<300){held=new Set();}
    else if(t%4===0){const d=controller.update(o);decisions.push({tick:p.tick,...d});if(d.done){reason=d.reason;break;}held=new Set(d.held);}
    step(held);
  }
  Object.assign(output,{reason,final:observe(),hypotheticalExitRequested:events.requests.some(r=>r.kind==='next'),changes,samples,decisions,requests:events.requests});
  fs.writeFileSync(manifest.output,JSON.stringify(output,null,2)+'\n');
  console.log(JSON.stringify({output:manifest.output,reason,final:output.final}));
}
