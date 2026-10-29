import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';import * as THREE from'three';
import{NativeReflectionProbe,NativePickupReflectionCache,NativeHeroReflectionState,nativeCharacterReflection,nativeReflectionMatrix}from'../src/game/reflections.js';
import{createNativeReflectionVisuals,nativeReflectedPickupVertices}from'../src/reflection-visuals.js';
import{createNativeModelDrawViews}from'../src/model-draw.js';
import{createNativeModelLighting,nativeModelColors}from'../src/model-lighting.js';
const read=p=>JSON.parse(fs.readFileSync(new URL(`../${p}`,import.meta.url))),audit=read('evidence/native/reflection-audit.json'),render=read('evidence/native/reflection-render-emulated.json');
function model(path='charact/boss4/output.bin'){const data=read(`public/assets/models/${path}.json`),g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));g.setAttribute('uv',new THREE.Float32BufferAttribute(data.mesh.uvs,2));g.setIndex(data.mesh.indices);return{data,mesh:new THREE.Mesh(g,new THREE.MeshBasicMaterial({fog:true}))};}
function world(){const scene=new THREE.Scene(),camera=new THREE.PerspectiveCamera();camera.position.set(0,150,500);camera.lookAt(0,0,0);scene.add(camera);return{scene,camera};}

test('444650 first-reflective-static probe matches265 shipped and10 adversarial original executions exactly',()=>{
 for(const row of audit.maps){const data=read(`public/assets/scenes/${row.scene}.json`),probe=new NativeReflectionProbe(data.collisions);assert.equal(probe.hasReflectiveFaces,true);
  for(const c of row.pickupProbes){const hit=probe.probe(c.position);assert.equal(!!hit,c.hit,`${row.scene}:${c.pickupIndex}`);if(hit){assert.equal(hit.height,c.planeHeight);assert.equal(hit.object,c.object);assert.equal(hit.face,c.face);}}
 }
 for(const c of audit.boundaryCases){const probe=new NativeReflectionProbe(c.parts.map(p=>({...p,kind:'static'}))),hit=probe.probe(c.native.position);assert.equal(!!hit,c.native.hit,c.name);if(hit)assert.equal(hit.height,c.native.planeHeight);}
 const fixture=audit.boundaryCases[0];assert.equal(new NativeReflectionProbe(fixture.parts.map(p=>({...p,kind:'moving'}))).probe(fixture.native.position),null);
});
test('pickup cache changes only on native reset/placement; character uses ordinary mask1 above10 query',()=>{
 const fixture=audit.boundaryCases[0],probe=new NativeReflectionProbe(fixture.parts.map(p=>({...p,kind:'static'}))),items=[{position:[0,30,0]}],cache=new NativePickupReflectionCache(probe,items);assert.equal(cache.get(0).height,10);
 const captured=cache.capture();items[0].position[0]=500;assert.equal(cache.get(0).height,10);cache.place(0,items[0].position);assert.equal(cache.get(0),null);cache.restore(captured);assert.equal(cache.get(0).height,10);cache.reset(items);assert.equal(cache.get(0),null);
 let options;assert.equal(nativeCharacterReflection((p,o)=>{options=o;return{y:20,surfaceFlags:0};},[0,30,0]),null);assert.deepEqual(options,{objectMask:1,above:10});assert.equal(nativeCharacterReflection(()=>({y:20,surfaceFlags:0x2000}),[0,30,0]).height,20);
});
test('20 original4695f0 snapshots retain hidden-body cache and preserve multiply-by-normalY plus vehicle truncation',()=>{
 for(const c of render.heroCases){const state=new NativeHeroReflectionState();state.restore(c.initial);state.update(c);assert.deepEqual(state.capture(),{enabled:c.native.enabled,height:c.native.height});assert.equal(state.vehicle.enabled,c.native.vehicleEnabled);assert.equal(state.vehicle.height,c.native.vehicleHeight);}
 for(const c of render.matrices)assert.deepEqual(nativeReflectionMatrix(c.height),c.matrix);
});
test('original checkpoint placement archives the previous graphic and probes atplayerY+120; proxyreset/archive retainmirrorfields',()=>{
 const {checkpoint:c,proxy:p}=render.lifecycle;assert.deepEqual(c.reflectionQueries,[[10,140,30]]);assert.deepEqual(c.graphicPosition,[10,140,30]);assert.equal(c.visible,true);assert.equal(c.reflectionEnabled,true);assert.equal(c.height,7.25);assert.equal(c.type,11);
 const fields=new Map(c.archivedFields.map(e=>[e.address,e]));assert.equal(fields.get('0x523640').value,'00');assert.equal(fields.get('0x523641').value,'01');assert.equal(fields.get('0x52363c').value,'0000f642');assert.ok(fields.has('0x30020029'));assert.equal(fields.has('0x30020028'),false);assert.equal(fields.has('0x30020024'),false);
 const proxyFields=new Set(p.archiveFields.map(e=>e.address));assert.equal(proxyFields.has('0x30030090'),false);assert.equal(proxyFields.has('0x30030094'),false);assert.deepEqual(p.fullObjectReset,{enabled:true,height:137});
});
test('18 original4441e0 reflected pickup corner executions match pitched view, negative plane and near rejection',()=>{
 for(const c of render.pickupCases)assert.deepEqual(nativeReflectedPickupVertices(c.position,c.width,c.height,c.planeHeight,c.view),c.vertices);
});
test('character mirrors share animated positions, own corrected RGB, retain owner passes and borrow no resource lifetime',()=>{
 const scene=world(),{mesh,data}=model();scene.scene.add(mesh);mesh.position.set(12,50,15);const originalDraw=createNativeModelDrawViews(mesh,data).attach(),sourceLight=createNativeModelLighting(data,mesh);sourceLight.update(scene.camera);
 const reflections=createNativeReflectionVisuals(scene),state={enabled:true,height:10},entry=reflections.registerModel(mesh,data,{kind:'character',index:4,getState:()=>state});reflections.update();
 assert.equal(entry.mesh.matrixWorld.elements[13],-30);assert.equal(entry.geometry.getAttribute('position'),mesh.geometry.getAttribute('position'));assert.notEqual(entry.geometry.getAttribute('color'),mesh.geometry.getAttribute('color'));assert.deepEqual(entry.geometry.getAttribute('color').array,mesh.geometry.getAttribute('color').array);
 assert.equal(entry.mesh.userData.nativeWorldOwner,undefined);for(const v of entry.draw.views){assert.equal(v.mesh.userData.nativeWorldOrder.family,'character');assert.equal(v.mesh.userData.nativeWorldOrder.index,4);assert.equal(v.mesh.userData.nativeWorldOrder.subdraw,1);assert.equal(v.material.stencilWrite,false);assert.equal(v.material.depthWrite,v.group.alpha===255);}
 const newPositions=mesh.geometry.getAttribute('position').clone();newPositions.setX(0,987);mesh.geometry.setAttribute('position',newPositions);const newColors=mesh.geometry.getAttribute('color').clone();newColors.setXYZ(0,.3,.5,.7);mesh.geometry.setAttribute('color',newColors);mesh.material.opacity=128/255;reflections.update();
 assert.equal(entry.geometry.getAttribute('position'),newPositions);assert.equal(entry.geometry.getAttribute('color').getX(0),newColors.getX(0));for(const v of entry.draw.views){assert.equal(v.mesh.userData.nativeWorldOrder.pass,1);assert.equal(v.material.depthWrite,false);assert.equal(v.material.opacity,Math.trunc(v.group.alpha*128/255)/255);}
 const replacement=mesh.geometry.clone();mesh.geometry=replacement;reflections.update();assert.equal(entry.geometry.getAttribute('position'),replacement.getAttribute('position'));
 mesh.visible=false;reflections.update();assert.equal(entry.mesh.visible,false);mesh.visible=true;reflections.update();assert.equal(entry.mesh.visible,true);state.enabled=false;reflections.update();assert.equal(entry.mesh.visible,false);
 let borrowedDisposals=0;mesh.geometry.addEventListener('dispose',()=>borrowedDisposals++);mesh.material.addEventListener('dispose',()=>borrowedDisposals++);reflections.remove(entry);reflections.dispose();reflections.dispose();assert.equal(borrowedDisposals,0);assert.equal(scene.scene.children.includes(reflections.object),false);originalDraw.dispose();mesh.geometry.dispose();mesh.material.dispose();
});
test('hero and animated pickup mirror lighting uses reflected view-space geometry without overwriting main colors',()=>{
 for(const kind of['hero','pickup']){const scene=world(),{mesh,data}=model('bonus/7-avail/output.bin');mesh.position.set(50,60,70);mesh.rotation.y=.45;scene.scene.add(mesh);const main=createNativeModelLighting(data,mesh);main.update(scene.camera);const before=mesh.geometry.getAttribute('color').array.slice(),reflections=createNativeReflectionVisuals(scene),entry=reflections.registerModel(mesh,data,{kind,index:0,subdraw:1,getState:()=>({enabled:true,height:0})});reflections.update();
  const matrix=new THREE.Matrix4().multiplyMatrices(scene.camera.matrixWorldInverse,entry.mesh.matrixWorld),expected=nativeModelColors(data.mesh.sourcePositions,data.normalFaces,matrix,data.mesh.sourceIndices);assert.deepEqual(entry.geometry.getAttribute('color').array,expected);assert.deepEqual(mesh.geometry.getAttribute('color').array,before);assert.ok(expected.some((v,i)=>v!==before[i]));for(const v of entry.draw.views)assert.equal(v.material.depthWrite,true);reflections.dispose();mesh.geometry.dispose();mesh.material.dispose();}
});
test('cached proxy mirrors require explicit enabled state and use alpha subset rather than fading all commands',()=>{
 const scene=world(),{mesh,data}=model('objects/lotnia/output.bin');scene.scene.add(mesh);const reflections=createNativeReflectionVisuals(scene),state={enabled:false,height:5,alpha:100},entry=reflections.registerModel(mesh,data,{kind:'proxy',index:3,getState:()=>state});reflections.update();assert.equal(entry.mesh.visible,false);state.enabled=true;reflections.update();
 for(const v of entry.draw.views){assert.equal(v.mesh.visible,true);assert.equal(v.mesh.userData.nativeWorldOrder.pass,1);assert.equal(v.material.opacity,Math.trunc(v.group.alpha*100/255)/255);assert.equal(v.material.depthWrite,false);}assert.throws(()=>reflections.registerModel(mesh,data,{kind:'glove',getState:()=>state}),/Unsupported/);reflections.dispose();mesh.geometry.dispose();mesh.material.dispose();
});
test('corrected deformed/activated proxy submits computed mirror instead of original duplicate main buffer and preserves expanded culling',()=>{
 const fixture=read('evidence/native/proxy-reflection-buffers-emulated.json');
 for(const variant of['deformed','activated-expanded']){
  const original=fixture.cases.find(c=>c.variant===variant&&c.alpha===255&&c.reflective&&c.pass===0&&c.hasAlpha);
  assert.deepEqual(original.events.filter(e=>e.buffer).map(e=>e.buffer),['main','main']);
  const scene=world(),{mesh,data}=model('objects/lotnia/output.bin');mesh.position.set(12,50,15);scene.scene.add(mesh);
  const state={enabled:true,height:25,alpha:255,deformed:variant==='deformed',activated:variant==='activated-expanded'},reflections=createNativeReflectionVisuals(scene),entry=reflections.registerModel(mesh,data,{kind:'proxy',index:7,getState:()=>state});reflections.update();
  assert.equal(mesh.matrixWorld.elements[13],50);assert.equal(entry.mesh.matrixWorld.elements[13],0);
  assert.ok(entry.draw.views.some(v=>v.mesh.visible));
  for(const v of entry.draw.views.filter(v=>v.mesh.visible)){assert.equal(v.mesh.userData.nativeWorldOrder.subdraw,1);if(state.activated)assert.equal(v.material.side,THREE.DoubleSide);else if(!v.group.doubleSided)assert.equal(v.material.side,THREE.FrontSide);}
  state.alpha=128;reflections.update();assert.equal(entry.draw.views.some(v=>v.mesh.visible)||entry.repeats.some(v=>v.visible),false);
  reflections.dispose();mesh.geometry.dispose();mesh.material.dispose();
 }
});
test('reflected sprites use authored world center despite view-space source mesh, follow frame maps and clean up',()=>{
 const scene=world(),source=new THREE.Mesh(new THREE.PlaneGeometry(),new THREE.MeshBasicMaterial({map:new THREE.Texture()}));source.matrixAutoUpdate=false;source.matrix.copy(scene.camera.matrixWorld);scene.scene.add(source);const reflections=createNativeReflectionVisuals(scene),state={enabled:true,height:0},position=[12,40,50],entry=reflections.registerSprite(source,{width:32,height:64,index:5,getPosition:()=>position,getState:()=>state,getVisible:()=>true});source.visible=false;reflections.update();
 assert.equal(entry.mesh.visible,true);assert.equal(entry.material.map,source.material.map);assert.equal(entry.material.blending,THREE.NoBlending);assert.equal(entry.material.depthWrite,true);assert.equal(entry.mesh.userData.nativeWorldOrder.subdraw,1);assert.equal(entry.material.stencilWrite,false);
 const next=new THREE.Texture();source.material.map=next;reflections.update();assert.equal(entry.material.map,next);let disposed=0;next.addEventListener('dispose',()=>disposed++);reflections.dispose();assert.equal(disposed,0);source.geometry.dispose();source.material.dispose();next.dispose();
});
