import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {nativeLedgeFace,nativeLedgeQuery,NativePlayerLedge} from '../src/game/ledge.js';
import {NativePlayer} from '../src/game/player.js';import {TriangleWorld} from '../src/game/collision.js';
const vertices=[{x:-50,y:75,z:-20},{x:50,y:75,z:-20},{x:50,y:75,z:-100},{x:-50,y:75,z:-100}];
const floor={positions:vertices.flatMap(v=>[v.x,v.y,-v.z]),indices:[2,1,0,2,0,3],polygons:[[3,2,1,0]],types:[0x140,0x140],faceIndices:[0,0],kind:'static',sourceOffset:7};
test('ledge query uses marked source edge, finite projection and inclusive yaw limit',()=>{
 const query={x:0,y:70,z:-15},hit=nativeLedgeFace(vertices,0x140,query,0,30);
 assert.deepEqual(hit,{position:{x:0,y:75,z:-20},yawUnits:0,edge:0});
 assert.equal(nativeLedgeFace(vertices,0x40,query,0,30),null);
 assert.equal(nativeLedgeFace(vertices,0x140,{...query,x:51},0,30),null);
 assert.ok(nativeLedgeFace(vertices,0x140,query,16383,30));
 assert.ok(nativeLedgeFace(vertices,0x140,query,16384,30));
 assert.equal(nativeLedgeFace(vertices,0x140,query,16385,30),null);
});
test('prepared reflection reverses polygon winding but retains original per-edge bit',()=>{
 const world=new TriangleWorld([floor]);const hit=nativeLedgeQuery(world,{x:0,y:70,z:15},0,30);
 assert.equal(hit.sourceOffset,7);assert.equal(hit.edge,0);assert.deepEqual(hit.position,{x:0,y:75,z:20});
 assert.equal(nativeLedgeQuery(new TriangleWorld([{...floor,kind:'moving'}]),{x:0,y:70,z:15},0,30),null);
});
const modelPath=new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url),textPath=new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),available=fs.existsSync(modelPath)&&fs.existsSync(textPath);
test('native catch requires descending eligible pose, original clearance, then sets catch blend and owner break', {skip:!available},()=>{
 const model=JSON.parse(fs.readFileSync(modelPath)),text=fs.readFileSync(textPath,'utf8'),p=new NativePlayer(model,text,{coordinateZ:-1,initialAnimation:'jmp4'}),owner={runtimeFlags:0,activatedTick:-1},objects=new Map([[7,owner]]),world=new TriangleWorld([floor],256,{objectStates:objects}),ledge=new NativePlayerLedge(p,{world,objects});
 assert.equal(ledge.tryCatch(),false);p.edgeCatchAllowed=true;p.descending=false;assert.equal(ledge.tryCatch(),false);p.descending=true;
 assert.equal(ledge.tryCatch(),true);assert.equal(p.animation,'catch');assert.equal(p.blendFrames,2);assert.equal(p.targetFrame,0);assert.equal(p.yawUnits,0);assert.equal(p.edgeCatchAllowed,false);
 assert.ok(Object.values(ledge.correction).every(Number.isFinite));assert.equal(ledge.broken,false);owner.activatedTick=10;assert.equal(ledge.broken,true);
 p.sampleInputs({held:new Set()});assert.ok(p.sampledFlags.has('EDGEBREAK'));
 const saved=ledge.snapshot();ledge.reset();ledge.restore(saved);assert.deepEqual(ledge.snapshot(),saved);
});
