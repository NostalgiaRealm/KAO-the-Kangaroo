/** One Level28 CPU fall candidate from unmodified authored entry. No browser,
 * Wine, saves or product edits. Prepared against index-Cw89kEZO.js. */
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
import {nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {nativePlayerCollision} from '../src/game/native-player-collision.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativePlayerFallVoice} from '../src/game/player-fall-voice.js';

const base=path.resolve('public/assets'),output='evidence/browser/level28-fall-candidate-Cw89kEZO-strafe1400.json';
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const sources={},sha=data=>crypto.createHash('sha256').update(data).digest('hex');
function read(relative){const name=path.join(base,relative),bytes=fs.readFileSync(name);sources[name]=sha(bytes);return bytes.toString();}
const json=relative=>JSON.parse(read(relative));
const data=json('scenes/level.28.json'),model=json('models/charact/denis.win/output.bin.json'),definition=read('text/charact/denis.win/anim3.def');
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
scene.updateCollisionWorld=()=>{
  world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);
  for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));
};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(model,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});
Object.assign(p,{coins:0,lives:3,gloves:0,checkpoints:0,nextCheckpointTick:125});p.world=world;
events.player=p;new NativePlayerFallVoice(p,{sounds,sea:scene.sea});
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
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random,campaign:{coins:0,lives:3,gloves:0}});
enemies.initialize(p);events.start();scene.updateCollisionWorld();

//Source geometry survey supports one left-side corridor. Include the actual
//body solver, not only downward support: the authored rear is a sloped wall.
const survey=[];
for(const x of[2860,2880,2900])for(let z=4400;z>=3825;z-=25){
 const point={x,y:-132,z},hit=world.floorAt(point,{above:50,objectMask:9}),body=nativePlayerCollision(world,point,{...point,z:z+2});
 survey.push({position:point,floor:hit?.y??null,owner:hit?.object??null,bodyOffset:Math.hypot(body.position.x-x,body.position.z-z),contacts:body.contacts.map(c=>c.item.sourceOffset)});
}
const rear={x:data.spawn.position[0],y:-132,z:4600},rearBody=nativePlayerCollision(world,rear,{...rear,z:4598});
const samples=[],milestones=[],keyChanges=[];let stopReason=null,minimumHealth=100,minRosicaDistance=Infinity,wallContacts=0;
const sample=tag=>({tag,tick:p.tick,position:{...p.position},yaw:p.yawUnits,source:p.sourceAnimation,target:p.animation,sourceFrame:p.sourceFrame,targetFrame:p.targetFrame,
 phase:p.capturePhase(),grounded:p.grounded,floorQueryFound:p.floorQueryFound,floorHeight:Number.isFinite(p.floorHeight)?p.floorHeight:null,health:p.health,fallTicks:p.fallTicks,
 cachedControls:{...p.cachedControls},directionDelay:{...p.directionDelay},cameraKill:p.cameraKillLatched,cameraKill2:p.cameraKill2Latched,voice:p.fallVoice.capture(),voiceActive:p.fallVoice.active});
function step(held){
 const tick=p.tick;
 events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();
 combat.beginTick();pickups.beginTick({tick,held,sceneId:data.id,zones:[...events.zones.values()]});
 p.update({held,pressed:new Set(),released:new Set()},{move:(from,to,player,context)=>{
  contacts.beforeMove(to);const result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
   effects.applySurface({...surface,position});context.beforeFloorTail?.(position,surface);
  }});
  fallRecovery.update({position:result.floorProbePosition,floorFound:result.floorQueryFound,noGravity:context.noGravity});
  const contact=contacts.process(result.contacts,{position:to,grounded:result.grounded,tick});result.vehicleCandidate=contact.vehicleCandidate;contacts.afterMove(result.position);
  wallContacts+=result.contacts.filter(c=>Math.abs(c.item.normal.y)<.8).length;return result;
 },beforeInput:()=>{combat.consumeAttacks(p.events);pickups.collectQuarter();}});
 combat.finishTick();pickups.finishTick();camera.update({held},p);
 enemies.update(p,{tick,freezeTicks:pickups.stepEnemyFreeze(),culling:true,farClip:Number(data.config['fog.max'])});
 events.electricity.consume(enemies.events,p);events.particleScheduler.updateRender(tick,p,enemies.actors);sounds.update(tick);
 const rosica=enemies.actors.find(a=>a.name.toLowerCase()==='rosica0');if(rosica)minRosicaDistance=Math.min(minRosicaDistance,Math.hypot(p.position.x-rosica.position.x,p.position.z-rosica.position.z));
 minimumHealth=Math.min(minimumHealth,p.health);if(!(tick&3))samples.push(sample('tick'));
 if(p.health<100)stopReason='damage';else if(events.requests.length)stopReason='scene transition';else if(p.fallTicks>125)stopReason='fall retry window';
 else if(![p.position.x,p.position.y,p.position.z].every(Number.isFinite))stopReason='nonfinite';
}
function leg(name,held,limit,done){
 keyChanges.push({tick:p.tick,name,held:[...held]});let elapsed=0;
 while(elapsed<limit&&!stopReason&&!done()){step(held);elapsed++;}
 milestones.push({...sample(name),elapsed});return done();
}
const authoredEntry=sample('authored entry');
leg('wait opening',new Set(),300,()=>p.tick>=300);
const reachedSide=leg('Z left until X<=2890',new Set(['strafeLeft']),1400,()=>p.position.x<=2890);
if(!reachedSide&&!stopReason)stopReason='left corridor timeout';
leg('release settle64',new Set(),64,()=>false);
if(!stopReason&&(p.position.x<2840||p.position.x>2910))stopReason='outside surveyed corridor';
leg('ArrowUp until fall voice',new Set(['forward']),500,()=>p.animation==='fly'&&p.fallVoice.active);
keyChanges.push({tick:p.tick,name:'release at first voice',held:[]});milestones.push(sample('stop'));
const paths=['src/game/player.js','src/game/collision.js','src/game/native-player-collision.js','src/game/camera.js','src/game/player-fall-voice.js','src/game/player-effects.js','src/game/player-input-state.js','src/game/player-control-cache.js','src/game/player-contacts.js','src/game/fall-recovery.js','src/scene-events.js','src/object-state.js','src/animation.js','tools/plan_level28_fall.mjs'];
for(const file of paths)sources[file]=sha(fs.readFileSync(file));
const report={scope:'ONE hypothetical CPU route from authored Level28 entry, Cw89kEZO preparation. Actual startup scripts, moving/proxy transforms, body collision, player phase/input/cache, enemy AI, camera and logical fall voice. No browser, Wine, saves, earned progression or audible output. Fixed RNG1 and all particle groups visible; this is not native runtime parity. Stop at first fall voice/damage/transition; no full death/return simulation.',
 bundle:'index-Cw89kEZO.js',sources,authoredEntry,initScript:data.scripts.prog_ini,runScript:data.scripts.prog_run,
 rearWall:{query:rear,position:rearBody.position,contacts:rearBody.contacts.map(c=>({owner:c.item.sourceOffset,normal:c.item.normal.toArray()}))},survey,
 result:{ok:!stopReason&&p.animation==='fly'&&p.fallVoice.active,stopReason,minimumHealth,minRosicaDistance,wallContacts,end:sample('end')},milestones,keyChanges,samples,
 unsupported:[...events.events.unsupported],pendingEnemies:[...enemies.pending],requests:events.requests};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,result:report.result,milestones,unsupported:report.unsupported},null,2));

