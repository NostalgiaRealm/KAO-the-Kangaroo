/** rdx6f10005008/100052e8: source mode1 diffuse conversion before drawing.
 * This quantizes effect vertex colors, never the framebuffer or texture. */
import {CustomBlending,OneFactor,AddEquation} from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
const f=Math.fround,installed=new WeakMap();
const alphaFactors=Float32Array.from({length:256},(_,alpha)=>f(alpha/255));
const even=n=>{const i=Math.floor(n),part=n-i;return part<.5?i:part>.5?i+1:i+(i&1);};
export function nativeAdditiveDiffuse(rgba,visibilityByte=255,{line=false}={}){
 let factor=f((rgba>>>24)/255);
 if(!line&&visibilityByte<64)factor=f(f(visibilityByte/64)*factor);
 const channel=shift=>(even(f(f(((rgba>>>shift)&255)*factor)-.5))&255)<<shift;
 return(0xff000000|channel(16)|channel(8)|channel(0))>>>0;
}
const mode1=m=>m.blending===CustomBlending&&m.blendSrc===OneFactor&&m.blendDst===OneFactor&&m.blendEquation===AddEquation;
export const NATIVE_ADDITIVE_GLSL=`
float kaoAdditiveRoundEven(float value){
 float lower=floor(value),fraction=value-lower;
 return fraction<0.5?lower:fraction>0.5?lower+1.0:lower+mod(lower,2.0);
}
float kaoAdditiveVisibility(float depth){
 if(kaoAdditiveFogEnabled<0.5||depth<kaoAdditiveFogNear)return 255.0;
 if(depth>kaoAdditiveFogFar)return 0.0;
 if(kaoAdditiveFogFar==kaoAdditiveFogNear)return 255.0;
 float scale=255.0/(kaoAdditiveFogFar-kaoAdditiveFogNear);
 float amount=(depth-kaoAdditiveFogNear)*scale;
 return 255.0-mod(kaoAdditiveRoundEven(amount),256.0);
}
vec3 kaoAdditiveConvert(vec3 rgb,float alpha,float visibility){
 // Reconstruct source byte inputs. An exact float32 lookup prevents GPU
 // division-to-reciprocal rewriting, which changes164 native byte results.
 vec3 bytes=floor(clamp(rgb,0.0,1.0)*255.0+0.5);
 float alphaByte=floor(clamp(alpha,0.0,1.0)*255.0+0.5);
 int alphaIndex=int(alphaByte),factorVector=alphaIndex/4;
 float factor=kaoAdditiveAlphaFactors[factorVector][alphaIndex-factorVector*4];
 if(kaoAdditiveLine<0.5&&visibility<64.0)factor=(visibility/64.0)*factor;
 vec3 scaled=bytes*factor;
 return vec3(kaoAdditiveRoundEven(scaled.r-0.5),kaoAdditiveRoundEven(scaled.g-0.5),kaoAdditiveRoundEven(scaled.b-0.5))/255.0;
}
`;

/** Install on native standard materials. Call prepareNativeAdditiveMaterials
 * before rendering to refresh current source color, alpha, blend and global
 * fog state; material.fog=false does not disable the source far-fog fade. */
export function applyNativeAdditiveDiffuse(material){
 if(installed.has(material))return material;
 // Ensure encoded texture modulation precedes our replacement of its color
 // chunk. Later callers safely reuse that hook through its WeakSet guard.
 applyNativeColorModulation(material);
 const uniforms={kaoAdditiveEnabled:{value:0},kaoAdditiveRGB:{value:[1,1,1]},kaoAdditiveAlpha:{value:1},kaoAdditiveAlphaFactors:{value:alphaFactors},kaoAdditiveLine:{value:0},kaoAdditiveFogEnabled:{value:0},kaoAdditiveFogNear:{value:1024},kaoAdditiveFogFar:{value:2048}};
 installed.set(material,uniforms);material.userData.nativeAdditiveDiffuse=true;
 const previous=material.onBeforeCompile,key=material.customProgramCacheKey();
 material.onBeforeCompile=function(shader,renderer){
  previous.call(this,shader,renderer);Object.assign(shader.uniforms,uniforms);
  shader.vertexShader=`uniform float kaoAdditiveEnabled;
uniform vec3 kaoAdditiveRGB;
uniform float kaoAdditiveAlpha;
uniform vec4 kaoAdditiveAlphaFactors[64];
uniform float kaoAdditiveLine;
uniform float kaoAdditiveFogEnabled;
uniform float kaoAdditiveFogNear;
uniform float kaoAdditiveFogFar;
varying vec3 vKaoAdditiveRGB;
${NATIVE_ADDITIVE_GLSL}
${shader.vertexShader}`.replace('#include <project_vertex>',`#include <project_vertex>
vec3 kaoSourceRGB=kaoAdditiveRGB;
float kaoSourceAlpha=kaoAdditiveAlpha;
#if defined(USE_COLOR) || defined(USE_COLOR_ALPHA)
kaoSourceRGB*=vColor.rgb;
#endif
#ifdef USE_COLOR_ALPHA
kaoSourceAlpha*=vColor.a;
#endif
vKaoAdditiveRGB=kaoAdditiveConvert(kaoSourceRGB,kaoSourceAlpha,kaoAdditiveVisibility(-mvPosition.z));`);
  shader.fragmentShader=`uniform float kaoAdditiveEnabled;
varying vec3 vKaoAdditiveRGB;
${shader.fragmentShader}`.replace('vec4 diffuseColor = vec4( diffuse, opacity );','vec4 diffuseColor = vec4( kaoAdditiveEnabled>0.5?vec3(1.0):diffuse, opacity );')
   .replace('#include <color_fragment>',`if(kaoAdditiveEnabled>0.5){
 diffuseColor.rgb*=vKaoAdditiveRGB;
 diffuseColor.a=1.0;
}else{
 #include <color_fragment>
}`)
   // Source state5=1 explicitly disables D3D fog at10005a7a/10005a22.
   // Compose with either ordering of the independent native fog hook.
   .replace('#include <fog_fragment>','if(kaoAdditiveEnabled<0.5){\n#include <fog_fragment>\n}')
   .replace('gl_FragColor.rgb=mix(gl_FragColor.rgb,fogColor,vKaoFogAmount);','if(kaoAdditiveEnabled<0.5)gl_FragColor.rgb=mix(gl_FragColor.rgb,fogColor,vKaoFogAmount);');
 };
 material.customProgramCacheKey=()=>`${key}:kao-additive-byte-diffuse-v1`;material.needsUpdate=true;return material;
}

/** Global fog values are still needed for additive materials whose normal
 * fog is disabled. Custom sky shaders convert their constant diffuse on CPU.
 * Return value is useful for inspection/tests; no simulation state is read. */
export function prepareNativeAdditiveMaterial(scene,object,material){
 if(material.isShaderMaterial||material.isRawShaderMaterial||!material.userData.nativeEncodedModulation)return 0;
 if(!installed.has(material)&&!mode1(material))return 0;
 applyNativeAdditiveDiffuse(material);const u=installed.get(material);
 u.kaoAdditiveEnabled.value=Number(mode1(material));u.kaoAdditiveRGB.value=material.color?.toArray()||[1,1,1];u.kaoAdditiveAlpha.value=material.opacity;
 u.kaoAdditiveLine.value=Number(!!object.isLine);u.kaoAdditiveFogEnabled.value=Number(!!scene.fog);
 u.kaoAdditiveFogNear.value=scene.fog?.near??1024;u.kaoAdditiveFogFar.value=scene.fog?.far??2048;return 1;
}
export function prepareNativeAdditiveMaterials(scene){
 let count=0;
 scene.traverseVisible(object=>{const materials=object.material;if(!materials)return; //PD118
  for(const material of Array.isArray(materials)?materials:[materials])count+=prepareNativeAdditiveMaterial(scene,object,material);
 });return count;
}
