import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Scene,Color,Object3D} from 'three';
import {NativePlayer} from '../src/game/player.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {TriangleWorld} from '../src/game/collision.js';
import {floorVehicleCandidate} from '../src/vehicle-visuals.js';
import {SceneEvents} from '../src/scene-events.js';
import {EnemyRandom} from '../src/game/enemies.js';
import {compareBoarding} from '../tools/compare_vehicle_boarding_cache.mjs';
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const evidence=json('evidence/native/vehicle-boarding-cache-emulated.json'),hero=json('public/assets/models/charact/denis.win/output.bin.json'),board=json('public/assets/models/objects/decha/output.bin.json');
const definition=read('decoded/charact/denis.win/anim3.def'),control=read('decoded/objects/decha/control.def');
function make(coordinateZ=1){const p=new NativePlayer(hero,definition,{initialAnimation:'stop',position:{x:0,y:100,z:0},coordinateZ});
 const placement={model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[0,100,0],rotationRaw:[0,0,0]};
 const v=new NativeVehicles(p,[placement],{models:{decha:board},definitions:{decha:control},floorAt:q=>({y:q.y,surfaceFlags:12,normal:{x:0,y:1,z:0}}),sphereContacts:()=>[]});return {p,v};}

test('original attachment retains control cache and floor/body acquisition have distinct dispatcher boundaries',()=>{
 assert.equal(evidence.cases.length,45);
 for(const c of evidence.cases){assert.deepEqual(c.native.beforeAttach,c.native.afterDirectAttach,c.name);assert.equal(c.native.afterDirectAttachVelocity,-3.25,c.name);
  const first=c.native.rows[0].trace,attach=first.findIndex(x=>x.call==='attach'),body=first.findIndex(x=>x.call==='body'),input=first.findIndex(x=>x.call==='input');
  if(c.boarding==='body'){assert.ok(attach>body);if(c.phase===4)assert.ok(input>attach);}
  if(c.boarding==='floor'){assert.ok(attach>first.findIndex(x=>x.call==='floor'));assert.equal(body,-1);}
  for(const row of c.native.rows){const calls=row.trace.map(t=>t.call);assert.equal(calls.includes('cache'),calls.includes('input'));if(calls.includes('cache'))assert.ok(calls.indexOf('cache')>calls.indexOf('vehicle-hero-animation'));}
 }
});
test('540 actual player/vehicle cache, phase and animation rows match original boarding boundaries exactly',()=>{
 const result=compareBoarding();assert.equal(result.rows.length,540);assert.equal(result.mismatches,0,JSON.stringify(result.rows.filter(r=>!r.exact).slice(0,3)));
});
test('stored controls survive between-wrap profile changes and attachment; the next graph computes their replacement',()=>{
 for(const z of [1,-1]){const {p,v}=make(z);p.phase=1;p.sourceAnimation=p.animation='jmp2';p.directionDelay.forward=16;p.multipliers=[1,1,1,1];p.sampledFlags=new Set(['FORW','TRNR','STRR']);p.refreshControlCache();
  const before={...p.cachedControls};p.verticalVelocity=-3.25;v.attach(7);assert.equal(p.verticalVelocity,-3.25);assert.deepEqual(p.cachedControls,before);
  p.sampleInputs=()=>new Set(['FORW','TRNR','STRR']);p.recordFloorInput=()=>{};
  for(let i=0;i<3;i++){p.update({});assert.deepEqual(p.cachedControls,before);}
  p.update({});assert.deepEqual(p.cachedControls,{turn:317,forward:Math.fround(1.15),strafe:0});assert.equal(p.animation,'decha.enter');
 }
});
test('real TriangleWorld floor boarding skips ordinary body spheres and runs vehicle motion before same-wrap input',()=>{
 for(const coordinateZ of [1,-1]){
  const {p,v}=make(coordinateZ),objects=new Map([[1,{runtimeFlags:0,flags:0}],[7,{runtimeFlags:16,flags:0x2000}]]);
  const quad=(id,y,type)=>({sourceOffset:id,kind:id===7?'proxy':'static',positions:[-100,y,-100,100,y,-100,100,y,100,-100,y,100],indices:[0,2,1,0,3,2],polygons:[[0,3,2,1]],faceIndices:[0,0],types:[type,type]});
  const world=new TriangleWorld([quad(1,99,12),quad(7,100,0)],256,{objectStates:objects});p.tick=100;p.phase=4;let result,atInput;
  p.update({held:new Set(['forward'])},{move:(from,to,player,context)=>{
   result=world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{surface.floorVehicleCandidate=floorVehicleCandidate(player,surface,objects,world);assert.equal(surface.floorVehicleCandidate,7);context.beforeFloorTail(position,surface);}});return result;
  },beforeInput:()=>{atInput={position:{...p.position},attached:!!v.active};}});
  assert.equal(result.bodyCollisionRan,false);assert.deepEqual(result.contacts,[]);assert.deepEqual(atInput,{position:{x:0,y:99,z:-3*coordinateZ},attached:true});
  assert.equal(p.animation,'decha.enter');assert.equal(p.phase,1);assert.equal(p.health,100);
 }
});
test('body attachment occurs after resolved position and does not run the already-completed vehicle motion phase twice',()=>{
 for(const coordinateZ of [1,-1]){const {p,v}=make(coordinateZ);p.tick=100;p.phase=4;let atInput;
  p.update({held:new Set(['forward'])},{move:()=>({position:{x:30,y:110,z:40*coordinateZ},floorHeight:100,bodyCollisionRan:true,collisionSucceeded:true,vehicleCandidate:7}),beforeInput:()=>{atInput={...p.position};}});
  assert.deepEqual(atInput,{x:0,y:100,z:0});assert.equal(p.animation,'decha.enter');assert.equal(v.active.heroAnimation.targetFrame,1);assert.equal(p.phase,1);
 }
});
test('a same-tick floor boarding obstacle preserves attach/destroy notifications once after fatal detach',()=>{
 const {p,v}=make();p.phase=4;p.tick=100;v.sphereContacts=()=>[{sourceOffset:9,faceIndex:0,type:0x40}];
 p.update({},{move:(_from,to,_player,context)=>{const surface={floorHeight:100,surfaceFlags:12,floorVehicleCandidate:7};context.beforeFloorTail(to,surface);context.afterFloor(to,surface);return {position:to,floorHeight:100,bodyCollisionRan:false};}});
 assert.equal(v.active,null);assert.equal(p.health,0);assert.equal(p.deathMode,2);
 assert.deepEqual(p.events.filter(e=>e.type.startsWith('vehicle-')).map(e=>e.type),['vehicle-attach','vehicle-destroy']);
 p.update({});assert.deepEqual(p.events.filter(e=>e.type.startsWith('vehicle-')),[]);
});
test('native reset/archive load clear cached controls; component replay restores them separately',()=>{
 for(const b of evidence.boundaries){const cleared=b.enabled&&b.modelLoaded;assert.deepEqual(b.cache,cleared?{turn:0,forward:0,strafe:0}:{turn:196,forward:Math.fround(2.3),strafe:Math.fround(-.8)});}
 const {p}=make(),scene={difficulty:2,data:{zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}},scene:new Scene(),proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new Object3D()}};
 scene.scene.background=new Color(0);const events=new SceneEvents(scene);events.player=p;p.cachedControls={turn:196,forward:Math.fround(2.3),strafe:Math.fround(-.8)};
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));assert.equal(Object.hasOwn(native,'playerControlCache'),false);
 p.cachedControls={turn:7,forward:8,strafe:9};events.restore(native);assert.equal(p.cachedControls.turn,7);events.restore(replay);assert.deepEqual(p.cachedControls,replay.playerControlCache);
 p.reset(p.position);assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0});
});
