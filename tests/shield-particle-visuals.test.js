import test from'node:test';import assert from'node:assert/strict';import*as THREE from'three';
import{createShieldParticleVisuals}from'../src/shield-particle-visuals.js';import{NativeShieldParticles}from'../src/game/shield-particles.js';
test('pooled shield renderer owns source mesh, prepared reflection, per-batch color/scale and retirement',async()=>{
 let path;const scene={scene:new THREE.Scene(),model:async p=>{path=p;return{mesh:new THREE.Mesh(new THREE.BoxGeometry(1,1,1),new THREE.MeshBasicMaterial()),data:{}};}};
 const visuals=await createShieldParticleVisuals(scene),manager=new NativeShieldParticles(),id=manager.spawnEmitter({classId:26,position:[12,30,-50],param1:1080});
 visuals.update(manager);const mesh=visuals.entries.get(id).mesh;assert.equal(path,'particle/shield/shield.msh');assert.equal(mesh.visible,false);
 manager.stepGroup(id);visuals.update(manager);assert.equal(mesh.visible,true);assert.deepEqual(mesh.position.toArray(),[12,30,50]);assert.equal(mesh.scale.x,manager.groups.get(id).scale);assert.deepEqual(mesh.rotation.toArray().slice(0,3),[0,0,0]);
 assert.equal(mesh.material.blendSrc,THREE.OneFactor);assert.equal(mesh.material.blendDst,THREE.OneFactor);assert.equal(mesh.material.depthWrite,false);assert.equal(mesh.material.fog,false);assert.equal(mesh.material.opacity,1);
 assert.deepEqual([...mesh.geometry.getAttribute('color').array.slice(0,3)],[Math.fround(180/255),0,Math.fround(75/255)]);
 manager.groups.get(id).renderVisible=false;visuals.update(manager);assert.equal(mesh.visible,false);manager.remove(id,true);visuals.update(manager);assert.equal(visuals.entries.size,0);assert.equal(scene.scene.children.length,0);visuals.dispose();
});
