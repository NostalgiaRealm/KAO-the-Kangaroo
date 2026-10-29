import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import * as THREE from 'three';
import {WebGLRenderLists} from 'three/src/renderers/webgl/WebGLRenderLists.js';
import {NATIVE_WORLD_FAMILIES,nativeWorldOrder,setNativeWorldRenderOrder,compareNativeWorldRenderItems,nativeWorldPassState,nativeMapBlockState,applyNativeWorldDrawState,nativeWorldModelPasses} from '../src/world-render-order.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/world-draw-order-emulated.json',import.meta.url)));

test('original448d60 draws both world owner passes before sea/particles/shadows',()=>{
 const draws=fixture.top.filter(e=>e[0]==='draw').map(e=>e.slice(1));
 const families=['world','pickups','authored-billboards','characters','hero','empty-Windows-hook','cutscene-objects'];
 assert.deepEqual(draws.slice(0,14),[0,1].flatMap(pass=>families.map(name=>[name,pass])));
 assert.deepEqual(draws.slice(14),[['sea',null],['particles',null],['hero-shadow',null],['character-shadows',null],['empty-flares',null]]);
 let state={};for(const event of fixture.top){if(event[0]==='state')state[event[1]]=event[2];if(event[0]==='draw'&&event[1]==='world'){
  const p=nativeWorldPassState(event[2]);assert.equal(p.depthWrite,!!state[1]);assert.equal(p.depthFunc,state[2]===7?THREE.LessEqualDepth:THREE.LessDepth);
 }}
 assert.deepEqual(fixture.worldArrays.filter(e=>e[0]!=='state'),[0,1].flatMap(pass=>[['family','static',pass],['family','moving',pass],['family','pushable',pass],['proxy',0,pass],['proxy',2,pass]]));
});

test('all40 original character alpha/reflection dispatches match owner descriptors',()=>{
 assert.equal(fixture.characters.length,40);
 for(const row of fixture.characters){const d=nativeWorldModelPasses('character',row.ownerAlpha,{hasAlpha:row.hasAlpha}).find(d=>d.pass===row.pass);
  const native=row.events.filter(e=>e[0]==='primary'||e[0]==='cached');assert.equal(!!d,native.length>0,JSON.stringify(row));
  if(!d)continue;
  assert.equal(native.length,row.reflection?2:1);assert.equal(native[0].at(-1),d.passMask);
  if(row.reflection){assert.equal(native[1][1],1);assert.equal(native[1][2],d.actorAlpha);assert.equal(native[1][3],d.passMask);}
 }
});

test('all144 original map strip states retain strip alpha independently of owner alpha',()=>{
 for(const row of fixture.mapStates){const part={displayPass:1,texture:0,rawDisplayInfo:8|row.flags},state=nativeMapBlockState(part,row.ownerAlpha,{pass:1});
  assert.equal(state.blendMode,row.events.find(e=>e[0]==='state'&&e[1]===5)[2]);
  assert.equal(state.nativeCullMode,row.events.find(e=>e[0]==='state'&&e[1]===4)[2]);
  assert.equal(state.stripAlphaMultiplier,1);
  assert.deepEqual(row.events.find(e=>e[0]==='vertices')[1],[0x123456,0x789abc,0xdef012].map(rgb=>((row.stripAlpha<<24)|rgb)>>>0));
 }
});

test('all10 original46d8f0 selections keep separate lists at255 and draw both only in pass1 below255',()=>{
 for(const row of fixture.mapPasses){const counts=[2,3],selected=[];for(const displayPass of[0,1])if(nativeMapBlockState({displayPass,texture:0,rawDisplayInfo:0},row.ownerAlpha,{pass:row.pass}).visible)selected.push(displayPass);
  const native=row.events.filter(e=>e[0]==='blocks');assert.equal(selected.reduce((n,p)=>n+counts[p],0),native[0]?.[2]??0);
  if(native.length)assert.equal(selected[0]===1?100:0,native[0][1]);
 }
});

test('original4aa480 proxy descriptors preserve cached255, reflection alpha and deformed innerpass0',()=>{
 assert.equal(fixture.proxyPasses.length,72);
 for(const row of fixture.proxyPasses){const opts={hasAlpha:row.hasAlpha,deformed:row.variant==='deformed',activated:row.variant==='activated'};
  const descriptors=nativeWorldModelPasses('proxy',row.ownerAlpha,opts).filter(d=>d.pass===row.pass);
  const map=row.events.find(e=>e[0]==='map');
  // The captured call is followed by original46d8f0's independently tested
  // early return when alpha<255 and the caller hardcodes inner pass0.
  const submitted=!!map&&(map[2]===255||map[3]===1);assert.equal(descriptors.length>0,submitted,JSON.stringify(row));
  if(submitted){const d=descriptors[0];assert.equal(d.actorAlpha,map[2]);assert.equal(d.passMask,1<<map[3]);assert.equal(d.blendMode,row.pass?2:0);}
  if(row.variant==='ordinary'&&row.reflection){const reflection=row.events.find(e=>e[0]==='reflection'),d=nativeWorldModelPasses('proxy',row.ownerAlpha,{...opts,reflected:true}).find(d=>d.pass===row.pass);
   assert.equal(!!reflection,!!d);if(reflection){assert.equal(d.actorAlpha,reflection[2]);assert.equal(d.passMask,reflection[3]);assert.equal(d.reflected,true);}
  }
 }
});

test('model owners retain source masks, faded character pass and hero/angel depth-write policy',()=>{
 assert.deepEqual(nativeWorldModelPasses('character',0),[]);
 assert.deepEqual(nativeWorldModelPasses('character',255).map(d=>[d.pass,d.passMask,d.blendMode,d.depthWrite]),[[0,1,0,true],[1,2,2,false]]);
 assert.deepEqual(nativeWorldModelPasses('character',128).map(d=>[d.pass,d.passMask,d.actorAlpha,d.blendMode]),[[1,3,128,2]]);
 for(const kind of['pickup','glove'])assert.deepEqual(nativeWorldModelPasses(kind).map(d=>[d.pass,d.passMask,d.blendMode,d.depthWrite]),[[0,3,0,true]]);
 for(const kind of['hero','idle-prop','angel','accessory'])assert.deepEqual(nativeWorldModelPasses(kind,128).map(d=>[d.pass,d.passMask,d.blendMode,d.depthWrite]),[[0,3,2,true]]);
 assert.deepEqual(nativeWorldModelPasses('cutscene').map(d=>[d.pass,d.passMask,d.blendMode]),[[0,1,0],[1,2,0]]);
 const overlay=nativeWorldModelPasses('hero',64,{hurtOverlay:true})[0];assert.equal(overlay.actorAlpha,191);assert.equal(overlay.color,0xff0000);assert.equal(overlay.pass,1);
});

test('map special headers and material application retain opaque RGB and native blend equations',()=>{
 assert.equal(nativeMapBlockState({texture:0x8000,rawDisplayInfo:6,displayPass:1},128).blendMode,0);
 assert.equal(nativeMapBlockState({texture:0,rawDisplayInfo:0,displayPass:0},255,{model:true}).nativeCullMode,2);
 assert.equal(nativeMapBlockState({texture:0,rawDisplayInfo:0,displayPass:0},255,{exploded:true}).nativeCullMode,1);
 for(let blend=0;blend<4;blend++){
  const state=nativeMapBlockState({texture:0,rawDisplayInfo:blend<<1,displayPass:1});
  const m=new THREE.MeshBasicMaterial({opacity:0,alphaTest:.5});applyNativeWorldDrawState(m,state);
  assert.equal(m.transparent,true);assert.equal(m.opacity,0);assert.equal(m.alphaTest,.5);assert.equal(m.depthWrite,false);assert.equal(m.depthFunc,THREE.LessDepth);
  assert.equal(m.blending,blend===0?THREE.NoBlending:THREE.CustomBlending);assert.equal(m.fog,blend===0||blend===2);m.dispose();
 }
});

test('actual Three world render list orders native tuples across opaque/alpha materials and camera depth',()=>{
 const list=new WebGLRenderLists().get(new THREE.Scene(),0);list.init();const expected=[];
 for(const pass of[0,1])for(const family of NATIVE_WORLD_FAMILIES)for(const index of[0,1])for(const subdraw of[0,1])for(const command of[0,1])expected.push({pass,family,index,subdraw,command});
 const objects=[];
 for(const [n,order]of [...expected].reverse().entries()){
  const m=new THREE.MeshBasicMaterial({transparent:!!(n&1),blending:n&1?THREE.NormalBlending:THREE.NoBlending,depthWrite:order.pass===0}),mesh=new THREE.Mesh(new THREE.BufferGeometry(),m);
  const before={blending:m.blending,depthWrite:m.depthWrite};setNativeWorldRenderOrder(mesh,order);assert.deepEqual({blending:m.blending,depthWrite:m.depthWrite},before);
  list.push(mesh,mesh.geometry,m,1000-n,n%5,null,{reversedDepth:false});objects.push(mesh);
 }
 list.finish();list.sort(null,compareNativeWorldRenderItems);assert.equal(list.opaque.length,0);
 assert.deepEqual(list.transparent.map(r=>r.object.userData.nativeWorldOrder),expected);
 for(const mesh of objects){mesh.geometry.dispose();mesh.material.dispose();}
 assert.throws(()=>nativeWorldOrder({family:'unknown'}),/Unknown/);assert.throws(()=>nativeMapBlockState({displayPass:0},-1),/alpha/);
});
