import {Float32BufferAttribute,Matrix4} from 'three';
import {selectNativeProxyPose} from './proxy-animation.js';
import {poseNativeProxyWorld,nativeProxyOwnerMatrix} from './proxy-world-pose.js';
import {nativeSupportPlacement} from './game/player-support.js';

const ATTRIBUTE='kaoProxyWorldPosition',DEFINE='KAO_NATIVE_PROXY_WORLD';
export const NATIVE_PROXY_WORLD_DEFINE=DEFINE;
const registeredDraws=new WeakMap(),installedMaterials=new WeakMap(),identity=new Matrix4();

function supportedDraw(object,geometry,material){
 return material?.isMeshBasicMaterial&&!material.envMap&&!material.transmission&&
  !object.isSkinnedMesh&&!object.isInstancedMesh&&!object.isBatchedMesh&&
  !object.castShadow&&!object.receiveShadow&&!Object.keys(geometry.morphAttributes||{}).length;
}
function renderGuard(previous){
 return function(renderer,scene,camera,geometry,object,group){
  previous.call(this,renderer,scene,camera,geometry,object,group);
  const record=registeredDraws.get(object),enabled=!!record?.owner.allowsDraw(object,geometry,this);
  // Defines select separate cached programs before Three.setProgram. Custom
  // standard-material uniforms are not guaranteed to upload on every draw.
  if(enabled!==Object.hasOwn(this.defines||{},DEFINE)){
   this.defines={...this.defines};if(enabled)this.defines[DEFINE]=1;else delete this.defines[DEFINE];
   this.needsUpdate=true;
  }
 };
}
function installMaterial(material){
 const installed=installedMaterials.get(material);
 if(installed){
  // Draw synchronization copies enumerable callbacks from its control
  // material. Restore the guard around that actual immutable predecessor.
  if(material.onBeforeRender!==installed.render)material.onBeforeRender=installed.render=renderGuard(material.onBeforeRender);
  return;
 }
 const record={render:renderGuard(material.onBeforeRender)};installedMaterials.set(material,record);
 const previousCompile=material.onBeforeCompile,key=material.customProgramCacheKey();
 material.onBeforeCompile=function(shader,renderer){
  previousCompile.call(this,shader,renderer);
  shader.vertexShader=`#ifdef ${DEFINE}\nattribute vec3 ${ATTRIBUTE};\n#endif\n${shader.vertexShader}`.replace('#include <project_vertex>',`
#ifdef ${DEFINE}
vec3 kaoProxyProjectedPosition=${ATTRIBUTE};
mat4 kaoProxyProjectedMatrix=viewMatrix;
#define transformed kaoProxyProjectedPosition
#define modelViewMatrix kaoProxyProjectedMatrix
#endif
#include <project_vertex>
#ifdef ${DEFINE}
#undef transformed
#undef modelViewMatrix
#endif`);
 };
 material.onBeforeRender=record.render;
 material.customProgramCacheKey=()=>`${key}:kao-proxy-world-display-v1`;
 material.needsUpdate=true;
}

/**4a9f30/4aa480 project the callback's canonical world vertices. Keep the
 * existing local geometry for lights, bounds and effects; only positively
 * registered ordinary command draws consume this separate world attribute.
 * GPU view/projection arithmetic is unchanged and is not494f00 emulation. */
export class NativeProxyDisplay {
 #ownerMatrix;#sourceMatrix;#sourceFlags;#sourceOffset;#draws=new Map();#cache=null;#topology=null;#disposed=false;
 constructor(actor,placement,draw,{getState=()=>null}={}){
  this.actor=actor;this.mesh=actor.mesh;this.data=actor.data;this.draw=draw;this.getState=getState;
  this.#ownerMatrix=nativeProxyOwnerMatrix(placement);this.#sourceFlags=placement.flags??0;this.#sourceOffset=placement.sourceOffset;
  this.mesh.updateWorldMatrix(true,false);this.#sourceMatrix=this.mesh.matrixWorld.clone();
  this.world=new Float32Array(this.data.mesh.sourcePositions.length);
  this.attribute=new Float32BufferAttribute(new Float32Array(this.data.mesh.sourceIndices.length*3),3);
  this.active=false;
 }
 validGeometry(){
  const geometry=this.mesh.geometry,position=geometry?.getAttribute?.('position'),index=geometry?.index,previous=this.#topology;
  if(!position||position.itemSize!==3||position.count!==this.data.mesh.sourceIndices.length||!index)return false;
  if(previous?.geometry===geometry&&previous.position===position&&previous.index===index&&previous.version===index.version)return previous.valid;
  const source=this.data.mesh.indices,valid=index.count===source.length&&source.every((value,i)=>index.array[i]===value);
  this.#topology={geometry,position,index,version:index.version,valid};return valid;
 }
 eligible(){
  const {actor,mesh,data,draw}=this,state=this.getState(),owner=mesh.userData.nativeWorldOwner;
  mesh.updateWorldMatrix(true,false);
  return !this.#disposed&&actor.mesh===mesh&&actor.data===data&&draw?.mesh===mesh&&
   owner?.kind==='proxy'&&owner.sourceOffset===this.#sourceOffset&&!owner.exploded&&
   !((this.#sourceFlags|(actor.flags??0))&0x2010)&&!(state?.activatedTick>=0)&&!state?.exploded&&
   !mesh.castShadow&&!mesh.receiveShadow&&mesh.matrixWorld.equals(this.#sourceMatrix)&&
   data.motions?.includes(actor.animation?.motion)&&this.validGeometry();
 }
 allowsDraw(object,geometry,material){
  const record=this.#draws.get(object);
  if(!this.active||!record||!this.eligible()||geometry!==record.geometry||object.geometry!==geometry||object.material!==material||
   object.parent!==this.draw.object||this.draw.object.parent!==this.mesh||geometry.getAttribute(ATTRIBUTE)!==this.attribute||
   !supportedDraw(object,geometry,material))return false;
  return object.matrix.equals(identity)&&this.draw.object.matrix.equals(identity);
 }
 prepare(tick){
  if(this.#disposed)return false;
  this.active=false;
  if(this.eligible()){
   const {actor,data}=this,motion=actor.animation.motion;
   const selection=selectNativeProxyPose({frame:actor.frame,frameCount:motion.frameCount,reverse:actor.reverse,playing:actor.playing,flags:actor.flags,tick});
   const target=actor.flags&0x100000?motion:data.motions[0],cache=this.#cache;
   if(selection){
    const changed=!cache||cache.motion!==motion||cache.target!==target||cache.geometry!==this.mesh.geometry||
     cache.sourceFrame!==selection.sourceFrame||cache.targetFrame!==selection.targetFrame||cache.weight!==selection.weight;
    if(changed){
     let posed;
     try{posed=poseNativeProxyWorld(data,motion,target,selection,this.#ownerMatrix,this.world);}catch(error){if(!(error instanceof RangeError))throw error;}
     if(posed){
      const indices=data.mesh.sourceIndices,world=this.world,output=this.attribute.array;
      for(let i=0,o=0;i<indices.length;i++,o+=3){const source=indices[i]*3;output[o]=world[source];output[o+1]=world[source+1];output[o+2]=world[source+2];}
      this.attribute.needsUpdate=true;this.#cache={motion,target,geometry:this.mesh.geometry,...selection};this.active=true;
     }else this.#cache=null;
    }else this.active=true;
   }
  }
  return this.active;
 }
 /** PD151: needed only for this proxy's own view draws; batched views have none. */
 register(){
  const current=new Map();
  // Synchronize after normal draw/pass preparation. A clone copying the
  // attribute or borrowing a material is absent from this exact draw registry.
  for(const entry of this.draw?.views||[])for(const object of [entry.mesh,...(entry.worldRepeats||[])]){
   if(object.parent!==this.draw.object||object.geometry!==entry.geometry)continue;
   const geometry=object.geometry;
   if(this.active)geometry.setAttribute(ATTRIBUTE,this.attribute);
   current.set(object,{geometry});registeredDraws.set(object,{owner:this});
   if(object.material?.isMeshBasicMaterial)installMaterial(object.material);
  }
  if(this.active)this.mesh.geometry.setAttribute(ATTRIBUTE,this.attribute);
  for(const object of this.#draws.keys())if(!current.has(object)&&registeredDraws.get(object)?.owner===this)registeredDraws.delete(object);
  this.#draws=current;return this.active;
 }
 dispose(){
  if(this.#disposed)return;
  this.#disposed=true;this.active=false;this.#cache=null;
  for(const object of this.#draws.keys())if(registeredDraws.get(object)?.owner===this)registeredDraws.delete(object);
  // Keep attributes attached until their owning geometry's normal dispose
  // event: Three frees GPU buffers by enumerating those attributes then.
  // Removing them here would bypass that cleanup; never dispose borrowed
  // geometry merely to release this derived buffer.
  this.#draws.clear();this.#topology=null;this.world=null;this.attribute=null;
 }
}
