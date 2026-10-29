import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
import {createWeatherVisuals} from './weather-visuals.js';
/** Footprint40 uses one original textured triangle; breath43 uses the shared
 * camera-facing billboard path. Renderer497900 UV table uses byte/256. */
export async function createPlayerParticleVisuals(scene,{signal}={}){
  const [map,breath]=await Promise.all([scene.texture('/assets/images/particle/step.tga.png'),createWeatherVisuals(scene,{signal,textures:{43:'/assets/images/particle/smoke.bmp.png'}})]);
  signal?.throwIfAborted();const entries=new Map();
  function remove(id){const e=entries.get(id);e.mesh.removeFromParent();e.geometry.dispose();e.material.dispose();entries.delete(id);}
  return {entries,breath,update(manager){
    breath.update({coordinateZ:manager.coordinateZ,groups:new Map([...manager.groups].filter(([,g])=>g.record.classId===43))});
    const seen=new Set();for(const [id,g]of manager.groups){if(g.record.classId!==40)continue;seen.add(id);let e=entries.get(id);
      if(!e){
        const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(9),3));geometry.setAttribute('uv',new THREE.BufferAttribute(new Float32Array(6),2));geometry.setAttribute('color',new THREE.BufferAttribute(new Float32Array(12),4));
        const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map,vertexColors:true,transparent:true,depthTest:true,depthWrite:false,side:THREE.DoubleSide,
          blending:THREE.CustomBlending,blendSrc:THREE.SrcAlphaFactor,blendDst:THREE.OneMinusSrcAlphaFactor,blendEquation:THREE.AddEquation,fog:true,toneMapped:false}));material.forceSinglePass=true;
        const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-footprint-${id}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(id,e={mesh,geometry,material});
      }
      if(g.renderSlot!==undefined)setNativeParticleRenderOrder(e.mesh,g.renderSlot,'indexed');
      const p=g.particles[0],position=e.geometry.getAttribute('position'),uv=e.geometry.getAttribute('uv'),color=e.geometry.getAttribute('color');
      for(let i=0;i<3;i++){const v=p.vertices[i],rgba=p.rgba[i];position.setXYZ(i,v[0],v[1],v[2]*manager.coordinateZ);uv.setXY(i,p.uv[i][0],1-p.uv[i][1]);color.setXYZW(i,(rgba>>>16&255)/255,(rgba>>>8&255)/255,(rgba&255)/255,(rgba>>>24)/255);}
      position.needsUpdate=uv.needsUpdate=color.needsUpdate=true;e.mesh.visible=p.drawn&&g.renderVisible!==false;
    }for(const id of entries.keys())if(!seen.has(id))remove(id);
  },dispose(){for(const id of entries.keys())remove(id);breath.dispose();}};
}
