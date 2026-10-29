import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
/** Class13 uses the supplied ring mesh, with original per-particle pose and
 * additive diffuse modulation. Geometry and texture are shared; each ring
 * has an independently owned material. */
export async function createTeleportVisuals(scene,{signal}={}) {
  const source=await scene.model('particle/ring/ring.msh',signal),entries=new Map();
  const remove=key=>{const mesh=entries.get(key);scene.removeModelDraw?.(mesh);mesh.removeFromParent();mesh.material.dispose();entries.delete(key);};
  return {entries,update(manager){
    const seen=new Set();
    for(const group of manager?.groups.values()||[])for(const [descriptorIndex,p] of group.particles.entries()){
      const key=`${group.id}:${p.id}`;seen.add(key);let mesh=entries.get(key);
      if(!mesh){const material=applyNativeColorModulation(source.mesh.material.clone());Object.assign(material,{alphaTest:0,transparent:true,depthWrite:false,depthTest:true,fog:false,toneMapped:false,
        blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation});
        mesh=new THREE.Mesh(source.mesh.geometry,material);scene.cloneModelDraw?.(source.mesh,mesh);mesh.frustumCulled=false;mesh.name=`original-teleport-${key}`;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(key,mesh);}
      if(group.renderSlot!==undefined)setNativeParticleRenderOrder(mesh,group.renderSlot,'model',descriptorIndex);
      mesh.visible=group.renderVisible!==false&&p.drawn;if(!mesh.visible)continue;
      mesh.position.set(p.drawPosition[0],p.drawPosition[1],p.drawPosition[2]*manager.coordinateZ);mesh.scale.setScalar(p.scale);
      mesh.rotation.set(-(p.rotation[0]&~7)*Math.PI/32768,(p.rotation[1]&~7)*Math.PI/32768,(p.rotation[2]&~7)*Math.PI/32768,'ZYX');
      mesh.material.color.setRGB((p.rgba>>>16&255)/255,(p.rgba>>>8&255)/255,(p.rgba&255)/255);mesh.material.opacity=(p.rgba>>>24)/255;
    }
    for(const key of entries.keys())if(!seen.has(key))remove(key);
  },dispose(){for(const key of entries.keys())remove(key);}};
}
