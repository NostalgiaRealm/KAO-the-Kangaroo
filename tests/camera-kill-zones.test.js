import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativeCamera,nativePlayerCameraTarget} from '../src/game/camera.js';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {NativePickups} from '../src/game/pickups.js';
import {NativeLifecycle} from '../src/game/lifecycle.js';
import {TriangleWorld} from '../src/game/collision.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {compareCameraKillZones,cameraKillFixturePlayer,cameraKillFixtureZones} from '../tools/compare_camera_kill_zones.mjs';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/camera-kill-zones-emulated.json'),model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const player=(coordinateZ=1)=>new NativePlayer(model,definition,{position:{x:0,y:0,z:0},initialAnimation:'stop',coordinateZ});
const flags=p=>[p.floorQueryFound,p.cameraKillLatched,p.cameraKill2Latched];
const quad=y=>({positions:[-100,y,-100,100,y,-100,100,y,100,-100,y,100],indices:[0,2,1,0,3,2],types:[0,0]});

test('all56 native target/admission cases agree exactly in both coordinate conventions',()=>{
 const result=compareCameraKillZones();assert.equal(result.comparisons,112);assert.equal(result.exact,112,JSON.stringify(result.rows.filter(r=>!r.exact)));
});

test('kill persists, kill2 pauses once, and both-name prefix can latch kill later',()=>{
 for(const coordinateZ of[1,-1])for(const sequence of evidence.latchSequences){
  const combined=sequence.name==='kill2-then-kill',type=combined?0x240:parseInt(sequence.name.split('type')[1],16);
  const p=cameraKillFixturePlayer({floorFound:0,position:combined?[0,100,0]:[0,0,0]},coordinateZ),zones=cameraKillFixtureZones([{type,min:[-10,-20,-30],max:[10,20,30]}],coordinateZ);
  for(let i=0;i<sequence.rows.length;i++){
   if(i){p.position=combined?{x:0,y:0,z:0}:{x:100,y:100,z:100*coordinateZ};if(!combined)p.floorQueryFound=true;}
   const result=nativePlayerCameraTarget(p,zones,60,200),expected=sequence.rows[i];
   assert.equal(result.allowEndpointSearch,expected.allowEndpointSearch,sequence.name);assert.equal(Number(p.cameraKillLatched),expected.kill);assert.equal(Number(p.cameraKill2Latched),expected.kill2);
   assert.deepEqual([result.target.x,result.target.y,result.target.z*coordinateZ].map(n=>n||0),expected.target);assert.equal(p.health,100);
  }
 }
});

test('real camera freezes endpoint but updates target/smoothing and detaches tracking; angel bypasses retained latches',()=>{
 for(const coordinateZ of[1,-1]){
  const p=player(coordinateZ),zone={name:'zone_kill',type:0,enabled:false,min:[-10,-20,-30],max:[10,20,30]},camera=new NativeCamera(p,{}, {coordinateZ,zones:[zone],isSafe:()=>true});
  camera.endpoint={x:400,y:500,z:600};camera.smooth={x:0,y:0,z:0};camera.scripted.active='fixture';
  camera.update({},p);assert.equal(p.cameraKillLatched,true);assert.equal(camera.scripted.active,null);assert.deepEqual(camera.endpoint,{x:400,y:500,z:600});assert.ok(camera.smooth.y>0);
  p.position.y=100;p.floorQueryFound=true;camera.update({},p);assert.equal(camera.target.y,160);assert.deepEqual(camera.endpoint,{x:400,y:500,z:600});
  p.deathAngel={active:true,cameraPosition:{x:100,y:200,z:300*coordinateZ}};camera.update({},p);
  assert.equal(camera.target.y,260);assert.equal(camera.originBase.y,400);assert.equal(camera.endpoint.y,210,'ordinary search resumes its10-unit height step');assert.equal(p.cameraKillLatched,true);assert.equal(p.health,100);
 }
});

test('real floor query distinguishes deep floor, miss and NoGravity retention across allfive original boundaries',()=>{
 for(const coordinateZ of[1,-1])for(const c of evidence.floorProducer){
  const p=player(coordinateZ),world=new TriangleWorld(c.found?[quad(c.height)]:[]);p.rootScale=0;p.grounded=false;p.floorQueryFound=!!c.previousFloorFound;p.noCollision.add('stop');if(c.noGravity)p.noGravity.add('stop');
  let queried=0;const floorAt=world.floorAt.bind(world);world.floorAt=(...args)=>{queried++;return floorAt(...args);};
  p.update({},world);assert.equal(Number(p.floorQueryFound),c.native.floorFound,JSON.stringify(c));assert.equal(Number(p.grounded),c.native.grounded);assert.equal(queried,c.noGravity?0:1);
 }
 const p=player();p.floorHeight=123;p.floorQueryFound=false;p.recordFloorInput(undefined);assert.equal(p.floorQueryFound,false,'retained floorHeight is not an executed query');
 p.floorQueryFound=true;p.recordFloorInput({floorHeight:-Infinity,floorQueryFound:true});assert.equal(p.floorQueryFound,true,'explicit result wins over tail-height metadata');
});

test('attached vehicle floor passes retain the same raw result across distance, miss and skipped NoGravity state',()=>{
 const board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');
 for(const found of[false,true])for(const noGravity of[false,true]){
  const p=player(),v=new NativeVehicles(p,[{name:'board',model:'decha',sourceOffset:7,flags:0x2000,position:[0,0,0],rotationRaw:[0,0,0]}],{
   models:{decha:board},definitions:{decha:control},floorAt:()=>found?{height:-1900,surfaceFlags:12}:null,sphereContacts:()=>[]});
  assert.equal(v.attach(7),true);p.rootScale=0;p.floorQueryFound=!found;if(noGravity)p.noGravity.add(p.animation);
  p.update();assert.equal(p.floorQueryFound,noGravity?!found:found);assert.equal(p.grounded,false);
 }
});

test('player prefix invokes fall voice before movement and current camera admission on ordinary, vehicle and dead paths',()=>{
 for(const path of['ordinary','vehicle','dead']){
  const p=player(),rows=[];p.fallVoice={update:tick=>rows.push(['voice',tick,p.cameraKill2Latched])};
  if(path==='vehicle')p.vehicles={active:{},update:()=>rows.push(['vehicle']),advanceQuarter(){},resetTransientPlayerAttachment(){}};
  if(path==='dead'){p.health=0;p.deathMode=2;}
  p.update({},{move:(_from,to)=>{rows.push(['floor']);return{position:to,floorHeight:-Infinity};}});
  assert.deepEqual(rows[0],['voice',0,false],path);
  nativePlayerCameraTarget(p,[{type:0x200,min:[-10,-20,-30],max:[10,20,30]}],60,200);assert.equal(p.cameraKill2Latched,true);
  p.update();assert.ok(rows.some(row=>row[0]==='voice'&&row[1]===1&&row[2]===true));
 }
});

function sceneFixture(p){
 const scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;return events;
}
test('component replay restores floor/latches/voice while native archive and real lifecycle reset clear only reset-owned state',()=>{
 const p=player(),events=sceneFixture(p);p.fallVoice={attempted:true,handle:7,update(){},reset(){this.attempted=false;},capture(){return{attempted:this.attempted,handle:this.handle};},restore(s){Object.assign(this,s);}};
 p.floorQueryFound=p.cameraKillLatched=p.cameraKill2Latched=true;const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
 assert.equal(Object.hasOwn(native,'playerCameraPolicy'),false);assert.equal(Object.hasOwn(native,'playerFallVoice'),false);
 p.floorQueryFound=p.cameraKillLatched=p.cameraKill2Latched=false;p.fallVoice.attempted=false;events.restore(replay);assert.deepEqual(flags(p),[true,true,true]);assert.equal(p.fallVoice.attempted,true);
 native.playerCameraPolicy={floorQueryFound:false,cameraKillLatched:false,cameraKill2Latched:false};native.playerFallVoice={attempted:false,handle:-1};events.restore(native);assert.deepEqual(flags(p),[true,true,true]);assert.equal(p.fallVoice.handle,7);assert.equal(p.fallVoice.attempted,true);
 const archive=captureNativePlayerArchive(p);restoreNativePlayerArchive(p,archive);assert.deepEqual(flags(p),[false,false,false]);assert.equal(p.fallVoice.attempted,false);assert.equal(p.fallVoice.handle,7);
 const pickups=new NativePickups(p,[]),life=new NativeLifecycle(p,pickups,{sceneId:'level.01',captureWorld:()=>events.capture({mode:'native-world'}),restoreWorld:s=>events.restore(s)});
 life.captureInitial();p.tick=160;life.captureInitialArchive();p.floorQueryFound=p.cameraKillLatched=p.cameraKill2Latched=true;p.fallVoice.attempted=true;p.health=0;p.deathTicks=501;
 assert.equal(life.update()[0].type,'respawn');assert.equal(p.tick,160);assert.deepEqual(flags(p),[false,false,false]);assert.equal(p.fallVoice.attempted,false);assert.equal(p.fallVoice.handle,7);
});
