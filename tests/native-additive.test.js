import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {nativeAdditiveDiffuse,applyNativeAdditiveDiffuse,prepareNativeAdditiveMaterials} from '../src/native-additive.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {applyNativeFog} from '../src/native-fog.js';
import {createNativeMoons,nativeMoonData} from '../src/moon-sky.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/additive-upload-emulated.json',import.meta.url)));
const additive=()=>applyNativeColorModulation(new THREE.MeshBasicMaterial({blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:false}));
const shader=()=>({uniforms:{},vertexShader:THREE.ShaderLib.basic.vertexShader,fragmentShader:THREE.ShaderLib.basic.fragmentShader});

test('Original DLL uploads match all65536 channel-alpha pairs and1760 source fog/mode vertices',()=>{
 for(let alpha=0;alpha<256;alpha++)for(let channel=0;channel<256;channel++){
  const input=((alpha<<24)|channel*0x10101)>>>0;
  assert.equal(nativeAdditiveDiffuse(input),fixture.grid[alpha][channel],`${alpha}/${channel}`);
 }
 for(const c of fixture.cases){const value=c.mode===1?nativeAdditiveDiffuse(c.input,c.fogEnabled?c.visibility:255,{line:c.kind==='line'}):c.input;assert.equal(value,c.output,JSON.stringify(c));}
 assert.equal(nativeAdditiveDiffuse(0xff010305),0xff000204);
 assert.equal(nativeAdditiveDiffuse(0xffffffff),0xfffefefe);
 assert.equal(nativeAdditiveDiffuse(0xffffffff,0),0xff000000);
 assert.equal(nativeAdditiveDiffuse(0xffffffff,0,{line:true}),0xfffefefe);
 assert.deepEqual(fixture.constants,{alphaScale:1/255,fogScale:1/64,channelBias:.5});
});

test('Additive hook converts vertex diffuse before interpolation and composes with both fog hook orders',()=>{
 for(const fogFirst of[false,true]){
  const m=additive();if(fogFirst)applyNativeFog(m);applyNativeAdditiveDiffuse(m);if(!fogFirst)applyNativeFog(m);
  const s=shader();m.onBeforeCompile(s);
  assert.match(s.vertexShader,/vKaoAdditiveRGB=kaoAdditiveConvert/);
  assert.match(s.vertexShader,/float factor=kaoAdditiveAlphaFactors/);
  assert.match(s.vertexShader,/kaoAdditiveVisibility\(-mvPosition.z\)/);
  assert.match(s.fragmentShader,/diffuseColor.rgb\*=vKaoAdditiveRGB/);
  assert.ok(s.fragmentShader.indexOf('sRGBTransferOETF')<s.fragmentShader.indexOf('diffuseColor.rgb*=vKaoAdditiveRGB'));
  assert.ok(s.fragmentShader.indexOf('diffuseColor.rgb*=vKaoAdditiveRGB')<s.fragmentShader.indexOf('sRGBTransferEOTF'));
  assert.match(s.fragmentShader,/if\(kaoAdditiveEnabled<0.5\)[{]?\s*(#ifdef USE_FOG\s*)?gl_FragColor.rgb=mix/);
  assert.doesNotMatch(s.fragmentShader,/diffuseColor.rgb\*=diffuseColor.a/);
 }
});

test('Render preparation refreshes alpha, color, global fog and line path while allowing blend changes',()=>{
 const scene=new THREE.Scene();scene.fog=new THREE.Fog(0,1800,2500);const m=additive();m.opacity=100/255;m.color.setRGB(.2,.4,.6);const mesh=new THREE.Mesh(new THREE.BufferGeometry(),m);scene.add(mesh);
 assert.equal(prepareNativeAdditiveMaterials(scene),1);const s=shader();m.onBeforeCompile(s);const u=s.uniforms;
 assert.equal(u.kaoAdditiveEnabled.value,1);assert.equal(u.kaoAdditiveFogEnabled.value,1);assert.equal(u.kaoAdditiveFogNear.value,1800);assert.equal(u.kaoAdditiveFogFar.value,2500);
 assert.equal(u.kaoAdditiveAlpha.value,100/255);assert.deepEqual(u.kaoAdditiveRGB.value,[.2,.4,.6]);assert.equal(m.fog,false);
 m.blendSrc=THREE.SrcAlphaFactor;m.blendDst=THREE.OneMinusSrcAlphaFactor;m.opacity=.5;prepareNativeAdditiveMaterials(scene);assert.equal(u.kaoAdditiveEnabled.value,0);assert.equal(u.kaoAdditiveAlpha.value,.5);
 const line=new THREE.Line(new THREE.BufferGeometry(),additive());scene.add(line);prepareNativeAdditiveMaterials(scene);const ls=shader();line.material.onBeforeCompile(ls);assert.equal(ls.uniforms.kaoAdditiveLine.value,1);
 const version=m.version;prepareNativeAdditiveMaterials(scene);assert.equal(m.version,version);
});

test('Cloned materials reinstall real additive and encoded hooks; unrelated and custom shaders stay untouched',()=>{
 const scene=new THREE.Scene(),original=additive();applyNativeAdditiveDiffuse(original);const clone=original.clone(),ordinary=new THREE.MeshBasicMaterial(),custom=new THREE.ShaderMaterial();
 scene.add(new THREE.Mesh(new THREE.BufferGeometry(),[clone,ordinary,custom]));prepareNativeAdditiveMaterials(scene);const s=shader();clone.onBeforeCompile(s);
 assert.match(s.vertexShader,/vKaoAdditiveRGB=kaoAdditiveConvert/);assert.match(s.fragmentShader,/sRGBTransferOETF/);assert.equal(ordinary.userData.nativeAdditiveDiffuse,undefined);assert.equal(custom.userData.nativeAdditiveDiffuse,undefined);
});

test('Celestial renderer converts original alpha254 marker at the later additive upload without changing geometry evidence',async()=>{
 const moons=await createNativeMoons({'moon.enable':'1','moon.texture':'sun','moon.alpha':'255'},async()=>new THREE.Texture());
 const source=nativeMoonData(moons.records[0]),material=moons.object.children[0].material;
 assert.equal(source.rgba[3],254);assert.equal(material.uniforms.uIntensity.value,(nativeAdditiveDiffuse(((254<<24)|source.rgba[0]*0x10101)>>>0)&255)/255);assert.match(material.fragmentShader,/vec4\(encoded,1.0\)/);moons.dispose();
});
