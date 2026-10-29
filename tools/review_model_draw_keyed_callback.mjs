/** Read-only source diagnostic: actual shipped keyed model command callbacks.
 * No product change, original execution, renderer or browser run. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {createNativeModelDrawViews} from '../src/model-draw.js';
import {nativeKeyedBlendMode} from '../src/native-keyed-texture.js';

const output=process.argv[2];assert(output);assert(!fs.existsSync(output));
const sha=path=>crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex');
const modelPath='public/assets/models/charact/motyl1/output.bin.json',scenePath='public/assets/scenes/level.01.json';
const data=JSON.parse(fs.readFileSync(modelPath));assert.equal(data.nativeTextureMode,1);
const scene=JSON.parse(fs.readFileSync(scenePath));
const paths=[modelPath,scenePath,'src/model-draw.js','src/model-lighting.js','src/native-keyed-texture.js','src/native-texture.js','src/scene.js','src/world-rendering.js','evidence/native/keyed-owner-policy-review-20261026-b.json','tools/review_model_draw_keyed_callback.mjs'];
const inputs=Object.fromEntries(paths.map(path=>[path,sha(path)]));
const sourceSelection=JSON.parse(fs.readFileSync(paths[8])).keyedCharacterPlacements.filter(row=>row.scene==='level.01'&&row.model==='motyl1');assert(sourceSelection.length);
const texture=new THREE.Texture();texture.userData.nativeKeyedTexture=true;
const control=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:texture}));
const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
const mesh=new THREE.Mesh(geometry,control),draw=createNativeModelDrawViews(mesh,data,{policy:'split'});draw.attach();
const compile=material=>{const shader={uniforms:{},vertexShader:THREE.ShaderLib.basic.vertexShader,fragmentShader:THREE.ShaderLib.basic.fragmentShader};material.onBeforeCompile(shader,{});return shader;};
const controlShader=compile(control),rows=[];
for(const alpha of [255,128]){
 draw.setPolicy({actorAlpha:alpha}).update();
 for(let pass=0;pass<2;pass++){
  draw.update();
  for(const [index,entry]of draw.views.entries()){
   const shader=compile(entry.material),before={enabled:shader.uniforms.kaoNativeKeyedEnabled.value,mode:shader.uniforms.kaoNativeKeyedMode.value};
   entry.material.onBeforeRender({},new THREE.Scene(),new THREE.Camera(),entry.geometry,entry.mesh,null);
   rows.push({alpha,pass,index,visible:entry.mesh.visible,expectedEnabled:1,expectedMode:nativeKeyedBlendMode(entry.material),before,actual:{enabled:shader.uniforms.kaoNativeKeyedEnabled.value,mode:shader.uniforms.kaoNativeKeyedMode.value},controlUniforms:{enabled:controlShader.uniforms.kaoNativeKeyedEnabled.value,mode:controlShader.uniforms.kaoNativeKeyedMode.value},callbackIsControl:entry.material.onBeforeRender===control.onBeforeRender,viewOwnShaderUniforms:shader.uniforms.kaoNativeKeyedEnabled!==controlShader.uniforms.kaoNativeKeyedEnabled});
  }
 }
}
const independent=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:texture})),independentShader=compile(independent);independent.onBeforeRender({},new THREE.Scene(),new THREE.Camera(),geometry,mesh,null);
const controlResult={enabled:independentShader.uniforms.kaoNativeKeyedEnabled.value,mode:independentShader.uniforms.kaoNativeKeyedMode.value};assert.deepEqual(controlResult,{enabled:1,mode:0});
assert(rows.every(row=>row.actual.enabled===0&&row.controlUniforms.enabled===1&&row.callbackIsControl&&row.viewOwnShaderUniforms));
draw.dispose();geometry.dispose();control.dispose();independent.dispose();texture.dispose();
for(const[path,hash]of Object.entries(inputs))assert.equal(sha(path),hash,path);
const report={schema:1,scope:'Actual supplied motyl1 prepared command geometry and native model-draw adapter, with its shipped keyed-mode selection. A Texture marker reproduces the loader classification; no pixels are uploaded or GPU invoked. Shader callbacks and draw synchronization execute current source. Native key policy is reused from prior retained review.',sourceSelection,modelPath,modelTextureMode:data.nativeTextureMode,rows,independentMaterialControl:controlResult,conclusion:'The command material has distinct compiled keyed uniforms, but model-draw.update replaces its onBeforeRender with the control callback. Drawing it updates the control uniforms and leaves its own key-enable uniform at zero. A standalone correctly owned callback enables its own uniform.',limits:['No new original or GPU execution; no pixel magnitude or live scene observation.','The existing intentional mode2 fade policy remains outside a callback-ownership correction.','Native input texture pixels, color depth and audio settings are unchanged.'],inputs};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,sha256:sha(output),rows:rows.length,independentMaterialControl:controlResult}));
