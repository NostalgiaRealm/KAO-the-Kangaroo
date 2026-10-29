import * as THREE from 'three';
export const NATIVE_PARTICLE_PRIMITIVES=Object.freeze({line:0,billboard:1,indexed:2,model:3});
// This spacing is port bookkeeping, not a native capacity limit. It covers
// every shipped descriptor array and keeps the complete key exact in a double.
const ARRAY_STRIDE=0x100000;
export function nativeParticleRenderOrder(slot,primitive,index=0){
 if(!Number.isInteger(slot)||slot<0||slot>=1024)throw new RangeError('Missing or invalid native particle render slot');
 const phase=NATIVE_PARTICLE_PRIMITIVES[primitive];if(phase===undefined)throw new TypeError(`Unknown particle primitive ${primitive}`);
 if(!Number.isInteger(index)||index<0||index>=ARRAY_STRIDE)throw new RangeError('Invalid particle descriptor index');
 return (slot*4+phase)*ARRAY_STRIDE+index;
}
/**496e50 keeps Z writes off for lines/billboards/indexed meshes.497730
 *temporarily enables them only for opaque models or full-alpha mode2 models. */
export function nativeParticleDepthWrite(primitive,blend,rgba=0xffffffff){
 return primitive==='model'&&(blend===0||(blend===2&&(rgba>>>24)===255));
}
/** A Three transparent-list entry need not alpha blend. Keeping every native
 *particle in that one list permits opaque mode0 draws to remain interleaved.
 *496e50 runs after pass 1, whose ZFUNC5 (GREATER, set by 448d60) nothing
 *resets, so the depth test is strict. No color, blending, alpha-test,
 *depth-write or fog policy changes in this helper. */
export function setNativeParticleRenderOrder(object,slot,primitive,index=0){
 object.renderOrder=nativeParticleRenderOrder(slot,primitive,index);
 object.userData.nativeParticleOrder={slot,primitive,index};
 for(const material of Array.isArray(object.material)?object.material:[object.material])if(material){
  if(!material.transparent){material.transparent=true;material.needsUpdate=true;}
  material.forceSinglePass=true;material.depthFunc=THREE.LessDepth;
 }
 return object;
}
/**Optional exact state adapter; texture color-key/alphaTest and fog remain
 *the owning renderer's responsibility. State5 is from rdx6f10005760. */
export function applyNativeParticleRenderState(material,{primitive,blend,rgba=0xffffffff}){
 if(!(blend>=0&&blend<=3&&Number.isInteger(blend)))throw new RangeError('Unknown native particle blend mode');
 material.transparent=true;material.forceSinglePass=true;material.depthWrite=nativeParticleDepthWrite(primitive,blend,rgba);
 material.blending=blend===0?THREE.NoBlending:THREE.CustomBlending;material.blendEquation=THREE.AddEquation;
 material.blendSrc=[THREE.OneFactor,THREE.OneFactor,THREE.SrcAlphaFactor,THREE.ZeroFactor][blend];
 material.blendDst=[THREE.ZeroFactor,THREE.OneFactor,THREE.OneMinusSrcAlphaFactor,THREE.SrcColorFactor][blend];
 return material;
}
/** Use only for the dedicated particle layer. It deliberately ignores Three
 *Group.renderOrder, material identity and camera depth. Geometry groups with
 *the same object key retain their submitted order through stable sorting. */
export function compareNativeParticleRenderItems(a,b){return a.renderOrder-b.renderOrder||a.id-b.id;}
