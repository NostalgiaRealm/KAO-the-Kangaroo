import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4,Vector3} from 'three';
import {nativeProxyPlane} from '../src/proxy-collision-plane.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {TriangleWorld} from '../src/game/collision.js';

const json=p=>JSON.parse(fs.readFileSync(p));
const receipt=json('evidence/native/proxy-collision-planes-original-20261026.json');
const controls=json('evidence/native/proxy-collision-plane-controls-original-20261026.json');
const prior=json('evidence/native/proxy-collision-planes-comparison-20261026.json');
const bits=values=>{const buffer=new Float32Array(values).buffer;return Array.from(new Uint32Array(buffer));};
const prepared=c=>c.nativeWorldVertices.map(([x,y,z])=>[x,y,-z]);
const plane=item=>[...item.normal.toArray(),item.planeDistance];
const partFor=c=>{
 const collider=new NativeProxyCollision(json(c.modelPath),c.placement);
 return {collider,part:collider.update(new Float32Array(prepared(c).flat()),new Matrix4())};
};

test('ordinary proxy plane helper matches937 original faces exactly',()=>{
 assert.equal(receipt.caseCount,21);assert.equal(receipt.faceCount,937);
 for(const[path,hash]of Object.entries(receipt.inputs).filter(([p])=>p.startsWith('public/assets/')||p.startsWith('recovered-source/inputs/'))){
  assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),hash,path);
 }
 for(const c of receipt.cases){
  const points=prepared(c).map(v=>new Vector3(...v));
  c.faceIndices.forEach((indices,i)=>assert.deepEqual(bits(nativeProxyPlane(...indices.map(index=>points[index]))),bits(c.preparedPlanes[i]),`${c.scene}/${c.name}/face${i}`));
 }
});

test('producer and TriangleWorld publish exact original planes while retaining bounds and identity',()=>{
 for(const c of receipt.cases){
  const {part}=partFor(c),world=new TriangleWorld([]),bucket=world.updateDynamicPart(part),bounds=structuredClone(part.bounds);
  assert.equal(part.nativeProxyPlane,true);assert.equal(bucket.items.length,c.faceIndices.length);
  bucket.items.forEach((item,i)=>{
   assert.deepEqual(bits(plane(item)),bits(c.preparedPlanes[i]));
   assert.equal(item.type,c.faceTypes[i]);assert.equal(item.faceIndex,i);assert.equal(item.sourceOffset,c.placement.sourceOffset);
   assert.equal(item.enabled,true);assert.equal(item.supportPart,part.supportParts[i]);
  });
  assert.deepEqual(bucket.box.min.toArray(),bounds.min);assert.deepEqual(bucket.box.max.toArray(),bounds.max);
  const items=bucket.items.slice();assert.equal(world.updateDynamicPart(part),bucket);
  assert.deepEqual(bucket.items,items);assert.deepEqual(part.bounds,bounds);
 }
});

test('unmarked and vehicle parts retain prior Three planes; current flags select the producer path',()=>{
 const c=receipt.cases[1],{collider,part}=partFor(c),world=new TriangleWorld([]),matrix=new Matrix4(),points=new Float32Array(prepared(c).flat());
 const old=prior.cases[1].differences.find(row=>row.face===8).actual;
 const unmarked={...part,sourceOffset:9000001,nativeProxyPlane:undefined};
 assert.deepEqual(plane(world.updateDynamicPart(unmarked).items[8]),old);
 collider.setSupportPose({flags:c.placement.flags|0x2000},matrix);collider.update(points,matrix);
 assert.equal(part.nativeProxyPlane,false);assert.deepEqual(plane(world.updateDynamicPart(part).items[8]),old);
 collider.setSupportPose({flags:c.placement.flags&~0x2000},matrix);collider.update(points,matrix);
 assert.equal(part.nativeProxyPlane,true);assert.deepEqual(bits(plane(world.updateDynamicPart(part).items[8])),bits(c.preparedPlanes[8]));
 const vehicle=new NativeProxyCollision(json(c.modelPath),{...c.placement,flags:c.placement.flags|0x2000});
 assert.equal(vehicle.update(points,matrix).nativeProxyPlane,false);
});

test('zero-cross and axis controls preserve native numeric results and existing disabled-face policy',()=>{
 for(const c of controls.cases){
  const points=c.preparedVertices.map(v=>new Vector3(...v));
  assert.deepEqual(bits(nativeProxyPlane(...points)),c.preparedBits,c.name);
  const part={sourceOffset:7,nativeProxyPlane:true,positions:points.flatMap(p=>p.toArray()),indices:[0,1,2]},world=new TriangleWorld([]);
  const item=world.updateDynamicPart(part).items[0];
  assert.deepEqual(bits(plane(item)),c.preparedBits,c.name);
  assert.equal(item.enabled,!['coincident','collinear'].includes(c.name));
  //An ordinary static model proxy uses this callback too; static map planes
  //have a separate producer and must not be selected by the default kind.
  const model={mesh:{sourcePositions:part.positions},facesRaw:[[0,0,1,0,2,0,0]]};
  const proxy=new NativeProxyCollision(model,{sourceOffset:8,flags:2});
  const proxyPart=proxy.update(part.positions,new Matrix4());
  assert.equal(proxyPart.nativeProxyPlane,true);
  //The unchanged fallback matrix path turns vertex-0 into+0. The signed-zero
  //control above tests equal inputs; this separate producer no longer has them.
  if(c.name==='signed-zero'){assert.equal(Object.is(proxyPart.positions[0],-0),false);continue;}
  assert.deepEqual(bits(plane(world.updateDynamicPart(proxyPart).items[0])),c.preparedBits,c.name);
 }
});

test('static map source planes retain their authored values',()=>{
 const part={sourceOffset:123,kind:'static',positions:[0,0,0,0,0,10,10,0,0],indices:[0,1,2],planes:[[0,1,0,-5]]};
 const world=new TriangleWorld([part]),item=world.triangles[0];
 assert.deepEqual(plane(item),part.planes[0]);
 assert.equal(world.floorAt({x:2,y:10,z:2}).y,5);
});
