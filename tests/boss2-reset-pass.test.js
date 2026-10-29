import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativeBosses} from '../src/game/bosses.js';
import {nativeEnemyGeometry} from '../src/game/enemy-geometry.js';

const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'latin1'),json=p=>JSON.parse(read(p));
const scene=json('public/assets/scenes/boss.02.json');
//Wine boss.02 traces, Kao standing at the spawn (native Z): run i samples every
//reachable tick from 3 with the boss cooldown and path timer; run d from tick 137.
const opening=json('evidence/reference/pass4-native32-20261028-i/boss02-opening.json');
const pushTrace=json('evidence/reference/pass4-native32-20261028-d/boss02-push-trace.json');
function boss02(){
  const models=new Map(),definitions=new Map();
  for(const e of scene.enemies){if(e.enabledWin===false||e.id==='none'||((e.flags||0)&255)!==0||/\$dc$/i.test(e.enemyname||''))continue;
    models.set(e.id,json(`public/assets/models/charact/${e.id}/output.bin.json`));definitions.set(e.id,read(`public/assets/text/charact/${e.id}/enemy.def`));}
  const enemies=new NativeEnemies(scene.enemies,{models,definitions,coordinateZ:-1,difficulty:2});
  const world=new TriangleWorld(scene.collisions,256),[x,y,z]=scene.spawn.position;
  const player={position:{x,y,z},health:100,enemyContactUntil:0,tick:0,yawUnits:scene.spawn.rotationRaw[1]};
  enemies.floorAt=(p,a)=>world.floorAt(p,{above:a.enemyType===1?0:16})?.y;Object.assign(enemies,nativeEnemyGeometry(world,player));
  new NativeBosses(enemies,player,{difficulty:2,floorAt:p=>world.floorAt(p,{above:0,objectMask:0})?.y,fallFloorAt:p=>world.floorAt(p,{above:0,objectMask:1})?.y});
  return {enemies,player};
}
function replay(trace,last){
  const {enemies,player}=boss02();enemies.initialize(player);
  const kaoY=new Map(trace.map(r=>[r.worldTick,r.position[1]])),track=new Map();
  for(let t=0;t<=last;t++){player.tick=t+1;if(kaoY.has(t))player.position.y=kaoY.get(t);enemies.update(player,{tick:t,culling:true,farClip:5000});
    const a=enemies.actors[0];track.set(t,{x:a.position.x,z:-a.position.z,state:a.state,yaw:a.yawIndex});}
  //Process reads are not atomic: a sample may pair its tick with an update up to two ticks away.
  let exact=0,skewed=0;
  for(const r of trace){if(r.worldTick>last)continue;const n=r.actors[0];
    const hit=k=>{const p=track.get(k);return p&&Math.hypot(p.x-n.position[0],p.z-n.position[2])<1e-3&&p.state===n.state;};
    if(hit(r.worldTick))exact++;else{assert.ok([-2,-1,1,2].some(d=>hit(r.worldTick+d)),`tick ${r.worldTick} matches no update within two ticks`);skewed++;}}
  return {exact,skewed};
}

//408570 grounds the boss before the 40e5f0 pass; the pass admits the chase against
//the spawn and takes one chase step, so no patrol runs and the path timer stays 2.
test('the reset pass grounds boss2 first, so it chases from the pass without patrolling',()=>{
  const {enemies,player}=boss02();enemies.initialize(player);const boss=enemies.actors[0];
  assert.deepEqual([boss.state,boss.cooldown,boss.pathBlockedTicks],[2,0,2]);
  assert.ok(boss.position.y>228&&boss.position.y<228.5,'on the floor, not at the authored 305');
  const n=opening[0].actors[0];assert.deepEqual([opening[0].worldTick,n.state,n.cooldown,n.pathBlocked],[3,2,0,2]);
});

test('boss2 matches the native per-tick opening exactly (run i, ticks 3-290)',()=>{
  const {exact,skewed}=replay(opening,290);assert.ok(exact>=70,`exact ${exact}`);assert.ok(skewed<=2,`skewed ${skewed}`);
});

test('boss2 matches the native approach exactly (run d, ticks 137-750)',()=>{
  const {exact,skewed}=replay(pushTrace,750);assert.ok(exact>=150,`exact ${exact}`);assert.ok(skewed<=7,`skewed ${skewed}`);
});
