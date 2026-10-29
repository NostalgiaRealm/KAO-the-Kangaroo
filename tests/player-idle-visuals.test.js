import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';import * as THREE from'three';
import{nativeIdlePropState,createPlayerIdleVisuals}from'../src/player-idle-visuals.js';import{ModelAnimation}from'../src/animation.js';
const models=new Map(['clock','skiprope'].map(name=>[name,JSON.parse(fs.readFileSync(new URL(`../public/assets/models/charact/denis.win/${name}/output.bin.json`,import.meta.url)))]));
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/idle-props-emulated.json',import.meta.url)));
const descriptors=[{name:'random4',prop:'clock',frame:0},{name:'random3',prop:'skiprope',frame:0}];
test('idle props match54 original draw/frame/transform decisions including crossfades and final clamping',()=>{
 for(const c of fixture.cases){const p={animation:c.target,sourceAnimation:c.source||'stop',targetFrame:c.frame,tick:999,drawPhase:c.quarter,idleAnimations:descriptors.map(d=>({...d,frame:d.prop==='clock'?c.startFrame||0:0}))};const state=nativeIdlePropState(p,models,{alpha:c.alpha??255});
  const calls=state?[{prop:state.prop,sourceMotion:0,sourceFrame:state.frame,targetMotion:0,targetFrame:state.nextFrame,weight:state.weight,sameHeroTransform:true,mirror:0,renderFlags:3}]:[];
  assert.deepEqual(calls,c.native,JSON.stringify(c));
 }
});
function sceneMock(){const scene={scene:new THREE.Scene(),resources:new Set(),animations:[],lighting:[],paths:[]};
 scene.model=async(path)=>{scene.paths.push(path);const name=path.split('/').at(-2),data=models.get(name),geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial());const animation=new ModelAnimation(data,mesh);scene.animations.push(animation);scene.resources.add(geometry);scene.resources.add(mesh.material);return{mesh,animation,data};};
 scene.lightModel=object=>{const light={dispose(){this.disposed=true;}};scene.lighting.push({mesh:object.mesh,light});return light;};return scene;
}
test('original prop models share interpolated hero transform/alpha and clean up owned resources',async()=>{
 const scene=sceneMock(),p={animation:'random4',sourceAnimation:'stop',targetFrame:12,tick:999,drawPhase:3,idleAnimations:descriptors},helper=await createPlayerIdleVisuals(scene,p);
 assert.deepEqual(scene.paths,['charact/denis.win/clock/output.bin','charact/denis.win/skiprope/output.bin']);
 const hero=new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial({opacity:.5}));scene.scene.add(hero);hero.position.set(10,20,30);hero.rotation.set(.1,.5,-.2,'ZYX');hero.scale.setScalar(.7);
 const state=helper.update(hero),clock=helper.objects.get('clock'),rope=helper.objects.get('skiprope');assert.equal(state.weight,.75);assert.equal(clock.mesh.visible,true);assert.equal(rope.mesh.visible,false);assert.deepEqual(clock.mesh.matrix.elements,hero.matrixWorld.elements);assert.equal(clock.mesh.material.opacity,128/255);assert.equal(clock.mesh.material.transparent,true);
 const expected=new Float32Array(clock.animation.vertices);clock.animation.blend('#0',12,'#0',13,.75);assert.deepEqual(clock.animation.vertices,expected);
 p.animation='stop';assert.equal(helper.update(hero),null);assert.equal(clock.mesh.visible,false);
 p.animation='random3';p.targetFrame=149;hero.material.opacity=1;assert.equal(helper.update(hero).nextFrame,149);assert.equal(rope.mesh.visible,true);assert.equal(rope.mesh.material.transparent,false);
 hero.visible=false;assert.equal(helper.update(hero),null);assert.equal(rope.mesh.visible,false);
 helper.dispose();helper.dispose();assert.equal(scene.animations.length,0);assert.equal(scene.lighting.length,0);assert.equal(scene.resources.size,0);assert.equal(scene.scene.children.length,1);
});
test('partial idle model loading failure disposes earlier loaded model',async()=>{
 const scene=sceneMock(),load=scene.model;scene.model=async(path)=>{if(path.includes('skiprope'))throw new Error('aborted');return load(path);};
 await assert.rejects(createPlayerIdleVisuals(scene,{idleAnimations:descriptors}),/aborted/);assert.equal(scene.resources.size,0);assert.equal(scene.animations.length,0);assert.equal(scene.scene.children.length,0);
});
