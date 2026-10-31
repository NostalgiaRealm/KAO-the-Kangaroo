import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Object3D,Scene,Color,Matrix4,BufferGeometry,Float32BufferAttribute} from 'three';
import {NativeProxyQueryBounds} from '../src/proxy-query-bounds.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {TriangleWorld} from '../src/game/collision.js';
import {OriginalScene} from '../src/scene.js';
import {SceneEvents} from '../src/scene-events.js';
import {ModelAnimation} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {EnemyRandom} from '../src/game/enemies.js';

const json=p=>JSON.parse(fs.readFileSync(p));
const native=json('evidence/native/proxy-query-bounds-original-20261026-b.json'),caseData=json(native.sourceCase.report).cases[native.sourceCase.case],data=json(caseData.modelPath);
const box=b=>({min:[b[0],b[1],-b[5]],max:[b[3],b[4],-b[2]]});
const pose=(frame=0,tick=1,extra={})=>({motion:data.motions[0],flags:caseData.placement.flags|0x100000,frame,tick,playing:true,reverse:false,...extra});
function fixture(){
 const mesh=new Object3D();mesh.position.fromArray(caseData.placement.position);mesh.scale.setScalar(caseData.placement.scale);applyNativeProxyRotation(mesh,caseData.placement.rotationRaw);mesh.updateMatrixWorld(true);
 mesh.geometry=new BufferGeometry();mesh.geometry.setAttribute('position',new Float32BufferAttribute(new Float32Array(data.mesh.sourceIndices.length*3),3));mesh.name=caseData.name;
 const collider=new NativeProxyCollision(data,caseData.placement),actor={mesh,data,frame:0,playing:true,reverse:false,complete:false,flags:caseData.placement.flags|0x100000,animation:new ModelAnimation(data,mesh)};
 const world=new TriangleWorld([]),scene={difficulty:2,id:'level.08',data:{zones:[],scripts:{particle:'',prog_ini:'a_kladka_1.vPlay(0,1)',prog_run:''}},scene:new Scene(),sky:{object:new Object3D()},enemies:{random:new EnemyRandom(),resolve(){}},proxyActors:new Map([[caseData.name,actor]]),proxyColliders:new Map([[caseData.placement.sourceOffset,{actor,collider,version:-1,matrix:new Matrix4()}]]),collisionWorld:world};
 scene.scene.background=new Color(0);scene.scene.add(mesh);
 for(const name of['refreshProxyQueryBounds','captureProxyQueryBounds','restoreProxyQueryBounds','updateCollisionWorld','syncProxyCollider','syncProxyColliders'])scene[name]=OriginalScene.prototype[name].bind(scene);
 return {scene,actor,collider,mesh,world};
}

test('PD020 integer cache matches two original endpoint boxes and leaves native raw initialization unrounded',()=>{
 for(const path of[caseData.modelPath,'recovered-source/inputs/installed-kao.exe/kao.exe'])assert.equal(createHash('sha256').update(fs.readFileSync(path)).digest('hex'),native.inputs[path]);
 const cache=new NativeProxyQueryBounds(data,nativeSupportPlacement(caseData.placement),caseData.placement.flags);
 assert.deepEqual(cache.current,box(native.endpointPoses[0].rawBounds));assert.equal(cache.phase,'initial');
 for(const row of native.endpointPoses){const actual=cache.frameBounds(data.motions[0],row.frame);assert.deepEqual(actual.raw,box(row.rawBounds));assert.deepEqual(actual.rounded,box(row.shortBounds));assert.equal(cache.frameBounds(data.motions[0],row.frame),actual);}
 cache.refresh(pose());assert.deepEqual(cache.current,box(native.cachedBounds));cache.resetNative();assert.deepEqual(cache.current,box(native.endpointPoses[0].rawBounds));
});

test('PD020 actual collider-generated owner box restores all five original sphere contacts and preserves instantaneous bounds',()=>{
 const {collider,mesh,world}=fixture();collider.setSupportPose(pose(),mesh.matrixWorld);collider.update(data.mesh.sourcePositions,mesh.matrixWorld);collider.refreshQueryBounds(pose());world.updateDynamicPart(collider.part);
 assert.deepEqual(collider.part.bounds,box(native.instantaneousBounds));assert.deepEqual(collider.part.queryBounds,box(native.cachedBounds));
 for(const q of native.queries){const [x,y,z]=q.nativePosition,contacts=world.sphereQuery({x,y,z:-z},q.radius);assert.deepEqual(contacts.map(i=>i.faceIndex),q.results.nativeCached.faces,q.name);}
 mesh.geometry.dispose();
});

test('PD020 quarter, pause, direction, clamp and wrap selection match ten original4aa890 controlled cases',()=>{
 const evidence=json('evidence/native/proxy-query-bound-selection-original-20261026.json'),keys=[0,20,40].map(x=>[[0,0,0,0,0,x,0,0]]),motion={frameCount:3,keys},points=[[0,0,0],[10,0,0],[0,10,10]],model={objects:[{name:'triangle',vertexCount:3,groups:[points]}],motions:[motion],mesh:{sourcePositions:points.flat()}};
 const cache=new NativeProxyQueryBounds(model,nativeSupportPlacement({}),0x100000);
 for(const c of evidence.cases){cache.refresh({...c,motion});assert.deepEqual(cache.current,box(c.nativeBounds),JSON.stringify(c));}
});

test('PD020 actual scene refresh runs after scripts during suspension; rendering alone retains the selected box',()=>{
 const {scene,actor,collider,mesh,world}=fixture(),events=new SceneEvents(scene);
 assert.equal(actor.frame,1);assert.equal(collider.queryBounds.phase,'initial');assert.deepEqual(collider.queryBounds.current,box(native.endpointPoses[0].rawBounds));
 events.resolve({object:'a_kladka_1',method:'vplay',args:[0,0]})();events.render(3);scene.updateCollisionWorld(world);assert.equal(collider.queryBounds.phase,'initial');
 events.update(1,null,{suspended:true});scene.updateCollisionWorld(world);assert.deepEqual(collider.part.queryBounds,box(native.cachedBounds));assert.equal(actor.frame,0);
 const saved=collider.queryBounds.capture();events.render(0);scene.updateCollisionWorld(world);assert.deepEqual(collider.queryBounds.capture(),saved);mesh.geometry.dispose();
});

test('PD020 bound-only stage refresh republishes owner admission without requiring another pose change',()=>{
 const {scene,actor,collider,mesh,world}=fixture();scene.events={poseTick:0,transforms:new Map()};actor.frame=0;
 scene.updateCollisionWorld(world);const before=world.dynamicParts.get(caseData.placement.sourceOffset).box.clone(),vertices=collider.part.positions.slice(),support=collider.supportMatrix(0);
 let calls=0;const update=world.updateDynamicPart.bind(world);world.updateDynamicPart=p=>{calls++;return update(p);};
 scene.refreshProxyQueryBounds(0);scene.updateCollisionWorld(world);assert.equal(calls,1);assert.notDeepEqual(world.dynamicParts.get(caseData.placement.sourceOffset).box,before);assert.deepEqual(collider.part.positions,vertices);assert.deepEqual(collider.supportMatrix(0),support);
 scene.refreshProxyQueryBounds(0);scene.updateCollisionWorld(world);assert.equal(calls,1);mesh.geometry.dispose();
});

test('PD020 replay restores query state while native restore retains it and native reset restores raw initial bounds',()=>{
 const {scene,actor,collider,mesh,world}=fixture(),events=new SceneEvents(scene);actor.frame=0;events.update(1,null,{suspended:true});scene.updateCollisionWorld(world);
 const selected=collider.queryBounds.capture(),replay=events.capture(),archive=events.capture({mode:'native-world'});assert.deepEqual(replay.proxyQueryBounds[0][1],selected);assert.equal(Object.hasOwn(archive,'proxyQueryBounds'),false);
 actor.frame=1;events.update(4,null,{suspended:true});scene.updateCollisionWorld(world);const later=collider.queryBounds.capture();assert.notDeepEqual(later,selected);
 events.restore(archive,1,{reset:false});scene.updateCollisionWorld(world);assert.deepEqual(collider.queryBounds.capture(),later);
 events.restore(replay,1);scene.updateCollisionWorld(world);assert.deepEqual(collider.queryBounds.capture(),selected);
 events.restore(archive,1,{reset:true});assert.equal(collider.queryBounds.phase,'initial');assert.deepEqual(collider.part.queryBounds,box(native.endpointPoses[0].rawBounds));
 events.update(2,null,{suspended:true});scene.updateCollisionWorld(world);assert.equal(collider.queryBounds.phase,'selected');mesh.geometry.dispose();
});

test('PD020 static, missing, invalid and vehicle pose fallbacks retain instantaneous owner boxes',()=>{
 const points=[1,2,3,4,5,6,7,8,9],key=[0,0,0,0,0,0,0,0],motion={frameCount:1,keys:[[key]]},model={objects:[{name:'p',vertexCount:3,groups:[[[1,2,3],[4,5,6],[7,8,9]]]}],motions:[motion],mesh:{sourcePositions:points},facesRaw:[[0,0,1,0,2,0,0]]},matrix=new Matrix4().makeTranslation(12,13,14);
 for(const kind of['static','absent','invalid','vehicle']){
  const flags=kind==='vehicle'?0x102002:0x100002,collider=new NativeProxyCollision(kind==='static'?{...model,motions:[]}:model,{sourceOffset:7,flags,position:[100,200,300]}),state={flags,motion:kind==='static'?undefined:kind==='invalid'?{frameCount:1,keys:[]}:motion};
  if(kind!=='absent'){collider.setSupportPose(state,matrix);collider.refreshQueryBounds(state);}collider.update(points,matrix);
  assert.equal(collider.part.queryBounds,null,kind);const world=new TriangleWorld([]);world.updateDynamicPart(collider.part);assert.deepEqual(world.dynamicParts.get(7).box.min.toArray(),collider.part.bounds.min,kind);
 }
});
