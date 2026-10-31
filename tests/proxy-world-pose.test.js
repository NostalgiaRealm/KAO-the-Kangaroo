import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Object3D,Scene,Matrix4,BufferGeometry,Float32BufferAttribute} from 'three';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {OriginalScene} from '../src/scene.js';
import {TriangleWorld} from '../src/game/collision.js';

const json=p=>JSON.parse(fs.readFileSync(p)),receipts=['evidence/native/proxy-pose-arithmetic-original-20261026.json','evidence/native/proxy-pose-arithmetic-boundaries-original-20261026.json'].map(json),cases=receipts.flatMap(r=>r.cases);
const model=c=>{const data=json(c.modelPath);if(c.controlledInput?.sourceReversalToggle)data.motions[c.motion].keys[c.frame][0][1]^=128;return data;};
const expected=c=>c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);
const pose=(c,data)=>({motion:data.motions[c.selected.sourceMotion],frame:c.frame,reverse:c.reverse,playing:!c.paused,tick:c.quarter,flags:c.appliedFlags??c.placement.flags});
const meshFor=c=>{const mesh=new Object3D();mesh.position.fromArray(c.placement.position);mesh.scale.setScalar(c.placement.scale);applyNativeProxyRotation(mesh,c.placement.rotationRaw);mesh.updateMatrixWorld(true);return mesh;};
const assertExact=(actual,wanted,label)=>{assert.equal(actual.length,wanted.length,label);actual.forEach((v,i)=>assert.ok(v===wanted[i],`${label} component${i}: ${v} != ${wanted[i]}`));};

test('PD016 canonical world kernel matches all 606 original vertices with zero tolerance',()=>{
 assert.equal(cases.length,21);assert.equal(cases.reduce((n,c)=>n+c.nativeWorldVertices.length,0),606);
 for(const receipt of receipts)for(const[path,hash]of Object.entries(receipt.inputs).filter(([p])=>p.startsWith('public/assets/')))assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),hash,path);
 for(const c of cases){const data=model(c),output=new Float32Array(data.mesh.sourcePositions.length),s=c.selected;
  assert.equal(poseNativeProxyWorld(data,data.motions[s.sourceMotion],data.motions[s.targetMotion],s,nativeSupportPlacement(c.placement),output),output);
  assertExact(Array.from(output),expected(c),`${c.scene}/${c.name} frame${c.frame} q${c.quarter}`);
 }
});

test('PD016 production collider publishes exact original world vertices and bounds without a second owner transform',()=>{
 for(const c of cases){const data=model(c),collider=new NativeProxyCollision(data,c.placement),mesh=meshFor(c),source=new Float32Array(data.mesh.sourcePositions.length).fill(777),before=source.slice();
  assert.equal(collider.setSupportPose(pose(c,data),mesh.matrixWorld),true);const part=collider.update(source,mesh.matrixWorld),wanted=expected(c);
  assertExact(Array.from(part.positions),wanted,`${c.scene}/${c.name}`);assert.deepEqual(source,before);
  assert.deepEqual(part.bounds,{min:[0,1,2].map(j=>Math.min(...wanted.filter((_,i)=>i%3===j))),max:[0,1,2].map(j=>Math.max(...wanted.filter((_,i)=>i%3===j)))});
  assert.equal(collider.setSupportPose(pose(c,data),mesh.matrixWorld),false);
 }
 const disabled=cases.find(c=>c.controlledInput?.flagMode==='clear');assert.equal(disabled.selected.sourceMotion,2);assert.equal(disabled.selected.targetMotion,0);assert.equal(disabled.selected.targetFrame,0);
});

test('PD016 static, absent, invalid and vehicle poses retain the existing matrix fallback',()=>{
 const key=[0,0,0,0,0,0,0,0],motion={frameCount:1,keys:[[key]]},points=[1,2,3,4,5,6,7,8,9],data={objects:[{name:'part',vertexCount:3,groups:[[[1,2,3],[4,5,6],[7,8,9]]]}],motions:[motion],mesh:{sourcePositions:points},facesRaw:[[0,0,1,0,2,0,0]]},matrix=new Matrix4().makeTranslation(12,13,14),wanted=[13,15,17,16,18,20,19,21,23];
 for(const kind of['absent','static','invalid','vehicle']){
  const collider=new NativeProxyCollision(kind==='static'?{...data,motions:[]}:data,{sourceOffset:7,flags:0x100002,position:[100,200,300]});
  if(kind!=='absent')collider.setSupportPose({motion:kind==='static'?undefined:kind==='invalid'?{frameCount:1,keys:[]}:motion,flags:kind==='vehicle'?0x102002:0x100002},matrix);
  assertExact(Array.from(collider.update(points,matrix).positions),wanted,kind);
 }
});

test('PD016 scene refreshes collision for a changed pose while display geometry and matrix stay unchanged',()=>{
 const c=cases[0],data=model(c),mesh=meshFor(c),collider=new NativeProxyCollision(data,c.placement),world=new TriangleWorld([]);
 mesh.geometry=new BufferGeometry();mesh.geometry.setAttribute('position',new Float32BufferAttribute(data.mesh.sourcePositions,3));
 const actor={mesh,data,frame:c.frame,playing:true,reverse:false,flags:c.placement.flags,animation:{motion:data.motions[0],vertices:new Float32Array(data.mesh.sourcePositions)}};
 const scene={difficulty:2,scene:new Scene(),events:{poseTick:0,transforms:new Map()},proxyColliders:new Map([[1,{actor,collider,version:-1,matrix:new Matrix4()}]])};scene.scene.add(mesh);
 let updates=0;const update=world.updateDynamicPart.bind(world);world.updateDynamicPart=part=>{updates++;return update(part);};
 const attribute=mesh.geometry.getAttribute('position'),version=attribute.version,values=attribute.array.slice(),matrix=mesh.matrixWorld.clone();
 OriginalScene.prototype.updateCollisionWorld.call(scene,world);assert.equal(updates,1);assertExact(Array.from(collider.part.positions),expected(c),'quarter0');
 OriginalScene.prototype.updateCollisionWorld.call(scene,world);assert.equal(updates,1);
 scene.events.poseTick=1;OriginalScene.prototype.updateCollisionWorld.call(scene,world);assert.equal(updates,2);assertExact(Array.from(collider.part.positions),expected(cases[1]),'quarter1');
 assert.equal(attribute.version,version);assert.deepEqual(attribute.array,values);assert.ok(mesh.matrixWorld.equals(matrix));
 OriginalScene.prototype.updateCollisionWorld.call(scene,world);assert.equal(updates,2);mesh.geometry.dispose();
});

test('PD092: deferred collider poses publish exactly the immediate positions, bounds and bucket triangles',()=>{
 let deferredCount=0;
 for(const c of cases){const data=model(c),mesh=meshFor(c),source=new Float32Array(data.mesh.sourcePositions.length).fill(777);
  const eager=new NativeProxyCollision(data,c.placement),lazy=new NativeProxyCollision(data,c.placement);
  eager.setSupportPose(pose(c,data),mesh.matrixWorld);lazy.setSupportPose(pose(c,data),mesh.matrixWorld);
  eager.refreshQueryBounds(pose(c,data));lazy.refreshQueryBounds(pose(c,data));
  let read=0;const a=eager.update(source,mesh.matrixWorld),b=lazy.update(()=>{read++;return source;},mesh.matrixWorld,{defer:true});
  const deferred=!!b.pendingPose;deferredCount+=deferred;
  if(deferred)assert.equal(read,0,'canonical deferral never reads the display vertices');
  // Buckets built from the deferred and the immediate part are identical.
  const wa=new TriangleWorld([]),wb=new TriangleWorld([]),ba=wa.updateDynamicPart(a),bb=wb.updateDynamicPart(b);
  const view=bucket=>bucket.items.map(i=>[i.triangle.a.toArray(),i.triangle.b.toArray(),i.triangle.c.toArray(),i.normal.toArray(),i.planeDistance,i.polygon.map(v=>v.toArray()),i.enabled]);
  assert.deepEqual(view(bb),view(ba),`${c.scene}/${c.name}`);assert.deepEqual([bb.box.min.toArray(),bb.box.max.toArray()],[ba.box.min.toArray(),ba.box.max.toArray()]);
  // Reading the part resolves the pose to the same values.
  assertExact(Array.from(b.positions),Array.from(a.positions),`${c.scene}/${c.name} positions`);assert.deepEqual(b.bounds,a.bounds);assert.equal(b.pendingPose,null);
  assert.deepEqual(b.queryBounds,a.queryBounds);assert.equal(b.nativeProxyPlane,a.nativeProxyPlane);assert.equal(lazy.usesCanonicalPose,eager.usesCanonicalPose);
 }
 assert.ok(deferredCount>0,'at least one original case is deferred');
});

test('PD148: a kept pose is an exact copy, and writes to the output do not change it',()=>{
 const c=cases[0],data=model(c),collider=new NativeProxyCollision(data,c.placement),motion=data.motions[0],selection={sourceFrame:0,targetFrame:1,weight:.25},matrix=collider.ownerMatrix;
 assert.ok(Object.isFrozen(matrix));
 const first=poseNativeProxyWorld(data,motion,motion,selection,matrix,new Float32Array(data.mesh.sourcePositions.length)).slice();
 const reused=new Float32Array(first.length).fill(99),second=poseNativeProxyWorld(data,motion,motion,selection,matrix,reused);
 assert.equal(second,reused);assert.deepEqual(second,first);second.fill(7);
 assert.deepEqual(poseNativeProxyWorld(data,motion,motion,selection,matrix,new Float32Array(first.length)),first);
 const thawed=[...matrix];assert.deepEqual(poseNativeProxyWorld(data,motion,motion,selection,thawed,new Float32Array(first.length)),first);
});
