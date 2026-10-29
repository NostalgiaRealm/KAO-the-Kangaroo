import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
/** Classes11/13 use the supplied ring mesh, with original per-particle pose and
 * additive diffuse modulation. Geometry and texture are shared; each ring
 * has an independently owned material. */
export async function createTeleportVisuals(scene,{signal,name='teleport'}={}) {
  const source=await scene.model('particle/ring/ring.msh',signal),entries=new Map(),draws=new WeakMap();
  const remove=key=>{const mesh=entries.get(key);scene.removeModelDraw?.(mesh);mesh.removeFromParent();mesh.material.dispose();entries.delete(key);};
  return {entries,update(manager){
    const seen=new Set();
    for(const group of manager?.groups.values()||[])for(const [descriptorIndex,p] of group.particles.entries()){
      const key=`${group.id}:${p.id}`;seen.add(key);let mesh=entries.get(key);
      if(!mesh){const material=applyNativeColorModulation(source.mesh.material.clone());Object.assign(material,{alphaTest:0,transparent:true,depthWrite:false,depthTest:true,fog:false,toneMapped:false,forceSinglePass:true,
        blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation});
        mesh=new THREE.Mesh(source.mesh.geometry,material);const draw=scene.cloneModelDraw?.(source.mesh,mesh);if(draw)draws.set(mesh,draw);mesh.frustumCulled=false;mesh.name=`original-${name}-${key}`;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(key,mesh);}
      // 497730 → 415c80 applies descriptor mask4 to model+a0 bit0, forcing
      // both sides even when the original display commands are single-sided.
      draws.get(mesh)?.setPolicy({forceDoubleSided:!!(p.drawFlags&4)});
      if(group.renderSlot!==undefined)setNativeParticleRenderOrder(mesh,group.renderSlot,'model',descriptorIndex);
      mesh.visible=group.renderVisible!==false&&p.drawn;if(!mesh.visible)continue;
      mesh.position.set(p.drawPosition[0],p.drawPosition[1],p.drawPosition[2]*manager.coordinateZ);mesh.scale.setScalar(p.scale);
      mesh.rotation.set(-(p.rotation[0]&~7)*Math.PI/32768,(p.rotation[1]&~7)*Math.PI/32768,(p.rotation[2]&~7)*Math.PI/32768,'ZYX');
      mesh.material.color.setRGB((p.rgba>>>16&255)/255,(p.rgba>>>8&255)/255,(p.rgba&255)/255);mesh.material.opacity=(p.rgba>>>24)/255;
    }
    for(const key of entries.keys())if(!seen.has(key))remove(key);
  },dispose(){for(const key of entries.keys())remove(key);}};
}
