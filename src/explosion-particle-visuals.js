import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import { NativeObjectExplosionParticles,nativeExplosionParticleDescriptors } from './game/object-explosion-particles.js';
import { applyNativeColorModulation } from './model-lighting.js';

export const EXPLOSION_TEXTURES={19:'/assets/images/particle/smoke.bmp.png',30:'/assets/images/particle/explode1.bmp.png','30:flags':'/assets/images/particle/explode2.bmp.png'};
/**485a0f-485a47: class30 uses explode2 when its descriptor Flags are nonzero, else explode1. */
export function nativeExplosionTextureKey(classId,flags){return classId===30&&flags?'30:flags':String(classId);}

/** Original collision faces, before triangulated display geometry. Moving
 * map faces use their world transform; proxy faces use the current rigid pose. */
export function objectExplosionFaces(scene,state) {
  let parts,matrix;
  if(state.kind==='proxy') {
    const entry=scene.proxyColliders.get(state.id);if(!entry)return [];
    scene.syncProxyCollider?.(entry);
    const {actor,collider}=entry;actor.mesh.updateWorldMatrix(true,false);
    parts=[collider.update(actor.animation.motion?actor.animation.vertices:actor.data.mesh.sourcePositions,actor.mesh.matrixWorld)];
  } else {
    parts=scene.data.collisions.filter(p=>p.sourceOffset===state.id);
    matrix=scene.pushables?.records.get(state.id)?.matrix||scene.events?.transforms.get(state.id)?.matrix;
  }
  const point=new THREE.Vector3(),faces=[];
  for(const part of parts) {
    const polygons=part.polygons||Array.from({length:part.indices.length/3},(_,i)=>part.indices.slice(i*3,i*3+3));
    for(const polygon of polygons)faces.push(polygon.map(index=>{
      point.fromArray(part.positions,index*3);if(matrix)point.applyMatrix4(matrix);return point.toArray().map(Math.fround);
    }));
  }
  return faces;
}

/** Native4973e0 billboards and rdx6 state5=1: encoded RGB, ONE+ONE,
 * depth testing without writes. The shared native additive upload converts
 * diffuse alpha into vertex RGB before blending. Smoke ignores camera roll;
 * flash follows all axes. */
export async function createExplosionParticleVisuals(scene,{signal}={}) {
  const maps=Object.fromEntries(await Promise.all(Object.entries(EXPLOSION_TEXTURES).map(async([type,url])=>[type,await scene.texture(url)])));
  signal?.throwIfAborted();
  const state=new NativeObjectExplosionParticles({next:()=>scene.events.random.next()}),entries=new Map(),cameraEuler=new THREE.Euler(0,0,0,'YXZ');
  function remove(key) {
    const entry=entries.get(key);entry.mesh.removeFromParent();entry.geometry.dispose();entry.material.dispose();entries.delete(key);
  }
  function make(group) {
    const smoke=group.descriptor.type===19,geometry=new THREE.PlaneGeometry(1,1);
    const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:maps[nativeExplosionTextureKey(group.descriptor.type,group.descriptor.flags)],color:0xffffff,
      transparent:true,depthTest:true,depthWrite:false,side:THREE.DoubleSide,fog:false,toneMapped:false,
      blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation}));
    // Native vertex colours are encoded byte values, not linear-light values.
    const color=smoke?0x88/255:1;geometry.setAttribute('color',new THREE.Float32BufferAttribute(Array(4).fill([color,color,color]).flat(),3));material.vertexColors=true;
    material.forceSinglePass=true;
    const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-explosion-particle-${group.id}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);
    return {mesh,geometry,material};
  }
  function update() {
    cameraEuler.setFromQuaternion(scene.camera.quaternion,'YXZ');const seen=new Set();
    for(const group of state.groups)for(const [descriptorIndex,particle] of group.particles.entries()) {
      const key=`${group.id}/${particle.id}`;seen.add(key);let entry=entries.get(key);
      if(!entry){entry=make(group);entries.set(key,entry);}if(group.renderSlot!==undefined)setNativeParticleRenderOrder(entry.mesh,group.renderSlot,'billboard',descriptorIndex);entry.mesh.visible=particle.drawn&&group.renderVisible!==false;if(!entry.mesh.visible)continue;
      const smoke=group.descriptor.type===19;entry.mesh.position.fromArray(particle.position);entry.mesh.scale.setScalar(particle.size);
      if(smoke)entry.mesh.rotation.set(cameraEuler.x,cameraEuler.y,particle.rotation*Math.PI/32768,'YXZ');
      else entry.mesh.quaternion.copy(scene.camera.quaternion);
      entry.material.opacity=particle.alpha/255;
      if(!smoke){const u=(particle.frame&7)/8,v=(particle.frame>>>3)/2,uv=entry.geometry.getAttribute('uv');
        uv.setXY(0,u,1-v);uv.setXY(1,u+1/8,1-v);uv.setXY(2,u,1-v-1/2);uv.setXY(3,u+1/8,1-v-1/2);uv.needsUpdate=true;}
    }
    for(const key of entries.keys())if(!seen.has(key))remove(key);
  }
  return {state,entries,update,
    spawnForObject(object){const bounds=scene.objectBounds(object);if(bounds)state.spawn(nativeExplosionParticleDescriptors(object,bounds,objectExplosionFaces(scene,object)));},
    updateNativeTicks:tick=>state.updateNativeTicks(tick),
    capture:()=>state.capture(),
    restore:snapshot=>{state.restore(snapshot);update();},
    dispose(){for(const key of entries.keys())remove(key);state.restore();},
  };
}
