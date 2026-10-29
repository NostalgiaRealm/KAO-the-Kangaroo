import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeParticleEmitters}from'../src/game/particle-emitters.js';import{NativeParticleScheduler}from'../src/game/particle-scheduler.js';
import{NativeRandom}from'../src/game/pickups.js';import{NativeEnvironmentEffects}from'../src/game/environment-effects.js';import{NativeElectricity}from'../src/game/electricity.js';import{NativeAmbientParticles}from'../src/game/ambient-particles.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/particle-archive-emulated.json',import.meta.url)));
for(const c of fixture.cases)test(`native4922e0 archive descriptor/order and difficulty${c.difficulty}`,()=>{
 const trace=[],p=new NativeParticleEmitters('',{difficulty:c.difficulty,spawn:r=>{const handle=100+trace.filter(v=>v.type==='spawn').length;trace.push({type:'spawn',classId:r.classId,descriptorWords:r.descriptorWords,arg27:0,handle});return handle;}});
 const snapshot=c.records.map(r=>[r.name,structuredClone(r)]);p.restoreNative(snapshot,{clearGroups:()=>trace.push(...c.trace.filter(v=>v.type==='remove'))});
 assert.deepEqual(trace,c.trace.filter(v=>v.type==='remove'||v.type==='spawn'));
 assert.deepEqual([...p.records.values()].map(({name,active,handle,classId,initialActive,skill})=>({name,active,handle,classId,initialActive,skill})),c.result);
 assert.equal(c.archiveBytes,4+c.records.length*140);assert.equal(c.highWater,0);
 for(const v of c.retainedGlobals)assert.equal(v.after,v.before,v.address);
 assert.deepEqual(c.trace.filter(v=>v.type==='archive'&&v.phase==='save').map(v=>v.size),[4,...c.records.map(()=>140)]);
});
test('native pool reset removes unnamed groups in slot order and retains RNG, wind and geometry jitter',()=>{
 const random=new NativeRandom(123),pool=new NativeParticleScheduler(),calls=[];
 const ambient=pool.register('ambient',new NativeAmbientParticles({random})),environment=pool.register('environment',new NativeEnvironmentEffects()),electricity=pool.register('electricity',new NativeElectricity({random}));
 const smoke={name:'smoke',classId:3,min:[0,0,0],max:[0,0,0],param1:2,param2:5,param3:0,param4:0,color:0xffffff,flags:0,active:true,skill:15};
 const named=new NativeParticleEmitters('',{spawn:r=>ambient.spawnEmitter(r),remove:id=>ambient.remove(id)});named.records.set('smoke',{...smoke,handle:ambient.spawnEmitter(smoke),initialActive:true});
 const saved=named.capture();ambient.spawnEmitter({...smoke,name:'unnamed'});environment.spawnEmitter({classId:29,min:[0,0,0],max:[1,0,0],param4:100});electricity.jitterY[4]=17;
 for(const [name,m]of pool.managers){const remove=m.remove.bind(m);m.remove=(id,immediate)=>{calls.push([name,id,immediate]);remove(id,immediate);};}
 const prior=random.state,wind={...environment.wind},oldNext=ambient.nextId;pool.lastSimulation=9999;pool.lastRenderBatch=2499;
 named.restoreNative(saved,{clearGroups:()=>pool.clearNative(100)});
 assert.deepEqual(calls,[['ambient',0,true],['ambient',1,true]]);assert.equal(ambient.groups.size,1);assert.equal(named.get('smoke').handle,oldNext);assert.deepEqual(environment.wind,wind);assert.equal(electricity.jitterY[4],17);
 assert.notEqual(random.state,prior,'recreated smoke consumes the retained random stream');assert.equal(pool.slots[0].id,oldNext);assert.equal(pool.lastSimulation,99);assert.equal(pool.lastRenderBatch,24);
 assert.equal([...ambient.groups.values()][0].age,0);
});
test('named snapshots preserve mutable descriptor values and isolate destructor mutations',()=>{
 const p=new NativeParticleEmitters('Emiter Class=CLASS_SMOKE\nEmiter Name=first\nEmiter Active=1\nEmiter Min=1,2,3\nEmiter Max=4,5,6',{spawn:()=>2});const s=p.capture();p.get('first').min[0]=88;p.get('first').param1=99;
 assert.equal(s[0][1].min[0],1);p.restoreNative(s,{clearGroups:()=>{p.get('first').active=false;}});assert.equal(p.get('first').active,true);assert.equal(p.get('first').min[0],1);assert.equal(p.get('first').param1,undefined);
 assert.throws(()=>p.restoreNative(s),/requires clearGroups/);
});
