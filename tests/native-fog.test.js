import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';import{MeshBasicMaterial,ShaderMaterial,LineBasicMaterial,Scene,Mesh,BufferGeometry,ShaderLib,Color,SRGBColorSpace}from'three';
import{NATIVE_KEYED_ALPHA_FRAGMENT}from'../src/native-keyed-texture.js';
import{nativeFogAmountByte,applyNativeFog,prepareNativeFogMaterials}from'../src/native-fog.js';
import{applyNativeColorModulation}from'../src/model-lighting.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/fog-emulated.json',import.meta.url)));
test('Original DLL fog upload matches linear vertex quantization including ties-to-even',()=>{
 for(const c of fixture.cases){assert.equal(nativeFogAmountByte(c.depth,c.near,c.far,c.enabled),c.fogAmountByte,JSON.stringify(c));assert.equal(c.diffuse,0xff89abcd);}
 assert.equal(nativeFogAmountByte(.5,0,255),0);assert.equal(nativeFogAmountByte(1.5,0,255),2);assert.equal(nativeFogAmountByte(2.5,0,255),2);
 assert.deepEqual(fixture.colorStates,[[34,0xffbebebe],[34,0xff1020f0],[34,0xff000000]]);
});
test('Dynamically added standard fog materials are installed while custom shader and disabled-fog paths remain explicit',()=>{
 const scene=new Scene(),fog=new MeshBasicMaterial(),disabled=new MeshBasicMaterial({fog:false}),custom=new ShaderMaterial({fog:true}),line=new LineBasicMaterial({fog:true});
 scene.add(new Mesh(new BufferGeometry(),[fog,disabled,custom]));prepareNativeFogMaterials(scene);
 assert.equal(fog.userData.nativeVertexFog,true);assert.equal(disabled.userData.nativeVertexFog,undefined);assert.equal(custom.userData.nativeVertexFog,undefined);
 const version=fog.version;scene.add(new Mesh(new BufferGeometry(),line));prepareNativeFogMaterials(scene);assert.equal(fog.version,version);assert.equal(line.userData.nativeVertexFog,true);
});
test('Original sky frontend applies fog coefficient to dome depth but exempts alpha254 celestial vertices',()=>{
 const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/sky-fog-emulated.json',import.meta.url)));
 for(const c of fixture.cases)for(let i=0;i<c.depths.length;i++){
  const expected=c.alpha===254?c.depths[i]:Math.fround(c.depths[i]*c.coefficient);
  assert.equal(c.native[i].depth,expected);assert.equal(c.native[i].color>>>24,c.alpha);
  assert.equal(c.native[i].rhw,expected?Math.fround(1/expected):null);
 }
});
test('Native fog hook composes with encoded modulation, interpolates fog not depth and preserves output-space blend',()=>{
 for(const reverse of[false,true]){const m=new MeshBasicMaterial();let previous=0;m.onBeforeCompile=()=>previous++;
  if(reverse){applyNativeFog(m);applyNativeColorModulation(m);}else{applyNativeColorModulation(m);applyNativeFog(m);}const key=m.customProgramCacheKey();applyNativeFog(m);assert.equal(m.customProgramCacheKey(),key);
  const shader={vertexShader:ShaderLib.basic.vertexShader,fragmentShader:ShaderLib.basic.fragmentShader};m.onBeforeCompile(shader);assert.equal(previous,1);
  assert.match(shader.vertexShader,/vKaoFogAmount=kaoFogAmount\(-mvPosition.z,fogNear,fogFar\)/);assert.doesNotMatch(shader.vertexShader,/#include <fog_vertex>/);
  assert.match(shader.fragmentShader,/sRGBTransferOETF/);assert.match(shader.fragmentShader,/mix\(gl_FragColor.rgb,fogColor,vKaoFogAmount\)/);assert.doesNotMatch(shader.fragmentShader.replace(NATIVE_KEYED_ALPHA_FRAGMENT,''),/smoothstep|#include <fog_fragment>/); //the keyed alpha test inlines three's alpha-to-coverage smoothstep
  assert.ok(shader.fragmentShader.indexOf('#include <colorspace_fragment>')<shader.fragmentShader.indexOf('mix(gl_FragColor.rgb,fogColor,vKaoFogAmount)'));
 }
 // Same output-space color conversion used by Three refreshFogUniforms.
 const c=new Color(0x1020f0),out={};c.getRGB(out,SRGBColorSpace);assert.ok(Math.abs(out.r-16/255)<1e-5);assert.ok(Math.abs(out.b-240/255)<1e-5);
});
test('Material clones reinstall both shader hooks despite copied diagnostic userData',()=>{
 const original=new MeshBasicMaterial();applyNativeColorModulation(original);applyNativeFog(original);
 const clone=original.clone();assert.equal(clone.userData.nativeVertexFog,true);assert.equal(clone.userData.nativeEncodedModulation,true);
 applyNativeColorModulation(clone);applyNativeFog(clone);
 const shader={vertexShader:ShaderLib.basic.vertexShader,fragmentShader:ShaderLib.basic.fragmentShader};clone.onBeforeCompile(shader);
 assert.match(shader.vertexShader,/vKaoFogAmount=kaoFogAmount/);assert.match(shader.fragmentShader,/sRGBTransferOETF/);assert.match(shader.fragmentShader,/mix\(gl_FragColor.rgb,fogColor,vKaoFogAmount\)/);
 const key=clone.customProgramCacheKey(),version=clone.version;applyNativeFog(clone);applyNativeColorModulation(clone);assert.equal(clone.customProgramCacheKey(),key);assert.equal(clone.version,version);
});


test('Original mode0/2 inherit scene fog while mode1/3 disable raster fog',()=>{
 for(const c of fixture.blendFogStates){
  const states=new Map(c.states);assert.equal(states.get(28),Number(c.enabled&&(c.mode===0||c.mode===2)),JSON.stringify(c));
  assert.equal(states.get(19),[2,2,5,1][c.mode]);assert.equal(states.get(20),[1,2,6,3][c.mode]);
 }
});
