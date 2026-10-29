import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';import{execFileSync}from'node:child_process';
import{NativeEnemies}from'../src/game/enemies.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-initial-dispatch-emulated.json',import.meta.url)));
const model={motions:[{name:'walk',frameCount:60}]},definitions={test:{'anim walk':'walk','anim walk speed':0,'use collisions':0,enemytype:0}};
const placement=index=>({id:'test',enemyname:`test${index}`,enabledWin:true,flags:0,difficultyMask:15,position:[index*10,5,index*20],path:[[index*10,5,index*20]],angle:0,range:0});
const player={position:{x:999999,y:999999,z:999999},health:0};
test('40e5f0 invokes every actor kernel after model/boss reset without advancing its reset clock',()=>{
 for(const c of fixture.cases){const n=new NativeEnemies(Array.from({length:c.count},(_,i)=>placement(i)),{models:{test:model},definitions}),calls=[];
  for(const a of n.actors)a.flags=c.events[a.index+2].flags;
  n.stepActor=(a,p,tick,subtick)=>calls.push({call:'0x40b420',index:a.index,subtick,frame:a.frame,clock:a.clock,rngState:n.random.state,flags:a.flags});
  n.initialize(player);assert.deepEqual(c.events.slice(0,2),[{call:'0x41d470'},{call:'0x408570'}]);assert.deepEqual(calls,c.events.slice(2));assert.equal(n.random.state,c.rngState);assert.equal(n.tick,0);
 }
});
test('deferred initialization has a single kernel pass, no cull/fade/afterActor/history writes, and refreshes reset snapshot',()=>{
 const n=new NativeEnemies([placement(0),placement(1)],{models:{test:model},definitions}),clocks=n.actors.map(a=>a.clock),calls=[];
 n.actors[0].flags=0;n.actors[0].alpha=17;n.actors[1].flags=35;n.actors[1].yawDegrees=-45;
 n.bosses={supports:()=>false,beforeState:()=>{},afterActor:()=>calls.push('afterActor')};n.characterParticles={afterActor:()=>calls.push('character')};
 const history=n.previousPlayerPosition;n.initialize(player);assert.deepEqual(n.actors.map(a=>a.frame),[1,1]);assert.deepEqual(n.actors.map(a=>a.clock),clocks);assert.equal(n.actors[0].alpha,17);assert.equal(n.actors[1].yawDegrees,-45);assert.equal(n.previousPlayerPosition,history);assert.deepEqual(calls,[]);assert.equal(n.tick,0);
 const initial=n.snapshot();n.initialize(player);assert.deepEqual(n.snapshot(),initial);n.actors[0].frame=10;n.reset();assert.deepEqual(n.snapshot(),initial);
});
test('unseeded menu startup now matches captured native actor XYZ, animation frame and clocks',()=>{
 const report=JSON.parse(execFileSync(process.execPath,['tools/compare_menu_reference.mjs'],{cwd:new URL('..',import.meta.url),encoding:'utf8'}));
 assert.equal(report.startup.length,4);for(const a of report.startup){assert.deepEqual(a.position,a.nativePosition,a.id);assert.equal(a.frame,a.nativeFrame,a.id);assert.equal(a.clock,a.nativeClock,a.id);}
});
