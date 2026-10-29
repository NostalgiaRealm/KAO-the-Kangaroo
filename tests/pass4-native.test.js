import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {NativeVehicles} from '../src/game/vehicles.js';
import {nativeRaceText,nativeRideText} from '../src/hud.js';
import {setNativeParticleRenderOrder} from '../src/particle-render-order.js';
import {createNativeShadows} from '../src/shadows.js';
const main=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8');
const source=name=>fs.readFileSync(new URL(`../src/${name}`,import.meta.url),'utf8');

//PD077: 0045b770 writes menu.enable on every scene load; Back To Map loads none,
//so the level's 0 stays live and 449ee0 -> 44bf76 closes the map pause.
test('Restore Keys closes the map pause only while the last loaded scene has menu.enable 0',()=>{
  assert.match(main,/scene = candidate; sceneMenuEnabled = candidate\.props\['menu\.enable'\] === '1';/);
  assert.match(main,/priorMode==='playing'\|\|priorMode==='worldmap'&&!sceneMenuEnabled/);
  const open=main.slice(main.indexOf('async function openWorldMap()'),main.indexOf('async function startSelectedLevel()'));
  assert.doesNotMatch(open,/sceneMenuEnabled/,'map entry must keep the previous scene value');
});

//PD079: 00443080 compares unsigned; 0041aec0 computes 7200-value in 32 bits.
test('a negative vCountDown wraps and keeps counting like the original',()=>{
  const v=new NativeVehicles({tick:100,motions:new Map()},[],{});
  v.resolve({method:'vCountDown',args:[-1]})();assert.equal(v.countDownTicks,-125);
  assert.equal(nativeRaceText(v),'58:60');
  v.stepCountdown(104);assert.equal(v.countDownTicks,-129);assert.equal(nativeRaceText(v),'58:63');
  for(let t=108;t<108+400;t+=4)v.stepCountdown(t);assert.equal(v.countDownTicks,-529);
  v.countDownTicks=3;v.stepCountdown(512);assert.equal(v.countDownTicks,0);
  v.countDownTicks=4;v.stepCountdown(516);assert.equal(v.countDownTicks,0);
});

//PD079: only 00460600 (4609ba) clears 578de4; attaching keeps it.
test('attaching a ride keeps the ride timer; the player reset clears it',()=>{
  const p={tick:0,motions:new Map(),position:{x:0,y:0,z:0}};
  const v=new NativeVehicles(p,[],{});
  v.records.push({name:'board',sourceOffset:7,flags:0,position:[0,0,0],yawUnits:0,profile:{forw:1,back:1,strx:1,trnx:1},definition:{},animation:{update(){},snapshot(){return{};}},heroAnimation:{snapshot(){return{};}}});
  v.timer=640;assert.equal(v.attach('board'),true);assert.equal(v.timer,640);
  assert.equal(nativeRideText(v,'level.03'),'   5:12');
  v.resetTransientPlayerAttachment();assert.equal(v.timer,0);
});

//PD080: 448d60 leaves ZFUNC5 (GREATER) after pass 1; 4a0470 sets it for the sea.
test('particles, the sea and the hero shadow use a strict depth test',async()=>{
  const mesh=new THREE.Mesh(new THREE.BufferGeometry(),new THREE.MeshBasicMaterial());
  setNativeParticleRenderOrder(mesh,3,'billboard');assert.equal(mesh.material.depthFunc,THREE.LessDepth);
  assert.match(source('sea-visuals.js'),/depthWrite:false,depthFunc:THREE\.LessDepth,fog:false/);
  const shadows=await createNativeShadows(async()=>new THREE.Texture());
  assert.equal(shadows.hero().mesh.material.depthFunc,THREE.LessDepth);
  assert.equal(shadows.pickup(0).mesh.material.depthFunc,THREE.LessEqualDepth);
});
