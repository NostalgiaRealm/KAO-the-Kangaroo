import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {NativeEnvironmentUVs,nativeEnvironmentUVs,nativeEnvironmentViewPositions} from '../src/environment-uv.js';
import {nativeParticleViewFromPreparedMatrix} from '../src/particle-visibility.js';
import {NativeObjectExplosionVisuals} from '../src/object-explosion.js';
import {SceneEvents} from '../src/scene-events.js';
import {NativeObjectStates} from '../src/object-state.js';
import {EnemyRandom} from '../src/game/enemies.js';
const read=p=>JSON.parse(fs.readFileSync(new URL(`../${p}`,import.meta.url))),fixture=read('evidence/native/environment-uv-emulated.json');
const array=a=>Array.from(a,n=>n||0);
test('camera transform and shared normal UVs match34 original x86 cases exactly',()=>{
 let coordinates=0,writes=0;
 for(const c of fixture.cases){const positions=nativeEnvironmentViewPositions(c.positions,c.view),uv=nativeEnvironmentUVs(positions,c.polygons);
  assert.deepEqual(array(positions),array(c.viewPositions),c.name);assert.deepEqual(array(uv),c.uv,c.name);coordinates+=uv.length;writes+=c.displayWrites;
 }assert.equal(coordinates,2592);assert.equal(writes,1456);
});
function sceneFixture(name){
 const data=read(`public/assets/scenes/${name}.json`),state={activatedTick:-1,nativeFlags:0x410,kind:'static',explosion:{speed:.3,spread:1,gravity:.2,rate:1}},scene={data,scene:new THREE.Scene(),camera:{updateWorldMatrix(){},matrixWorldInverse:new THREE.Matrix4()},objectStates:{get:()=>state,isVisible:()=>true}},adapter=new NativeEnvironmentUVs(scene),meshes=[];
 const add=sourceOffset=>{const source=data.collisions.find(p=>p.sourceOffset===sourceOffset);for(const part of data.meshes.filter(p=>p.sourceOffset===sourceOffset)){
  const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(part.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(part.uvs,2));geometry.setIndex(part.indices);const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial());scene.scene.add(mesh);meshes.push(mesh);adapter.register(mesh,part,source);
 }return source;};
 const setView=view=>scene.camera.matrixWorldInverse.fromArray(nativeParticleViewFromPreparedMatrix(view));
 const dispose=()=>{adapter.dispose();for(const m of meshes){m.geometry.dispose();m.material.dispose();}};
 return{data,state,scene,adapter,meshes,add,setView,dispose};
}
test('shipped display splits receive the original shared-vertex UVs in every sampled scene',()=>{
 for(const c of fixture.cases.filter(c=>c.source)){
  const name=c.source.split('/')[2],s=sceneFixture(name);s.add(c.sourceOffset);s.setView(c.view);s.adapter.update();
  for(const r of s.adapter.records.values())for(const p of r.parts){const actual=p.mesh.geometry.getAttribute('uv');for(let i=0;i<p.indices.length;i++){
   assert.equal(actual.getX(i),c.uv[p.indices[i]*2]/256,c.name);assert.equal(actual.getY(i),1-c.uv[p.indices[i]*2+1]/256,c.name);
  }}s.dispose();
 }
});
test('corpus scope is150 flagged owners/160 parts, with142 initially enabled on Normal and only translation tracks',()=>{
 const scenes=new Set(),owners=new Set();let parts=0,normal=0,moving=0;
 for(const entry of fixture.inventory){const name=entry.source.split('/')[2],data=read(`public/assets/scenes/${name}.json`);scenes.add(name);
  for(const owner of entry.owners){owners.add(`${name}/${owner.id}`);if((owner.flags&2)&&!(owner.flags&64))normal++;if(owner.kind==='moving'){
   moving++;const motion=data.motionObjects.find(p=>p.id===owner.id);assert.ok(motion.tracks.every(t=>!t.rotationKeys.length));
  }}
  for(const p of data.meshes)if(p.flags&16){parts++;assert.equal(p.sourceIndices.length,p.positions.length/3);}
 }assert.equal(scenes.size,12);assert.equal(owners.size,150);assert.equal(parts,160);assert.equal(normal,142);assert.equal(moving,8);
});
test('camera/translation updates preserve topology and have no clock; hidden/exploded UVs retain their last value and replay restores it',()=>{
 const c=fixture.cases.find(c=>c.name==='level.21/emiter_07/0'),mixed=fixture.cases.find(c=>c.name==='level.21/emiter_07/1'),s=sceneFixture('level.21');s.add(c.sourceOffset);s.setView(c.view);
 const source=structuredClone(s.data.collisions.find(p=>p.sourceOffset===c.sourceOffset)),mesh=s.meshes[0],positions=array(mesh.geometry.attributes.position.array),uv=mesh.geometry.attributes.uv;
 s.adapter.update();const first=array(uv.array),snapshot=s.adapter.capture();s.adapter.update();assert.deepEqual(array(uv.array),first);
 mesh.position.set(123.25,13.5,-201.75);s.setView(mixed.view);s.adapter.update();const moved=array(uv.array);assert.notDeepEqual(moved,first);
 const world=source.positions.map((v,i)=>Math.fround(v+[123.25,13.5,-201.75][i%3])*(i%3===2?-1:1)),expected=nativeEnvironmentUVs(nativeEnvironmentViewPositions(world,mixed.view),source.polygons.map(p=>[...p].reverse()));
 const indices=s.adapter.records.get(c.sourceOffset).parts[0].indices;for(let i=0;i<indices.length;i++){assert.equal(uv.getX(i),expected[indices[i]*2]/256);assert.equal(uv.getY(i),1-expected[indices[i]*2+1]/256);}
 s.state.activatedTick=10;s.setView(c.view);s.adapter.update();assert.deepEqual(array(uv.array),moved);
 s.state.activatedTick=-1;mesh.visible=false;s.adapter.update();assert.deepEqual(array(uv.array),moved);
 mesh.visible=true;s.adapter.update();assert.notDeepEqual(array(uv.array),moved);s.adapter.restore(snapshot);assert.deepEqual(array(uv.array),first);
 assert.deepEqual(array(mesh.geometry.attributes.position.array),positions);assert.deepEqual(s.data.collisions.find(p=>p.sourceOffset===c.sourceOffset),source);
 let geometryDisposed=0,materialDisposed=0;mesh.geometry.addEventListener('dispose',()=>geometryDisposed++);mesh.material.addEventListener('dispose',()=>materialDisposed++);
 s.adapter.dispose();s.adapter.update();s.adapter.dispose();assert.equal(s.adapter.records.size,0);assert.equal(geometryDisposed,0);assert.equal(materialDisposed,0);s.dispose();
});
test('explosion clone refreshes mapped UVs after reset/reactivation without updating source geometry',()=>{
 const c=fixture.cases.find(c=>c.name==='level.03/chamfercy400/0'),mixed=fixture.cases.find(c=>c.name==='level.03/chamfercy400/1'),s=sceneFixture('level.03'),source=s.add(c.sourceOffset);s.setView(c.view);s.adapter.update();
 s.scene.objectBounds=()=>source.bounds;const explosion=new NativeObjectExplosionVisuals(s.scene),part=explosion.register(s.meshes[0],{id:c.sourceOffset}),mesh=part.mesh;
 s.state.activatedTick=0;explosion.beforeRender(4);const clone=part.clone,first=array(clone.geometry.attributes.uv.array);explosion.afterRender();
 s.state.activatedTick=-1;explosion.beforeRender(5);assert.equal(clone.visible,false);s.setView(mixed.view);s.adapter.update();s.state.activatedTick=6;explosion.beforeRender(7);
 assert.equal(part.clone,clone);assert.notDeepEqual(array(clone.geometry.attributes.uv.array),first);
 for(let i=0;i<mesh.geometry.index.count;i++){const n=mesh.geometry.index.getX(i);assert.equal(clone.geometry.attributes.uv.getX(i),mesh.geometry.attributes.uv.getX(n));assert.equal(clone.geometry.attributes.uv.getY(i),mesh.geometry.attributes.uv.getY(n));}
 explosion.dispose();s.dispose();
});
test('SceneEvents replay restores a frozen shipped-owner UV stream while native checkpoint and full reset retain the current stream',()=>{
 const s=sceneFixture('level.06'),owner=s.data.objectStates.find(o=>o.name==='e6'),cameras=fixture.cases.filter(c=>c.source?.includes('level.06'));
 s.add(owner.id);
 // Keep the real map geometry/topology/owner and use empty scripts so this
 // integration isolates archival rather than spawning unrelated level effects.
 Object.assign(s.scene,{difficulty:2,proxyActors:new Map(),enemies:{random:new EnemyRandom()},sky:{object:new THREE.Object3D()},environmentUVs:s.adapter,
  data:{...s.data,objectStates:[owner],motionObjects:[],zones:[],scripts:{particle:'',prog_ini:'',prog_run:''}}});
 s.scene.scene.background=new THREE.Color(0);
 s.scene.objectStates=new NativeObjectStates(s.scene.data,{getMeshes:()=>s.meshes});
 const events=new SceneEvents(s.scene),state=s.scene.objectStates.get(owner.id),uv=s.meshes[0].geometry.attributes.uv;
 s.setView(cameras[0].view);s.adapter.update();const original=array(uv.array);
 assert.ok(s.scene.objectStates.activate(state,{flags:0x400,tick:20}));
 const replay=structuredClone(events.capture()),native=structuredClone(events.capture({mode:'native-world'}));
 assert.ok(replay.environmentUVs);assert.equal(Object.hasOwn(native,'environmentUVs'),false);
 state.activatedTick=-1;s.setView(cameras[1].view);s.adapter.update();const changed=array(uv.array);assert.notDeepEqual(changed,original);
 const version=uv.version;events.restore(replay,20);assert.equal(state.activatedTick,20);assert.deepEqual(array(uv.array),original);assert.ok(uv.version>version);
 s.adapter.update();assert.deepEqual(array(uv.array),original,'restored activation freezes the restored UV cache');
 state.activatedTick=-1;s.adapter.update();assert.deepEqual(array(uv.array),changed);
 // Even an extraneous replay field must not enter either native load path.
 native.environmentUVs=replay.environmentUVs;
 for(const reset of [false,true]){const before=uv.version;events.restore(native,20,{reset});assert.deepEqual(array(uv.array),changed);assert.equal(uv.version,before);s.adapter.update();assert.deepEqual(array(uv.array),changed);}
 // Old replay archives without this newly added derived field remain valid.
 delete replay.environmentUVs;events.restore(replay,20);assert.deepEqual(array(uv.array),changed);
 s.dispose();
});
