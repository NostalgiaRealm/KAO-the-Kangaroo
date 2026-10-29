import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
const f=Math.fround,sub=(a,b)=>a.map((x,i)=>f(x-b[i])),add=(a,b)=>a.map((x,i)=>f(x+b[i]));
const cross=(a,b)=>[f(a[1]*b[2]-b[1]*a[2]),f(a[2]*b[0]-b[2]*a[0]),f(a[0]*b[1]-b[0]*a[1])];
const normalized=v=>{const n=Math.sqrt(v.reduce((s,x)=>s+x*x,0));return n>0?v.map(x=>f(x/n)):v;};
/** 0048abf0: two crossed strips of half-width4; source vertical degeneracy. */
export function nativeLaserVertices(origin,target,coordinateZ=-1){
  const a=[origin.x,origin.y,origin.z*coordinateZ],b=[target.x,target.y,target.z*coordinateZ],d=sub(b,a);
  const midpoint=a.map((v,i)=>f((v+b[i])*.5));midpoint[1]=f(midpoint[1]+1);
  const n=normalized(cross(sub(midpoint,a),d)),side=[f(n[0]*4),0,f(n[2]*4)],left=add(a,side),right=sub(a,side);
  const normal=normalized(cross(sub(left,b),sub(right,b))).map(x=>f(x*4)),top=add(a,normal),bottom=sub(a,normal);
  return [left,right,add(left,d),add(right,d),top,bottom,add(top,d),add(bottom,d)].flatMap(p=>[p[0],p[1],p[2]*coordinateZ]);
}
export function nativeLaserUVs(phase){const u=phase/256,v=(phase+128)/256,max=255/256;
  // Prepared winding mirrors source triangles0,1,2 and2,1,3.
  return [u,1-max,v,1-max,u,1, v,1-max,v,1,u,1, u,1-max,v,1-max,u,1, v,1-max,v,1,u,1];
}
export async function createLaserVisuals(scene,{signal}={}){
  const maps=await Promise.all(['laser','laser1'].map(s=>scene.texture(`/assets/images/particle/${s}.bmp.png`)));signal?.throwIfAborted();
  const entries=new Map(),indices=[0,2,1,2,3,1,4,6,5,6,7,5];
  function remove(id){const e=entries.get(id);if(!e)return;e.mesh.removeFromParent();for(const r of[e.geometry,e.material]){r.dispose();scene.resources?.delete(r);}entries.delete(id);}
  return {entries,update(beams){const seen=new Set();for(const b of beams){seen.add(b.id);let e=entries.get(b.id);if(!e){
    const geometry=scene.own(new THREE.BufferGeometry());geometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(36),3));geometry.setAttribute('uv',new THREE.BufferAttribute(new Float32Array(24),2));
    const material=scene.own(applyNativeColorModulation(new THREE.MeshBasicMaterial({map:maps[b.texture],transparent:true,depthWrite:false,depthTest:true,side:THREE.DoubleSide,blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:false,toneMapped:false})));material.forceSinglePass=true;
    const mesh=new THREE.Mesh(geometry,material);mesh.name=`laser-${b.name}`;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(b.id,e={geometry,material,mesh});}
    if(b.renderSlot!==undefined)setNativeParticleRenderOrder(e.mesh,b.renderSlot,'indexed');
    e.mesh.visible=b.visible&&b.renderVisible!==false;if(!e.mesh.visible)continue;const vertices=nativeLaserVertices(b.origin,b.renderTarget);const p=e.geometry.getAttribute('position');indices.forEach((n,i)=>p.array.set(vertices.slice(n*3,n*3+3),i*3));p.needsUpdate=true;
    const uv=e.geometry.getAttribute('uv');uv.array.set(nativeLaserUVs(b.uvPhase));uv.needsUpdate=true;e.geometry.computeBoundingSphere();
  }for(const id of entries.keys())if(!seen.has(id))remove(id);},dispose(){for(const id of [...entries.keys()])remove(id);}};
}
