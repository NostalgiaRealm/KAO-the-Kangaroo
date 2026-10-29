import test from 'node:test';import assert from 'node:assert/strict';import {readFileSync} from 'node:fs';
import {NativeSoundPool} from '../src/game/sound-pool.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/sound-pool-emulated.json',import.meta.url)));
const xyz=p=>p.map((v,i)=>Math.fround(i===2?-v:v));
function create(pool,id,c){const descriptor={sample:c.sample??0,loop:c.loop??false,near:c.near??100,far:c.far??300,volume:c.volume??1};
 if(c.kind==='zone'){const min=c.min??[-1,-1,-1],max=c.max??[1,1,1];descriptor.bounds={min:[min[0],min[1],-max[2]],max:[max[0],max[1],-min[2]]};}
 else if(c.kind!=='nonpositional')descriptor.position=xyz(c.position??[0,0,0]);return pool.create(id,descriptor);}
function snapshot(pool){return {emitters:pool.emitters.filter(e=>e.active).map(e=>({slot:e.slot,sample:e.sample,physical:e.physical,fade:e.fade,linkedPlaying:Number(e.linkedPlaying),flags:e.flags,near:e.near,far:e.far})),voices:pool.voices.filter(Boolean).map(v=>({slot:v.slot,sample:v.sample,volume:v.volume,playing:v.playing,offsetBytes:v.offsetBytes})),offsetCounter:pool.offsetCounter,errors:[]};}
function compare(actual,expected,path=''){
 if(typeof expected==='number'&&!Number.isInteger(expected)){assert.ok(Math.abs(actual-expected)<1e-7,`${path}: ${actual} != ${expected}`);return;}
 if(Array.isArray(expected)){assert.equal(actual.length,expected.length,path);expected.forEach((v,i)=>compare(actual[i],v,`${path}[${i}]`));return;}
 if(expected&&typeof expected==='object'){for(const[k,v]of Object.entries(expected))compare(actual[k],v,`${path}.${k}`);return;}
 assert.equal(actual,expected,path);
}
for(const c of fixture.cases)test(`original audio pool: ${c.name}`,()=>{
 const calls=[];
 const pool=new NativeSoundPool({timeMilliseconds:1000,onEvent:event=>{
  const slot=event.physicalSlot;
  if(event.type==='voice-start'){
   calls.push({op:'allocate',slot,sample:event.descriptor.sample},{op:'play',slot,loop:event.descriptor.loop});
   if(event.descriptor.loop&&(event.descriptor.flags&1))calls.push({op:'offset',slot,bytes:event.offsetBytes});
  }else if(event.type==='voice-stop')calls.push({op:'stop',slot},{op:'release',slot});
 }});let ms=1000;
 for(const a of c.actions){
  calls.length=0;
  switch(a.op){
   case'create':create(pool,a.id,a);break;
   case'createMany':for(let i=0;i<a.count;i++)create(pool,`${a.prefix??'s'}${i}`,{...a,sample:a.unique?i:0});break;
   case'update':ms+=a.elapsedMs??8;pool.update(ms,{position:xyz(a.listener??[0,0,0]),yawUnits:a.yaw??0});break;
   case'move':pool.change(a.id,{position:xyz(a.position),near:a.near??100,far:a.far??300});break;
   case'stop':pool.stop(a.id);break;
   case'complete':pool.complete(a.slot);break;
   case'clear':pool.clear();break;
   case'volume':pool.change(a.id,{volume:a.value});break;
  }
  compare(snapshot(pool),a.native.state,`${c.name}/${a.op}`);
  assert.deepEqual(calls,a.native.calls,`${c.name}/${a.op} DirectSound lifetime call order`);
 }
 const saved=pool.capture();pool.clear();pool.restore(saved);assert.deepEqual(pool.capture(),saved);
});
test('original outer callback updates audio before each physics/render batch, including catch-up',()=>{
 assert.deepEqual(fixture.cadence,[0,0,1,5,22].flatMap(tick=>[{call:'sound',tick},{call:'physics/render',tick}]));
});
test('emitter capacity is300 with a concrete error rather than overwriting a live slot',()=>{
 const pool=new NativeSoundPool();for(let i=0;i<300;i++)pool.create(i,{sample:0});assert.throws(()=>pool.create(300,{sample:0}),/300/);
});
