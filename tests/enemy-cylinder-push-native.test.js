import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeEnemyCylinderPush} from '../src/game/enemy-cylinder-push.js';

// evidence/native/enemy-cylinder-push-emulated.json: the unchanged 0046a490 run
// in Unicorn at PC24 (tools/native/emulate_enemy_cylinder_push.py).
const report=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-cylinder-push-emulated.json',import.meta.url)));
const bits=v=>new Uint32Array(new Float32Array([v]).buffer)[0];

test('port push matches the original 0046a490 bit for bit',()=>{
  assert.equal(report.function,'0x46a490');assert.ok(report.cases.length>=4000);
  let moved=0;
  for(const c of report.cases){
    const actors=c.actors.map(a=>({position:{x:a.position[0],y:a.position[1],z:a.position[2]},flags:a.flags,collisionHeight:a.height,collisionRadius:a.radius}));
    const p=nativeEnemyCylinderPush({x:c.position[0],y:c.position[1],z:c.position[2]},actors);
    assert.deepEqual([p.x,p.y,p.z].map(bits),c.native.map(bits),c.name);
    if(p.x!==c.position[0]||p.z!==c.position[2])moved++;
  }
  assert.ok(moved>1000,`only ${moved} cases pushed`);
});

test('edge cases cover zero distance, the cap boundary and the span ends',()=>{
  const byName=Object.fromEntries(report.cases.map(c=>[c.name,c.native]));
  assert.deepEqual(byName['zero distance'],[20,5,-20]);
  assert.deepEqual(byName['on radius'],[16,0,0]);
  assert.deepEqual(byName['cap boundary'],[16,0,0]);
  assert.deepEqual(byName['above span'],report.cases.find(c=>c.name==='above span').position);
  assert.deepEqual(byName['dead actor'],report.cases.find(c=>c.name==='dead actor').position);
});
