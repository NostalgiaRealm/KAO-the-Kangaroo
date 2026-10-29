import test from 'node:test';
import assert from 'node:assert/strict';
import { TriangleWorld } from '../src/game/collision.js';
import { Matrix4 } from 'three';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerWaterEffects} from '../src/game/player-water-effects.js';
import {NativeRandom} from '../src/game/pickups.js';
const floor = { positions: [-100, 0, -100, 100, 0, -100, 100, 0, 100, -100, 0, 100], indices: [0, 2, 1, 0, 3, 2] };
test('original-mesh collision adapter finds floors and preserves absence of floor past ledges', () => {
  const w = new TriangleWorld([floor]);
  assert.ok(w.move({ x: 0, y: 0, z: 0 }, { x: 0, y: -1, z: 0 }, { grounded: true }).floorHeight === 0);
  assert.equal(w.move({ x: 150, y: 0, z: 0 }, { x: 150, y: -1, z: 0 }, { grounded: true }).floorHeight, -Infinity);
});
test('native cylinder/cone adapter resolves wall and ceiling contacts', () => {
  const wall = { positions: [0,-100,-100,0,200,-100,0,200,100,0,-100,100], indices:[0,1,2,0,2,3] };
  const w = new TriangleWorld([wall]);
  const p = w.move({ x: 28, y: 0, z: 0 }, { x: 20, y: 0, z: 0 }, {});
  assert.ok(p.position.x >= 25 - 1e-8);
  const ceiling = { positions: [-100,100,-100,100,100,-100,100,100,100,-100,100,100], indices:[0,1,2,0,2,3],
    sourceOffset:1, polygons:[[0,1,2,3]], faceIndices:[0,0], types:[0x40,0x40] };
  const c = new TriangleWorld([ceiling]).move({ x:0,y:-20,z:0 },{ x:0,y:0,z:0 },{});
  assert.ok(c.ceiling); assert.equal(c.position.y, -2);
});
test('moving floors use local mesh transforms and carry an existing grounded contact', () => {
  const w = new TriangleWorld([{ ...floor, motionId: 7 }]);
  const record = { flags: 15, matrix: new Matrix4().makeTranslation(1000, 50, 0), previousMatrix: new Matrix4().makeTranslation(1000, 50, 0) };
  w.setMotionTransforms(new Map([[7, record]]));
  assert.equal(w.move({ x:0,y:0,z:0 }, { x:0,y:-1,z:0 }, { grounded:true }).floorHeight, -Infinity);
  const player = { grounded: true };
  assert.equal(w.move({ x:1000,y:50,z:0 }, { x:1000,y:49,z:0 }, player).floorHeight, 50);
  assert.equal(player.groundMotion, 7);
  record.previousMatrix.copy(record.matrix); record.matrix.makeTranslation(1010, 55, 0);
  w.setMotionTransforms(new Map([[7, record]]));
  const result = w.move({ x:1000,y:50,z:0 }, { x:1000,y:49,z:0 }, player);
  assert.deepEqual(result.position, { x:1010,y:55,z:0 });
});

test('native floor plane flags retain one-sided slopes, double-sided undersides and original plane height',()=>{
  const reversed={...floor,indices:[0,1,2,0,2,3],types:[0,0]};
  assert.equal(new TriangleWorld([reversed]).floorAt({x:0,y:10,z:0},{above:0}),null);
  const twoSided={...reversed,types:[0x80,0x80]};
  assert.equal(new TriangleWorld([twoSided]).floorAt({x:0,y:10,z:0},{above:0}).normalY,1);
  const cached={...floor,planes:[[0,1,0,-.125],[0,1,0,-.125]]};
  assert.equal(new TriangleWorld([cached]).floorAt({x:0,y:10,z:0},{above:0}).y,.125);
  const steep={positions:[-1,-100,-100,1,100,-100,1,100,100,-1,-100,100],indices:[0,2,1,0,3,2]};
  const result=new TriangleWorld([steep]).floorAt({x:0,y:10,z:0},{above:0});
  assert.ok(result&&result.normalY<.02,'native floor lookup does not discard steep support planes');
});
test('native floor caller mask0 includes noncollidable objects but still excludes zone/difficulty flags',()=>{
  let flags=1;const world=new TriangleWorld([{...floor,sourceOffset:5}],256,{objectStates:{get:()=>({runtimeFlags:flags})}});
  assert.equal(world.floorAt({x:0,y:0,z:0}),null);
  assert.ok(world.floorAt({x:0,y:0,z:0},{objectMask:0}));
  for(const bit of [32,64]){flags=bit;assert.equal(world.floorAt({x:0,y:0,z:0},{objectMask:0}),null);}
});
test('movement exposes the exact selected cached floor plane for the later reflection snapshot',()=>{
  const plane=[0,1,0,-.125],world=new TriangleWorld([{...floor,planes:[plane,plane],types:[0x2000,0x2000]}]);
  let selected;
  const result=world.move({x:0,y:1,z:0},{x:0,y:.5,z:0},{},{afterFloor:(_position,surface)=>{selected=surface;}});
  assert.deepEqual(selected.plane,plane);assert.equal(selected.surfaceFlags,0x2000);
  assert.strictEqual(result.floorPlane,selected.plane);assert.equal(result.surfaceFlags,0x2000);
  const absent=world.move({x:150,y:1,z:0},{x:150,y:.5,z:0},{});
  //PD033: an actual floor miss presents 45f4b0's [0,1,0,65536] sentinel.
  assert.deepEqual(absent.floorPlane,[0,1,0,65536]);assert.equal(absent.surfaceFlags,0);
});
test('vehicle floor mask excludes its owner and returns source owner flags and plane normal',()=>{const world=new TriangleWorld([{...floor,sourceOffset:5}],256,{objectStates:{get:()=>({runtimeFlags:0,flags:0x4000})}});const at={x:0,y:0,z:0};assert.equal(world.floorAt(at,{objectMask:24,ignoreOwner:5}),null);const hit=world.floorAt(at,{objectMask:24});assert.equal(hit.ownerFlags,0x4000);assert.deepEqual(hit.normal,{x:0,y:1,z:0});});
test('NoCollisionAnims skips body resolution and contacts for native ledge poses',()=>{
 const wall={positions:[0,-100,-100,0,200,-100,0,200,100,0,-100,100],indices:[0,1,2,0,2,3]};
 const result=new TriangleWorld([wall]).move({x:28,y:0,z:0},{x:20,y:0,z:0},{},{noCollision:true,noGravity:true});
 assert.deepEqual(result.position,{x:20,y:0,z:0});assert.deepEqual(result.contacts,[]);
});
test('fatal floor damage precedes water entry and skips the later body sphere',()=>{
 const wall={sourceOffset:2,positions:[0,-100,-100,0,200,-100,0,200,100,0,-100,100],indices:[0,1,2,0,2,3]},
  world=new TriangleWorld([{...floor,sourceOffset:1,damage:30},wall]);
 for(const [health,fatal]of[[20,true],[100,false]]){
  const p={position:{x:28,y:0,z:0},health,tick:4,yawUnits:0,coordinateZ:-1,config:{NoHurtTime:62}},effects=new NativePlayerEffects(p),spawn=[],water=new NativePlayerWaterEffects(p,{random:new NativeRandom(1),sea:{enabled:true,height:10},spawn:r=>spawn.push(r.classId)});
  const r=world.move(p.position,{x:20,y:0,z:0},p,{afterFloor:(position,surface)=>{assert.equal(surface.objectDamage,30);effects.applySurface({...surface,position});water.floor({position,surfaceFlags:surface.surfaceFlags});water.step(position);}});
  assert.equal(p.health,fatal?0:70);assert.equal(r.position.x===20,fatal);assert.deepEqual(spawn,fatal?[]:[25]);assert.equal(r.contacts.length===0,fatal);
 }
});
