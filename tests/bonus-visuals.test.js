import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {createBonusVisuals} from '../src/bonus-visuals.js';
import {ModelAnimation} from '../src/animation.js';
import {createNativeModelLighting} from '../src/model-lighting.js';
import {createNativeModelDrawViews,cloneNativeModelDrawViews} from '../src/model-draw.js';

test('ordinary pickup instances share the original stepped pose and own their independently lit RGB buffers',async()=>{
 const data=JSON.parse(fs.readFileSync(new URL('../public/assets/models/bonus/2-avail/output.bin.json',import.meta.url))),resources=[],lights=[],draws=[];let master;
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),manifest:{pickupTextures:{}},own:r=>(resources.push(r),r),
  model:async()=>{
   const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(data.mesh.uvs,2));geometry.setIndex(data.mesh.indices);
   const mesh=new THREE.Mesh(scene.own(geometry),scene.own(new THREE.MeshBasicMaterial()));const animation=new ModelAnimation(data,mesh);animation.apply();
   const draw=createNativeModelDrawViews(mesh,data).attach();draws.push(draw);return master={mesh,data,animation};
  },lightModel:o=>{lights.push(createNativeModelLighting(o.data,o.mesh));},cloneModelDraw:(source,target)=>{const draw=cloneNativeModelDrawViews(source,target);draws.push(draw);return draw;}};
 const visual=await createBonusVisuals(scene,[{type:2,difficulty:7,position:[0,0,0]},{type:2,difficulty:7,position:[200,100,-80]}]);
 const [a,b]=visual.objects;
 assert.strictEqual(a.geometry.getAttribute('position'),master.mesh.geometry.getAttribute('position'));
 assert.strictEqual(a.geometry.getAttribute('position'),b.geometry.getAttribute('position'));
 assert.notStrictEqual(a.geometry.getAttribute('color'),b.geometry.getAttribute('color'));
 assert.notStrictEqual(a.material,b.material);
 visual.updateNativeTicks(4);const frame1=a.geometry.getAttribute('position').array.slice();
 for(const tick of[5,6,7]){visual.updateNativeTicks(tick);assert.deepEqual(a.geometry.getAttribute('position').array,frame1);}
 visual.updateNativeTicks(8);assert.notDeepEqual(a.geometry.getAttribute('position').array,frame1);
 b.matrixAutoUpdate=true;b.rotation.y=Math.PI/2;for(const light of lights)light.update(scene.camera); // PD125: placed pickups keep their matrix; this test turns one.
 assert.notDeepEqual(a.geometry.getAttribute('color').array,b.geometry.getAttribute('color').array);
 for(const draw of draws)draw.dispose();for(const light of lights)light.dispose();for(const resource of resources)resource.dispose();
});

test('ordinary sprite pickups use upright view-space quads, whole-quad near rejection and current texture frames',async()=>{
 const textures=[new THREE.Texture(),new THREE.Texture()],resources=[];
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),manifest:{pickupTextures:{0:{width:20,height:40,frames:[{url:'0',delay:4},{url:'1',delay:4}]}}},own:r=>(resources.push(r),r),texture:async path=>textures[Number(path)]};
 const visual=await createBonusVisuals(scene,[{type:0,difficulty:7,position:[0,0,-40]},{type:0,difficulty:7,position:[0,0,-15]}]);
 visual.updateNativeTicks(0);const [far,near]=visual.objects;
 assert.equal(far.visible,true);assert.equal(near.visible,false);
 assert.deepEqual([...far.geometry.getAttribute('position').array],[-10,20,-40,10,20,-40,10,-20,-40,-10,-20,-40]);
 assert.deepEqual([...far.geometry.getAttribute('uv').array],[0,1,1,1,1,0,0,0]);
 assert.strictEqual(far.material.map,textures[0]);
 visual.updateNativeTicks(16);assert.strictEqual(far.material.map,textures[1]);
 scene.camera.rotation.z=Math.PI/2;visual.updateNativeTicks(0);
 assert.equal(far.visible,true);assert.ok(Math.abs(far.geometry.getAttribute('position').getX(0)-10)<1e-5);
 assert.ok(Math.abs(far.geometry.getAttribute('position').getX(1)-30)<1e-5);
 for(const resource of resources)resource.dispose();for(const texture of textures)texture.dispose();
});
