import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
/** Original34/36 water ribbon,487b20 blend2 and492d00 wasser mode2TGA. */
export async function createVehicleWaterParticleVisuals(scene,{signal}={}){
 const map=await scene.texture('/assets/images/particle/wasser.tga.png');signal?.throwIfAborted();const entries=new Map();
 function remove(id){const e=entries.get(id);e.mesh.removeFromParent();e.geometry.dispose();e.material.dispose();entries.delete(id);}
 return {entries,update(manager){const seen=new Set();
  for(const[id,g]of manager.groups){seen.add(id);let e=entries.get(id);
   if(!e){const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(720),3));geometry.setAttribute('uv',new THREE.BufferAttribute(new Float32Array(480),2));geometry.setAttribute('color',new THREE.BufferAttribute(new Float32Array(960),4));
    const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map,vertexColors:true,transparent:true,depthTest:true,depthWrite:false,side:THREE.DoubleSide,blending:THREE.CustomBlending,blendSrc:THREE.SrcAlphaFactor,blendDst:THREE.OneMinusSrcAlphaFactor,blendEquation:THREE.AddEquation,fog:true,toneMapped:false}));material.forceSinglePass=true;
    const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-vehicle-water-${g.record.classId}-${id}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(id,e={geometry,material,mesh});}
   if(g.renderSlot!==undefined)setNativeParticleRenderOrder(e.mesh,g.renderSlot,'indexed');
   const p=g.particles[0];e.mesh.visible=p.drawn&&g.renderVisible!==false;if(!p.vertices.length)continue;
   const position=e.geometry.getAttribute('position'),uv=e.geometry.getAttribute('uv'),color=e.geometry.getAttribute('color');let n=0;
   for(const triangle of p.triangles)for(let k=0;k<3;k++){const index=triangle.vertices[k],v=p.vertices[index],rgba=p.rgba[index];position.setXYZ(n,v[0],v[1],v[2]*manager.coordinateZ);uv.setXY(n,triangle.uv[k][0]/256,1-triangle.uv[k][1]/256);color.setXYZW(n,(rgba>>>16&255)/255,(rgba>>>8&255)/255,(rgba&255)/255,(rgba>>>24)/255);n++;}
   e.geometry.setDrawRange(0,n);position.needsUpdate=uv.needsUpdate=color.needsUpdate=true;
  }for(const id of entries.keys())if(!seen.has(id))remove(id);
 },dispose(){for(const id of entries.keys())remove(id);}};
}
