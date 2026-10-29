import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from'three';
import{applyNativeColorModulation}from'./model-lighting.js';
export const ELECTRIC_HURT_TEXTURE='/assets/images/particle/cross/ring2.bmp.png';
/**484040/497730: original cross model, constant diffuse color, full native
 * matrices and additive mode1. The model's authored two-sided faces remain
 * two-sided. No billboard, normal lighting or invented alpha premultiply. */
export async function createElectricHurtVisuals(scene,{signal}={}){
 const source=await scene.model('particle/cross/cross.msh',signal,ELECTRIC_HURT_TEXTURE),entries=new Map();let disposed=false;
 const animationIndex=scene.animations?.indexOf(source.animation)??-1;if(animationIndex>=0)scene.animations.splice(animationIndex,1);
 function release(resource){resource.dispose();scene.resources?.delete(resource);}
 function remove(id){const entry=entries.get(id);if(!entry)return;for(const mesh of entry.meshes){scene.removeModelDraw?.(mesh);mesh.removeFromParent();}release(entry.geometry);release(entry.material);entries.delete(id);}
 function dispose(){if(disposed)return;disposed=true;for(const id of entries.keys())remove(id);scene.removeModelDraw?.(source.mesh);source.mesh.removeFromParent();release(source.mesh.geometry);for(const m of Array.isArray(source.mesh.material)?source.mesh.material:[source.mesh.material])release(m);}
 try{signal?.throwIfAborted();}catch(error){dispose();throw error;}
 return {entries,update(manager){if(disposed)return;const seen=new Set();
  for(const g of manager?.groups.values()||[]){seen.add(g.id);let entry=entries.get(g.id);
   if(!entry){const geometry=source.mesh.geometry.clone(),colors=new THREE.BufferAttribute(new Float32Array(geometry.getAttribute('position').count*3),3);geometry.setAttribute('color',colors);
    const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:source.mesh.material.map,vertexColors:true,side:THREE.DoubleSide,transparent:true,alphaTest:0,depthWrite:false,depthTest:true,fog:false,toneMapped:false,
     blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation}));material.forceSinglePass=true;
    entry={geometry,material,colors,rgba:null,meshes:[]};entries.set(g.id,entry);
   }
   const rgba=g.particles[0]?.rgba??0;if(entry.rgba!==rgba){entry.rgba=rgba;const rgb=[(rgba>>>16&255)/255,(rgba>>>8&255)/255,(rgba&255)/255];for(let i=0;i<entry.colors.count;i++)entry.colors.setXYZ(i,...rgb);entry.colors.needsUpdate=true;entry.material.opacity=(rgba>>>24)/255;}
   for(let i=0;i<g.particles.length;i++){const p=g.particles[i];let mesh=entry.meshes[i];if(!mesh){mesh=new THREE.Mesh(entry.geometry,entry.material);scene.cloneModelDraw?.(source.mesh,mesh);mesh.matrixAutoUpdate=false;mesh.frustumCulled=false;mesh.name=`original-electric-hurt-${g.id}-${i}`;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entry.meshes.push(mesh);}
    if(g.renderSlot!==undefined)setNativeParticleRenderOrder(mesh,g.renderSlot,'model',i);
    mesh.visible=g.renderVisible!==false&&Boolean(p.drawFlags&1);if(!mesh.visible)continue;
    if((p.drawFlags&0x40)&&p.matrix){const sign=manager.coordinateZ;mesh.matrix.fromArray(p.matrix.map((v,k)=>v*((k%4===2)!==(Math.floor(k/4)===2)?sign:1)));}
    else mesh.matrix.identity(); //496610: initial simple transform is position0, angles0, scale1.
    mesh.matrixWorldNeedsUpdate=true;
   }
  }
  for(const id of entries.keys())if(!seen.has(id))remove(id);
 },dispose};
}
