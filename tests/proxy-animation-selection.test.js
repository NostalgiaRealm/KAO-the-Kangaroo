import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Object3D,BufferAttribute,BufferGeometry,Mesh} from 'three';
import {selectNativeProxyPose} from '../src/proxy-animation.js';
import {ModelAnimation,poseModel} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {SceneEvents} from '../src/scene-events.js';
const json=p=>JSON.parse(fs.readFileSync(p));
const fixture=json('evidence/native/proxy-render-pose-original-20261026.json');
const boundary=json('evidence/native/proxy-pose-selection-original-20261026.json');
const makeMesh=data=>{const mesh=new Mesh(new BufferGeometry());mesh.geometry.setAttribute('position',new BufferAttribute(new Float32Array(data.mesh.sourceIndices.length*3),3));return mesh;};

test('12 original callback cases select exact integer source/target and weight',()=>{
  for(const row of boundary.cases)assert.deepEqual(selectNativeProxyPose({frame:row.frame,frameCount:boundary.motionFrameCount,reverse:row.reverse,playing:!row.paused,flags:row.flags,tick:row.quarter}),row.selected);
});

test('15 actual original proxy poses match with their separately retained matrix residual',()=>{
  for(const row of fixture.cases){
    const data=json(row.modelPath),mesh=makeMesh(data),animation=new ModelAnimation(data,mesh),placement=row.placement;
    mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);mesh.updateMatrixWorld(true);
    const actor={frame:row.frame,reverse:row.reverse,playing:!row.paused,flags:placement.flags,animation};
    //Exercise the production SceneEvents owner call, not just the selector.
    SceneEvents.prototype.render.call({moving:new Map(),actors:new Map([[row.name,actor]]),scene:{}},row.quarter);
    const collider=new NativeProxyCollision(data,placement);collider.update(animation.vertices,mesh.matrixWorld);
    const limit=row.scene==='level.03'?1/2048:row.scene==='level.08'?1/8192:1/16384;
    row.nativeWorldVertices.forEach((v,i)=>v.forEach((n,j)=>assert.ok(Math.abs(collider.part.positions[i*3+j]-n*(j===2?-1:1))<=limit,`${row.name} frame${row.frame} q${row.quarter} vertex${i}/${j}`)));
    mesh.geometry.dispose();mesh.material.dispose();
  }
});

const simpleData=()=>({objects:[{name:'part',vertexCount:1,groups:[[[1,0,0]]]}],mesh:{sourceIndices:[0,0]},motions:[{name:'move',frameCount:2,keys:[[[0,0,0,0,0,0,0,0]],[[0,128,0,0,0,10,0,0]]]}]});
test('reverse pair preserves the current key reversal instead of using frame-minus-quarter',()=>{
  const data=simpleData(),mesh=makeMesh(data),animation=new ModelAnimation(data,mesh),pose=selectNativeProxyPose({frame:1,frameCount:2,reverse:true,playing:true,flags:0x100000,tick:2});
  animation.poseFrames(pose.sourceFrame,pose.targetFrame,pose.weight);
  assert.equal(animation.vertices[0],4);assert.equal(mesh.geometry.getAttribute('position').array[3],4);
  assert.equal(poseModel(data,data.motions[0],.5,new Float32Array(3))[0],6);
  mesh.geometry.dispose();mesh.material.dispose();
});
test('explicit-pair cache invalidates across set, fractional apply and blend APIs',()=>{
  const data=simpleData(),mesh=makeMesh(data),animation=new ModelAnimation(data,mesh),position=mesh.geometry.getAttribute('position');
  animation.poseFrames(1,0,.5);const first=position.version;animation.poseFrames(1,0,.5);assert.equal(position.version,first);
  animation.apply(.5);assert.equal(animation.vertices[0],6);animation.poseFrames(1,0,.5);assert.equal(animation.vertices[0],4);
  animation.blend('move',0,'move',0,0);assert.equal(animation.vertices[0],1);animation.poseFrames(1,0,.5);assert.equal(animation.vertices[0],4);
  animation.set('move');const before=position.version;animation.poseFrames(1,0,.5);assert.equal(position.version,before,'PD113: deferred until read');assert.equal(animation.vertices[0],4);assert.equal(position.version,before+1);
  mesh.geometry.dispose();mesh.material.dispose();
});
test('ordinary proxy render keeps vehicle-manager ownership and motionless models unchanged',()=>{
  let calls=0;const vehicle={flags:0x2000,animation:{poseFrames(){calls++;}}};
  const data={objects:[],mesh:{sourceIndices:[]},motions:[]},mesh=makeMesh(data),animation=new ModelAnimation(data,mesh),still={flags:2,frame:0,playing:true,animation};
  const owner={moving:new Map(),actors:new Map([['vehicle',vehicle],['still',still]]),scene:{vehicles:{}}};
  SceneEvents.prototype.render.call(owner,3);assert.equal(calls,0);assert.equal(owner.poseTick,3);assert.equal(mesh.geometry.getAttribute('position').version,0);
  mesh.geometry.dispose();mesh.material.dispose();
});
