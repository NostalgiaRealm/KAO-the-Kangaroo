import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { nativePolyhedronOverlap, NativePolyhedronWorld } from '../src/game/native-polyhedron-collision.js';
import { NativePushables } from '../src/game/pushables.js';
import { TriangleWorld } from '../src/game/collision.js';

const data=JSON.parse(fs.readFileSync(new URL('../evidence/native/push-overlap-emulated.json',import.meta.url)));
const order={static:0,moving:1,pushable:2};

test('original polyhedron overlap: every fixture owner and persistent classification byte matches',()=>{
  for(const c of data.cases){
    const scratch=new Uint8Array(1024);scratch.set(c.scratch||[]);
    const result=nativePolyhedronOverlap(c.query,[...c.owners].sort((a,b)=>order[a.kind]-order[b.kind]),{objectMask:c.objectMask,scratch});
    assert.equal(result?.id??null,c.expected.owner,c.id);
    assert.equal(result!==null,c.expected.blocked,c.id);
    assert.deepEqual([...scratch.slice(0,c.query.vertices.length)],c.expected.scratch,c.id);
  }
});

test('original translated pushable vertices and regenerated planes match shipped-mesh fixtures',()=>{
  for(const c of data.translations){
    const world=new NativePolyhedronWorld([c.part]),owner=world.owner(world.parts[0],{offset:c.offset});
    assert.deepEqual(owner.vertices,c.expectedVertices,c.id);
    assert.deepEqual(owner.faces.map(f=>f.plane),c.expectedPlanes,c.id);
  }
});

function part(owner){
  const indices=[],types=[],planes=[],faceIndices=[];
  owner.faces.forEach((face,i)=>{const polygon=[...face.indices].reverse();for(let k=1;k<polygon.length-1;k++){indices.push(polygon[0],polygon[k],polygon[k+1]);types.push(face.type);planes.push(face.plane);faceIndices.push(i);}});
  return {sourceOffset:owner.id,kind:owner.kind,flags:2,name:String(owner.id),positions:owner.vertices.flat(),bounds:owner.bounds,indices,types,planes,faceIndices,polygons:owner.faces.map(f=>[...f.indices].reverse())};
}

test('world push adapter uses original mesh crossing, excludes proxies, and rolls blocked translation back',()=>{
  const c=data.cases.find(c=>c.id==='cross'),query=part(c.query),obstacle=part(c.owners[0]);
  const source={collisions:[query,obstacle]},world=new TriangleWorld(source.collisions);
  const pushes=new NativePushables(source,{isBlocked:r=>world.pushableBlocked(r)}),record=pushes.records.get(query.sourceOffset);
  world.setMotionTransforms(pushes.records);
  assert.equal(world.pushableBlocked(record),true);
  assert.equal(pushes.begin(query.sourceOffset,[0,0,0],[1,0,0]),true);
  assert.equal(pushes.advance([.1,0,0]),1);assert.deepEqual(record.offset,[0,0,0]);
  const proxyWorld=new TriangleWorld([query]);proxyWorld.setMotionTransforms(pushes.records);proxyWorld.setDynamicParts([{...obstacle,kind:'proxy'}]);
  assert.equal(proxyWorld.pushableBlocked(record),false);
  const disabledWorld=new TriangleWorld(source.collisions,256,{objectStates:{get:id=>({runtimeFlags:id===obstacle.sourceOffset?0x20:0})}});
  disabledWorld.setMotionTransforms(pushes.records);assert.equal(disabledWorld.pushableBlocked(record),false);
});
