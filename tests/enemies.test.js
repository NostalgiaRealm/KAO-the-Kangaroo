import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {execFileSync} from 'node:child_process';
import {NativeEnemies,parseEnemyDefinition,EnemyRandom,sampleEnemyPath} from '../src/game/enemies.js';
const model={motions:[{name:'walk',frameCount:10,frameBoundsRaw:Array.from({length:10},()=>[-20,0,-20,20,100,20])}]};
const text='Anim walk=walk\nAnim walk speed=2\nDestroyable=1\nEnemyType=0';
const placement={id:'test',enemyname:'TEST',enabledWin:true,flags:7680,difficultyMask:15,position:[800,0,800],range:100,angle:0,path:[[0,0,0],[0,0,100],[0,0,200]]};
const setup=options=>new NativeEnemies([placement],{models:{test:model},definitions:{test:text},...options});
const player={position:{x:9999,y:0,z:9999},yawUnits:0,health:100,tick:0,config:{}};
test('enemy definitions preserve native values, initial position is path0, and difficulty gates flags',()=>{
 assert.equal(parseEnemyDefinition(' Time beetwen attacks = 175 ')['time beetwen attacks'],175);
 const s=setup(),a=s.actors[0];assert.deepEqual(a.position,{x:0,y:0,z:0});assert.equal(a.health,100);assert.equal(a.flags,3);
 const excluded=new NativeEnemies([{...placement,difficultyMask:4}],{models:{test:model},definitions:{test:text},difficulty:2});assert.equal(excluded.actors[0].flags,0);
});
test('native cyclic Hermite path uses half next-minus-previous tangent',()=>{
 const path=[[0,0,0],[10,20,30],[30,0,60]];assert.deepEqual(sampleEnemyPath(path,0,0),path[0]);assert.deepEqual(sampleEnemyPath(path,0,1),path[1]);
 assert.deepEqual(sampleEnemyPath(path,0,.5),[1.875,11.25,9.375]);
});
test('melee death shrinks20 physics ticks then normal difficulty cooldown2812 decrements twice',()=>{
 const s=setup(),a=s.actors[0];a.state=5;
 for(let i=0;i<20;i++)s.update(player);
 assert.equal(a.state,255);assert.equal(a.scale,0);assert.equal(a.flags,2);assert.equal(a.cooldown,2810);
 for(let i=0;i<1405;i++)s.update(player);assert.equal(a.cooldown,0);assert.equal(a.state,255);
 assert.ok(s.update(player).some(e=>e.type==='enemy-respawn'));assert.equal(a.state,1);assert.equal(a.flags,3);assert.equal(a.scale,1);
});
test('glove death remains absent after respawn timeout through native timer feedback',()=>{
 const s=setup(),a=s.actors[0];a.state=6;a.noRespawn=true;for(let i=0;i<4000;i++)s.update(player);
 assert.equal(a.state,255);assert.equal(a.flags,2);assert.equal(a.cooldown,0);
});
test('freeze retains destroyed-enemy lifecycle while live destroyable enemies stop',()=>{
 const s=setup(),a=s.actors[0];s.update(player,{freezeTicks:20});assert.equal(a.frame,0);assert.equal(a.position.z,0);
 a.state=5;s.update(player,{freezeTicks:20});assert.ok(a.scale<1);
});
test('enemy snapshot restores animation, path progress, flags and private RNG',()=>{
 const s=setup();for(let i=0;i<30;i++)s.update(player);const saved=s.snapshot();for(let i=0;i<30;i++)s.update(player);s.restore(saved);assert.deepEqual(s.snapshot(),saved);
 const rng=new EnemyRandom(1);assert.equal(rng.range(100),73);assert.equal(rng.state,0xbb40e69e);
});
test('first level can instantiate all16 enabled supplied actors from original definitions',()=>{
 const scene=JSON.parse(fs.readFileSync(new URL('../public/assets/scenes/level.01.json',import.meta.url)));
 const models={},definitions={};for(const p of scene.enemies){if(p.id==='none')continue;
 models[p.id]=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/charact/${p.id}/output.bin.json`,import.meta.url)));
 definitions[p.id]=fs.readFileSync(new URL(`../decoded/charact/${p.id}/enemy.def`,import.meta.url),'utf8');}
 const enemies=new NativeEnemies(scene.enemies,{models,definitions,coordinateZ:-1});
 assert.equal(enemies.actors.length,16);assert.equal(enemies.pending.size,0);
});
test('zone enable uses path sample and preserves other runtime bits',()=>{
 const s=setup(),a=s.actors[0];a.position.x=10000;
 s.enableInZone({min:[-1,-1,-1],max:[1,1,1]},false);assert.equal(a.flags,35);
 s.update(player);assert.equal(a.position.x,10000);assert.equal(a.frame,0);
 s.enableInZone({min:[-1,-1,-1],max:[1,1,1]},true);assert.equal(a.flags,3);
});
test('ordinary chase requires all3 visibility rays and original centre/range/height gates',()=>{
 const s=setup({traceRay:()=>true}),a=s.actors[0];a.center={x:0,y:0,z:0};a.range=100;a.attackRange=100;a.motions[1]=0;
 const p={...player,position:{x:0,y:0,z:50}};
 s.stateDecisions(a,p,0);assert.equal(a.state,2);assert.deepEqual(a.pendingMotion,{slot:1,frame:0});
 const blocked=setup({traceRay:()=>false}),b=blocked.actors[0];b.center={x:0,y:0,z:0};b.range=100;b.attackRange=100;
 blocked.stateDecisions(b,p,0);assert.equal(b.state,1);
 a.state=1;a.pendingMotion=null;s.stateDecisions(a,{...p,position:{x:0,y:256,z:50}},0);assert.equal(a.state,1);
});
test('ordinary contact applies configured20 damage once and starts native260-tick shared gate',()=>{
 const s=setup(),a=s.actors[0];a.attackPower=20;a.bounds=[-50,0,-50,50,120,50];
 const p={position:{x:0,y:0,z:0},yawUnits:0,health:100,tick:0,config:{NoHurtTime:62}};
 s.contact(p,a,0,false);assert.equal(p.health,80);assert.equal(p.enemyContactUntil,260);assert.equal(a.contactCooldown,50);
 a.contactCooldown=0;s.contact(p,a,1,false);assert.equal(p.health,80);
});
test('enemy script handlers preserve native asymmetric visible/active and alive semantics',()=>{
 const s=setup(),a=s.actors[0],call=(method,args=[])=>s.resolve({object:'c_test',method,args})();
 assert.equal(call('bAlive'),true);call('vKill');assert.equal(a.state,5);assert.equal(call('bAlive'),true);
 a.state=6;assert.equal(call('bAlive'),false);call('vVisible',[false]);assert.equal(a.flags,0);
 call('vVisible',[true]);assert.equal(a.flags,1);call('vActivate',[true]);assert.equal(a.flags,3);assert.equal(a.frame,0);
 call('vActivate',[false]);assert.equal(a.flags,1);assert.equal(call('bVisible'),true);
 call('vRemove');assert.equal(a.flags,1);assert.equal(s.resolve({object:'c_test',method:'bEnable'}),undefined);
});
test('captured native patrol and butterfly state replay retains16 actors over492ticks',()=>{
 const report=JSON.parse(execFileSync(process.execPath,['tools/compare_native_enemies.mjs'],{cwd:new URL('..',import.meta.url),encoding:'utf8'}));
 assert.equal(report.samples,128);assert.equal(report.results.length,16);assert.equal(report.rngAlignedMismatches,0);
 for(const actor of report.results){assert.deepEqual(actor.unexplainedFieldMismatches,{},actor.id);assert.equal(actor.maxXZWithinReadWindow,0,actor.id);assert.equal(actor.maxYawWithinReadWindow,0,actor.id);}
 assert.equal(report.results.reduce((n,a)=>n+a.positionReadWindowAdjustments,0),2);
 assert.equal(report.results.reduce((n,a)=>n+(a.fieldMismatches.pathFraction||0),0),3);
 // Live /proc reads are non-atomic: preserve raw mismatches and verify the
 // explicit preceding-two-tick read window; this excludes Y/collision/chase.
});
test('all2048 original x86 patrol cases match at measured native FPCW007f',()=>{
 const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-patrol-emulated-24bit.json',import.meta.url)));
 assert.equal(fixture.cases.length,2048);
 for(const c of fixture.cases){const raw=c.actor,a={...raw,position:{x:raw.position[0],y:raw.position[1],z:raw.position[2]},path:c.path,pathBlockedTicks:raw.blockedTimer,useGravity:!!c.config.usegravity,useCollisions:false,config:c.config};
  NativeEnemies.prototype.patrol.call({coordinateZ:1,pending:new Set()},a);
  assert.deepEqual([a.position.x,a.position.y,a.position.z],c.native.position,c.id);
  assert.equal(a.yawDegrees,c.native.yawDegrees,c.id);assert.equal(a.yawIndex,c.native.yawIndex,c.id);
  assert.equal(a.pathIndex,c.native.pathIndex,c.id);assert.equal(a.pathFraction,c.native.pathFraction,c.id);
 }
});
