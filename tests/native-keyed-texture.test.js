import test from 'node:test';
import assert from 'node:assert/strict';
import * as T from 'three';
import {configureNativeTexture} from '../src/native-texture.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {applyNativeAdditiveDiffuse} from '../src/native-additive.js';
import {isNativeKeyedTexture,nativeKeyedBlendMode} from '../src/native-keyed-texture.js';
import {createBallisticHazardVisuals} from '../src/ballistic-hazard-visuals.js';

const shader=()=>({uniforms:{},vertexShader:T.ShaderLib.basic.vertexShader,fragmentShader:T.ShaderLib.basic.fragmentShader});
const keyed=()=>configureNativeTexture(new T.Texture(),{keyed:true});
const material=(options={})=>applyNativeColorModulation(new T.MeshBasicMaterial({map:keyed(),alphaTest:.5,...options}));

test('key identity is explicit and survives texture/material clones without replacing source RGBA',()=>{
 const pixels=new Uint8Array([1,129,254,0,255,17,41,255]);
 const map=configureNativeTexture(new T.DataTexture(pixels,2,1),{keyed:true});
 const clone=map.clone();assert.equal(isNativeKeyedTexture(clone),true);assert.equal(clone.image.data,pixels);
 assert.deepEqual([...pixels],[1,129,254,0,255,17,41,255]);
 assert.equal(isNativeKeyedTexture(configureNativeTexture(new T.Texture())),false);
 const a=material({map}),b=applyNativeColorModulation(a.clone()),sa=shader(),sb=shader();
 a.onBeforeCompile(sa);b.onBeforeCompile(sb);a.onBeforeRender();b.onBeforeRender();
 assert.equal(sa.fragmentShader,sb.fragmentShader);assert.equal(sb.uniforms.kaoNativeKeyedEnabled.value,1);
 assert.equal(b.alphaTest,.5);assert.equal(b.map,map);
});

test('native blend selection follows actual draw factors and treats opaque list draws as mode0',()=>{
 const m=material();assert.equal(nativeKeyedBlendMode(m),0);
 m.transparent=true;assert.equal(nativeKeyedBlendMode(m),2);
 m.blending=T.CustomBlending;m.blendEquation=T.AddEquation;
 for(const[mode,src,dst]of[[0,T.OneFactor,T.ZeroFactor],[1,T.OneFactor,T.OneFactor],[2,T.SrcAlphaFactor,T.OneMinusSrcAlphaFactor],[3,T.ZeroFactor,T.SrcColorFactor]]){
  m.blendSrc=src;m.blendDst=dst;assert.equal(nativeKeyedBlendMode(m),mode);
 }
 m.blendEquation=T.SubtractEquation;assert.equal(nativeKeyedBlendMode(m),-1);
});

test('uniforms follow animated texture and blend changes without copying hooks or suppressing prior callbacks',()=>{
 const m=new T.MeshBasicMaterial({map:keyed(),transparent:true});let renders=0;
 m.onBeforeRender=()=>renders++;applyNativeColorModulation(m);const s=shader();m.onBeforeCompile(s);
 m.onBeforeRender();assert.equal(s.uniforms.kaoNativeKeyedEnabled.value,1);assert.equal(s.uniforms.kaoNativeKeyedMode.value,2);
 m.map=configureNativeTexture(new T.Texture());m.onBeforeRender();assert.equal(s.uniforms.kaoNativeKeyedEnabled.value,0);
 m.map=keyed();m.blending=T.NoBlending;m.onBeforeRender();assert.equal(s.uniforms.kaoNativeKeyedMode.value,0);
 assert.equal(renders,3);
});

test('key test retains sampled coverage after the additive hook forces fragment alpha1',()=>{
 const m=material({transparent:true,blending:T.CustomBlending,blendSrc:T.OneFactor,blendDst:T.OneFactor,blendEquation:T.AddEquation});
 applyNativeAdditiveDiffuse(m);const s=shader();m.onBeforeCompile(s);m.onBeforeRender();
 assert.equal(s.uniforms.kaoNativeKeyedMode.value,1);
 assert.ok(s.fragmentShader.indexOf('diffuseColor.a=1.0')<s.fragmentShader.indexOf('kaoCoverage=sampledDiffuseColor.a'));
 assert.match(s.fragmentShader,/kaoUploadedAlpha\*=vColor.a/);
 assert.match(s.fragmentShader,/kaoNativeKeyedMode==2.0\)diffuseColor.a=kaoUploadedAlpha/);
 assert.equal((s.fragmentShader.match(/uniform float kaoNativeKeyedEnabled/g)||[]).length,1);
});

test('bomb visual retains native descriptor alpha even though its RGB draw uses no blending',async()=>{
 const scene={scene:new T.Scene(),camera:new T.PerspectiveCamera(),texture:async()=>keyed()};
 const visuals=await createBallisticHazardVisuals(scene);
 const p={drawn:true,rgba:0xcbffffff,rotation:[0,0,0],drawFlags:0,size:48,drawPosition:[0,0,0]};
 const group={id:1,capacity:1,record:{classId:31,name:'bomb'},particles:[p]};
 visuals.update({coordinateZ:-1,groups:new Map([[1,group]])});
 const e=visuals.entries.get(1);assert.equal(e.material.blending,T.NoBlending);
 assert.equal(e.geometry.getAttribute('color').getW(0),Math.fround(203/255));
 visuals.dispose();
});
