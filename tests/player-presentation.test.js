import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {ModelAnimation} from '../src/animation.js';
import {createNativeModelDrawViews} from '../src/model-draw.js';
import {createNativeModelLighting} from '../src/model-lighting.js';
import {nativeHeroBoneMatrix,nativePlayerAccessoryState,createPlayerAccessoryVisuals} from '../src/player-accessories.js';
import {nativePlayerHurtDraw,nativePlayerHurtShell,createPlayerHurtVisuals} from '../src/player-hurt-visuals.js';
import {nativePlayerOpacity} from '../src/game/death-angel.js';
import {damagePlayer} from '../src/game/pickups.js';
const json=p=>JSON.parse(fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'));
const data=json('public/assets/models/charact/denis.win/output.bin.json'),fixture=json('evidence/native/player-presentation-emulated.json'),flip=new THREE.Matrix4().makeScale(1,1,-1);
const config={Head:'glowa',BottleBone:'szyja',ReadyAni:'enter',SplashAni:'splash',NoHurtTime:62};
function playerFor(c){const q=(c.quarter||0)*.25,offset=c.blendFrames?q:0;return{health:c.health,config,visualState:{source:data.motions[c.source??2].name,sourceFrame:(c.sourceFrame||0)+offset,target:data.motions[c.target??2].name,targetFrame:(c.targetFrame??1)+offset,blend:c.blendFrames?(c.blendProgress+q)/c.blendFrames:q}};}
function makeObject(data){const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setAttribute('uv',new THREE.Float32BufferAttribute(data.mesh.uvs,2));geometry.setIndex(data.mesh.indices);const mesh=new THREE.Mesh(geometry,new THREE.MeshBasicMaterial());return{mesh,data,animation:new ModelAnimation(data,mesh)};}
function sceneFixture(){const scene={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),props:{'denis.cosmos':'1'},lighting:[],animations:[],resources:new Set(),modelDraws:new Map()};scene.camera.position.set(30,130,250);scene.camera.lookAt(0,70,0);scene.scene.add(scene.camera);
 scene.model=async path=>{const o=makeObject(json(`public/assets/models/${path}.json`));scene.animations.push(o.animation);scene.resources.add(o.mesh.geometry);scene.resources.add(o.mesh.material);scene.modelDraws.set(o.mesh,createNativeModelDrawViews(o.mesh,o.data).attach());return o;};
 scene.removeModelDraw=mesh=>{scene.modelDraws.get(mesh)?.dispose();scene.modelDraws.delete(mesh);};scene.worldOwner=(mesh,owner)=>mesh.userData.nativeWorldOwner=owner;scene.lightModel=o=>scene.lighting.push({mesh:o.mesh,light:createNativeModelLighting(o.data,o.mesh)});return scene;}
test('hurt overlay selects exactly the original46c3b0 pass1 draws and preserves authored opacity multiplication',()=>{
 for(const c of fixture.cases.filter(c=>!c.cosmos)){const state=nativePlayerHurtDraw({health:c.health},c.alpha),expected=c.native[1].draws[0];assert.equal(!!state,!!expected,c.name);if(state){assert.equal(state.actorAlpha,expected.rgba[0]);assert.equal(state.pass,1);assert.equal(state.depthWrite,false);assert.equal(state.blendMode,2);assert.equal(expected.flags&1,1);assert.equal(expected.texture,0);}}
 const player={health:100,config,tick:100};assert.equal(damagePlayer(player,10,{tick:100}),true);const opacity=nativePlayerOpacity({tick:162,lastDamageTick:player.lastDamageTick,noHurtTime:62});assert.equal(opacity.heroAlpha,178);assert.equal(nativePlayerHurtDraw(player,opacity.heroAlpha).actorAlpha,77);
});
test('original416de0 shipped head/bottle bone matrices and attachment transforms agree within float rounding',()=>{
 let maxBone=0,maxAttachment=0;
 for(const c of fixture.cases.filter(c=>c.cosmos)){
  for(const b of c.boneMatrices){const matrix=nativeHeroBoneMatrix(data,data.motions[b.source],b.sourceFrame,data.motions[b.target],b.targetFrame,b.blend,b.bone);matrix.elements.forEach((x,i)=>maxBone=Math.max(maxBone,Math.abs(x-b.matrix[i])));}
  const body=c.native[0].draws.find(d=>d.model==='0x5660d0'&&!d.reflected),hero=flip.clone().multiply(new THREE.Matrix4().fromArray(body.matrix)).multiply(flip);
  for(const kind of['cosmos','bottle']){const state=nativePlayerAccessoryState(playerFor(c),data,kind),expected=c.native[0].draws.find(d=>d.model===(kind==='cosmos'?'0x565c80':'0x565ef8')&&!d.reflected),actual=hero.clone().multiply(state.relative),native=flip.clone().multiply(new THREE.Matrix4().fromArray(expected.matrix)).multiply(flip);
   assert.deepEqual([state.source,state.sourceFrame,state.target,state.targetFrame],[expected.pose.source,expected.pose.sourceFrame,expected.pose.target,expected.pose.targetFrame]);assert.ok(Math.abs(state.blend-expected.pose.blend)<1e-7);actual.elements.forEach((x,i)=>maxAttachment=Math.max(maxAttachment,Math.abs(x-native.elements[i])));
  }
 }
 assert.ok(maxBone<=1.3e-7,`bone delta ${maxBone}`);assert.ok(maxAttachment<=1e-5,`attachment delta ${maxAttachment}`);
});
test('hurt shell expands by the sum of face normals, not one normalized vertex normal',()=>{
 const positions=new Float32Array([0,0,0,10,0,0,0,10,0,0,0,10]),shell=nativePlayerHurtShell(positions,[[0,1,2],[0,3,1]]);
 assert.deepEqual([...shell.subarray(0,3)],[0,Math.fround(.4),Math.fround(.4)]);assert.equal(shell[5],Math.fround(.4));assert.equal(positions[1],0);
 for(const c of fixture.shells){const actual=nativePlayerHurtShell(c.positions,c.faces),max=Math.max(...actual.map((v,i)=>Math.abs(v-c.expanded[i])));assert.ok(max<=8e-6,`${c.name}: ${max}`);}
});
test('original portal draws shrink hero/accessories through zero while the hurt pass keeps unit scale',()=>{
 for(const c of fixture.cases.filter(c=>c.leaveElapsed!==undefined)){
  const scale=(124-c.leaveElapsed)/124;
  const body=c.native[0].draws.find(d=>d.model==='0x5660d0'&&!d.reflected);
  for(const column of[0,4,8])assert.ok(Math.abs(Math.hypot(...body.matrix.slice(column,column+3))-scale)<1e-6,c.name);
  const shell=c.native[1].draws[0];assert.equal(!!shell,c.alpha<255,c.name);
  if(shell)for(const column of[0,4,8])assert.ok(Math.abs(Math.hypot(...shell.matrix.slice(column,column+3))-1)<1e-6,c.name);
 }
});
test('red shell owns expanded geometry and lighting, restores draw visibility, and leaves original buffers intact',()=>{
 const scene=sceneFixture(),hero=makeObject(data),player={health:100};scene.scene.add(hero.mesh);hero.mesh.material.map=new THREE.Texture();hero.mesh.material.opacity=178/255;hero.mesh.scale.setScalar(.5);hero.animation.apply(0);
 const original=hero.mesh.geometry.getAttribute('position').array.slice(),overlay=createPlayerHurtVisuals(scene,player,hero);overlay.update();
 assert.equal(overlay.mesh.visible,true);assert.equal(overlay.mesh.material.map,null);assert.equal(overlay.mesh.material.alphaTest,0);assert.equal(overlay.mesh.matrix.elements[0],1);assert.equal(overlay.mesh.geometry.index,hero.mesh.geometry.index);assert.notEqual(overlay.mesh.geometry.attributes.position,hero.mesh.geometry.attributes.position);
 for(const view of overlay.draw.views){assert.equal(view.material.side,THREE.DoubleSide);assert.equal(view.material.depthWrite,false);assert.equal(view.mesh.userData.nativeWorldOrder.pass,1);}
 assert.deepEqual(hero.mesh.geometry.getAttribute('position').array,original);player.health=0;overlay.update();assert.equal(overlay.mesh.visible,false);player.health=100;overlay.update();assert.equal(overlay.mesh.visible,true);hero.mesh.visible=false;overlay.update();assert.equal(overlay.mesh.visible,false);
 let originalDisposed=false;hero.mesh.geometry.addEventListener('dispose',()=>originalDisposed=true);overlay.dispose();overlay.dispose();assert.equal(originalDisposed,false);hero.mesh.geometry.dispose();hero.mesh.material.map.dispose();hero.mesh.material.dispose();
});
test('portal zero body scale retains a finite unit-sized hurt shell at the same world orientation',()=>{
 const scene=sceneFixture(),hero=makeObject(data),parent=new THREE.Group(),player={health:100};
 parent.position.set(10,20,30);parent.rotation.y=.4;scene.scene.add(parent);parent.add(hero.mesh);
 hero.mesh.position.set(3,4,5);hero.mesh.rotation.set(.1,.2,.3);hero.mesh.material.opacity=178/255;hero.animation.apply(0);
 const overlay=createPlayerHurtVisuals(scene,player,hero);overlay.update();const baseline=overlay.mesh.matrixWorld.clone(),positions=overlay.mesh.geometry.attributes.position.array.slice();
 for(const scale of [.5,0]){hero.mesh.scale.setScalar(scale);overlay.update();assert.ok(overlay.mesh.visible);
  assert.ok(overlay.mesh.matrixWorld.elements.every(Number.isFinite));assert.deepEqual(overlay.mesh.matrixWorld.elements,baseline.elements);
  assert.deepEqual(overlay.mesh.geometry.attributes.position.array,positions);
 }
 overlay.dispose();hero.mesh.geometry.dispose();hero.mesh.material.dispose();
});
test('space accessories reuse hero texture, follow their individual bones, and dispose all owned registrations',async()=>{
 const scene=sceneFixture(),hero=makeObject(data),player=playerFor(fixture.cases.find(c=>c.name==='cosmos-enter-splash'));scene.scene.add(hero.mesh);hero.mesh.position.set(12,30,-88);hero.mesh.material.opacity=.7;const texture=hero.mesh.material.map=new THREE.Texture();let textureDisposed=false;texture.addEventListener('dispose',()=>textureDisposed=true);
 const adapter=await createPlayerAccessoryVisuals(scene,player,hero);adapter.update();assert.equal(adapter.objects.size,2);const[c,b]=adapter.objects.values();assert.notDeepEqual(c.mesh.matrix.elements,b.mesh.matrix.elements);
 for(const o of adapter.objects.values()){assert.equal(o.mesh.material.map,texture);assert.equal(o.mesh.material.opacity,.7);assert.equal(o.mesh.visible,true);assert.equal(o.mesh.userData.nativeWorldOwner.kind,'accessory');assert.equal(o.mesh.material.alphaTest,0);}
 hero.mesh.visible=false;adapter.update();assert.ok([...adapter.objects.values()].every(o=>!o.mesh.visible));hero.mesh.visible=true;adapter.update();assert.ok([...adapter.objects.values()].every(o=>o.mesh.visible));adapter.dispose();adapter.dispose();assert.equal(scene.modelDraws.size,0);assert.equal(scene.lighting.length,0);assert.equal(scene.animations.length,0);assert.equal(scene.resources.size,0);assert.equal(textureDisposed,false);texture.dispose();hero.mesh.geometry.dispose();hero.mesh.material.dispose();
});
test('accessory cancellation cleans a completed model before throwing and disabled scenes load nothing',async()=>{
 const scene=sceneFixture(),hero=makeObject(data),player=playerFor(fixture.cases[0]),controller=new AbortController();controller.abort();await assert.rejects(createPlayerAccessoryVisuals(scene,player,hero,{signal:controller.signal}),{name:'AbortError'});assert.equal(scene.resources.size,0);assert.equal(scene.modelDraws.size,0);
 const adapter=await createPlayerAccessoryVisuals(scene,player,hero,{enabled:false});assert.equal(adapter.objects.size,0);adapter.dispose();hero.mesh.geometry.dispose();hero.mesh.material.dispose();
});
