/** ONE controlled Level23 spawn-only push/jump fixture. Ordinary forward,
 * release and jump inputs; no browser/Wine/save/product edits. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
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
import {nativePlayerCollision} from '../src/game/native-player-collision.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativePushables} from '../src/game/pushables.js';
import {NativePlayerActionAudio} from '../src/game/player-action-audio.js';

const base=path.resolve('public/assets'),output=process.env.KAO_FIXTURE_OUTPUT??'evidence/browser/level23-action-audio-fixture-integration.json';
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex');
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name);sources[name]=sha(bytes);return bytes.toString();}
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/level.23.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
const originalScene=structuredClone(data),originalSpawn=structuredClone(data.spawn);
data.spawn.position=[35,-1017.19189453125,95];
data.spawn.rotationRaw[1]=16384;
assert.deepEqual({...data,spawn:originalSpawn},originalScene);
assert.deepEqual([data.spawn.rotationRaw[0],data.spawn.rotationRaw[2],data.spawn.enabled],[originalSpawn.rotationRaw[0],originalSpawn.rotationRaw[2],originalSpawn.enabled]);
const models=new Map(),definitions=new Map();
for(const e of data.enemies)if(e.enabledWin&&!models.has(e.id)){
  models.set(e.id,json(`models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`text/charact/${e.id}/enemy.def`));
}
// This initial section has no rideable object. Do not silently omit boarding
// if a different scene or asset revision is supplied later.
if(data.proxies.some(p=>p.flags&0x2000))throw Error('Rideable objects require a full vehicle adapter');
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
const sounds=new NativeSoundEvents(json('manifest.json').audio);
const scene={sounds,id:data.id,data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,
  collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{enabled:false,active:true,height:0}};
scene.scene.background=new Color(0);
scene.objectBounds=state=>{
  if(state.kind==='pushable')return scene.pushables?.records.get(state.id)?.bounds??state.bounds;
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
scene.pushables=new NativePushables(data,{isCollidable:r=>objects.collisionEnabled(r.id),isBlocked:r=>world.pushableBlocked(r)});
scene.updateCollisionWorld=()=>{
  const records=new Map(scene.events.transforms);
  for(const [id,r]of scene.pushables.records){records.set(id,{...r,previousMatrix:r.previousMatrix.clone()});r.previousMatrix.copy(r.matrix);}
  world.setMotionTransforms(records,2);scene.scene.updateMatrixWorld(true);
  for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));
};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;new NativePlayerActionAudio(p,{sounds});
const camera=new NativeCamera(p,data.config,{coordinateZ:-1,authoredState:data.authoredCamera,paths:data.scripts.cmapaths,zones:data.zones,
  intersectSegment:(a,b,o)=>nativeSegmentIntersection(world,a,b,o),isSafe:(a,b,r)=>world.cameraSafe(a,b,r,p.position)});
scene.followCamera=camera;
const sliding=new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
const fallRecovery=new NativeFallRecovery(p,{sea:scene.sea,objects:()=>[...objects.records.values()].flatMap(state=>{
  const bounds=scene.objectBounds(state);return bounds?[{id:state.id,...bounds}]:[];
})});
const contacts=new NativePlayerContacts(p,{objects,pushables:scene.pushables,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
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

// Only the selected straight heading, including body collision, is surveyed.
const survey=[],angle=data.spawn.rotationRaw[1]/65536*Math.PI*2;
for(let distance=0;distance<=240;distance+=20){
 const point={x:data.spawn.position[0]-Math.sin(angle)*distance,y:data.spawn.position[1],z:data.spawn.position[2]+Math.cos(angle)*distance};
 const hit=world.floorAt(point,{above:50,objectMask:9}),body=nativePlayerCollision(world,point,{...point,x:point.x+Math.sin(angle)*2,z:point.z-Math.cos(angle)*2});
 survey.push({distance,position:point,floor:hit?.y??null,owner:hit?.object??null,bodyOffset:Math.hypot(body.position.x-point.x,body.position.z-point.z),contacts:body.contacts.map(c=>c.item.sourceOffset)});
}
const samples=[],milestones=[],keyChanges=[],audioEvents=[];let stopReason=null,minimumHealth=100,wallContacts=0;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,source:p.sourceAnimation,target:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,
 blendFrames:p.blendFrames,blendProgress:p.blendProgress,phase:p.capturePhase(),grounded:p.grounded,floorQueryFound:p.floorQueryFound,floorHeight:Number.isFinite(p.floorHeight)?p.floorHeight:null,health:p.health,fallTicks:p.fallTicks,
 noGndFrames:p.noGndFrames,cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},cameraKill:p.cameraKillLatched,cameraKill2:p.cameraKill2Latched,pushActive:structuredClone(scene.pushables.active),pushBlocked:p.pushBlocked,pushOffset:[...scene.pushables.records.get(350040).offset],actionAudio:p.actionAudio.capture(),pushVoiceActive:p.actionAudio.pushActive});
function step(held){
 const tick=p.tick;
 events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
 combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
 p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
  const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
   effects.applySurface({...surface,position});context.beforeFloorTail?.(position,surface);
  },afterFloor:(position,surface)=>{context.afterFloor?.(position,surface);if(!p.actionAudio?.pushProcessed)contacts.beforeMove(position);}});
  fallRecovery.update({position:result.floorProbePosition,floorFound:result.floorQueryFound,noGravity:context.noGravity});
  const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);
  wallContacts+=result.contacts.filter(c=>Math.abs(c.item.normal.y)<.8).length;return result;
 },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
 combat.finishTick();pickups.finishTick();camera.update({held},p);
 enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:Number(data.config['fog.max'])});
 events.electricity.consume(enemies.events,p);events.particleScheduler.updateRender(tick,p,enemies.actors);sounds.update(tick);audioEvents.push(...sounds.drain().filter(e=>['engine/push','engine/impact'].includes(e.sample)||e.type!=='play'));
 minimumHealth=Math.min(minimumHealth,p.health);if(!(tick&3))samples.push(sample('tick'));
 if(p.health<100)stopReason='damage';else if(events.requests.length)stopReason='scene transition';else if(p.fallTicks>125)stopReason='fall retry window';
 else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite';
}
function leg(name,held,limit,done){
 keyChanges.push({tick:p.tick,name,held:[...held]});let elapsed=0;
 while(elapsed<limit&&!stopReason&&!done()){step(held);elapsed++;}
 milestones.push({...sample(name),elapsed});return done();
}
const fixtureEntry=sample('controlled fixture entry');
leg('wait opening',new Set(),300,()=>p.tick>=300);
if(!p.grounded||Math.abs(p.position.y-data.spawn.position[1])>1)stopReason='fixture support failed';
const pushed=leg('forward until cube moved16 units and push blend completed',new Set(['forward']),300,()=>scene.pushables.records.get(350040).offset[0]<=-16&&p.actionAudio.pushActive);
if(!pushed&&!stopReason)stopReason='cube push timeout';
leg('release until push pointer cleared and stop animation',new Set(),200,()=>!scene.pushables.active&&p.animation==='stop'&&!p.blendFrames);
const jumped=leg('jump until jmp4 descent',new Set(['jump']),160,()=>p.animation==='jmp4');
if(!jumped&&!stopReason)stopReason='jump descent timeout';
const landed=leg('release until noGnd target exits',new Set(),160,()=>!p.noGndAnimations.has(p.animation));
if(!landed&&!stopReason)stopReason='landing timeout';
leg('observe12 neutral ticks',new Set(),12,()=>false);
const paths=['src/game/player.js','src/game/collision.js','src/game/native-player-collision.js','src/game/camera.js','src/game/pushables.js','src/game/player-action-audio.js','src/main.js','src/game/vehicles.js','src/game/player-effects.js','src/game/player-input-state.js','src/game/player-control-cache.js','src/game/player-contacts.js','src/game/fall-recovery.js','src/scene-events.js','src/object-state.js','src/animation.js','tools/plan_level23_action_audio_fixture.mjs'];
for(const file of paths)sources[file]=sha(fs.readFileSync(file));
const report={scope:'ONE controlled Level23 spawn-only CPU fixture preparation from current action-audio product sources (hashes below). Source cube350040 on its authored support. All startup scripts execute fresh. Actual geometry/body collision, push rollback/commit, moving/proxy transforms, player phase/input/cache, enemy AI and camera. Logical push/impact producers attached; no browser, Wine, saves, audible output or native runtime parity. Fixed RNG1 and all particle groups visible. Only ordinary forward/release/jump inputs; bounded at first damage/transition/fall-recovery window.',
 bundle:null,sources,override:{url:'**/assets/scenes/level.23.json',changedFields:['spawn.position','spawn.rotationRaw[1]'],originalSpawn,fixtureSpawn:data.spawn,otherFieldsDeepEqual:true},fixtureEntry,initScript:data.scripts.prog_ini,runScript:data.scripts.prog_run,survey,
 result:{ok:!stopReason&&p.grounded&&scene.pushables.records.get(350040).offset[0]<=-16&&audioEvents.some(e=>e.type==='play'&&e.sample==='engine/push')&&audioEvents.some(e=>e.type==='play'&&e.sample==='engine/impact'),stopReason,minimumHealth,wallContacts,end:sample('end')},milestones,keyChanges,samples,audioEvents,
 unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,result:report.result,milestones,unsupported:report.unsupported},null,2));

