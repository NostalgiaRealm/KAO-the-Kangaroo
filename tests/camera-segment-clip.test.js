import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeSegmentBoxClip,nativeSegmentIntersection} from '../src/game/native-camera-collision.js';
import {Vector3} from 'three';
const box={min:{x:0,y:0,z:0},max:{x:10,y:10,z:10}},v=(x,y,z)=>({x,y,z});
//00421c00 trace: A=(12,9,5) c0=1; s=1/(7-12); P=(0,9+(0-9)s,5+(0-5)s)=(0,10.8,6); c0=4=c1 -> reject.
test('0x421c00 reproduces the shipped clip, including its false reject',()=>{
  assert.equal(nativeSegmentBoxClip(v(12,9,5),v(7,10.5,5),box),false);
  assert.equal(nativeSegmentBoxClip(v(5,5,5),v(50,50,50),box),true);
  assert.equal(nativeSegmentBoxClip(v(20,5,5),v(30,5,5),box),false);
  assert.equal(nativeSegmentBoxClip(v(-5,20,5),v(-5,30,5),box),false);
  assert.equal(nativeSegmentBoxClip(v(-5,5,5),v(5,5,5),box),true); //a lone x<min code accepts
  assert.equal(nativeSegmentBoxClip(v(15,5,5),v(-5,5,5),box),true);
});
test('a clip-rejected owner hides all of its polygons from the camera segment',()=>{
  const n=new Vector3(0,1,0),tri={a:new Vector3(-100,9.6,-100),b:new Vector3(100,9.6,-100),c:new Vector3(0,9.6,100)};
  const item=o=>({kind:'static',sourceOffset:1,faceIndex:0,type:0,normal:n,triangle:tri,planeDistance:-9.6,...o});
  const world=items=>({nearby:()=>items});
  assert.equal(nativeSegmentIntersection(world([item({ownerBox:box})]),v(12,9,5),v(7,10.5,5)),null);
  assert.ok(nativeSegmentIntersection(world([item({})]),v(12,9,5),v(7,10.5,5)));
});
