import test from'node:test';import assert from'node:assert/strict';import*as THREE from'three';
import{createBossVisuals}from'../src/boss-visuals.js';
import{NativeCharacterDistanceFade}from'../src/game/character-distance-fade.js';
test('pooled class26 is the only shield mesh, procedural texture and light owner',async()=>{
 const scene={enemies:{actors:[{specialType:4}]},model:async()=>{throw Error('duplicate shield asset request');},texture:async()=>{throw Error('duplicate procedural texture');}};
 const visuals=await createBossVisuals(scene);
 visuals.consume([{type:'boss-shield-charge',actor:{position:{x:1,y:2,z:3},flags:3},charge:900}]);
 visuals.updateNativeTicks(3);assert.deepEqual(visuals.lights,[]);visuals.dispose();
});
test('cloud rendering combines its phase alpha with per-tick camera-depth fade without mutating the boss',async()=>{
 const object={mesh:new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial()),animation:{interpolated(){}}};
 const scene={enemies:{actors:[{specialType:3}]},scene:new THREE.Scene(),characterDistanceFade:new NativeCharacterDistanceFade({min:100,max:200}),lightModel(){},model:async()=>object};
 const visuals=await createBossVisuals(scene),actor={position:{x:10,y:292,z:-10},scale:1,rotationY:0,alpha:255};
 visuals.consume([{type:'boss-cloud',actor,visible:true,anchor:{x:0,y:310,z:0},anchorYOffset:-12,alpha:128}]);assert.equal(object.mesh.visible,false);
 const view=new THREE.Matrix4();visuals.stepCharacterFade(view);assert.equal(object.mesh.visible,true);assert.equal(object.mesh.material.opacity,128/255);
 actor.position.z=-500;visuals.consume([{type:'boss-cloud',actor,visible:true,anchor:{x:0,y:310,z:0},anchorYOffset:-12,alpha:128}]);
 for(let i=0;i<102;i++)visuals.stepCharacterFade(view);assert.equal(object.mesh.visible,false);assert.equal(actor.alpha,255);
 visuals.dispose();object.mesh.geometry.dispose();object.mesh.material.dispose();
});
test('removing duplicate shield keeps cloud and cork attachments intact',async()=>{
 const paths=[],objects=[],scene={enemies:{actors:[{specialType:3},{specialType:4},{specialType:7}]},scene:new THREE.Scene(),lightModel(){},
  async model(path){paths.push(path);const object={mesh:new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial()),animation:{interpolated(frame){assert.equal(frame,0);}}};objects.push(object);return object;}};
 const visuals=await createBossVisuals(scene);assert.deepEqual(paths,['charact/chmurka/output.bin','charact/boss5/korek/output.bin']);
 const actor={position:{x:10,y:292,z:20},scale:1.5,rotationY:0};visuals.consume([{type:'boss-cloud',actor,visible:true,anchor:{x:0,y:310,z:0},anchorYOffset:-12,alpha:128}]);
 assert.equal(objects[0].mesh.visible,true);assert.deepEqual(objects[0].mesh.position.toArray(),[10,298,20]);assert.equal(objects[0].mesh.material.opacity,128/255);
 visuals.dispose();assert.equal(scene.scene.children.length,0);for(const o of objects){o.mesh.geometry.dispose();o.mesh.material.dispose();}
});
