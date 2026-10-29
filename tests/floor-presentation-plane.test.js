import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeVehicles} from '../src/game/vehicles.js';
import {NativePlayer} from '../src/game/player.js';
import {NativeHeroReflectionState} from '../src/game/reflections.js';

const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'),json=p=>JSON.parse(read(p));
const hero=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('decoded/charact/denis.win/anim3.def');
const board=json('public/assets/models/objects/decha/output.bin.json'),control=read('decoded/objects/decha/control.def');
async function preservedModule(name,expectedImports){
 const originalURL=new URL(`../src/game/${name}`,import.meta.url);let count=0;
 // Load exact preserved implementation, changing import resolution only.
 // Relative dependencies retain their original source-directory meaning;
 // package imports resolve through this workspace, without copying a tree.
 const source=read(`evidence/native/pd033-before/src/game/${name}`).replace(/(from\s*['"])([^'"]+)(['"])/g,(_match,head,spec,tail)=>{
  count++;return head+(spec.startsWith('.')?new URL(spec,originalURL).href:import.meta.resolve(spec))+tail;
 });
 assert.equal(count,expectedImports);
 return import(`data:text/javascript;base64,${Buffer.from(source).toString('base64')}`);
}
const oldWorld=(await preservedModule('collision.js',8)).TriangleWorld;
const oldVehicles=(await preservedModule('vehicles.js',5)).NativeVehicles;
//bodyStart (PD062 D2: 00469ed0 reads the pre-solver position) postdates the preserved module.
const planeOf=r=>r.floorPlane,withoutPlane=({floorPlane,bodyStart,...rest})=>rest;
const part={kind:'static',sourceOffset:1,positions:[-100,0,-100,100,0,-100,100,0,100,-100,0,100],indices:[0,2,1,0,3,2],types:[12,12]};
function worldCase(World,mode){
 const p=new NativePlayer(hero,definition,{initialAnimation:'stop',position:{x:0,y:15,z:0},coordinateZ:1});
 const world=new World(mode==='miss'?[]:[structuredClone(part)]),query=world.floorAt.bind(world);let calls=0,hit,tail;
 world.floorAt=(position,options)=>{calls++;hit=query(position,options);if(mode==='hit-without-plane')delete hit.plane;return hit;};
 const result=world.move({x:0,y:15,z:0},{x:0,y:14,z:0},p,{preGravityPosition:{x:0,y:15,z:0},noGravity:mode==='nogravity',noCollision:true,afterFloor:(_position,state)=>{tail=structuredClone(state);}});
 return{result,hit,calls,tail,physics:{groundNormalY:p.groundNormalY,groundMotion:p.groundMotion,groundObject:p.groundObject,position:p.position}};
}
test('PD033 actual TriangleWorld.move changes only presentation planes for processed misses and NoGravity',()=>{
 for(const mode of['miss','nogravity','hit','hit-without-plane']){
  const before=worldCase(oldWorld,mode),after=worldCase(TriangleWorld,mode);
  assert.deepEqual(withoutPlane(after.result),withoutPlane(before.result),`${mode} other move outputs`);
  assert.deepEqual(after.physics,before.physics);assert.deepEqual(after.tail,before.tail);assert.equal(after.calls,before.calls);
  if(mode==='miss'){assert.deepEqual(planeOf(after.result),[0,1,0,65536]);assert.equal(after.result.floorHeight,-Infinity);assert.equal(after.result.floorQueryFound,false);assert.equal(after.result.surfaceFlags,0);assert.equal(after.calls,1);}
  else if(mode==='nogravity'){assert.deepEqual(planeOf(after.result),[0,0,0,0]);assert.equal(after.calls,0);assert.equal(after.tail.plane,undefined);}
  else{assert.ok(after.hit);assert.strictEqual(planeOf(after.result),after.hit.plane);if(mode==='hit-without-plane')assert.equal(planeOf(after.result),undefined);}
  if(mode==='miss'||mode==='nogravity'){
   const reflection=new NativeHeroReflectionState();reflection.update({position:after.result.position,floorPlane:after.result.floorPlane,surfaceFlags:mode==='nogravity'?0x2000:after.result.surfaceFlags});assert.equal(reflection.enabled,false);
  }
 }
});
const selectedPlayerFields=p=>Object.fromEntries(['position','previousPosition','yawUnits','pitchUnits','rollUnits','health','grounded','floorHeight','surfaceMaterial','surfaceFlags','verticalVelocity','descending','groundNormal','groundNormalY','floorQueryFound','phase','drawPhase','sourceAnimation','sourceFrame','animation','targetFrame','events'].map(key=>[key,structuredClone(p[key])]));
function vehicleCase(Vehicles,mode){
 const p=new NativePlayer(hero,definition,{initialAnimation:'stop',position:{x:0,y:100,z:0},coordinateZ:1}),plane=[0,1,0,-100],queries=[];
 const floor=mode==='miss'?null:{y:100,normal:{x:0,y:1,z:0},surfaceFlags:12,...(mode==='hit-without-plane'?{}:{plane})};
 const placement={model:'decha',name:'board',sourceOffset:7,flags:0x2000,position:[0,100,0],rotationRaw:[0,0,0]};
 const v=new Vehicles(p,[placement],{models:{decha:board},definitions:{decha:control},floorAt:(position,options)=>{queries.push(structuredClone({position,options}));return floor;},sphereContacts:()=>[]});
 assert.equal(v.attach(7),true);if(mode==='nogravity')p.noGravity.add(p.animation);
 const returned=v.update({},{playerTick:true});
 return{p,v,floor,queries,returned,physics:selectedPlayerFields(p),vehicle:v.snapshot()};
}
test('PD033 actual NativeVehicles.update preserves all other motion query and cache outputs',()=>{
 for(const mode of['miss','nogravity','hit','hit-without-plane']){
  const before=vehicleCase(oldVehicles,mode),after=vehicleCase(NativeVehicles,mode);
  assert.deepEqual(after.physics,before.physics,`${mode} player physics`);assert.deepEqual(after.vehicle,before.vehicle,`${mode} vehicle state`);assert.deepEqual(after.queries,before.queries);assert.equal(after.returned,before.returned);assert.equal(after.queries.length,1);
  if(mode==='miss'){assert.deepEqual(after.p.floorPlane,[0,1,0,65536]);assert.equal(after.p.floorHeight,null);assert.equal(after.p.surfaceFlags,0);}
  else if(mode==='nogravity'){assert.deepEqual(after.p.floorPlane,[0,0,0,0]);assert.ok(after.floor,'Existing vehicle query remains outside this plane-only correction');}
  else{assert.strictEqual(after.p.floorPlane,after.floor.plane);if(mode==='hit-without-plane')assert.equal(after.p.floorPlane,undefined);}
 }
});
test('PD033 actual reset and skipped player or vehicle floor phases never fabricate a presentation plane',()=>{
 const p=new NativePlayer(hero,definition,{initialAnimation:'stop',position:{x:0,y:100,z:0}});assert.equal(p.floorPlane,null);
 const retained=[0,1,0,-88];p.floorPlane=retained;p.reset({x:0,y:100,z:0},0,'stop');assert.equal(p.floorPlane,null);
 for(const mode of[1,2]){
  p.floorPlane=retained;p.health=0;p.deathMode=mode;let calls=0;p.update({},{move:()=>{calls++;throw new Error('Hidden dead player must skip floor');}});assert.equal(calls,0);assert.strictEqual(p.floorPlane,retained);
 }
 const vcase=vehicleCase(NativeVehicles,'hit'),v=vcase.v;vcase.p.floorPlane=retained;vcase.p.health=0;const count=vcase.queries.length;
 v.update({},{playerTick:true});assert.equal(vcase.queries.length,count);assert.strictEqual(vcase.p.floorPlane,retained);
 v.update({},{playerTick:true});assert.equal(vcase.queries.length,count);assert.strictEqual(vcase.p.floorPlane,retained);
});
