import test from 'node:test';import assert from 'node:assert/strict';
import {nativeEnemyBlocked,nativeEnemyGeometry} from '../src/game/enemy-geometry.js';
import {NativeEnemies} from '../src/game/enemies.js';
const player={position:{x:0,y:0,z:0},health:100,enemyContactUntil:0,tick:20};
test('patrol and chase reject missing, deep or steep floors only for gravity actors',()=>{
 let floor={y:0,normalY:.5};const world={floorAt:(p,o)=>{assert.deepEqual(o,{above:0,objectMask:1});return floor;},sphereBlocked:()=>false};
 assert.equal(nativeEnemyBlocked(world,{x:1000,y:100,z:0},{useGravity:true},player,8),0);
 floor={y:-.01,normalY:.5};assert.equal(nativeEnemyBlocked(world,{x:1000,y:100,z:0},{useGravity:true},player,8),2);
 floor={y:100,normalY:.499};assert.equal(nativeEnemyBlocked(world,{x:1000,y:100,z:0},{useGravity:true},player,28),2);
 floor=null;assert.equal(nativeEnemyBlocked(world,{x:1000,y:100,z:0},{useGravity:true},player,8),2);
 assert.equal(nativeEnemyBlocked(world,{x:1000,y:100,z:0},{useGravity:false},player,8),0);
});
test('hurt-player exclusion uses inclusive sum of64 and enemy query radius',()=>{
 const world={sphereBlocked:()=>false},p={...player,enemyContactUntil:21};
 assert.equal(nativeEnemyBlocked(world,{x:92,y:64,z:0},{},p,28),1);
 assert.equal(nativeEnemyBlocked(world,{x:92.01,y:64,z:0},{},p,28),0);
 assert.equal(nativeEnemyBlocked(world,{x:72,y:64,z:0},{},p,8),1);
 assert.equal(nativeEnemyBlocked(world,{x:0,y:64,z:0},{},player,28),0);
});
test('lowest visibility ray starts at source floor; higher three remain at supplied height',()=>{
 const calls=[],a={position:{x:200,y:40,z:100},yawIndex:0},system={coordinateZ:1,traceRay:(from,to)=>{calls.push([from.y,to.y]);return true;},visibilityFloor:p=>{assert.equal(p.y,20);return -5;}};
 assert.equal(NativeEnemies.prototype.visibilityMask.call(system,a,player,20,1.1),0);assert.deepEqual(calls.map(x=>x[0]),[-5,-5,-5]);calls.length=0;
 NativeEnemies.prototype.visibilityMask.call(system,a,player,40,1.1);assert.deepEqual(calls.map(x=>x[0]),[40,40,40]);
});
