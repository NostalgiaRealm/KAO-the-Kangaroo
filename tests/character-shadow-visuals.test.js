import test from'node:test';import assert from'node:assert/strict';import*as THREE from'three';
import{createNativeCharacterShadows,characterShadowCommands}from'../src/character-shadow-visuals.js';
import fs from'node:fs';
import{ModelAnimation}from'../src/animation.js';
import{TriangleWorld}from'../src/game/collision.js';
import{nativeParticleViewFromPreparedMatrix}from'../src/particle-visibility.js';
function source(flags=0){const vertices=[0,80,0,20,80,0,0,100,20],data={modelFlags:flags,commands:[{vertices:[[0,0,0],[1,0,0],[2,0,0]],alpha:128,doubleSided:false}],mesh:{sourceIndices:[0,1,2],sourcePositions:vertices,indices:[0,1,2]},motions:[]};
 return {data,animation:{vertices:Float32Array.from(vertices)},mesh:new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial())};}
function scene(){return{scene:new THREE.Scene(),manifest:{shadowTextures:{}},texture:async()=>new THREE.Texture(),enemyRenderers:new Map(),enemies:{actors:[]}};}
test('Loader model flags select authored command alpha and culling without changing source metadata',()=>{
 const d=source().data;assert.deepEqual(characterShadowCommands(d),[{first:0,count:3,alpha:255,doubleSided:false}]);d.modelFlags=3;assert.deepEqual(characterShadowCommands(d),[{first:0,count:3,alpha:128,doubleSided:true}]);assert.equal(d.commands[0].alpha,128);
});
test('Character shadow renderer uses exact depth/stencil state and ordered inherited depth writes',async()=>{
 const s=scene(),calls=[],v=await createNativeCharacterShadows(s,{floorAt:(position,options)=>{calls.push({position:position.toArray(),options});return{plane:[0,1,0,0]};}});
 const first=source(),model=source(2),last=source();first.mesh.material.opacity=128/255;model.mesh.material.opacity=128/255;last.mesh.material.opacity=128/255;
 const a=v.register('first',first,{type:1,size:10}),b=v.register('model',model,{type:3}),c=v.register('last',last,{type:1,size:10});v.update();
 assert.equal(a.mesh.visible,true);assert.equal(a.materials[0].opacity,1);assert.equal(a.materials[0].depthWrite,false);
 const m=b.materials[0];assert.equal(m.opacity,Math.trunc(32*128/255)/255);assert.equal(m.depthWrite,true);assert.equal(m.depthFunc,THREE.LessDepth);assert.equal(m.fog,true);assert.equal(m.side,THREE.FrontSide);assert.equal(m.stencilWrite,true);assert.equal(m.stencilRef,1);assert.equal(m.stencilFuncMask,1);assert.equal(m.stencilFunc,THREE.GreaterStencilFunc);assert.equal(m.stencilFail,THREE.KeepStencilOp);assert.equal(m.stencilZFail,THREE.KeepStencilOp);assert.equal(m.stencilZPass,THREE.ReplaceStencilOp);
 assert.equal(c.materials[0].depthWrite,true);assert.equal(c.materials[0].stencilWrite,false);assert.equal(c.mesh.layers.mask,8);
 assert.deepEqual(calls.map(c=>c.options),Array(3).fill({objectMask:1,above:10}));assert.equal(b.mesh.geometry.getAttribute('position').getY(0),1);
 model.mesh.visible=false;v.update();assert.equal(b.mesh.visible,false);assert.equal(c.materials[0].depthWrite,false);
 model.mesh.visible=true;v.update();assert.equal(b.mesh.visible,true);v.dispose();assert.equal(s.scene.children.length,0);
});
test('Render-time ground miss hides immediately and next render retries without simulation progress',async()=>{
 const s=scene();let hit=false,queries=0;const v=await createNativeCharacterShadows(s,{floorAt:()=>{queries++;return hit?{plane:[0,1,0,0]}:null;}}),o=source(),e=v.register('flyer',o,{type:1});
 v.update();assert.equal(e.mesh.visible,false);hit=true;v.update();assert.equal(e.mesh.visible,true);assert.equal(queries,2);hit=false;v.update();assert.equal(e.mesh.visible,false);v.dispose();
});
test('Anvil override keeps source type4 while final boss retains configured silhouette',async()=>{
 const s=scene();for(const [index,specialType]of[[0,5],[1,7]]){s.enemies.actors.push({index,sourceIndex:index,specialType,config:{enemyshadow:3}});s.enemyRenderers.set(index,source());}
 const v=await createNativeCharacterShadows(s);assert.equal(v.entries.get('enemy:0').type,4);assert.equal(v.entries.get('enemy:1').type,3);v.dispose();
});
test('Shadow teardown releases only owned geometry/material and is idempotent',async()=>{
 const s=scene(),v=await createNativeCharacterShadows(s),original=source();let g=0,m=0,sourceFreed=0;original.mesh.material.addEventListener('dispose',()=>sourceFreed++);
 const e=v.register('model',original,{type:2});e.mesh.geometry.addEventListener('dispose',()=>g++);e.materials[0].addEventListener('dispose',()=>m++);v.dispose();v.dispose();assert.deepEqual([g,m,sourceFreed],[1,1,0]);assert.equal(v.entries.size,0);
});
test('Shipped pig poses, raw local bounds and level01 floor project through the native coordinate adapter',async()=>{
 const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/character-shadow-pose-emulated.json',import.meta.url)));
 const nativeFloor=JSON.parse(fs.readFileSync(new URL('../evidence/native/pig-shadow-floor-query-20261028.json',import.meta.url)));
 const data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/swinia/output.bin.json',import.meta.url)));
 const level=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.01.json',import.meta.url))),world=new TriangleWorld(level.collisions);
 let maximumWorldError=0,maximumShadowError=0,visible=0,culled=0;
 for(const c of fixture.cases){
  const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(data.mesh.sourceIndices.length*3),3));
  const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial()),animation=new ModelAnimation(data,mesh);animation.set(data.motions[c.motion].name,c.frame);animation.apply();
  mesh.position.set(...c.position);mesh.rotation.set(-c.angles[0]*Math.PI/32768,-c.angles[1]*Math.PI/32768,c.angles[2]*Math.PI/32768,'ZYX');mesh.scale.setScalar(c.scale);mesh.updateMatrixWorld();
  const nativeMatrix=nativeParticleViewFromPreparedMatrix(mesh.matrixWorld);
  assert.ok(nativeMatrix.every((v,i)=>Math.abs(v-c.worldMatrix[i])<2e-7),'Actor placement is F * nativeMatrix * F');
  for(let i=0;i<animation.vertices.length;i+=3){const p=new THREE.Vector3().fromArray(animation.vertices,i).applyMatrix4(mesh.matrixWorld),native=[Math.fround(p.x),Math.fround(p.y),Math.fround(-p.z)];
   native.forEach((v,j)=>{maximumWorldError=Math.max(maximumWorldError,Math.abs(v-c.vertices[i/3][j]));});}
  //fixture.floor.y was a host reproduction (pre-PD021 arithmetic); the original
  //00444b50 query on the same face returns this height (query_pig_shadow_floor.py).
  const hit=world.floorAt(mesh.position,{objectMask:1,above:10});assert.deepEqual(hit.plane,fixture.floor.plane);assert.equal(hit.object,fixture.floor.sourceOffset);assert.equal(hit.y,nativeFloor.native[0].height);
  const s=scene();s.collisionWorld=world;s.camera=new THREE.PerspectiveCamera(75,4/3,16,32767);s.referenceFov=0;
  const renderer=await createNativeCharacterShadows(s),getState=()=>({visualState:{source:data.motions[c.motion].name,sourceFrame:c.frame}});
  const entries=c.projections.map(p=>renderer.register(`type${p.type}`,{data,mesh,animation},{type:p.type,getState}));
  for(const camera of c.cameras){s.camera.position.set(camera.position[0],camera.position[1],-camera.position[2]);renderer.update();
   assert.equal(entries[0].state.renderPass>=0,camera.visible,'Original4a5a20 source-frame AABB gate');
   if(!camera.visible){culled++;assert.ok(entries.every(e=>!e.mesh.visible));continue;}visible++;
   for(let j=0;j<entries.length;j++){const a=entries[j].mesh.geometry.getAttribute('position').array,projected=c.projections[j].positions;assert.equal(entries[j].mesh.visible,true);
    data.mesh.sourceIndices.forEach((index,i)=>{const native=projected[index],expected=[native[0],native[1],-native[2]];expected.forEach((v,k)=>{maximumShadowError=Math.max(maximumShadowError,Math.abs(a[i*3+k]-v));});});}
  }
  renderer.dispose();geometry.dispose();mesh.material.dispose();
 }
 // Native integer-pose composition uses x87 PC24 while the existing renderer
 // uses JS/Three matrices. Bound the residual separately from exact4175a0 tests.
 assert.ok(maximumWorldError<=.00025,`world residual ${maximumWorldError}`);
 assert.ok(maximumShadowError<=.001,`shadow residual ${maximumShadowError}`);
 assert.deepEqual([visible,culled],[3,3]);
});
