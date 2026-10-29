import {applyNativeColorModulation} from './model-lighting.js';
import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import*as THREE from'three';
import{prepareProceduralTextures}from'./procedural-texture.js';
import{nativeProceduralShieldActive}from'./procedural-activation.js';
/** Source particle/shield/shield.msh, procedural362, additive mesh pass. */
export async function createShieldParticleVisuals(scene,{signal}={}){
 const source=await scene.model('particle/shield/shield.msh',signal),entries=new Map();
 const material=source.mesh.material;material.alphaTest=0;material.vertexColors=true;material.transparent=true;material.depthWrite=false;material.fog=false;material.side=THREE.FrontSide;material.blending=THREE.CustomBlending;material.blendSrc=THREE.OneFactor;material.blendDst=THREE.OneFactor;material.blendEquation=THREE.AddEquation;
 const texture=await prepareProceduralTextures([{procedural:source.data.procedural}],url=>scene.texture(url),[[material]],{collection:scene.proceduralCollection});
 return{entries,updateNativeTicks(tick){texture.updateNativeTicks?.(tick);},updateNativePhase(phase){texture.updateNativePhase?.(phase);},activateProcedural(manager,view,options){if(nativeProceduralShieldActive(manager,view,options))texture.activate?.(0);},update(manager){const alive=new Set();for(const g of manager.groups.values()){alive.add(g.id);let entry=entries.get(g.id);if(!entry){const mesh=source.mesh.clone();mesh.geometry=source.mesh.geometry.clone();mesh.material=applyNativeColorModulation(material.clone());const colors=new Float32Array(mesh.geometry.getAttribute('position').count*3);mesh.geometry.setAttribute('color',new THREE.BufferAttribute(colors,3));mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.cloneModelDraw?.(source.mesh,mesh);scene.scene.add(mesh);entry={mesh};entries.set(g.id,entry);}const mesh=entry.mesh;if(g.renderSlot!==undefined)setNativeParticleRenderOrder(mesh,g.renderSlot,'model');mesh.visible=g.drawn&&g.renderVisible!==false;if(!mesh.visible)continue;mesh.position.set(g.position[0],g.position[1],g.position[2]*manager.coordinateZ);mesh.rotation.set(0,0,0);mesh.scale.setScalar(g.scale);mesh.material.opacity=g.rgba[3]/255;const color=mesh.geometry.getAttribute('color');for(let i=0;i<color.array.length;i++)color.array[i]=g.rgba[i%3]/255;color.needsUpdate=true;}
   for(const[id,e]of entries)if(!alive.has(id)){scene.removeModelDraw?.(e.mesh);e.mesh.removeFromParent();e.mesh.geometry.dispose();e.mesh.material.dispose();entries.delete(id);}},dispose(){texture.dispose();for(const e of entries.values()){scene.removeModelDraw?.(e.mesh);e.mesh.removeFromParent();e.mesh.geometry.dispose();e.mesh.material.dispose();}entries.clear();}};
}
