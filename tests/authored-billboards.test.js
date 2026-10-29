import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';import * as THREE from 'three';
import {decodeAuthoredBillboard,authoredBillboardDrawState,authoredBillboardViewVertices,createAuthoredBillboardVisuals} from '../src/authored-billboards.js';
import {prepareTextureAnimations} from '../src/texture-animation.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/authored-billboards-emulated.json',import.meta.url))),identity=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
test('all328 shipped billboard records decode identically to original455200',()=>{
 for(const item of fixture.loaded){const d=decodeAuthoredBillboard(item.record),n=item.native;for(const key of ['vertexCount','orientation','blendMode','alpha','color','texture','uv'])assert.deepEqual(d[key],n[key],`${item.scene}:${item.index}:${key}`);assert.equal(d.enabled,!!n.enabled);assert.equal(d.linkIndex>=0,n.linked);}
});
test('56 original418a20 executions match pass, geometry, color,UV and all-vertex near rejection',()=>{
 for(const c of fixture.cases){const record=decodeAuthoredBillboard(c.record),state=authoredBillboardDrawState(record),vertices=authoredBillboardViewVertices(record,c.view,{pass:c.pass,difficulty:c.difficulty,link:{initial:[10,20,30],current:[110,220,330]}});
  assert.deepEqual(vertices?[vertices]:[],c.native.views,c.name||`${record.orientation}/${record.blendMode}/${record.alpha}/${c.pass}`);
  if(vertices){assert.equal(c.native.draws.length,1);for(let i=0;i<vertices.length;i++){assert.equal(state.rgba,c.native.draws[0][i].rgba);assert.deepEqual(record.uv.slice(i*2,i*2+2),c.native.draws[0][i].uv);}assert.deepEqual(c.native.states[0],[5,state.blendMode]);}
 }
 const record=decodeAuthoredBillboard(fixture.cases[1].record);assert.equal(authoredBillboardViewVertices(record,identity,{enabled:false}),null);
});
test('authored renderer binds shared texture schedule, restores visibility and retains native world pass/depth states',async()=>{
 const source=fixture.cases.find(c=>c.record.unknown[1]===65281).record,record0={...source,name:'opaque',unknown:[...source.unknown]};record0.unknown[1]=65280;
 const maps=[new THREE.Texture(),new THREE.Texture(),new THREE.Texture()],bindings=[[],[],[]],camera=new THREE.PerspectiveCamera(),registered=[];
 const scene={scene:new THREE.Scene(),camera,difficulty:2,data:{billboards:[source,record0],textures:[{},{},{url:'first',animation:{frames:[{url:'first',delay:1},{url:'second',delay:1}],tickDivisor:4}}]},worldOwner:(mesh,info)=>registered.push(info)};
 const visuals=await createAuthoredBillboardVisuals(scene,{maps,bindings});assert.equal(bindings[2].length,2);assert.equal(registered.length,2);assert.equal(registered[0].kind,'billboard');
 const [additive,opaque]=visuals.entries;assert.equal(additive.material.blendSrc,THREE.OneFactor);assert.equal(additive.material.blendDst,THREE.OneFactor);assert.equal(additive.material.fog,false);assert.equal(additive.material.depthWrite,false);assert.equal(additive.material.depthFunc,THREE.LessDepth);assert.equal(opaque.material.blending,THREE.NoBlending);assert.equal(opaque.material.depthWrite,true);assert.equal(opaque.material.depthFunc,THREE.LessEqualDepth);assert.equal(opaque.material.fog,true);
 const second=new THREE.Texture(),tracks=await prepareTextureAnimations(scene.data.textures,async url=>url==='second'?second:maps[2],bindings);tracks.updateNativeTicks(4);assert.equal(additive.material.map,second);
 visuals.update();assert.equal(additive.mesh.visible,true);assert.deepEqual(Array.from(additive.position.array),[-23,37.5,-100,25,37.5,-100,25,-33.5,-100,-23,-33.5,-100]);
 visuals.resolve({object:'g_fixture',method:'vvisible',args:[false]})();assert.equal(visuals.resolve({object:'g_fixture',method:'bvisible',args:[]})(),false);visuals.update();assert.equal(additive.mesh.visible,false);const snapshot=visuals.capture();visuals.reset();visuals.update();assert.equal(additive.mesh.visible,true);visuals.restore(snapshot);visuals.update();assert.equal(additive.mesh.visible,false);
 visuals.reset();camera.position.z=-200;visuals.update();assert.equal(additive.mesh.visible,false);camera.position.z=0;visuals.update();assert.equal(additive.mesh.visible,true);
 let textureDisposals=0;for(const map of maps)map.addEventListener('dispose',()=>textureDisposals++);visuals.dispose();assert.equal(bindings[2].length,0);assert.equal(scene.scene.children.length,0);assert.equal(textureDisposals,0);visuals.dispose();
});
test('loading cancellation disposes created billboard geometry/material and removes partial bindings',async()=>{
 const record=fixture.cases[1].record,controller=new AbortController(),bindings=[[],[],[]],scene={scene:new THREE.Scene(),difficulty:2,data:{billboards:[record,record],textures:[{},{},{url:'map'}]},texture:async()=>{if(bindings[2].length)controller.abort();return new THREE.Texture();}};
 await assert.rejects(createAuthoredBillboardVisuals(scene,{bindings,signal:controller.signal}),{name:'AbortError'});assert.equal(bindings[2].length,0);assert.equal(scene.scene.children.length,0);
});
