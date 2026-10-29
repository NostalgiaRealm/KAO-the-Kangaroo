import {nativeParticleBoundsVisible,nativeParticleGroupBounds} from './particle-visibility.js';

const nativeBounds=b=>({min:[b.min[0],b.min[1],-b.max[2]],max:[b.max[0],b.max[1],-b.min[2]]});
/**4a9ce0 owner admission precedes470a50/46dda0's per-triangle clipping.
 * A procedural texture is active even if every admitted triangle is clipped. */
export function activateNativeProceduralWorld(scene,view,options){
  for(const [id,indices]of scene.proceduralWorldOwners||[]){
    const state=scene.objectStates?.get(id);if(!state||!scene.objectStates.isVisible(state))continue;
    const bounds=scene.objectBounds(state);if(!bounds||!nativeParticleBoundsVisible(nativeBounds(bounds),view,options))continue;
    for(const index of indices)scene.proceduralTextures?.activate(index);
  }
  //418a20 applies near/common clip tests before activating authored sprites.
  for(const entry of scene.authoredBillboards?.entries||[]){
    const vertices=entry.nativeViewVertices;if(!vertices||!nativeProceduralBillboardAdmitted(vertices,options))continue;
    scene.proceduralTextures?.activate(entry.record.texture);
  }
}
export function nativeProceduralBillboardAdmitted(vertices,{farClip=32767,planes}={}){
  if(!vertices.length||vertices.some(v=>v[2]<16)||!vertices.some(v=>v[2]<farClip))return false;
  const f=Math.fround;
  return !planes||planes.every(p=>vertices.some(v=>f(f(f(f(p[0]*v[0])+f(p[2]*v[2]))+f(p[1]*v[1]))+p[3])<=0));
}
/**496e50 and497730 admit the renderer-group box and descriptor draw bit,
 * without requiring any model triangle, alpha or scale to survive drawing. */
export function nativeProceduralShieldActive(manager,view,options){
  for(const group of manager?.groups.values()||[]){
    if(!group.drawn)continue;
    const bounds=nativeParticleGroupBounds(manager,{id:group.id,classId:26});
    if(bounds&&nativeParticleBoundsVisible(bounds,view,options))return true;
  }
  return false;
}
