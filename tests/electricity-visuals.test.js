import test from 'node:test';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import { nativeElectricityVertices,nativeElectricityTopology,nativeElectricityColor,createElectricityVisuals,ELECTRICITY_TEXTURE } from '../src/electricity-visuals.js';
const zero=()=>new Float32Array(64),point=(x,y,z)=>({x,y,z});
const close=(a,b)=>assert.ok(Math.abs(a-b)<.00001,`${a} != ${b}`);

test('electricity emits two crossed ribbons with native endpoint narrowing and full interior width',()=>{
  const p=nativeElectricityVertices(point(0,0,0),point(100,0,0),2,zero(),zero());
  assert.equal(p.length,36);
  close(p[2],4.8);close(p[5],-4.8);close(p[8],16);close(p[11],-16);close(p[14],4.8);
  const second=18;close(p[second+1],4.8);close(p[second+4],-4.8);
  close(p[second+7],16);close(p[second+10],-16);
  for(let i=0;i<3;i++){close(p[i*6],i*50);close(p[second+i*6],i*50);}
});
test('source jitter moves only interior centers and tilts the second ribbon through the first',()=>{
  const y=zero(),w=zero();y.fill(10);w.fill(4);
  const p=nativeElectricityVertices(point(0,0,0),point(100,0,0),2,y,w);
  close(p[1],0);close(p[7],10);close(p[13],0);
  close(p[2],6);close(p[8],20);close(p[14],6);
  const a=24,b=27;close((p[a]+p[b])/2,50);close((p[a+1]+p[b+1])/2,10);
  close(Math.hypot(p[a]-50,p[a+1]-10,p[a+2]),20);
  assert.ok(p[a]>50); // Secondary ribbon normal is reconstructed, not fixed vertical.
});
test('each source segment repeats byte UVs at255/256 and retains four triangles',()=>{
  const {sourceIndices,uvs}=nativeElectricityTopology(2);
  assert.equal(sourceIndices.length,24);assert.equal(uvs.length,48);
  assert.deepEqual([...sourceIndices.slice(0,6)],[0,1,2,2,1,3]);
  assert.deepEqual([...sourceIndices.slice(12,18)],[6,7,8,8,7,9]);
  assert.equal(uvs[4],255/256);assert.equal(uvs[3],1/256);
  assert.deepEqual([...uvs.slice(0,12)],[...uvs.slice(12,24)]);
});
test('prepared reflection preserves native geometry and vertical degeneracy without invented billboard orientation',()=>{
  const a=nativeElectricityVertices(point(1,2,3),point(90,70,50),3,zero(),zero(),{coordinateZ:1});
  const b=nativeElectricityVertices(point(1,2,-3),point(90,70,-50),3,zero(),zero());
  for(let i=0;i<a.length;i++)close(b[i],i%3===2?-a[i]:a[i]);
  const vertical=nativeElectricityVertices(point(0,0,0),point(0,100,0),2,zero(),zero());
  for(let i=0;i<vertical.length;i+=3){assert.equal(vertical[i],0);assert.ok(vertical[i+2]===0);}
});
test('beam adapter uses original texture, ONE+ONE blending, depth tests without depth writes, and removes expired meshes',async()=>{
  let url;const scene={scene:new THREE.Scene(),own:x=>x,texture:async path=>{url=path;return new THREE.Texture();}};
  const visuals=await createElectricityVisuals(scene),beam={id:7,origin:point(0,0,0),target:point(100,0,0),segments:2,color:0xffffff,active:true};
  visuals.update([beam],zero(),zero());assert.equal(url,ELECTRICITY_TEXTURE);
  const entry=visuals.entries.get(7);assert.equal(entry.mesh.material.blendSrc,THREE.OneFactor);assert.equal(entry.mesh.material.blendDst,THREE.OneFactor);
  assert.equal(entry.mesh.material.depthWrite,false);assert.equal(entry.mesh.material.depthTest,true);assert.equal(entry.mesh.material.forceSinglePass,true);
  assert.deepEqual(nativeElectricityColor(0xffffff),[100/255,110/255,1,100/255]);
  close(entry.colors[0],100/255);close(entry.colors[1],110/255);close(entry.colors[2],1);
  beam.active=false;visuals.update([beam],zero(),zero());assert.equal(entry.mesh.visible,false);
  visuals.update([],zero(),zero());assert.equal(visuals.entries.size,0);assert.equal(scene.scene.children.length,0);
});
