import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {createNativeModelDrawViews,cloneNativeModelDrawViews} from '../src/model-draw.js';

const data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/motyl1/output.bin.json',import.meta.url)));
const compile=material=>{
 const shader={uniforms:{},vertexShader:THREE.ShaderLib.basic.vertexShader,fragmentShader:THREE.ShaderLib.basic.fragmentShader};
 material.onBeforeCompile(shader,{});return shader.uniforms;
};
function fixture(){
 assert.equal(data.nativeTextureMode,1);
 const texture=new THREE.Texture();texture.userData.nativeKeyedTexture=true;
 const control=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:texture,alphaTest:.5}));
 const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
 const mesh=new THREE.Mesh(geometry,control),draw=createNativeModelDrawViews(mesh,data,{policy:'split'}).attach();
 return {texture,control,geometry,mesh,draw,dispose(){draw.dispose();geometry.dispose();control.dispose();texture.dispose();}};
}
const render=entry=>entry.material.onBeforeRender({},new THREE.Scene(),new THREE.Camera(),entry.geometry,entry.mesh,null);

test('shipped keyed model views update their own mask uniforms after sync, fades and texture replacement',()=>{
 const f=fixture(),plain=new THREE.Texture();
 try{
  const controlUniforms=compile(f.control),records=f.draw.views.map(entry=>({entry,uniforms:compile(entry.material)}));
  const originalPositions=Array.from(f.geometry.attributes.position.array),ranges=records.map(({entry})=>({...entry.geometry.drawRange}));
  for(const step of [{alpha:255,map:f.texture,enabled:1,mode:0},{alpha:128,map:f.texture,enabled:1,mode:2},{alpha:128,map:plain,enabled:0,mode:2},{alpha:255,map:f.texture,enabled:1,mode:0}]){
   f.control.map=step.map;f.draw.setPolicy({actorAlpha:step.alpha});f.draw.update();f.draw.update();
   for(const {entry,uniforms}of records){
    render(entry);assert.equal(uniforms.kaoNativeKeyedEnabled.value,step.enabled);assert.equal(uniforms.kaoNativeKeyedMode.value,step.mode);
    assert.notEqual(entry.material.onBeforeRender,f.control.onBeforeRender);
    assert.notEqual(uniforms.kaoNativeKeyedEnabled,controlUniforms.kaoNativeKeyedEnabled);
    assert.equal(entry.material.map,step.map);assert.equal(entry.material.opacity,step.alpha/255);assert.equal(entry.material.alphaTest,.5);
   }
  }
  assert.equal(controlUniforms.kaoNativeKeyedEnabled.value,0,'View callbacks must not update control shader state');
  assert.deepEqual(Array.from(f.geometry.attributes.position.array),originalPositions);
  assert.deepEqual(records.map(({entry})=>({...entry.geometry.drawRange})),ranges);
  const entry=records[0].entry,owned=entry.material.onBeforeRender;let calls=0;
  entry.material.onBeforeRender=function(...args){calls++;return owned.apply(this,args);};
  f.draw.update();render(entry);assert.equal(calls,1,'Later per-draw wrappers survive synchronization');
 }finally{plain.dispose();f.dispose();}
});

test('cloned model views retain independent callback and compiled key state',()=>{
 const f=fixture();let clonedDraw;
 try{
  const sourceUniforms=f.draw.views.map(entry=>compile(entry.material)),clone=f.mesh.clone(true);
  clonedDraw=cloneNativeModelDrawViews(f.mesh,clone);assert(clonedDraw);
  const clonedUniforms=clonedDraw.views.map(entry=>compile(entry.material));clonedDraw.update();f.draw.update();
  for(let i=0;i<clonedDraw.views.length;i++){
   render(clonedDraw.views[i]);assert.equal(clonedUniforms[i].kaoNativeKeyedEnabled.value,1);assert.equal(sourceUniforms[i].kaoNativeKeyedEnabled.value,0);
   assert.notEqual(clonedUniforms[i].kaoNativeKeyedEnabled,sourceUniforms[i].kaoNativeKeyedEnabled);
   assert.notEqual(clonedDraw.views[i].material,f.draw.views[i].material);
  }
  for(const entry of f.draw.views)render(entry);
  assert(sourceUniforms.every(uniforms=>uniforms.kaoNativeKeyedEnabled.value===1));
 }finally{clonedDraw?.dispose();f.dispose();}
});
