/** Optional bonus planning in a separate CPU world; never touches live saves. */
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
import {NativePickups} from '../src/game/pickups.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {SceneEvents} from '../src/scene-events.js';
import {createObservedRouteController} from './observed_route_controller.mjs';

const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p));
const offset=Number(process.argv[2]??77),cadence=Number(process.argv[3]??5),variant=process.argv[4]??'square';
const readyTick=Number(process.argv[5]??121);
if(!(offset>=65&&offset<=100)||!Number.isInteger(cadence)||cadence<1||cadence>16)throw Error('Expected square offset65..100 and cadence1..16');
if(!['square','sweep','wide'].includes(variant))throw Error('Expected square, sweep or wide candidate');
if(!Number.isInteger(readyTick)||readyTick<121||readyTick>300)throw Error('Expected observed entry readiness tick121..300');
const data=json('public/assets/scenes/bonus.08.json'),survey=json('evidence/browser/bonus08-source-survey.json');
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('public/assets/text/charact/denis.win/anim3.def');
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const enemies=new NativeEnemies(data.enemies,{models:new Map(),definitions:new Map(),coordinateZ:-1,difficulty:2});
const scene={data,difficulty:2,scene:new Scene(),proxyActors:new Map(),enemies,objectStates:objects,collisionWorld:world,sky:{object:new Object3D()},props:{...data.config},sea:{active:false}};
scene.scene.background=new Color(0);
const colliders=[];
for(const placement of data.proxies){
 const d=json(`public/assets/models/objects/${placement.model.toLowerCase()}/output.bin.json`),geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute(d.mesh.positions,3));
 const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.visible=Boolean(placement.flags&2)&&!(placement.flags&64);
 const animation=new ModelAnimation(d,mesh);animation.apply();const actor={data:d,mesh,animation,sourceOffset:placement.sourceOffset,flags:placement.flags,frame:0,playing:false,reverse:false,complete:false};scene.proxyActors.set(placement.name.toLowerCase(),actor);scene.scene.add(mesh);colliders.push({actor,collider:new NativeProxyCollision(d,placement)});
}
scene.updateCollisionWorld=()=>{world.setMotionTransforms(scene.events.transforms,2);scene.scene.updateMatrixWorld(true);for(const {actor,collider} of colliders)world.updateDynamicPart(collider.update(actor.animation.vertices,actor.mesh.matrixWorld));};
const events=new SceneEvents(scene,{deferStart:true});events.random.state=1;
const p=new NativePlayer(hero,definition,{position:{x:data.spawn.position[0],y:data.spawn.position[1],z:data.spawn.position[2]},yawUnits:data.spawn.rotationRaw[1],coordinateZ:-1,random:events.random});events.player=p;
p.health=80;p.coins=0;p.lives=2;
scene.vehicles=new NativeVehicles(p,data.proxies,{models:new Map(),definitions:new Map(),difficulty:2,sceneId:data.id});
new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
const effects=new NativePlayerEffects(p,{difficulty:2});scene.playerEffects=effects;
const contacts=new NativePlayerContacts(p,{objects,activate:(id,o)=>objects.activate(id,o),hurt:(n,o)=>effects.hurt(n,o)});
const pickups=new NativePickups(p,data.bonuses,{difficulty:2,random:events.random});
const rows=[],changes=[];let lastHealth=p.health;
const sample=()=>({tick:p.tick,mode:'playing',scene:data.id,grounded:p.grounded,state:{...p.position,yawUnits:p.yawUnits,health:p.health,coins:p.coins,lives:p.lives,animation:p.animation,frame:p.targetFrame,fallTicks:p.fallTicks},phase:p.capturePhase(),directionDelay:{...p.directionDelay},inputState:{...p.inputState},rootScale:p.rootScale,iceInertia:[...p.iceInertia],surfaceMaterial:p.surfaceMaterial,requests:[...events.requests]});
function step(held){
 const tick=p.tick;events.particleScheduler.updateSimulation(tick,p,enemies.actors);events.update(tick,p);scene.updateCollisionWorld();pickups.beginTick({tick,held,sceneId:data.id});
 p.update({held},{move:(from,to,player,context)=>{
  const r=world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}});
  contacts.process(r.contacts,{position:to,grounded:r.grounded,tick});return r;
 },beforeInput:()=>pickups.collectQuarter()});
 pickups.finishTick();events.particleScheduler.updateRender(tick,p,enemies.actors);
 if(p.health!==lastHealth){changes.push(sample());lastHealth=p.health;}
 if(!(tick&7))rows.push(sample());
}
enemies.initialize(p);events.start();scene.updateCollisionWorld();
// Authored material1 immediately selects ice after enter. Neutral ice roots
// keep moving; waiting for stop would silently waste most of the opening.
while(p.tick<300&&p.animation==='enter')step(new Set());
if(p.tick>readyTick)throw Error('Requested readiness precedes end of authored enter');
while(p.tick<readyTick)step(new Set());
const groups=[30,24,18,0,54,48,42,36,6,12],steps=[];
for(const first of groups){
 const {center}=survey.groups.find(g=>g.first===first);
 for(const [x,z] of [[-1,-1],[1,-1],[1,1],[-1,1],[-1,-1]])steps.push({kind:'walk',target:[center[0]+x*offset,center[1]+z*offset],radius:8,maxTicks:1000,group:first});
}
if(['sweep','wide'].includes(variant))steps.splice(0,steps.length,...[
 [-440,900],[-100,1050],[200,1050],[650,950],[1050,550],[1050,-500],
 [650,-1050],[150,-1050],[-250,-1050],[-900,-800],[-1000,-400],[-1000,400],
 [-650,900],[-200,900],[-100,500],[-100,-400],[300,-450],[450,-950],[450,800]
].map(target=>({kind:'walk',target,radius:80,maxTicks:1000})));
if(variant==='wide'){
 steps[17].target=[420,-950];steps[18].target=[420,800];
 // On ice, neutral waits keep moving. This final line continues into the
 // outer wall away from the TNT zones while the original timer expires.
 steps.push({kind:'walk',target:[420,1180],radius:80,maxTicks:1000},{kind:'wait',ticks:7200});
}
const config={scene:data.id,steps,turnDeadband:350,forwardCone:2048,maxObservationGapTicks:cadence,stopOnDamage:true,minimumY:-850,requiresGrounded:false};
const before=sample(),controller=createObservedRouteController(config,before),mapping={ArrowUp:'forward',ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight',Space:'jump',ControlLeft:'punch'};
let steering,held=new Set(),reason='time budget exceeded';const milestones=[];
// Dispatch the original deadline tick itself before checking the request.
// Stopping with p.tick===7200 leaves that tick's script queue unprocessed.
while(p.tick<=7200){
 if((p.tick-before.tick)%cadence===0){steering=controller.update(sample());milestones.push(...steering.milestones);if(steering.done){reason=steering.reason;break;}held=new Set(steering.keys.map(k=>mapping[k]));}
 step(held);if(events.requests.length){reason='script return requested';break;}
}
const inputs=['public/assets/scenes/bonus.08.json','evidence/browser/bonus08-source-survey.json','src/game/player.js','src/game/player-input-state.js','src/game/player-ice.js','src/game/collision.js','src/game/player-effects.js','src/game/pickups.js','src/game/vehicles.js','src/scene-events.js','tools/observed_route_controller.mjs','tools/plan_bonus08_coins.mjs'];
const sourceBundle=process.env.KAO_PLANNING_SOURCE_BUNDLE??null;
const report={scope:'CPU-only bonus.08 candidate from authored spawn with80health/zero coin counter and planning seed1. Actual player, material1 inertia, pickup query, static/posed-proxy collision and original scene programs. No native/browser/profile access or live state writes. No camera/audio/native-process-global parity; particle groups treated visible. Coin count is local planning inventory, not an earned campaign save.',sourceBundle,planningManifest:process.env.KAO_PLANNING_MANIFEST??null,sources:Object.fromEntries(inputs.map(path=>[path,crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex')])),variant,offset,cadence,config,before,reason,after:sample(),milestones,changes,uncollected:pickups.items.filter(i=>i.active).map(i=>i.index),unsupported:[...events.events.unsupported],pending:[...scene.vehicles.pending,...enemies.pending],rows};
const suffix=sourceBundle?`-${sourceBundle.slice(6,-3)}`:'';
report.readyTick=readyTick;
const output=`evidence/browser/bonus08-${variant}-${offset}-cadence${cadence}-readyice${readyTick===121?'':readyTick}-deadline${suffix}.json`;if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,reason,after:report.after,milestones:milestones.length,damageEvents:changes.length,remaining:report.uncollected,unsupported:report.unsupported,pending:report.pending},null,2));
