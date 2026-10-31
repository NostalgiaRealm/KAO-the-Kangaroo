import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';

const adapters=new WeakMap(),suppressed=new WeakMap();
function suppress(geometry){let state=suppressed.get(geometry);if(!state){state={range:{...geometry.drawRange},users:0};suppressed.set(geometry,state);}state.users++;geometry.setDrawRange(0,0);}
function unsuppress(geometry){const state=suppressed.get(geometry);if(!state)return;if(--state.users===0){geometry.setDrawRange(state.range.start,state.range.count);suppressed.delete(geometry);}}
const byte=n=>Math.max(0,Math.min(255,Math.round(n)));
/**40fb60 discards authored opacity unless headerbit1 AND at least one face
 * carries a nonzero alpha byte. Headerbit0 forces both command lists two-sided. */
export function nativeModelCommandGroups(data){
 const retain=!!(data.modelFlags&2)&&(data.facesRaw||[]).some(face=>(face[7]&255)!==0),groups=[];let start=0;
 for(const command of data.commands||[]){const count=Math.max(0,command.vertices.length-2)*3,alpha=retain?command.alpha:255,doubleSided=!!(data.modelFlags&1)||command.doubleSided;
  const last=groups.at(-1);if(last&&last.alpha===alpha&&last.doubleSided===doubleSided)last.count+=count;
  else if(count)groups.push({start,count,alpha,doubleSided});start+=count;
 }
 if(start!==data.mesh.indices.length)throw new Error('Model command ranges do not match prepared indices');return groups;
}
/**4142f0 integer byte multiplication and pass bit test. Zero alpha is still
 * a submitted command; with owner blend0 it remains an opaque RGB draw. */
export function nativeModelCommandState(group,actorAlpha=255,{passMask=3,policy='owner',reflected=false,matrixMirrored=false,forceDoubleSided=false}={}){
 const alpha=Math.trunc(group.alpha*byte(actorAlpha)/255),pass=alpha===255?1:2;
 return{alpha,visible:!!(passMask&pass),side:forceDoubleSided||group.doubleSided?THREE.DoubleSide:reflected!==matrixMirrored?THREE.BackSide:THREE.FrontSide,
  ...(policy==='split'?{transparent:pass===2,depthWrite:pass===1,blending:pass===2?THREE.NormalBlending:THREE.NoBlending}:{}),pass};
}
export const nativeModelKeyedTexture=data=>data.nativeTextureMode===1;
let nextSyncCycle=0;
const ignored=new Set(['id','uuid','version','userData','_listeners','name','type','onBeforeCompile','onBeforeRender','customProgramCacheKey','opacity','side','transparent','depthWrite','visible']);
const shaderFields=new Set(['map','alphaMap','alphaTest','vertexColors','fog','side','transparent','flatShading','premultipliedAlpha','alphaHash','alphaToCoverage']);

/**Isolated draw views. Existing animation/lighting/collision keep using the
 * original mesh and single control material. attach() suppresses only that
 * mesh's full draw range; children share current attributes/index but own their
 * draw ranges/materials. update() must follow poses, lighting and substitutions.
 * policy:'owner' preserves caller blending/depth (hero, props, pickups, effects).
 * policy:'split' represents ordinary character opaque and alpha owner passes.
 * This helper does not reproduce global ordering of different world owners. */
export function createNativeModelDrawViews(mesh,data,{policy='owner',passMask=3,reflected=false,actorAlpha,forceDoubleSided=false}={}){
 if(adapters.has(mesh))return adapters.get(mesh);
 if(Array.isArray(mesh.material))throw new TypeError('Model draw views require one control material');
 if(!['owner','split'].includes(policy))throw new TypeError('Unknown model draw owner policy');
 const groups=nativeModelCommandGroups(data),object=new THREE.Group(),views=[];object.name='native-model-draw-views';object.userData.nativeModelDrawViews=true;object.matrixAutoUpdate=false; //PD118: identity
 let attached=false,disposed=false,currentGeometry=null,hasSuppression=false,controlVersion=-1,keysVersion=-1,syncedKeyCount=-1,syncedKeys=[],synced=null,syncedVersion,syncedMirrored,syncedPolicy,syncedPass,syncedReflected,syncedAlpha,syncedDouble,syncedMask,syncedOrder,syncedParticle,syncedWorld,syncedOpacity,syncedVisible,syncedTransparent,syncedDepthWrite,syncedMap,syncedAlphaTest,syncedFog,syncedColors,syncedBlending,syncedDepthFunc,syncCycle=nextSyncCycle++,boundPosition,boundColor,boundUv,boundIndex,bindCycle=syncCycle;
 for(const group of groups){const geometry=new THREE.BufferGeometry(),material=applyNativeColorModulation(mesh.material.clone());material.visible=true;
  const view=new THREE.Mesh(geometry,material);view.frustumCulled=false;view.matrixAutoUpdate=false;view.name=`native-model-commands-${group.start}`;view.userData.nativeModelDrawView=true;view.userData.nativeModelCommand={...group};object.add(view);views.push({group,mesh:view,geometry,material});}
 function restoreRange(){if(hasSuppression){unsuppress(currentGeometry);hasSuppression=false;}}
 //PD089: while the control mesh's own range is suppressed it draws nothing, but
 //Three still runs its two-pass side swap for transparent double-sided
 //materials, bumping the control version (and so every view's program) twice
 //per frame. Force one pass for that empty draw only; restore it afterwards.
 let forcedPass=null;
 const skipEmptyPasses=function(_renderer,_scene,_camera,geometry,material){
  forcedPass=null;
  if(hasSuppression&&geometry===currentGeometry&&geometry.drawRange.count===0&&material===mesh.material&&!material.forceSinglePass){forcedPass=material;material.forceSinglePass=true;}
 };
 const restorePass=function(){if(forcedPass){forcedPass.forceSinglePass=false;forcedPass=null;}};
 function bindGeometry(){
  if(mesh.geometry!==currentGeometry){boundPosition=undefined;const previousRange=suppressed.get(currentGeometry)?.range;if(previousRange&&!suppressed.has(mesh.geometry)&&mesh.geometry.drawRange.count===0)mesh.geometry.setDrawRange(previousRange.start,previousRange.count);restoreRange();currentGeometry=mesh.geometry;}
  if(attached&&!hasSuppression){suppress(currentGeometry);hasSuppression=true;}
  //PD128: rebind when an attribute a view reads changed, rechecking everything on the cycle.
  const attributes=currentGeometry.attributes;
  if(boundPosition===attributes.position&&boundColor===attributes.color&&boundUv===attributes.uv&&boundIndex===currentGeometry.index&&(++bindCycle%30))return;
  boundPosition=attributes.position;boundColor=attributes.color;boundUv=attributes.uv;boundIndex=currentGeometry.index;
  for(const entry of views){const g=entry.geometry;for(const key of Object.keys(g.attributes))if(!currentGeometry.attributes[key])g.deleteAttribute(key);
   for(const[key,attribute]of Object.entries(currentGeometry.attributes))if(g.getAttribute(key)!==attribute)g.setAttribute(key,attribute);
   if(g.index!==currentGeometry.index)g.setIndex(currentGeometry.index);g.setDrawRange(entry.group.start,entry.group.count);
  }
 }
 const api={mesh,data,object,views,revision:0,dirty:false,
  /**PD106: the control mesh's own range is suppressed, so its draw would be empty.*/
  get emptyControl(){return attached&&hasSuppression&&currentGeometry?.drawRange.count===0;},
  get policy(){return policy;},get options(){return{policy,passMask,reflected,actorAlpha,forceDoubleSided};},
  setPolicy(next){if(next.policy!==undefined){if(!['owner','split'].includes(next.policy))throw new TypeError('Unknown model draw owner policy');policy=next.policy;}if(next.passMask!==undefined)passMask=next.passMask;if(next.reflected!==undefined)reflected=next.reflected;if('actorAlpha'in next)actorAlpha=next.actorAlpha;if(next.forceDoubleSided!==undefined)forceDoubleSided=next.forceDoubleSided;return api;},
  attach(){if(disposed)throw new Error('Model draw views disposed');if(!attached){attached=true;mesh.add(object);mesh.onBeforeRender=skipEmptyPasses;mesh.onAfterRender=restorePass;}api.update();return api;},
  detach(){if(attached){restoreRange();object.removeFromParent();attached=false;restorePass();if(mesh.onBeforeRender===skipEmptyPasses)delete mesh.onBeforeRender;if(mesh.onAfterRender===restorePass)delete mesh.onAfterRender;}return api;},
  update(){if(disposed)return;const control=mesh.material;if(Array.isArray(control))throw new TypeError('Model control material changed to array');bindGeometry();mesh.updateWorldMatrix(true,false);const matrixMirrored=mesh.matrixWorld.determinant()<0;
   //PD108: the synchronized fields are read once per update, not once per view.
   //PD127: fields are added when a material is installed, which also bumps its version.
   if(keysVersion!==control.version){keysVersion=control.version;const keys=Object.keys(control);if(keys.length!==syncedKeyCount){syncedKeyCount=keys.length;syncedKeys=keys.filter(key=>!ignored.has(key));synced=null;}}
   //PD120: with every input as it was at the last sync, the views are already right.
   let same=!!synced&&syncedVersion===control.version&&syncedMirrored===matrixMirrored&&syncedPolicy===policy&&syncedPass===passMask&&syncedReflected===reflected&&syncedAlpha===actorAlpha&&syncedDouble===forceDoubleSided&&syncedMask===mesh.layers.mask&&syncedOrder===mesh.renderOrder&&syncedParticle===mesh.userData.nativeParticleOrder&&syncedWorld===mesh.userData.nativeWorldOrder&&syncedOpacity===control.opacity&&syncedVisible===control.visible&&syncedTransparent===control.transparent&&syncedDepthWrite===control.depthWrite;
   //PD128: fields changed at run time every frame, all of them on a staggered cycle.
   if(same&&(syncedMap!==control.map||syncedAlphaTest!==control.alphaTest||syncedFog!==control.fog||syncedColors!==control.vertexColors||syncedBlending!==control.blending||syncedDepthFunc!==control.depthFunc))same=false;
   if(same&&!(++syncCycle%30))for(let i=0;i<syncedKeys.length;i++)if(synced[i]!==control[syncedKeys[i]]){same=false;break;}
   if(same&&!api.dirty)return api;
   synced??=new Array(syncedKeys.length);for(let i=0;i<syncedKeys.length;i++)synced[i]=control[syncedKeys[i]];
   syncedVersion=control.version;syncedMirrored=matrixMirrored;syncedPolicy=policy;syncedPass=passMask;syncedReflected=reflected;syncedAlpha=actorAlpha;syncedDouble=forceDoubleSided;syncedMask=mesh.layers.mask;syncedOrder=mesh.renderOrder;syncedParticle=mesh.userData.nativeParticleOrder;syncedWorld=mesh.userData.nativeWorldOrder;syncedOpacity=control.opacity;syncedVisible=control.visible;syncedTransparent=control.transparent;syncedDepthWrite=control.depthWrite;
   syncedMap=control.map;syncedAlphaTest=control.alphaTest;syncedFog=control.fog;syncedColors=control.vertexColors;syncedBlending=control.blending;syncedDepthFunc=control.depthFunc;
   api.dirty=false;api.revision++;
   for(const entry of views){const state=nativeModelCommandState(entry.group,actorAlpha??byte(control.opacity*255),{policy,passMask,reflected,matrixMirrored,forceDoubleSided}),material=entry.material;let recompile=controlVersion!==control.version;
    for(let i=0;i<syncedKeys.length;i++){const key=syncedKeys[i],value=control[key];if(material[key]===value)continue;if(shaderFields.has(key))recompile=true;material[key]=value;}
    const transparent=policy==='split'?state.transparent:control.transparent;
    if(material.side!==state.side||material.transparent!==transparent)recompile=true;
    material.side=state.side;material.transparent=transparent;material.depthWrite=policy==='split'?state.depthWrite:control.depthWrite;
    if(policy==='split')material.blending=state.blending;
    material.opacity=state.alpha/255;material.visible=control.visible&&state.visible;material.forceSinglePass=true;
    entry.mesh.layers.mask=mesh.layers.mask;entry.mesh.renderOrder=mesh.renderOrder;entry.mesh.visible=state.visible;
    if(mesh.userData.nativeParticleOrder)entry.mesh.userData.nativeParticleOrder=mesh.userData.nativeParticleOrder;else delete entry.mesh.userData.nativeParticleOrder;
    if(mesh.userData.nativeWorldOrder&&!entry.mesh.userData.nativeWorldOrder)entry.mesh.userData.nativeWorldOrder=mesh.userData.nativeWorldOrder;
    if(recompile)material.needsUpdate=true;
   }controlVersion=control.version;return api;
  },
  dispose(){if(disposed)return;api.detach();disposed=true;adapters.delete(mesh);for(const entry of views){entry.geometry.dispose();entry.material.dispose();}object.clear();},
 };
 adapters.set(mesh,api);api.update();return api;
}
/**Use after Mesh.clone: copied draw-view children share resources, so remove
 * them WITHOUT disposal and create independent views bound to the clone's
 * control material. Animation buffers may be shared or separately cloned. */
export function cloneNativeModelDrawViews(source,target){
 const original=adapters.get(source);if(!original)return null;
 for(const child of [...target.children])if(child.userData.nativeModelDrawViews)target.remove(child);
 if(target.geometry!==source.geometry&&target.geometry.drawRange.count===0){const range=suppressed.get(source.geometry)?.range??{start:0,count:Infinity};target.geometry.setDrawRange(range.start,range.count);}
 const adapter=createNativeModelDrawViews(target,original.data,original.options);adapter.attach();return adapter;
}
export function getNativeModelDrawViews(mesh){return adapters.get(mesh);}

/** Synchronize after poses, lighting, alpha and material/geometry changes. */
export function syncNativeModelDrawViews(root){root.traverse(object=>adapters.get(object)?.update());}
/** Release the owned view resources before disposing scene master resources. */
export function disposeNativeModelDrawViews(root){root.traverse(object=>adapters.get(object)?.dispose());}
