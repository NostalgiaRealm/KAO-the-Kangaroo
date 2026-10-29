import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import { applyNativeColorModulation } from './model-lighting.js';
export const FLAME_TEXTURES={21:'/assets/images/particle/torch.bmp.png',23:'/assets/images/particle/flamer.bmp.png'};
/** Source21/23 use4973e0 square billboards, camera pitch/yaw plus particle Z
 * rotation, original texture and ONE+ONE blending without fog or depth writes. */
export async function createFlameVisuals(scene,{signal}={}) {
  const maps=Object.fromEntries(await Promise.all(Object.entries(FLAME_TEXTURES).map(async([key,url])=>[key,await scene.texture(url)])));
  signal?.throwIfAborted();const entries=new Map(),rotation=new THREE.Euler(0,0,0,'YXZ');
  function remove(key){const e=entries.get(key);e.mesh.removeFromParent();e.geometry.dispose();e.material.dispose();entries.delete(key);}
  return {entries,
    update(manager) {
      const seen=new Set();rotation.setFromQuaternion(scene.camera.quaternion,'YXZ');
      for(const group of manager?.groups.values()||[])for(const [descriptorIndex,p] of group.particles.entries()) {
        const key=`${group.id}/${p.id}`;seen.add(key);let e=entries.get(key);
        if(!e){const geometry=new THREE.PlaneGeometry(1,1),color=group.record.color;
          const rgb=[(color>>>16)/255,((color>>>8)&255)/255,(color&255)/255];geometry.setAttribute('color',new THREE.Float32BufferAttribute(Array(4).fill(rgb).flat(),3));
          const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:maps[group.record.classId],vertexColors:true,transparent:true,depthWrite:false,depthTest:true,
            side:THREE.DoubleSide,blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:false,toneMapped:false}));material.forceSinglePass=true;
          const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-flame-${group.record.name}-${p.id}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(key,e={mesh,geometry,material});
        }
        if(group.renderSlot!==undefined)setNativeParticleRenderOrder(e.mesh,group.renderSlot,'billboard',descriptorIndex);
        e.mesh.visible=group.renderVisible!==false&&p.drawn;if(!e.mesh.visible)continue;e.mesh.position.set(p.position[0],p.position[1],p.position[2]*manager.coordinateZ);e.mesh.scale.setScalar(p.size);
        e.mesh.rotation.set(rotation.x,rotation.y,(p.rotation&~7)*Math.PI/32768,'YXZ');e.material.opacity=p.alpha/255;
      }
      for(const key of entries.keys())if(!seen.has(key))remove(key);
    },dispose(){for(const key of entries.keys())remove(key);},
  };
}
