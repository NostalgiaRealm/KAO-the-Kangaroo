import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/proxy-reflection-buffers-emulated.json',import.meta.url)));

test('64 original proxy traversals select the mirror buffer only for ordinary cached geometry',()=>{
 assert.equal(fixture.cases.length,64);
 for(const c of fixture.cases){
  const draws=c.events.filter(e=>e.call!=='46d8f0'),special=c.variant!=='ordinary';
  const drawsOwner=special?c.alpha===255&&(c.pass===0||c.hasAlpha):c.pass===0?c.alpha===255:c.alpha<255||c.hasAlpha;
  assert.equal(draws.length,drawsOwner?(c.reflective?2:1):0,JSON.stringify(c));
  if(!draws.length)continue;
  assert.equal(draws[0].buffer,'main');
  assert.deepEqual(draws[0].positions,c.buffers.main);
  if(c.reflective){
   assert.notDeepEqual(c.buffers.main,c.buffers.mirror,'The original projection must actually distinguish its buffers');
   assert.equal(draws[1].buffer,special?'main':'mirror');
   assert.deepEqual(draws[1].positions,c.buffers[special?'main':'mirror']);
   if(special)assert.deepEqual(draws[1],draws[0]);
   else assert.equal(draws[1].reflected,1);
  }
 }
});

test('deformed sixth-argument reflection selector has no effect in the original five-argument map renderer',()=>{
 const rows=fixture.cases.filter(c=>c.variant==='deformed'&&c.alpha===255&&c.reflective&&c.pass===0);
 assert.equal(rows.length,2);
 for(const c of rows){const calls=c.events.filter(e=>e.call==='46d8f0');assert.equal(calls.length,2);assert.equal(calls[0].arguments[4],0);assert.equal(calls[1].arguments[4],1);assert.deepEqual(c.events.filter(e=>e.call==='470a50').map(e=>e.buffer),['main','main']);}
});

test('original expanded triangle submission forces cull1 through46dda0 regardless of authored single-sided header',()=>{
 for(const c of fixture.cases.filter(c=>c.variant==='activated-expanded')){
  const draws=c.events.filter(e=>e.call==='46e120'),culls=c.states.filter(e=>e[0]===4);
  assert.equal(culls.length,draws.length);
  for(const state of culls)assert.deepEqual(state,[4,1]);
 }
});
