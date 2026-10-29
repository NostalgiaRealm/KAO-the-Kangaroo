import test from 'node:test';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import {configureNativeTexture,isNativeByteTexture} from '../src/native-texture.js';
import {prepareProceduralTextures} from '../src/procedural-texture.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';

test('native sampling retains original RGBA bytes and full-color single-level configuration',()=>{
 const pixels=new Uint8Array([1,127,254,17,9,64,192,255]),texture=new THREE.DataTexture(pixels,2,1);
 const first=configureNativeTexture(texture);assert.equal(first,texture);
 assert.equal(first.colorSpace,THREE.NoColorSpace);assert.equal(first.generateMipmaps,false);
 assert.equal(first.minFilter,THREE.LinearFilter);assert.equal(first.magFilter,THREE.LinearFilter);
 assert.equal(first.wrapS,THREE.RepeatWrapping);assert.equal(first.wrapT,THREE.RepeatWrapping);
 assert.equal(isNativeByteTexture(first),true);assert.equal(first.image.data,pixels);
 assert.deepEqual([...pixels],[1,127,254,17,9,64,192,255]);
});

test('procedural image inherits byte sampling, explicit owner filter override and original RGBA',async t=>{
 const source=Uint8ClampedArray.from({length:16*16*4},(_,i)=>(i*17+3)&255);
 const prior=globalThis.document;t.after(()=>{if(prior===undefined)delete globalThis.document;else globalThis.document=prior;});
 globalThis.document={createElement:()=>({getContext:()=>({drawImage(){},getImageData:()=>({data:source})})})};
 const original=configureNativeTexture(new THREE.Texture({width:16,height:16}));
 original.magFilter=THREE.NearestFilter;original.wrapS=THREE.ClampToEdgeWrapping;
 const material={},p={supported:true,mode:1,width:16,height:16,amplitude:[0,0],frequency:[0,0],speed:0,scroll:[0,0],baseUrl:'water'};
 const controller=await prepareProceduralTextures([{procedural:p}],async()=>original,[[material]]);
 controller.updateNativeTicks(0);
 assert.equal(isNativeByteTexture(material.map),true);assert.equal(material.map.colorSpace,THREE.NoColorSpace);
 assert.equal(material.map.generateMipmaps,false);assert.equal(material.map.minFilter,THREE.LinearFilter);
 assert.equal(material.map.magFilter,THREE.NearestFilter);assert.equal(material.map.wrapS,THREE.ClampToEdgeWrapping);
 assert.deepEqual([...material.map.image.data],[...source]);
 controller.dispose();original.dispose();
});

test('cloned native materials retain post-filter decode while ordinary sRGB maps keep their existing path',()=>{
 const raw=configureNativeTexture(new THREE.Texture()),standard=new THREE.Texture();standard.colorSpace=THREE.SRGBColorSpace;
 const original=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:raw,alphaTest:.5}));
 const clone=applyNativeColorModulation(original.clone());
 const other=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:standard}));
 const compile=material=>{const shader={fragmentShader:'#include <map_fragment>\n#include <color_fragment>'};material.onBeforeCompile(shader);return shader.fragmentShader;};
 assert.equal(compile(clone),compile(original));assert.match(compile(clone),/sampledDiffuseColor = sRGBTransferEOTF\( texture2D/);
 assert.match(compile(other),/#include <map_fragment>/);assert.notEqual(clone.customProgramCacheKey(),other.customProgramCacheKey());
 assert.equal(clone.alphaTest,.5);assert.equal(clone.map,raw);
});
