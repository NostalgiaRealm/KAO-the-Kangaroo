import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';import * as THREE from 'three';
import {NativePickupPopups,nativePickupPopupState,nativeBonusModelFrame} from '../src/game/pickup-popups.js';
import {createPickupPopupVisuals,pickupPopupBillboardVertices} from '../src/pickup-popup-visuals.js';
import {ModelAnimation} from '../src/animation.js';
import {createNativeModelDrawViews,cloneNativeModelDrawViews} from '../src/model-draw.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/pickup-popups-emulated.json',import.meta.url)));

test('all883 original popup samples retain exact lifetime, position, alpha, blend and depth/stencil decisions',()=>{
 assert.equal(evidence.cases.length,883);
 for(const row of evidence.cases){const record={active:true,startTick:1000,position:row.position,type:row.type},s=nativePickupPopupState(row.kind,record,1000+row.age),draw=row.events.find(e=>e[0]==='model'||e[0]==='billboard');
  assert.equal(!!s,row.active);assert.equal(!!s,!!draw);if(!s)continue;
  assert.deepEqual(s.position,draw.at(-1),`${row.kind}:${row.type}:${row.age}`);assert.equal(s.drawAlpha,draw[0]==='model'?draw[2]:draw[1]>>>24);
  assert.equal(s.blendMode,row.events.find(e=>e[0]==='state'&&e[1]===5)[2]);
  const depth=row.events.find(e=>e[0]==='state'&&e[1]===1);assert.equal(s.depthWrite,depth?!!depth[2]:undefined);
  assert.equal(s.stencil,row.events.some(e=>e[0]==='state'&&e[1]===15&&e[2]===1));
 }
});
test('source producers replace separate singleton records without changing inventory or emitting duplicate audio',()=>{
 for(const row of evidence.producers.life){const p=new NativePickupPopups();assert.equal(p.awardLife(row.coins,[8,16,32],1234),!!row.result);assert.equal(p.life.active,row.active);assert.equal(p.life.startTick,row.startTick);assert.deepEqual(p.life.position,row.position);assert.equal(row.events.length,row.active?1:0);}
 for(const row of evidence.producers.random){const p=new NativePickupPopups();p.revealRandom(row.type,[-1,2,-3],4567);assert.equal(p.random.type,row.displayType);assert.equal(p.random.startTick,row.startTick);assert.deepEqual(p.random.position,row.position);}
 const p=new NativePickupPopups();p.awardLife(50,[1,2,3],10);p.revealRandom(5,[4,5,6],11);p.awardLife(100,[7,8,9],12);assert.equal(p.life.startTick,12);assert.equal(p.random.startTick,11);
});
test('native checkpoint preserves popup globals, full reset only clears flags, component replay restores both records',()=>{
 const p=new NativePickupPopups();p.awardLife(50,[1,2,3],10);p.revealRandom(8,[4,5,6],11);p.update(12);const saved=p.capture();
 p.revealRandom(7,[7,8,9],13);const current=p.capture();p.restore(saved,{mode:'native-world'});assert.deepEqual(p.capture(),current);
 p.restore(saved);assert.deepEqual(p.capture(),saved);p.restore(saved,{mode:'native-world',reset:true});assert.deepEqual(p.capture(),{...saved,life:{...saved.life,active:false},random:{...saved.random,active:false}});
 p.restore(saved);p.update(135);assert.equal(p.life.active,true);p.update(136);assert.equal(p.life.active,false);p.update(261);assert.equal(p.random.active,true);p.update(262);assert.equal(p.random.active,false);
});
test('original419de0 truncates every quarter-frame weight tozero, keeping the global fourtick animation clock',()=>{
 for(const row of evidence.animation){const state=nativePickupPopupState('life',{active:true,startTick:0,position:[0,0,0]},row.tick),frames=nativeBonusModelFrame(row.tick,41);assert.equal(state.frame%41,row.sourceFrame);assert.equal((state.frame+1)%41,row.targetFrame);assert.equal(state.weight,row.weight);assert.deepEqual(frames,{sourceFrame:row.sourceFrame,targetFrame:row.targetFrame,weight:row.weight});assert.equal(row.passMask,3);}
 assert.deepEqual(nativeBonusModelFrame(163,41),{sourceFrame:40,targetFrame:0,weight:0});assert.deepEqual(nativeBonusModelFrame(164,41),{sourceFrame:0,targetFrame:1,weight:0});assert.throws(()=>nativeBonusModelFrame(0,0),RangeError);
});
test('all12 original4441e0 view-space upright quads and near-plane rejections match',()=>{
 for(const row of evidence.billboards){const position=[row.position[0],row.position[1],-row.position[2]];assert.deepEqual(pickupPopupBillboardVertices(position,row.width,row.height,row.view),row.vertices);}
});
function mockScene(){const s={scene:new THREE.Scene(),camera:new THREE.PerspectiveCamera(),manifest:{pickupTextures:{}},data:{bonuses:Array(3)},animations:[],resources:new Set(),modelDraws:new Map()};
 s.own=r=>(s.resources.add(r),r);s.texture=async()=>new THREE.Texture();for(const type of[0,1,4,6])s.manifest.pickupTextures[type]={width:type===0||type===4?32:64,height:type===0||type===4?32:64,frames:[{url:`/${type}.png`,delay:1}]};
 s.model=async path=>{const data=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/${path}.json`,import.meta.url))),geometry=s.own(new THREE.BufferGeometry());geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));geometry.setIndex(data.mesh.indices);
  const mesh=new THREE.Mesh(geometry,s.own(new THREE.MeshBasicMaterial())),animation=new ModelAnimation(data,mesh);animation.apply();s.animations.push(animation);const draw=createNativeModelDrawViews(mesh,data).attach();s.modelDraws.set(mesh,draw);return{data,mesh,animation,draw};};
 s.cloneModelDraw=(source,target)=>{const draw=cloneNativeModelDrawViews(source,target);s.modelDraws.set(target,draw);return draw;};s.removeModelDraw=mesh=>{s.modelDraws.get(mesh)?.dispose();s.modelDraws.delete(mesh);};return s;
}
test('popup renderer creates original model/sprite calls in both owner passes and preserves hurt stencil',async()=>{
 const s=mockScene(),p=new NativePickupPopups(),v=await createPickupPopupVisuals(s,p);p.awardLife(50,[10,20,-100],0);p.revealRandom(8,[10,20,-100],0);p.update(1);v.update(1);for(const d of s.modelDraws.values())d.update();v.prepareRender();
 const active=v.entries.filter(e=>e.mesh.visible);assert.equal(active.length,4);
 for(const e of active){assert.equal(e.mesh.scale.x,e.type===12?.25:.5);assert.deepEqual(e.mesh.position.toArray(),p.stateAt(1)[e.kind].position);
  assert.equal(e.mesh.material.vertexColors,true);assert.ok(e.mesh.geometry.getAttribute('color').array.some(v=>v<1));assert.notEqual(e.mesh.geometry,v.masters.get(e.type).mesh.geometry);assert.equal(e.mesh.geometry.getAttribute('position'),v.masters.get(e.type).mesh.geometry.getAttribute('position'));
  for(const draw of e.draw.views){const m=draw.material;assert.equal(m.depthFunc,e.pass===0?THREE.LessEqualDepth:THREE.LessDepth);assert.equal(m.depthWrite,e.kind==='life'&&e.pass===0);assert.equal(m.blendSrc,THREE.SrcAlphaFactor);assert.equal(m.stencilWrite,e.type===12);assert.equal(draw.mesh.userData.nativeWorldOrder.pass,e.pass);assert.equal(draw.mesh.userData.nativeWorldOrder.index,4);assert.equal(draw.mesh.userData.nativeWorldOrder.subdraw,e.kind==='life'?0:1);}
 }
 assert.equal(active.find(e=>e.kind==='life').mesh.material.opacity,1);
 p.revealRandom(0,[0,0,-100],1);v.update(2);for(const d of s.modelDraws.values())d.update();v.prepareRender();const sprites=v.entries.filter(e=>e.mesh.visible&&e.sprite);assert.equal(sprites.length,2);for(const e of sprites){assert.equal(e.mesh.material.opacity,1);assert.equal(e.mesh.material.depthWrite,true);assert.equal(e.mesh.material.blending,THREE.NoBlending);assert.equal(e.mesh.geometry.getAttribute('position').count,4);}
 p.update(300);v.update(300);assert.equal(v.entries.some(e=>e.mesh.visible),false);v.dispose();v.dispose();assert.equal(s.scene.children.length,0);assert.equal(s.resources.size,0);assert.equal(s.modelDraws.size,0);assert.equal(s.animations.length,0);
});
test('popup loading cancellation releases source models and draws',async()=>{
 const s=mockScene(),controller=new AbortController(),model=s.model;s.model=async(...args)=>{const result=await model(...args);controller.abort();return result;};
 await assert.rejects(createPickupPopupVisuals(s,new NativePickupPopups(),{signal:controller.signal}),{name:'AbortError'});assert.equal(s.resources.size,0);assert.equal(s.modelDraws.size,0);assert.equal(s.animations.length,0);
});
