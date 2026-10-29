import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {nativeParticleDescriptorRuns} from './particle-batches.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
export const BALLISTIC_TEXTURES={bomb:'/assets/images/particle/bomb.bmp.keyed.png',lava:'/assets/images/particle/lavasprk.bmp.png',smoke:'/assets/images/particle/smoke.bmp.png',quake:'/assets/images/particle/quake.bmp.png',
 star2:'/assets/images/particle/star2.bmp.png',star3:'/assets/images/particle/star3.bmp.png',star4:'/assets/images/particle/star4.bmp.png',star5:'/assets/images/particle/star5.bmp.png'};
const corners=[[-.5,.5,0,0],[.5,.5,1,0],[.5,-.5,1,1],[-.5,-.5,0,1]],triangles=[0,1,2,0,2,3];
/** 004973e0: opaque keyed bomb billboard; additive lava and class17 trail.
 * Original size, diffuse bytes and eight-unit quantized Z/X/Y rotations. */
export async function createBallisticHazardVisuals(scene,{signal}={}){
 const maps=Object.fromEntries(await Promise.all(Object.entries(BALLISTIC_TEXTURES).map(async([key,url])=>[key,await scene.texture(url)])));signal?.throwIfAborted();
 const entries=new Map(),cameraAngles=new THREE.Euler(0,0,0,'YXZ'),rotation=new THREE.Euler(0,0,0,'YXZ'),matrix=new THREE.Matrix4(),vertex=new THREE.Vector3();
 function remove(key){const e=entries.get(key);e.mesh.removeFromParent();e.geometry.dispose();e.material.dispose();entries.delete(key);}
 return {entries,update(manager){const seen=new Set();cameraAngles.setFromQuaternion(scene.camera.quaternion,'YXZ');
  const groups=[];for(const group of manager?.groups.values()||[]){if(group.record.classId!==7)groups.push(group);else for(const run of nativeParticleDescriptorRuns(group.particles,p=>p.texture))groups.push({...group,id:`${group.id}/star${run.key}/${run.first}`,texture:`star${run.key}`,renderDescriptorOffset:run.first,capacity:run.particles.length,particles:run.particles});}
  for(const group of groups){seen.add(group.id);let e=entries.get(group.id);
   if(!e){const geometry=new THREE.BufferGeometry(),count=group.capacity*6,bomb=group.record.classId===31;
    geometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(count*3),3));geometry.setAttribute('uv',new THREE.BufferAttribute(new Float32Array(count*2),2));geometry.setAttribute('color',new THREE.BufferAttribute(new Float32Array(count*4),4));
    const key=group.texture||(bomb?'bomb':group.record.classId===22||group.record.param2===1?'lava':group.record.param2===2?'smoke':'quake');
    const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:maps[key],vertexColors:true,transparent:!bomb,depthWrite:false,depthTest:true,side:THREE.DoubleSide,
     alphaTest:bomb?.5:0,blending:bomb?THREE.NoBlending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:bomb,toneMapped:false}));material.forceSinglePass=true;
    const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-ballistic-${group.record.name||group.id}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(group.id,e={mesh,geometry,material});
   }
   if(group.renderSlot!==undefined)setNativeParticleRenderOrder(e.mesh,group.renderSlot,'billboard',group.renderDescriptorOffset??0);
   e.mesh.visible=group.renderVisible!==false;if(!e.mesh.visible)continue;
   const positions=e.geometry.getAttribute('position'),uv=e.geometry.getAttribute('uv'),colors=e.geometry.getAttribute('color');let n=0;
   for(const p of group.particles){if(!p.drawn)continue;const angles=p.rotation.map(a=>(a&~7)*Math.PI/32768),sign=manager.coordinateZ;
    rotation.set((p.drawFlags&4)?cameraAngles.x:angles[0]*sign,(p.drawFlags&8)?cameraAngles.y:angles[1]*sign,(p.drawFlags&16)?cameraAngles.z:angles[2],'YXZ');matrix.makeRotationFromEuler(rotation);
    const rgba=[(p.rgba>>>16&255)/255,(p.rgba>>>8&255)/255,(p.rgba&255)/255,group.record.classId===31?1:(p.rgba>>>24)/255];
    for(const index of triangles){const c=corners[index];vertex.set(c[0]*p.size,c[1]*p.size,0).applyMatrix4(matrix);positions.setXYZ(n,vertex.x+p.drawPosition[0],vertex.y+p.drawPosition[1],vertex.z+p.drawPosition[2]*sign);uv.setXY(n,c[2],1-c[3]);colors.setXYZW(n,...rgba);n++;}
   }
   e.geometry.setDrawRange(0,n);positions.needsUpdate=true;uv.needsUpdate=true;colors.needsUpdate=true;
  }
  for(const key of entries.keys())if(!seen.has(key))remove(key);
 },dispose(){for(const key of entries.keys())remove(key);}};
}
