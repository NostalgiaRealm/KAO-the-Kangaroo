import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {applyNativeEnemyFloor} from '../src/game/enemy-floor.js';
import {NativeEnemies} from '../src/game/enemies.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-floor-emulated.json',import.meta.url)));
test('128 original ordinary/flying floor cases match success,miss,quarter gates andPC24 bob arithmetic',()=>{
 for(const c of evidence.cases){const a={position:{x:12,y:c.y,z:-34},enemyType:c.type,useGravity:!!c.gravity,clock:c.clock,bobScale:c.bobScale},queries=[];
  applyNativeEnemyFloor(a,(position,actor)=>{queries.push({position:[position.x,Math.fround(position.y+(actor.enemyType===1?0:16)),position.z],objectMask:1,above:0});return c.found?c.floor:undefined;},c.subtick);
  assert.deepEqual(Object.values(a.position),c.native.position,JSON.stringify(c));assert.deepEqual(queries,c.native.queries);
 }
});
test('missing geometry callback remains distinguishable from a valid no-floor result',()=>{
 const a={position:{x:0,y:10,z:0},enemyType:1,clock:0,bobScale:1};
 assert.deepEqual(applyNativeEnemyFloor(a,undefined),{queried:false,missing:true});assert.equal(a.position.y,10);
 assert.deepEqual(applyNativeEnemyFloor(a,()=>undefined),{queried:true,found:false});assert.equal(a.position.y,74);
 applyNativeEnemyFloor(a,()=>undefined);assert.equal(a.position.y,138,'native no-hit adds bob to the current Y again');
});
test('an implemented world query missing geometry is normal runtime behavior, not an unsupported feature',()=>{
 const placement={id:'fly',enemyname:'fly',enabledWin:true,flags:0,difficultyMask:2,path:[[0,10,0]],position:[0,10,0],angle:0,range:0};
 const model={motions:[{name:'idle',frameCount:60}]},definitions={fly:{enemytype:1,'anim walk':0,'anim walk speed':0,'anim attack':0}};
 const enemies=new NativeEnemies([placement],{models:{fly:model},definitions,floorAt:()=>undefined});enemies.actors[0].cooldown=100;
 enemies.update({position:{x:999999,y:999999,z:999999},health:100},{tick:0,playerEnabled:false});
 assert.equal(enemies.pending.size,0);assert.ok(enemies.actors[0].position.y>10);
});
