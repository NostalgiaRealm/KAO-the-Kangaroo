/** rdx6f10005cb0/10004f30/100051f0: camera-depth linear fog, quantized per vertex.
 * This is an8-bit effect factor, not an output framebuffer color-depth limit. */
const f=Math.fround;
const installed=new WeakSet();
const even=n=>{const i=Math.floor(n),part=n-i;return part<.5?i:part>.5?i+1:i+(i&1);};
export function nativeFogAmountByte(depth,near=1024,far=2048,enabled=true){
 depth=f(depth);near=f(near);far=f(far);
 if(!enabled||depth<near)return 0;if(depth>far)return 255;
 const value=f(f(depth-near)*f(255/f(far-near)));
 // Equal near/far at the boundary produces x87 integer-indefinite; only its
 // low byte survives the source specular-alpha packing, yielding zero fog.
 return Number.isFinite(value)?even(value)&255:0;
}
/**Shared source function for standard materials and the separately projected
 * sky. GLSL highp is the browser float32 counterpart; GPU fusion and clipping
 * can retain sub-ULP differences from the isolated x87 fixtures. */
export const NATIVE_FOG_GLSL=`
float kaoRoundEvenPositive(float value) {
  float lower=floor(value),fraction=value-lower;
  return fraction<0.5?lower:fraction>0.5?lower+1.0:lower+mod(lower,2.0);
}
float kaoFogAmount(float depth,float nearDepth,float farDepth) {
  if(depth<nearDepth)return 0.0;
  if(depth>farDepth)return 1.0;
  if(farDepth==nearDepth)return 0.0;
  float scale=255.0/(farDepth-nearDepth);
  float amount=(depth-nearDepth)*scale;
  return mod(kaoRoundEvenPositive(amount),256.0)/255.0;
}
`;

/**Install on Three standard fog materials. The interpolated value is the
 * source vertex fog byte, rather than an interpolated depth fed to smoothstep.
 * Fog remains after colorspace_fragment, where Three's fogColor is encoded. */
export function applyNativeFog(material){
 // Material.copy clones userData but does not copy onBeforeCompile.
 if(installed.has(material))return material;
 installed.add(material);
 material.userData.nativeVertexFog=true;
 const previous=material.onBeforeCompile,previousKey=material.customProgramCacheKey.bind(material),key=previousKey();
 material.onBeforeCompile=function(shader,renderer){
  previous.call(this,shader,renderer);
  shader.vertexShader=shader.vertexShader.replace('#include <fog_pars_vertex>',`#ifdef USE_FOG
uniform float fogNear;
uniform float fogFar;
varying float vKaoFogAmount;
${NATIVE_FOG_GLSL}
#endif`).replace('#include <fog_vertex>',`#ifdef USE_FOG
vKaoFogAmount=kaoFogAmount(-mvPosition.z,fogNear,fogFar);
#endif`);
  shader.fragmentShader=shader.fragmentShader.replace('#include <fog_pars_fragment>',`#ifdef USE_FOG
uniform vec3 fogColor;
varying float vKaoFogAmount;
#endif`).replace('#include <fog_fragment>',`#ifdef USE_FOG
gl_FragColor.rgb=mix(gl_FragColor.rgb,fogColor,vKaoFogAmount);
#endif`);
 };
 material.customProgramCacheKey=()=>`${key}:kao-vertex-fog-v1`;material.needsUpdate=true;return material;
}

/** Call after dynamically created particle/character meshes are present and
 * before rendering. Custom sky/sea shaders have their own explicit fog path.
 * Existing materials are unchanged after their first installation. */
/** PD138: for the one per-frame material walk in scene.render. */
export function prepareNativeFogMaterial(material){if(material.fog&&!material.isShaderMaterial&&!material.isRawShaderMaterial)applyNativeFog(material);}
export function prepareNativeFogMaterials(scene){
 //PD118: only drawn objects need it; a hidden one is prepared when it is next shown.
 scene.traverseVisible(object=>{const materials=object.material;
  if(!materials)return;
  for(const material of Array.isArray(materials)?materials:[materials]){
   if(material.fog&&!material.isShaderMaterial&&!material.isRawShaderMaterial)applyNativeFog(material);
  }
 });
}
