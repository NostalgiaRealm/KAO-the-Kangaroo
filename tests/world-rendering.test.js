import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {createNativeModelDrawViews} from '../src/model-draw.js';
import {prepareNativeWorldRendering} from '../src/world-rendering.js';

function sceneForModel(source,kind,alpha=255){
 const data=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/${source}.json`,import.meta.url)));
 const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
 const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial({opacity:alpha/255}));mesh.userData.nativeWorldOwner={kind,sourceIndex:4,sourceOffset:42};
 const draw=createNativeModelDrawViews(mesh,data).attach(),resources=[];
 const scene={scene:new THREE.Scene(),modelDraws:new Map([[mesh,draw]]),own:r=>(resources.push(r),r),objectStates:{get:()=>({alpha})}};scene.scene.add(mesh);
 return{mesh,draw,scene,dispose(){draw.dispose();geometry.dispose();mesh.material.dispose();for(const r of resources)r.dispose();}};
}
test('integrated cached glider proxy preserves authored127 alpha; owner fade hides its opaque command subset',()=>{
 const q=sceneForModel('objects/lotnia/output.bin','proxy',128);prepareNativeWorldRendering(q.scene);
 const visible=q.draw.views.filter(v=>v.mesh.visible);assert.ok(visible.length);assert.ok(visible.every(v=>v.group.alpha===127));
 for(const v of visible){assert.equal(v.material.opacity,127/255);assert.equal(v.material.depthWrite,false);assert.equal(v.material.depthFunc,THREE.LessDepth);assert.equal(v.mesh.userData.nativeWorldOrder.pass,1);assert.equal(v.material.blendSrc,THREE.SrcAlphaFactor);}
 q.dispose();
});
test('integrated hero clock retains zero-alpha opaque RGB commands in world pass0 and blends only when owner fades',()=>{
 const q=sceneForModel('charact/denis.win/clock/output.bin','idle-prop');prepareNativeWorldRendering(q.scene);
 const zero=q.draw.views.find(v=>v.group.alpha===0);assert.equal(zero.mesh.visible,true);assert.equal(zero.material.opacity,0);assert.equal(zero.material.blending,THREE.NoBlending);assert.equal(zero.material.depthWrite,true);assert.equal(zero.mesh.userData.nativeWorldOrder.family,'hero');
 q.mesh.material.opacity=100/255;q.draw.update();prepareNativeWorldRendering(q.scene);
 assert.equal(zero.mesh.visible,true);assert.equal(zero.material.blending,THREE.CustomBlending);assert.equal(zero.material.depthWrite,true);assert.equal(zero.mesh.userData.nativeWorldOrder.pass,0);q.dispose();
});
test('integrated map owner fading changes pass and blend without multiplying original strip alpha',()=>{
 const geometry=new THREE.BufferGeometry();geometry.setAttribute('color',new THREE.Float32BufferAttribute([1,.5,0,182/255],4));
 const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial({vertexColors:true}));mesh.userData.nativeWorldOwner={kind:'moving',sourceIndex:8,sourceOffset:8,part:{displayPass:0,displayOrder:3,blendMode:0,doubleSided:false,texture:2}};
 const scene={scene:new THREE.Scene(),modelDraws:new Map(),objectStates:{get:()=>({alpha:64})}};scene.scene.add(mesh);prepareNativeWorldRendering(scene);
 assert.equal(mesh.material.opacity,1);assert.equal(mesh.geometry.getAttribute('color').getW(0),Math.fround(182/255));assert.equal(mesh.material.depthWrite,false);assert.equal(mesh.material.blendSrc,THREE.SrcAlphaFactor);assert.deepEqual(mesh.userData.nativeWorldOrder,{pass:1,family:'moving',index:8,subdraw:0,command:3});geometry.dispose();mesh.material.dispose();
});
test('activated proxy repeats only original opaque commands in the strict second world pass',()=>{
 const q=sceneForModel('objects/lotnia/output.bin','proxy');q.mesh.userData.nativeWorldOwner.exploded=true;prepareNativeWorldRendering(q.scene);
 const opaque=q.draw.views.filter(v=>v.group.alpha===255);assert.ok(opaque.length);for(const v of opaque){assert.equal(v.mesh.visible,true);assert.equal(v.worldRepeats.length,1);assert.equal(v.worldRepeats[0].material.depthFunc,THREE.LessDepth);assert.equal(v.worldRepeats[0].material.side,THREE.DoubleSide);}
 for(const v of q.draw.views.filter(v=>v.group.alpha<255))assert.equal(v.mesh.visible,false);
 q.dispose();
});
