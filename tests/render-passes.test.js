import test from 'node:test';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import {NATIVE_RENDER_LAYERS,renderNativeScenePasses} from '../src/render-passes.js';
import {createWeatherVisuals} from '../src/weather-visuals.js';
import {createNativeShadows} from '../src/shadows.js';
import {compareNativeParticleRenderItems} from '../src/particle-render-order.js';
import {compareNativeWorldRenderItems} from '../src/world-render-order.js';

test('source world/sea/particle/shadow passes preserve shared depth and restore renderer state',()=>{
 const scene=new THREE.Scene(),camera=new THREE.PerspectiveCamera();scene.background=new THREE.Color(0x123456);camera.layers.enable(9);
 const originalMask=camera.layers.mask,background=scene.background,calls=[];let resets=0;
 const renderer={autoClear:true,sort:null,setTransparentSort(sort){this.sort=sort;},info:{autoReset:true,reset(){resets++;}},render(s,c){calls.push({mask:c.layers.mask,clear:this.autoClear,background:s.background,sort:this.sort});}};
 renderNativeScenePasses(renderer,scene,camera);
 assert.deepEqual(calls.map(c=>c.mask),[1,4,2,8]);assert.deepEqual(calls.map(c=>c.clear),[true,false,false,false]);assert.deepEqual(calls.map(c=>c.background),[background,null,null,null]);
 assert.equal(resets,1);assert.equal(camera.layers.mask,originalMask);assert.equal(scene.background,background);assert.equal(renderer.autoClear,true);assert.equal(renderer.info.autoReset,true);
 assert.deepEqual(calls.map(c=>c.sort),[compareNativeWorldRenderItems,null,compareNativeParticleRenderItems,null]);assert.equal(renderer.sort,null);
 renderer.render=()=>{throw new Error('renderer interrupted');};assert.throws(()=>renderNativeScenePasses(renderer,scene,camera),/interrupted/);
 assert.equal(camera.layers.mask,originalMask);assert.equal(scene.background,background);assert.equal(renderer.autoClear,true);assert.equal(renderer.info.autoReset,true);
});

test('common particle billboards and rain lines render after sea; hero shadow follows particles while pickup shadows stay in world',async()=>{
 const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),texture:async()=>null},visuals=await createWeatherVisuals(scene,{textures:{}});
 visuals.update({coordinateZ:-1,groups:new Map([[1,{id:1,renderSlot:7,capacity:1,record:{classId:0,name:'rain'},particles:[]}]])});
 const entry=visuals.entries.get(1);for(const mesh of[entry.mesh,entry.lines])assert.equal(mesh.layers.mask,1<<NATIVE_RENDER_LAYERS.particles);
 assert.deepEqual(entry.mesh.userData.nativeParticleOrder,{slot:7,primitive:'billboard',index:0});assert.deepEqual(entry.lines.userData.nativeParticleOrder,{slot:7,primitive:'line',index:0});assert.ok(entry.lines.renderOrder<entry.mesh.renderOrder);
 const shadows=await createNativeShadows(async()=>null);assert.equal(shadows.hero().mesh.layers.mask,1<<NATIVE_RENDER_LAYERS.shadows);assert.equal(shadows.pickup(0).mesh.layers.mask,1<<NATIVE_RENDER_LAYERS.world);
 visuals.dispose();shadows.dispose();assert.equal(scene.scene.children.length,0);
});
