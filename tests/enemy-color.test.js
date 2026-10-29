import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{nativeEnemyColor}from'../src/game/enemy-color.js';import{EnemyRandom}from'../src/game/enemies.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-color-emulated.json',import.meta.url)));
test('144 original clock/color draws preserve6 source tints and actor-order RNG state',()=>{
 const colors=new Set();for(const c of evidence.cases){const random=new EnemyRandom(),uploads=[],actors=[];
  c.enabled.forEach((enabled,index)=>{const clock=random.range(1000),color=nativeEnemyColor(enabled,random);colors.add(color);actors.push({clock,color});uploads.push({index,color:(color|0xff000000)>>>0,rngState:random.state});});
  assert.deepEqual({uploads,actors,rngState:random.state},c.native);
 }assert.equal(colors.size,7,'six reachable tints plus uncolored sentinel');
});
test('RandomColor disabled consumes no extra RNG call',()=>{
 assert.equal(nativeEnemyColor(0,{range(){throw Error('unexpected color draw');}}),0xffffffff);
});
