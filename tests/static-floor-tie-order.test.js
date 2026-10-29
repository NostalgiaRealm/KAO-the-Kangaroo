import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';

const read=p=>JSON.parse(fs.readFileSync(p)),sha=p=>createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const native=read('evidence/native/static-floor-tie-dispatch-original-20261026.json');
const q=native.cases[0],scenePath='public/assets/scenes/menu.json',scene=read(scenePath);
const point={x:q.nativePosition[0],y:q.nativePosition[1],z:-q.nativePosition[2]};
const describe=items=>items.map(t=>[t.sourceOffset,t.faceIndex]);

test('PD024 full static menu query returns original plane and flags without reordering nearby',()=>{
 for(const p of[scenePath,'extracted/world/menu/map-win.bin','recovered-source/inputs/installed-kao.exe/kao.exe'])assert.equal(sha(p),native.inputs[p]);
 const parts=scene.collisions.filter(p=>p.kind==='static'),world=new TriangleWorld(parts,256,{objectStates:new NativeObjectStates(scene,{difficulty:2})});
 assert.equal(parts.length,47);assert.equal(parts.reduce((n,p)=>n+p.polygons.length,0),1091);
 for(const owner of native.owners){assert.equal(world.objectStates.get(owner.sourceOffset).runtimeFlags,owner.runtimeFlags);assert.ok(owner.preparedBoundsEqual);}
 const options={above:q.above,objectMask:q.objectMask},before=world.nearby(point,0,options),large=[...world.large];
 const oldFirst=before.find(t=>nativeFloorHit(t,point,q.nativeMaximum)?.y===q.height);
 assert.equal(oldFirst.sourceOffset,6088);assert.equal(oldFirst.faceIndex,6);
 const hit=world.floorAt(point,options),plane=[q.plane[0],q.plane[1],-q.plane[2],q.plane[3]];
 assert.equal(hit.y,q.height);assert.equal(hit.object,q.selected.owner);assert.equal(hit.category,q.category);assert.equal(hit.normalY,plane[1]);
 assert.deepEqual(hit.plane,plane);assert.deepEqual(hit.normal,{x:plane[0],y:plane[1],z:plane[2]});assert.equal(hit.surfaceFlags,q.selectedFaceType);
 assert.equal(hit.support,null);assert.ok(!Object.keys(hit).some(k=>/order|selectedItem/i.test(k)));
 assert.deepEqual(world.nearby(point,0,options),before);assert.deepEqual(world.large,large);
 assert.deepEqual(describe(world.nearby(point,0,options)),describe(before));
});

function square(owner,half,height=5,marked=true){
 const part={kind:'static',name:'controlled-square',sourceOffset:owner,positions:[-half,height,half,-half,height,-half,half,height,-half,half,height,half],
  indices:[2,1,0,2,0,3],polygons:[[3,2,1,0]],faceIndices:[0,0],planes:[[0,1,0,-height],[0,1,0,-height]],types:[64,64]};
 if(!marked)delete part.polygons;
 return part;
}
const p={x:0,y:10,z:0};

test('PD024 marked static ties use source insertion while higher floors retain priority',()=>{
 const world=new TriangleWorld([square(100,1),square(200,4096)]),before=world.nearby(p,0);
 assert.equal(before[0].sourceOffset,200);assert.equal(world.large.length,2);
 assert.equal(world.floorAt(p).object,100);
 assert.deepEqual(world.nearby(p,0),before);
 assert.equal(new TriangleWorld([square(100,1,6),square(200,4096,5)]).floorAt(p).object,100);
 assert.equal(new TriangleWorld([square(100,1,5),square(200,4096,6)]).floorAt(p).object,200);
 //Input order is authoritative; do not sort numeric owner labels instead.
 assert.equal(new TriangleWorld([square(300,1),square(100,4096)]).floorAt(p).object,300);
});

test('PD024 equal-height ties preserve first hit when either contender is unmarked',()=>{
 for(const [smallMarked,largeMarked]of [[false,false],[false,true],[true,false]]){
  const world=new TriangleWorld([square(100,1,5,smallMarked),square(200,4096,5,largeMarked)]);
  assert.equal(world.nearby(p,0)[0].sourceOffset,200);
  assert.equal(world.floorAt(p).object,200,`small=${smallMarked}, large=${largeMarked}`);
 }
});

test('PD024 an unmarked higher winner cannot retain an earlier marked ordinal',()=>{
 //Actual grid order: marked large5, unmarked large6, marked small6. The
 //unmarked higher hit must remain when the equal marked contender arrives.
 const world=new TriangleWorld([square(100,1,6),square(200,4096,5),square(300,4096,6,false)]);
 assert.deepEqual([...new Set(world.nearby(p,0).map(t=>t.sourceOffset))],[200,300,100]);
 assert.equal(world.floorAt(p).object,300);
});
