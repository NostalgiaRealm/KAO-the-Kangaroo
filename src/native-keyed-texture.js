import {NoBlending,NormalBlending,CustomBlending,AddEquation,OneFactor,ZeroFactor,SrcAlphaFactor,OneMinusSrcAlphaFactor,SrcColorFactor} from 'three';

const installed=new WeakMap();
export const isNativeKeyedTexture=texture=>texture?.userData.nativeKeyedTexture===true;

/** rdx6f10005760 state5. List membership alone does not select blending. */
export function nativeKeyedBlendMode(material){
 if(!material.transparent||material.blending===NoBlending)return 0;
 if(material.blending===NormalBlending)return 2;
 if(material.blending!==CustomBlending||material.blendEquation!==AddEquation)return-1;
 const pair=[material.blendSrc,material.blendDst];
 if(pair[0]===OneFactor&&pair[1]===OneFactor)return 1;
 if(pair[0]===SrcAlphaFactor&&pair[1]===OneMinusSrcAlphaFactor)return 2;
 if(pair[0]===ZeroFactor&&pair[1]===SrcColorFactor)return 3;
 if(pair[0]===OneFactor&&pair[1]===ZeroFactor)return 0;
 return-1;
}

// Both branches only compute kaoKill; a single discard follows them. Adreno 643
// (Fairphone 5, Chrome 156) failed to discard inside these uniform branches and
// drew keyed sprites (coins) as black squares; the result is otherwise identical.
export const NATIVE_KEYED_ALPHA_FRAGMENT=`
float kaoKill=0.0;
if(kaoNativeKeyedEnabled>0.5){
 float kaoCoverage=1.0;
 #ifdef USE_MAP
 kaoCoverage=sampledDiffuseColor.a;
 #endif
 float kaoUploadedAlpha=opacity;
 #ifdef USE_COLOR_ALPHA
 kaoUploadedAlpha*=vColor.a;
 #endif
 // Native mode1 upload forces diffuse alpha255. For mode2, PD009 repairs
 // the original inverse-mask/SRCALPHA conflict: key coverage is independent
 // of actor opacity and the ordinary diffuse alpha controls the fade.
 float kaoTestAlpha=(1.0-kaoCoverage)*((kaoNativeKeyedMode==1.0||kaoNativeKeyedMode==2.0)?1.0:kaoUploadedAlpha);
 kaoKill=kaoTestAlpha>8.0/255.0?1.0:0.0;
 if(kaoNativeKeyedMode==2.0)diffuseColor.a=kaoUploadedAlpha;
}else{
 // Three's alphatest_fragment, with its discards turned into kaoKill.
 #ifdef USE_ALPHATEST
 #ifdef ALPHA_TO_COVERAGE
 diffuseColor.a=smoothstep(alphaTest,alphaTest+fwidth(diffuseColor.a),diffuseColor.a);
 kaoKill=diffuseColor.a==0.0?1.0:0.0;
 #else
 kaoKill=diffuseColor.a<alphaTest?1.0:0.0;
 #endif
 #endif
}
if(kaoKill>0.5)discard;
`;

/** Standard-material hook, composed after byte sampling/color modulation.
 * sampledDiffuseColor retains filtered coverage even when the additive hook
 * replaces diffuseColor.a with1. Shared textures keep full source RGB.
 * Three clones omit callbacks, so each owning adapter reinstalls this hook. */
export function applyNativeKeyedTexture(material){
 if(installed.has(material))return material;
 const uniforms={kaoNativeKeyedEnabled:{value:0},kaoNativeKeyedMode:{value:0}};
 installed.set(material,uniforms);
 const previousCompile=material.onBeforeCompile,previousRender=material.onBeforeRender,key=material.customProgramCacheKey();
 material.onBeforeCompile=function(shader,renderer){
  previousCompile.call(this,shader,renderer);Object.assign(shader.uniforms||(shader.uniforms={}),uniforms);
  shader.fragmentShader=`uniform float kaoNativeKeyedEnabled;\nuniform float kaoNativeKeyedMode;\n${shader.fragmentShader}`.replace('#include <alphatest_fragment>',NATIVE_KEYED_ALPHA_FRAGMENT);
 };
 material.onBeforeRender=function(...args){
  previousRender.apply(this,args);
  const mode=nativeKeyedBlendMode(this);
  uniforms.kaoNativeKeyedEnabled.value=Number(isNativeKeyedTexture(this.map)&&mode>=0);
  uniforms.kaoNativeKeyedMode.value=mode;
 };
 material.customProgramCacheKey=()=>`${key}:kao-native-key-mask-v2`;
 material.needsUpdate=true;
 return material;
}
