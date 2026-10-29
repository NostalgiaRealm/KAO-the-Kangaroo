import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {ModelAnimation} from '../src/animation.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativePlayerBonePresentation,nativeBoneDescendants,applyPlayerBonePresentation} from '../src/game/player-bone-presentation.js';
const json=p=>JSON.parse(fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8'));
const data=json('public/assets/models/charact/denis.win/output.bin.json'),fixture=json('evidence/native/player-bone-presentation-emulated.json');
const config={Head:'glowa',Eye1:'czubek glowy oko prawe01',Eye2:'czubek glowy oko prawe',CloseEyes:'eye1',NoEyesAnims:'splash, falldie',EyesTimeMin:4,EyesTimeMax:15,HeadY:68.5};
test('blink fourth-tick state and shared RNG exactly match96 original updates including either NoEyes animation',()=>{
 const player={quarterStep:true,config,sourceAnimation:'run',animation:'stop',position:{y:0}},random=new NativeRandom(0x12345678),state=new NativePlayerBonePresentation(player,data,{random});
 assert.equal(random.state,0x12345678);
 for(const c of fixture.timer){player.sourceAnimation=c.sourceNoEyes?'splash':'run';player.animation=c.targetNoEyes?'falldie':'stop';const before=state.capture(),rng=random.state;player.quarterStep=false;state.advance();assert.deepEqual(state.capture(),before);assert.equal(random.state,rng);player.quarterStep=true;state.advance();assert.deepEqual([state.eyeFrame,state.eyeInterval,random.state],[c.eyeFrame,c.eyeInterval,c.rng]);}
});
test('4695f0 snapshot retains dormant values, handles exact head-height boundary and skips hidden body',()=>{
 for(const c of fixture.snapshots){const player={quarterStep:true,config,sourceAnimation:'stop',animation:'stop',position:{y:c.y},waterHeight:c.waterHeight,underwater:c.underwater},state=new NativePlayerBonePresentation(player,data,{random:new NativeRandom(1)});state.eyeFrame=c.eyeFrame;state.eyeInterval=c.eyeInterval;state.presentation={eyeActive:true,eyeFrame:2.5,headActive:true,headOffset:7.25};assert.deepEqual(state.snapshot({heroAlpha:c.hidden?0:255}),c.native);}
});
test('reset clears blink clocks without drawing RNG; replay restores counters and cached presentation',()=>{
 const player={quarterStep:true,config,sourceAnimation:'stop',animation:'stop',position:{y:0},waterHeight:100,underwater:true},random=new NativeRandom(7),state=new NativePlayerBonePresentation(player,data,{random});state.advance(0);state.snapshot();const saved=state.capture(),rng=random.state;state.reset();assert.equal(state.eyeFrame,0);assert.equal(state.eyeInterval,0);assert.equal(random.state,rng);assert.deepEqual(state.presentation,saved.presentation);state.restore(saved);assert.deepEqual(state.capture(),saved);
 state.reset();state.advance(4);assert.notEqual(random.state,rng);assert.equal(state.eyeFrame,0);
});
test('retained parent indices select actual Head descendants while excluding torso and hands',()=>{
 const head=nativeBoneDescendants(data,4);assert.deepEqual([...head],[4,5,6,7,8,9,10,11,12,13,14,15,16,17]);assert.deepEqual([...nativeBoneDescendants(data,6)],[6]);assert.deepEqual([...nativeBoneDescendants(data,7)],[7]);
});
test('full shipped hero vertex poses with blink and underwater offsets match original411d70 within float rounding',()=>{
 for(const c of fixture.poses){const geometry=new THREE.BufferGeometry();geometry.setAttribute('position',new THREE.Float32BufferAttribute(data.mesh.positions,3));const mesh=new THREE.Mesh(geometry),hero={data,animation:new ModelAnimation(data,mesh)},player={config,drawPhase:c.quarter,tick:999,visualState:{source:data.motions[c.source].name,sourceFrame:c.sourceFrame,target:data.motions[c.target].name,targetFrame:c.targetFrame,blend:c.blend}};
  hero.animation.blend(player.visualState.source,c.sourceFrame,player.visualState.target,c.targetFrame,c.blend);const ordinary=hero.animation.vertices.slice();
  applyPlayerBonePresentation(hero,player,{eyeActive:c.eyeFrame!==null,eyeFrame:c.eyeFrame,headActive:!!c.headOffset,headOffset:c.headOffset});const error=Math.max(...hero.animation.vertices.map((v,i)=>Math.abs(v-c.vertices[i])));assert.ok(error<=1.6e-5,`source ${c.source} blink ${c.eyeFrame} error ${error}`);
  assert.deepEqual(hero.animation.vertices.slice(0,46*3),ordinary.slice(0,46*3),'first body object remains unchanged');const index=data.mesh.sourceIndices.indexOf(80);if(index>=0)assert.equal(geometry.attributes.position.getX(index),hero.animation.vertices[240]);geometry.dispose();mesh.material.dispose();
 }
});
