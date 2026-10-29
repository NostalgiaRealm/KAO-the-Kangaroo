import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeParticleScheduler} from '../src/game/particle-scheduler.js';
import {NativeRandom} from '../src/game/pickups.js';
import {NativeElectricity} from '../src/game/electricity.js';
import {NativeLasers} from '../src/game/lasers.js';
import {NativeEnvironmentEffects} from '../src/game/environment-effects.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/particle-scheduler-emulated.json',import.meta.url)));
test('original allocator reserves first free slot, retains high water and rejects513th group',()=>{
 const p=new NativeParticleScheduler(),native=fixture.allocation;p.register('test',{stepGroup(){}});
 assert.deepEqual(Array.from({length:6},(_,i)=>p.allocate('test',i,32)),native.allocated);
 for(const id of native.freed)p.release('test',id);
 assert.deepEqual(Array.from({length:3},(_,i)=>p.allocate('test',i+6,32)),native.reused);assert.equal(p.highWater,native.highWater);
 for(let i=9;p.slots.includes(null);i++)p.allocate('test',i,32);
 assert.throws(()=>p.allocate('test',999,32),/capacity512/);assert.equal(native.exhausted,0xffffffff);
});
for(const c of fixture.cases)test(`original particle traversal: ${c.name}`,()=>{
 const p=new NativeParticleScheduler(),calls=[];p.register('test',{groups:new Map(c.groups.map((g,id)=>[id,{dying:!!g.dying}])),stepGroup:id=>calls.push(id)});
 for(const [id,g]of c.groups.entries()){p.allocate('test',id,32,g);if(g.active===false)p.release('test',id);}
 const options={suspended:!!c.suspended,visible:item=>c.groups[item.id].visible!==false};
 for(const n of c.native){calls.length=0;p.updateSimulation(n.tick,null,null,options);assert.deepEqual(calls,n.simulation,`simulation tick${n.tick}`);
  calls.length=0;p.updateRender(n.tick,null,null,options);assert.deepEqual(calls,n.render,`render tick${n.tick}`);}
});
test('a group born after the current scan slot runs in that traversal; a reused earlier slot waits',()=>{
 const p=new NativeParticleScheduler(),calls=[];p.register('a',{stepGroup(id){calls.push(id);if(id===1){p.release('a',0);p.allocate('a',3,32);p.allocate('a',4,32);}}});
 for(let id=0;id<3;id++)p.allocate('a',id,32);
 p.updateSimulation(0);assert.deepEqual(calls,[0,1,2,4]);
});
test('integrated static/rotating laser and electricity follow distinct native phases and restore pool state',()=>{
 const random=new NativeRandom(1),p=new NativeParticleScheduler();
 const lasers=p.register('lasers',new NativeLasers({random,coordinateZ:1})),electricity=p.register('electricity',new NativeElectricity({random})),environment=p.register('environment',new NativeEnvironmentEffects());
 lasers.spawnEmitter({min:[0,0,0],max:[100,0,0],flags:0});lasers.spawnEmitter({min:[0,0,0],max:[100,0,0],flags:1});
 environment.spawnEmitter({classId:32,min:[0,0,0],param1:10,param2:0,param3:100,param4:8,color:0xffffff,flags:0});
 const ages=[...lasers.beams.values()].map(b=>b.age);for(let tick=0;tick<8;tick++){p.updateSimulation(tick);p.updateRender(tick);}
 assert.deepEqual([...lasers.beams.values()].map((b,i)=>b.age-ages[i]),[2,8]);assert.equal([...environment.groups.values()][0].age,2);
 const saved={pool:p.capture(),lasers:lasers.capture(),electricity:electricity.capture(),environment:environment.capture(),random:random.state};
 const advance=()=>{for(let tick=8;tick<40;tick++){p.updateSimulation(tick);p.updateRender(tick);}return {pool:p.capture(),lasers:lasers.capture(),electricity:electricity.capture(),environment:environment.capture(),random:random.state};};
 const expected=advance();p.restore(saved.pool);lasers.restore(saved.lasers);electricity.restore(saved.electricity);environment.restore(saved.environment);random.state=saved.random;assert.deepEqual(advance(),expected);
 assert.equal(environment.groups.size,0);assert.equal(p.slots.filter(Boolean).length,2);
});
