import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeWallTurn} from '../src/game/player-contacts.js';
import {damagePlayer} from '../src/game/pickups.js';
import {NativePushables} from '../src/game/pushables.js';
import {playerIntersectsActor} from '../src/game/combat.js';
import {nativeAdd,nativeMultiply} from '../src/game/native-float.js';
const f=Math.fround;
//D1: 46a27c-46a293 PC24 products give exact cardinal units.
test('wall-turn normals quantise like the PC24 FPATAN sequence',()=>{
  assert.equal(nativeWallTurn(0,{x:1,y:0,z:0}),0);
  assert.equal(nativeWallTurn(6384,{x:1,y:0,z:0}),6384-1024); //relative 10000 lies in (8192,16384): desired 0, clamped by -1024
});
//D3: 466dfe-466e91 round per operation.
test('push progress and offsets round each operation',()=>{
  const d=f(Math.SQRT1_2),records=new Map();
  const r={id:1,offset:[0,0,0],bounds:null};const p=Object.create(NativePushables.prototype);Object.assign(p,{records:new Map([[1,r]]),isCollidable:()=>true,isBlocked:()=>false,onUpdate(){},apply(){}});
  p.active={id:1,direction:[d,0,d],origin:[f(10.3),0,f(-7.7)],progress:0,baseOffset:[f(3.1),0,f(-2.2)]};
  const pos=[f(55.123),0,f(31.987)];p.advance(pos);
  const progress=nativeAdd(nativeMultiply(d,f(pos[2]-f(-7.7))),nativeMultiply(d,f(pos[0]-f(10.3))));
  assert.equal(p.active.progress,progress);assert.deepEqual(r.offset,[nativeAdd(nativeMultiply(d,progress),f(3.1)),nativeAdd(nativeMultiply(0,progress),0),nativeAdd(nativeMultiply(d,progress),f(-2.2))]);
});
//D6: 4637e6 latches 566998 on a lethal hit.
test('a lethal hit latches enemy contact',()=>{
  const p={health:30,yawUnits:0,config:{},enemyContactUntil:0};damagePlayer(p,50,{tick:1000});
  assert.equal(p.health,0);assert.equal(p.enemyContactUntil,1000+999999);
  const q={health:80,yawUnits:0,config:{},enemyContactUntil:0};damagePlayer(q,50,{tick:1000});assert.equal(q.enemyContactUntil,0);
});
test('combat rotation and normalisation use the native table and reciprocal',()=>{
  const s=fs.readFileSync(new URL('../src/game/combat.js',import.meta.url),'utf8');
  assert.match(s,/const rotate = \(p,units\) => \{const c=nativeCos\(units\),s=nativeSin\(units\);/);
  assert.match(s,/if\(length>0\)\{const r=div\(1,length\);dx=f\(dx\*r\);/);
  const actor={position:{x:0,y:0,z:0},yawDegrees:0,bounds:[-20,0,-20,20,120,20]};
  assert.equal(playerIntersectsActor({position:{x:0,y:0,z:-30}},actor,12,1),true);
});
//D2/D5/D7 wiring.
test('push acquisition, damaging owner pass-through and recent objects follow 46a7b0 order',()=>{
  const c=fs.readFileSync(new URL('../src/game/collision.js',import.meta.url),'utf8'),m=fs.readFileSync(new URL('../src/main.js',import.meta.url),'utf8'),e=fs.readFileSync(new URL('../src/game/player-effects.js',import.meta.url),'utf8');
  assert.match(c,/excludeOwner\(true\);\n    const floor = context\.noGravity/);assert.match(c,/if\(bodyCollisionRan\)excludeOwner\(true\);\n    const collision/);
  assert.match(m,/position:result\.bodyStart\?\?to/);assert.match(m,/recentObjectsTested=true;scene\.playerEffects\.applyRecentObjects\(recentDamageObjects\(\),\{tick,position\}\);/);
  assert.match(e,/y:Math\.fround\(position\.y\+50\)/);
});
