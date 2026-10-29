import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeEnemyCylinderPush} from '../src/game/enemy-cylinder-push.js';
import {NativeEnemies} from '../src/game/enemies.js';

const f=Math.fround,actor=(x,y,z,o={})=>({flags:1,position:{x,y,z},collisionRadius:16,collisionHeight:80,...o});
const push=(p,actors)=>nativeEnemyCylinderPush({...p},actors);

//46a583-46a5a8: push = (dist+10<=radius)?10:radius-dist, along (dx,dz)/dist.
test('pushes outward by at most 10 units, or to the radius',()=>{
  assert.deepEqual(push({x:5,y:0,z:0},[actor(0,0,0,{collisionRadius:40})]),{x:15,y:0,z:0});
  assert.deepEqual(push({x:0,y:10,z:-12},[actor(0,0,0)]),{x:0,y:10,z:-16});
  const p=push({x:3,y:0,z:4},[actor(0,0,0)]);assert.equal(p.x,f(3+f(f(3*f(1/5))*10)));assert.equal(p.z,f(4+f(f(4*f(1/5))*10)));
});
//46a567: zero horizontal distance uses direction (1,0,0).
test('zero distance pushes along +X',()=>{assert.deepEqual(push({x:2,y:5,z:7},[actor(2,0,7)]),{x:12,y:5,z:7});});
//46a4c6-46a4f0 inclusive Y span; 46a519-46a526 inclusive radius; +0x140 bit0.
test('vertical span, radius and live bit gate each actor',()=>{
  assert.deepEqual(push({x:1,y:-0.5,z:0},[actor(0,0,0)]),{x:1,y:-0.5,z:0});
  assert.deepEqual(push({x:1,y:80.5,z:0},[actor(0,0,0)]),{x:1,y:80.5,z:0});
  assert.equal(push({x:1,y:80,z:0},[actor(0,0,0)]).x,11);
  assert.equal(push({x:16,y:0,z:0},[actor(0,0,0)]).x,16);
  assert.equal(push({x:16.5,y:0,z:0},[actor(0,0,0)]).x,16.5);
  assert.equal(push({x:1,y:0,z:0},[actor(0,0,0,{flags:2})]).x,1);
});
//X/Z remain in registers: a later actor sees the earlier push.
test('later actors use the already pushed position',()=>{
  assert.deepEqual(push({x:0,y:0,z:0},[actor(0,0,0),actor(16,0,0,{collisionRadius:8})]),{x:8,y:0,z:0});
});
test('loader reads Enemy radius/height with defaults 16/80 and death interpolation 8',()=>{
  const model={motions:[{name:'walk',frameCount:2,frameBoundsRaw:[[0,0,0,1,1,1]]},{name:'death',frameCount:2,frameBoundsRaw:[[0,0,0,1,1,1]]}]};
  const placement={id:'x',enabledWin:1,flags:0,difficultyMask:2,position:[0,0,0],path:[[0,0,0]],range:100,angle:0};
  const text=d=>`Anim walk = walk\nAnim death = death\nAnim death interpolation = 10\n${d}`;
  const e=new NativeEnemies([placement,{...placement,id:'y'}],{models:{x:model,y:model},definitions:{x:text(''),y:text('Enemy height = 128\nEnemy radius = 90\n')}});
  assert.deepEqual(e.actors.map(a=>[a.collisionRadius,a.collisionHeight,a.interpolation[7]]),[[16,80,8],[90,128,8]]);
});
