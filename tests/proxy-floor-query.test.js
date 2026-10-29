import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4,Vector3,Triangle} from 'three';
import {nativeProxyFloorHeight} from '../src/proxy-floor-query.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';

const json=p=>JSON.parse(fs.readFileSync(p));
const original=json('evidence/native/proxy-floor-queries-original-20261026.json');
const geometry=json('evidence/native/proxy-collision-planes-original-20261026.json');
const prepared=([x,y,z])=>new Vector3(x,y,-z);
const bits=value=>new Uint32Array(new Float32Array([value]).buffer)[0];
const source=fs.readFileSync('evidence/native/PD019-before-20261026/src/game/collision.js','utf8');
const oldFunction=source.slice(source.indexOf('export function nativeFloorHit'),source.indexOf('\n}\n',source.indexOf('export function nativeFloorHit'))+2).replace('export ','');
const previousFloorHit=Function(`${oldFunction};return nativeFloorHit;`)();
function itemFor(shape,face){
 const normal=prepared(shape.nativePlanes[face]);
 return {triangle:new Triangle(...shape.faceIndices[face].map(index=>prepared(shape.nativeWorldVertices[index]))),normal,planeDistance:shape.nativePlanes[face][3],type:shape.faceTypes[face]};
}
function colliderFor(shape,flags=shape.placement.flags){
 const data=json(shape.modelPath),collider=new NativeProxyCollision(data,{...shape.placement,flags});
 const points=new Float32Array(shape.nativeWorldVertices.flatMap(v=>prepared(v).toArray()));
 return {collider,points,part:collider.update(points,new Matrix4())};
}
function assertResult(hit,q,label){
 assert.equal(hit!==null,q.accepted,label);
 if(q.accepted)assert.equal(bits(typeof hit==='number'?hit:hit.y),q.heightBits,label);
}

test('ordinary proxy floor helper matches2216 original queries and1595 accepted height bit patterns',()=>{
 assert.equal(original.queryCount,2216);assert.equal(original.acceptedCount,1595);
 for(const[path,hash]of Object.entries(original.inputs))assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),hash,path);
 let count=0,accepted=0;
 for(const c of original.cases){const shape=geometry.cases[c.inputCase];for(const q of c.queries){
  const item=itemFor(shape,q.face),value=nativeProxyFloorHeight(item.triangle,item.normal,item.planeDistance,prepared(q.nativePosition),q.maximumY);
  assertResult(value,q,`${c.inputCase}/${q.face}/${q.point}`);count++;accepted+=value!==null;
 }}
 assert.equal(count,2216);assert.equal(accepted,1595);
});

test('marked TriangleWorld per-face adapter matches all2216 queries without substituting floor arithmetic',()=>{
 let count=0,accepted=0;
 for(const c of original.cases){
  const shape=geometry.cases[c.inputCase],{part}=colliderFor(shape),world=new TriangleWorld([]),bucket=world.updateDynamicPart(part);
  for(const q of c.queries){
   const item=bucket.items[q.face];assert.equal(item.nativeProxyPlane,true);
   //The native receipt also isolates one already admitted face. Stub only
   //owner broadphase/competing faces, retaining production floorAt and item.
   world.nearby=()=>[item];
   const position=prepared(q.nativePosition),hit=world.floorAt(position,{above:q.maximumY-position.y});
   assertResult(hit,q,`${c.inputCase}/${q.face}/${q.point}`);count++;accepted+=hit!==null;
   if(hit){assert.equal(hit.object,shape.placement.sourceOffset);assert.equal(hit.support.face,q.face);assert.equal(hit.support.part,part.supportParts[q.face]);}
  }
 }
 assert.equal(count,2216);assert.equal(accepted,1595);
});

test('unmarked per-face queries retain the exact pre-PD019 evaluator including custom slope/maximum',()=>{
 for(const c of original.cases){const shape=geometry.cases[c.inputCase];for(const q of c.queries){
  const item=itemFor(shape,q.face),position=prepared(q.nativePosition);
  for(const [maximum,minimum]of[[q.maximumY,1e-5],[position.y,.8]]){
   assert.deepEqual(nativeFloorHit(item,position,maximum,minimum),previousFloorHit(item,position,maximum,minimum));
  }
 }}
});

test('reused TriangleWorld items clear ordinary eligibility for unmarked and vehicle updates',()=>{
 const shape=geometry.cases[1],{collider,points,part}=colliderFor(shape),world=new TriangleWorld([]),matrix=new Matrix4();
 const bucket=world.updateDynamicPart(part),items=bucket.items.slice();assert.ok(items.every(item=>item.nativeProxyPlane));
 //PD088: buckets rebuild their (reused) items when read through bucket.items.
 const unmarked={...part,nativeProxyPlane:undefined};assert.equal(world.updateDynamicPart(unmarked),bucket);assert.deepEqual(bucket.items,items);
 assert.ok(items.every(item=>item.nativeProxyPlane===false));
 const q=original.cases[1].queries.find(q=>q.accepted),position=prepared(q.nativePosition);
 assert.deepEqual(nativeFloorHit(items[q.face],position,Infinity),previousFloorHit(items[q.face],position,Infinity));
 world.updateDynamicPart(part).items;assert.ok(items.every(item=>item.nativeProxyPlane));
 collider.setSupportPose({flags:shape.placement.flags|0x2000},matrix);collider.update(points,matrix);world.updateDynamicPart(part).items;
 assert.equal(part.nativeProxyPlane,false);assert.ok(items.every(item=>item.nativeProxyPlane===false));
 assert.deepEqual(bucket.items,items);
 assert.deepEqual(nativeFloorHit(items[q.face],position,Infinity),previousFloorHit(items[q.face],position,Infinity));
});

test('marked caller gates preserve face flags, requested slope and inclusive maximum',()=>{
 const shape=geometry.cases[0],q=original.cases[0].queries.find(q=>q.accepted&&Math.abs(shape.nativePlanes[q.face][1])>.05&&Math.abs(shape.nativePlanes[q.face][1])<.99);
 assert.ok(q);const item={...itemFor(shape,q.face),nativeProxyPlane:true},p=prepared(q.nativePosition),ny=Math.abs(item.normal.y);
 assert.equal(nativeFloorHit(item,p,q.height,ny+.001),null);
 assert.equal(bits(nativeFloorHit(item,p,q.height,ny-.001).y),q.heightBits);
 assert.equal(nativeFloorHit(item,p,q.height-.01,ny-.001),null);
 assert.equal(nativeFloorHit({...item,type:item.type|0x4000},p,Infinity),null);
 // The retained native samples contain no accepted downward faces. Reverse
 // this accepted face explicitly to check the caller's two-sided contract;
 // this control is not an additional original-instruction observation.
 assert.ok(item.normal.y>0);
 const down={...item,triangle:new Triangle(item.triangle.a,item.triangle.c,item.triangle.b),normal:item.normal.clone().negate(),planeDistance:-item.planeDistance,type:item.type|0x80};
 assert.equal(nativeFloorHit({...down,type:down.type&~0x80},p,Infinity),null);
 const hit=nativeFloorHit(down,p,Infinity);assert.equal(bits(hit.y),q.heightBits);assert.equal(hit.normalY,-down.normal.y);
 assert.deepEqual(hit.plane,[-down.normal.x,-down.normal.y,-down.normal.z,-down.planeDistance]);
});

test('floor winner order, below limit, owner masks and static map fallback remain caller-owned',()=>{
 const shape=geometry.cases[0],{part}=colliderFor(shape),state={runtimeFlags:0,flags:2};
 const world=new TriangleWorld([],256,{objectStates:{get:()=>state}}),bucket=world.updateDynamicPart(part);
 const q=original.cases[0].queries.find(q=>q.accepted&&q.point==='centroid'),p=prepared(q.nativePosition),first=bucket.items[q.face];
 const second={...first,sourceOffset:999999,planeDistance:first.planeDistance-first.normal.y};
 const admitted=world.nearby(p,0,{objectMask:9});assert.ok(admitted.includes(first));
 state.runtimeFlags=1;assert.equal(world.nearby(p,0,{objectMask:9}).length,0);state.runtimeFlags=0;
 world.nearby=()=>[first,{...first,sourceOffset:999999}];assert.equal(world.floorAt(p,{above:100}).object,part.sourceOffset);
 world.nearby=()=>[first,second];assert.equal(world.floorAt(p,{above:100}).object,999999);
 assert.equal(world.floorAt({...p,y:q.height+5},{above:100,below:1}),null);
 const map={sourceOffset:123,kind:'static',positions:[0,0,0,0,0,10,10,0,0],indices:[0,1,2],planes:[[0,1,0,-5]]};
 const staticWorld=new TriangleWorld([map]),staticItem=staticWorld.triangles[0];
 assert.equal(staticItem.nativeProxyPlane,undefined);assert.deepEqual(nativeFloorHit(staticItem,{x:2,y:10,z:2},100),previousFloorHit(staticItem,{x:2,y:10,z:2},100));
 assert.equal(staticWorld.floorAt({x:2,y:10,z:2}).y,5);
});
