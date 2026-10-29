import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {nativeSoundListener} from '../src/game/sound-listener.js';
const fixtures=JSON.parse(readFileSync(new URL('../evidence/native/sound-spatial-emulated.json',import.meta.url)));
const prepared=p=>p.map((v,i)=>Math.fround(i===2?-v:v));
test('listener selection and hero+100 height match18 original44bd30/44bdd0 calls',()=>{
 for(const c of fixtures.listeners){
  const player={position:prepared(c.playerPosition),yawUnits:c.playerYaw};
  const result=nativeSoundListener(player,{playerEnabled:c.playerEnabled,cameraPosition:prepared(c.cameraPosition),cameraYawUnits:c.cameraYaw});
  assert.deepEqual(result,{position:prepared(c.native.position),yawUnits:c.native.yawUnits});
 }
});
test('shipped disabled aliases and missing inspection hero use camera; gameplay defaults enabled',()=>{
 const player={position:{x:1,y:2,z:3},yawUnits:123},options={cameraPosition:[4,5,6],cameraYawUnits:456};
 for(const playerEnabled of [0,false,'0','false','F',' false '])assert.deepEqual(nativeSoundListener(player,{...options,playerEnabled}),{position:[4,5,6],yawUnits:456});
 assert.deepEqual(nativeSoundListener(player,options),{position:[1,102,3],yawUnits:123});
 assert.deepEqual(nativeSoundListener(null,options),{position:[4,5,6],yawUnits:456});
});
