import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {NativeDeathAngel} from '../src/game/death-angel.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p)),f=Math.fround;
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('public/assets/text/charact/denis.win/anim3.def'),angelModel=json('public/assets/models/charact/angel/output.bin.json');
const evidence=json('evidence/native/player-ice-emulated.json'),bodyCases=evidence.cases.filter(c=>c.active&&!c.angelActive);
const object=(a,z=1)=>({x:f(a[0]),y:f(a[1]),z:f(a[2])*z}),vector=(p,z=1)=>[p.x,p.y,p.z*z];
function configure(p,c){
 Object.assign(p,{position:object(c.position??[123.25,456.5,-789.75],p.coordinateZ),yawUnits:c.yaw??0,phase:c.phase??0,rootScale:c.rootScale??1,
  sourceAnimation:c.source??'ice',animation:c.target??c.source??'ice',sourceFrame:c.sourceFrame??0,targetFrame:c.targetFrame??1,
  blendFrames:c.blend??0,blendProgress:c.progress??0,iceInertiaActive:c.active??true,iceInertia:(c.inertia??[3,4,0]).map(f),surfaceAnimationMaterial:1,
  floorHeight:-Infinity,grounded:false,verticalVelocity:0,descending:false,multipliers:[0,0,0,0],sampledFlags:new Set()});
 p.noGravity.clear();return p;
}
const create=(c,z=1)=>configure(new NativePlayer(model,definition,{initialAnimation:'stop',coordinateZ:z}),c);

test('actual ordinary and dead NativePlayer root boundaries match24 native cases in both world conventions',()=>{
 let compared=0;
 for(const coordinateZ of [1,-1])for(const dead of [false,true])for(const c of bodyCases){
  const p=create(c,coordinateZ);if(dead){p.health=0;p.deathAngel=new NativeDeathAngel(p,angelModel);}
  let boundary;
  p.update({}, {move:(_from,_to,player,context)=>{boundary={position:vector(context.preGravityPosition,coordinateZ),inertia:[...player.iceInertia]};return {position:context.preGravityPosition,floorHeight:-Infinity,grounded:false};}});
  assert.deepEqual(boundary,{position:c.native.position,inertia:c.native.inertia},`${c.name}/z${coordinateZ}/dead${dead}`);
  assert.equal(p.quarterStep,false,'fixture uses explicit nonwrap local phase; graph/floor are outside this root comparison');compared++;
 }
 assert.equal(compared,96);
});

test('attached NativeVehicles uses the same native root operation before its distinct floor/displacement',()=>{
 const data=json('public/assets/scenes/level.10.json'),board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');let compared=0;
 for(const coordinateZ of [1,-1])for(const c of bodyCases){
  const p=create(c,coordinateZ),effects=new NativePlayerEffects(p);let boundary;
  const vehicles=new NativeVehicles(p,data.proxies,{models:{decha:board},definitions:{decha:control},floorAt:query=>{
   boundary={position:vector(query,coordinateZ),inertia:[...p.iceInertia]};return {height:-10000,surfaceFlags:12};
  },sphereContacts:()=>[],onSurface:surface=>effects.applySurface(surface)});
  assert.equal(vehicles.attach(vehicles.records[0].sourceOffset),true);configure(p,c);p.update();
  assert.deepEqual(boundary,{position:c.native.position,inertia:c.native.inertia},`${c.name}/z${coordinateZ}`);
  assert.equal(p.iceInertiaActive,true,'first valid nonice floor copies prior material1');assert.equal(p.surfaceAnimationMaterial,3);
  assert.equal(p.surfaceGrounded,false);assert.equal(p.health,100);compared++;
 }
 assert.equal(compared,48);
});

test('active angel moves the retained body vector separately and preserves native inactive-latch history',()=>{
 for(const coordinateZ of [1,-1])for(const c of evidence.cases.filter(c=>c.angelActive)){
  const p=create(c,coordinateZ);p.health=0;p.deathMode=2;
  const angel=new NativeDeathAngel(p,angelModel);p.deathAngel=angel;angel.active=true;angel.frame=c.angelFrame;angel.position=object([11,22,33],coordinateZ);
  p.update();assert.deepEqual(vector(p.position,coordinateZ),c.native.position,c.name);assert.deepEqual(vector(angel.position,coordinateZ),c.native.angelPosition,c.name);assert.deepEqual(p.iceInertia,c.native.inertia,c.name);
 }
});

test('real surface consumer matches all16 original floor/latch/noGravity vector boundaries',()=>{
 for(const c of evidence.boundaries.filter(c=>c.mode==='floor')){
  const p=create({active:true,inertia:[3,4,-5]});p.surfaceAnimationMaterial=c.previousMaterial1?1:5;if(c.noGravity)p.noGravity.add(p.animation);
  new NativePlayerEffects(p).applySurface({position:{x:0,y:c.height,z:0},floorHeight:c.found?0:-Infinity,surfaceFlags:c.material<<2});
  assert.deepEqual(p.iceInertia,c.native.inertia,c.name);assert.equal(p.iceInertiaActive,c.native.active,c.name);
 }
});

test('paired original root/floor sequence enters and leaves material1 without shifting the retained latch',()=>{
 for(const coordinateZ of [1,-1]){
  const p=create(evidence.surfaceSequence.initial,coordinateZ),effects=new NativePlayerEffects(p),angel=new NativeDeathAngel(p,angelModel);p.health=0;p.surfaceAnimationMaterial=0;
  //The source fixture repeats the same original motion keys/phase with a
  //controlled flat floor. It isolates state carry, not graph advancement.
  for(const row of evidence.surfaceSequence.samples){
   angel.beforePlayerTick(row.tick);assert.deepEqual(vector(p.position,coordinateZ),row.afterRoot.position,`root${row.tick}`);assert.deepEqual(p.iceInertia,row.afterRoot.inertia,`root vector${row.tick}`);
   const preFloor={...p.position};p.position.y=0;effects.applySurface({position:preFloor,floorHeight:0,surfaceFlags:row.material<<2});
   assert.deepEqual(vector(p.position,coordinateZ),row.afterFloor.position,`floor${row.tick}`);assert.deepEqual(p.iceInertia,row.afterFloor.inertia,`floor vector${row.tick}`);assert.equal(p.iceInertiaActive,row.afterFloor.active,`latch${row.tick}`);
  }
 }
});

test('fatal vehicle floor return still applies native previous-material latch and vector clearing',()=>{
 const data=json('public/assets/scenes/level.10.json'),board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');
 for(const previousMaterial of [1,3]){
  const p=create({active:true,inertia:[3,4,0],rootScale:0}),vehicles=new NativeVehicles(p,data.proxies,{models:{decha:board},definitions:{decha:control},floorAt:q=>({height:q.y,surfaceFlags:0}),onSurface:()=>assert.fail('fatal surface exits before damage callback')});
  vehicles.attach(vehicles.records[0].sourceOffset);configure(p,{active:true,inertia:[3,4,0],rootScale:0});p.surfaceAnimationMaterial=previousMaterial;p.update();
  assert.equal(p.health,0);assert.equal(vehicles.lastDetach.reason,'surface');assert.equal(p.surfaceAnimationMaterial,0);
  assert.equal(p.iceInertiaActive,previousMaterial===1);assert.deepEqual(p.iceInertia,previousMaterial===1?evidence.cases.find(c=>c.angelActive&&c.active).native.inertia:[0,0,0]);
 }
});

test('noGravity clears inertia after root even with isolated collision adapters lacking a surface consumer',()=>{
 for(const dead of [false,true]){
  const p=create(bodyCases[9]);p.noGravity.add(p.animation);if(dead){p.health=0;p.deathAngel=new NativeDeathAngel(p,angelModel);}
  p.update();assert.deepEqual(p.iceInertia,[0,0,0]);assert.equal(p.iceInertiaActive,true);
 }
});

test('component replay restores native vector, native-world omits it, and actual player archive/reset clears it',()=>{
 const p=create({active:true,inertia:[3,4,-5]}),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));assert.deepEqual(replay.playerIceInertia,[3,4,-5]);assert.equal(Object.hasOwn(native,'playerIceInertia'),false);
 p.iceInertia=[9,8,7];events.restore(replay);assert.deepEqual(p.iceInertia,[3,4,-5]);p.iceInertia=[9,8,7];native.playerIceInertia=[3,4,-5];events.restore(native);assert.deepEqual(p.iceInertia,[9,8,7]);
 const archive=captureNativePlayerArchive(p);assert.equal(Object.hasOwn(archive,'iceInertia'),false);restoreNativePlayerArchive(p,archive);assert.deepEqual(p.iceInertia,[0,0,0]);assert.equal(p.iceInertiaActive,false);
 p.iceInertia=[1,2,3];p.iceInertiaActive=true;p.reset(p.position);assert.deepEqual(p.iceInertia,[0,0,0]);assert.equal(p.iceInertiaActive,false);
});
