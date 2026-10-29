import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';import * as THREE from 'three';
import{nativeModelCommandGroups,nativeModelCommandState,nativeModelKeyedTexture,createNativeModelDrawViews,cloneNativeModelDrawViews,syncNativeModelDrawViews,disposeNativeModelDrawViews}from'../src/model-draw.js';
import{prepareNativeFogMaterials}from'../src/native-fog.js';
const load=name=>JSON.parse(fs.readFileSync(new URL(`../public/assets/models/${name}.json`,import.meta.url))),fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/model-draw-emulated.json',import.meta.url)));
function meshFor(data){const g=new THREE.BufferGeometry();g.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));g.setAttribute('uv',new THREE.Float32BufferAttribute(data.mesh.uvs,2));g.setIndex(data.mesh.indices);return new THREE.Mesh(g,new THREE.MeshBasicMaterial({fog:true,alphaTest:0}));}
test('120 original414840 executions match command alpha truncation, masks and culling mode decisions',()=>{
 for(const c of fixture.cases){const draws=[];for(const[i,alpha]of fixture.commandAlphas.entries()){const state=nativeModelCommandState({alpha,doubleSided:!!(c.flags&1)||i>=2},c.actorAlpha,{passMask:c.mask,reflected:!!c.reflected});
  if(state.visible)draws.push({mode:i%2?'strip':'fan',alpha:state.alpha,count:3,firstVertex:i*3});assert.equal(state.side,i>=2||(c.flags&1)?THREE.DoubleSide:c.reflected?THREE.BackSide:THREE.FrontSide);}
  assert.deepEqual(draws,c.draws);assert.deepEqual(c.states,c.flags&1?[[4,1]]:[[4,c.reflected?3:2],[4,1]]);
 }
});
test('forced two-sided model state overrides winding without changing authored defaults or other draw state',()=>{
 const group={alpha:127,doubleSided:false};
 for(const reflected of[false,true])for(const matrixMirrored of[false,true]){
  const options={reflected,matrixMirrored,passMask:3,policy:'owner'},ordinary=nativeModelCommandState(group,127,options),forced=nativeModelCommandState(group,127,{...options,forceDoubleSided:true});
  assert.equal(ordinary.side,reflected!==matrixMirrored?THREE.BackSide:THREE.FrontSide);
  assert.deepEqual(forced,{...ordinary,side:THREE.DoubleSide});
 }
 const data=load('particle/ring/ring.msh'),mesh=meshFor(data),source=createNativeModelDrawViews(mesh,data).attach(),copy=new THREE.Mesh(mesh.geometry,mesh.material.clone()),clone=cloneNativeModelDrawViews(mesh,copy);
 clone.setPolicy({forceDoubleSided:true});clone.update();for(const entry of clone.views){assert.equal(entry.material.side,THREE.DoubleSide);assert.equal(entry.material.forceSinglePass,true);}
 assert.equal(clone.options.forceDoubleSided,true);for(const entry of source.views)assert.equal(entry.material.side,THREE.FrontSide);
 clone.setPolicy({forceDoubleSided:false});clone.update();for(const entry of clone.views)assert.equal(entry.material.side,THREE.FrontSide);
 clone.dispose();source.dispose();copy.material.dispose();mesh.geometry.dispose();mesh.material.dispose();
});
test('all303 shipped model command ranges match the inventory and loader alpha exception',()=>{
 const inventory=JSON.parse(fs.readFileSync(new URL('../evidence/native/model-draw-inventory.json',import.meta.url)));
 for(const row of inventory.models){const data=load(row.source),groups=nativeModelCommandGroups(data);assert.equal(groups.reduce((n,g)=>n+g.count,0),data.mesh.indices.length,row.source);
  for(const c of row.commands){const g=groups.find(g=>g.start<=c.start&&g.start+g.count>=c.start+c.count);assert.equal(g.alpha,c.alpha,row.source);assert.equal(g.doubleSided,c.doubleSided,row.source);}
  assert.equal(nativeModelKeyedTexture(data),row.nativeTextureMode===1);
 }
 const source=load('charact/chmurka/output.bin');assert.equal(nativeModelCommandGroups(source)[0].alpha,165);assert.equal(nativeModelCommandGroups({...source,modelFlags:0})[0].alpha,255);assert.equal(nativeModelCommandGroups({...source,facesRaw:[[0,0,0,0,0,0,0,0]]})[0].alpha,255);
});
test('ordinary character split preserves boss4 opaque body and76alpha double-sided commands; fading actor moves all to pass1',()=>{
 const data=load('charact/boss4/output.bin'),mesh=meshFor(data),control=mesh.material,adapter=createNativeModelDrawViews(mesh,data,{policy:'split'}).attach();assert.equal(mesh.material,control);assert.equal(mesh.geometry.drawRange.count,0);
 const translucent=adapter.views.filter(e=>e.group.alpha===76);assert.ok(translucent.length);for(const e of translucent){assert.equal(e.material.opacity,76/255);assert.equal(e.material.side,THREE.DoubleSide);assert.equal(e.material.transparent,true);assert.equal(e.material.depthWrite,false);}
 assert.ok(adapter.views.some(e=>!e.material.transparent&&e.material.depthWrite));control.opacity=127/255;adapter.update();for(const e of adapter.views){assert.equal(e.material.opacity,Math.trunc(e.group.alpha*127/255)/255);assert.equal(e.material.transparent,true);assert.equal(e.material.depthWrite,false);assert.equal(e.material.alphaTest,0);}
 adapter.dispose();assert.equal(mesh.geometry.drawRange.count,Infinity);assert.equal(mesh.children.length,0);mesh.geometry.dispose();control.dispose();
});
test('caller policy retains alpha0 clock draws, hero blend/depth and later color/geometry attributes',()=>{
 const data=load('charact/denis.win/clock/output.bin'),mesh=meshFor(data),adapter=createNativeModelDrawViews(mesh,data).attach(),control=mesh.material,zero=adapter.views.find(e=>e.group.alpha===0);assert.ok(zero);assert.equal(zero.mesh.visible,true);assert.equal(zero.material.transparent,false);assert.equal(zero.material.depthWrite,true);
 const color=new THREE.Float32BufferAttribute(new Float32Array(data.mesh.positions.length).fill(.75),3);mesh.geometry.setAttribute('color',color);control.vertexColors=true;control.opacity=64/255;control.transparent=true;adapter.update();
 for(const e of adapter.views){assert.equal(e.geometry.getAttribute('color'),color);assert.equal(e.material.transparent,true);assert.equal(e.material.depthWrite,true);assert.equal(e.material.alphaTest,0);}
 const scene=new THREE.Scene();scene.add(mesh);prepareNativeFogMaterials(scene);const shader={vertexShader:THREE.ShaderLib.basic.vertexShader,fragmentShader:THREE.ShaderLib.basic.fragmentShader};zero.material.onBeforeCompile(shader);assert.match(shader.vertexShader,/vKaoFogAmount/);assert.match(shader.fragmentShader,/sRGBTransferOETF/);
 adapter.update();const version=zero.material.version;adapter.update();assert.equal(zero.material.version,version);adapter.dispose();mesh.geometry.dispose();control.dispose();
});
test('pickup mesh clones share live animated buffers but own view materials and suppression reference counts',()=>{
 const data=load('bonus/7-avail/output.bin'),mesh=meshFor(data),a=createNativeModelDrawViews(mesh,data).attach(),copy=mesh.clone(),b=cloneNativeModelDrawViews(mesh,copy);assert.notEqual(a.views[0].material,b.views[0].material);assert.equal(a.views[0].geometry.getAttribute('position'),b.views[0].geometry.getAttribute('position'));
 mesh.geometry.getAttribute('position').setX(0,123);assert.equal(b.views[0].geometry.getAttribute('position').getX(0),123);b.dispose();assert.equal(mesh.geometry.drawRange.count,0);a.dispose();assert.equal(mesh.geometry.drawRange.count,Infinity);mesh.geometry.dispose();mesh.material.dispose();
});
test('explosion clone draws all expanded command triangles, follows replacement colors and owns only its views',()=>{
 const data=load('objects/lotnia/output.bin'),mesh=meshFor(data),a=createNativeModelDrawViews(mesh,data,{policy:'split'}).attach(),exploded=new THREE.Mesh(mesh.geometry.toNonIndexed(),mesh.material),b=cloneNativeModelDrawViews(mesh,exploded);
 assert.equal(exploded.geometry.index,null);assert.equal(b.views.reduce((n,e)=>n+e.geometry.drawRange.count,0),exploded.geometry.getAttribute('position').count);assert.ok(b.views.some(e=>e.material.opacity===127/255));
 const colors=new THREE.Float32BufferAttribute(new Float32Array(exploded.geometry.getAttribute('position').count*3).fill(.4),3);exploded.geometry.setAttribute('color',colors);b.update();assert.equal(b.views[0].geometry.getAttribute('color'),colors);
 let sourceDisposals=0;mesh.geometry.addEventListener('dispose',()=>sourceDisposals++);mesh.material.addEventListener('dispose',()=>sourceDisposals++);b.dispose();a.dispose();assert.equal(sourceDisposals,0);assert.equal(exploded.geometry.drawRange.count,Infinity);exploded.geometry.dispose();mesh.geometry.dispose();mesh.material.dispose();
});

test('view culling compensates Three automatic negative determinant winding and sync follows geometry replacement',()=>{
 const data=load('charact/denis.win/clock/output.bin'),mesh=meshFor(data),a=createNativeModelDrawViews(mesh,data).attach(),scene=new THREE.Scene();scene.add(mesh);
 mesh.userData.nativeParticleOrder={slot:5,primitive:'model',index:2};mesh.userData.nativeWorldOrder={owner:4};mesh.scale.x=-1;syncNativeModelDrawViews(scene);assert.equal(a.views[0].mesh.userData.nativeParticleOrder,mesh.userData.nativeParticleOrder);assert.equal(a.views[0].mesh.userData.nativeWorldOrder,mesh.userData.nativeWorldOrder);a.views[0].mesh.userData.nativeWorldOrder={owner:4,subgroup:2};assert.equal(a.views[0].material.side,THREE.BackSide);
 a.setPolicy({reflected:true});syncNativeModelDrawViews(scene);assert.equal(a.views[0].material.side,THREE.FrontSide);assert.equal(a.views[0].mesh.userData.nativeWorldOrder.subgroup,2);
 mesh.scale.x=1;syncNativeModelDrawViews(scene);assert.equal(a.views[0].material.side,THREE.BackSide);
 const previous=mesh.geometry,replacement=previous.clone();mesh.geometry=replacement;syncNativeModelDrawViews(scene);assert.equal(previous.drawRange.count,Infinity);assert.equal(replacement.drawRange.count,0);assert.equal(a.views[0].geometry.getAttribute('position'),replacement.getAttribute('position'));
 disposeNativeModelDrawViews(scene);assert.equal(replacement.drawRange.count,Infinity);assert.equal(mesh.children.length,0);previous.dispose();replacement.dispose();mesh.material.dispose();
});

test('explicit owner mask and hard-coded actoralpha represent cached proxy alpha subset without character fade',()=>{
 const data=load('objects/lotnia/output.bin'),mesh=meshFor(data),adapter=createNativeModelDrawViews(mesh,data,{actorAlpha:255,passMask:2}).attach();mesh.material.opacity=20/255;adapter.update();
 for(const entry of adapter.views){assert.equal(entry.material.opacity,entry.group.alpha/255);assert.equal(entry.mesh.visible,entry.group.alpha!==255);}
 adapter.setPolicy({actorAlpha:undefined,passMask:3});adapter.update();for(const entry of adapter.views)assert.equal(entry.material.opacity,Math.trunc(entry.group.alpha*20/255)/255);adapter.dispose();mesh.geometry.dispose();mesh.material.dispose();
});
test('PD089: a suppressed transparent double-sided control draw no longer bumps programs every frame',()=>{
 // Three r186 renderObject: onBeforeRender, two-pass side swap with needsUpdate, onAfterRender.
 const renderObject=(object,material)=>{object.onBeforeRender(null,null,null,object.geometry,material,null);
  if(material.transparent===true&&material.side===THREE.DoubleSide&&material.forceSinglePass===false){material.side=THREE.BackSide;material.needsUpdate=true;material.side=THREE.FrontSide;material.needsUpdate=true;material.side=THREE.DoubleSide;}
  object.onAfterRender(null,null,null,object.geometry,material,null);};
 const data=load('particle/ring/ring.msh'),mesh=meshFor(data);mesh.material.transparent=true;mesh.material.side=THREE.DoubleSide;
 const draw=createNativeModelDrawViews(mesh,data).attach();assert.equal(mesh.geometry.drawRange.count,0);
 const control=mesh.material.version,views=draw.views.map(e=>e.material.version);
 for(let frame=0;frame<5;frame++){draw.update();renderObject(mesh,mesh.material);for(const e of draw.views)renderObject(e.mesh,e.material);}
 assert.equal(mesh.material.version,control);assert.equal(mesh.material.forceSinglePass,false);
 assert.deepEqual(draw.views.map(e=>e.material.version),views);
 // Unsuppressed (detached) the control keeps Three's ordinary two-pass behaviour.
 draw.detach();assert.notEqual(mesh.geometry.drawRange.count,0);assert.equal(Object.hasOwn(mesh,'onBeforeRender'),false);
 renderObject(mesh,mesh.material);assert.equal(mesh.material.version,control+2);
 draw.dispose();mesh.geometry.dispose();mesh.material.dispose();
});
