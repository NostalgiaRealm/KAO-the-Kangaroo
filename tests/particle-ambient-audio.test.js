import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{NativeParticleAmbientAudio}from'../src/game/particle-ambient-audio.js';
import{NativeSoundEvents}from'../src/game/sound-events.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/particle-ambient-audio-emulated.json',import.meta.url)));
for(const c of evidence.cases)test(`original electrical ambience: ${c.name}`,()=>{
 const events=[],active=new Set(),manager=new NativeParticleAmbientAudio({coordinateZ:1,isBeamActive:id=>active.has(id),sounds:{play:(sample,tick,o)=>events.push({type:'play',sample,tick,...o}),move:(id,position,tick,o)=>events.push({type:'move',id,position,tick,...o})}});
 manager.range=c.initialRange??0;manager.start(0);const start=events.pop(),original=c.native.start[0];assert.equal(start.sample,'engine/prad');for(const k of['position','near','far'])assert.deepEqual(start[k],original[k]);
 let accumulated=0,tick=0;
 for(const row of c.native.frames){tick+=row.input.elapsed??4;accumulated+=Math.min(row.input.elapsed??4,100);active.clear();
  if(accumulated>=4){manager.beginRenderBatch();for(const [id,b]of(row.input.beams||[]).entries()){
   if(b.active===false)continue;active.add(id);if(row.input.suspended||b.visible===false&&!b.always)continue;
   if(b.mode===1&&(row.input.health??100)<1){active.delete(id);continue;}
   const p=row.input.player||[0,0,0],target=b.mode===1?[p[0],Math.fround(p[1]+32),p[2]]:b.target;
   manager.collectBeam({...b,id,target},{position:p});
  }
  for(const id of row.input.removeAfter||[])active.delete(id);manager.endRenderBatch(tick);accumulated&=3;}
  assert.equal(events.length,row.calls.length);if(events.length){const actual=events.pop(),n=row.calls[0];for(const k of['position','near','far'])assert.deepEqual(actual[k],n[k],`${c.name}/${tick}/${k}`);
   assert.deepEqual(manager.contributions.map(({id,...r})=>({slot:id,...r,active:active.has(id)})),n.contributions);}
  assert.deepEqual(manager.position,row.position);assert.equal(manager.range,row.range);assert.equal(accumulated,row.accumulator);
 }
});

test('electrical loop keeps live voice across group reconstruction and restarts after full sound reset',()=>{
 const assets=JSON.parse(fs.readFileSync(new URL('../public/assets/manifest.json',import.meta.url))).audio;
 const sounds=new NativeSoundEvents(assets),manager=new NativeParticleAmbientAudio({sounds});manager.start(12);
 let events=sounds.drain();assert.equal(events.length,1);assert.equal(events[0].loop,true);assert.deepEqual(events[0].position,[-65535,-65535,65535]);
 manager.beginRenderBatch();manager.collectBeam({id:0,origin:{x:-150,y:0,z:200},target:{x:150,y:0,z:200}},{position:{x:0,y:0,z:200}});manager.endRenderBatch(15);
 const voice=sounds.active.get(manager.id);assert.deepEqual(voice.position,[0,0,200]);assert.equal(voice.volume,undefined);assert.equal(voice.near,120);assert.equal(voice.far,750);sounds.drain();
 //4922e0 discards groups, not this live voice or ambient globals.
 manager.beginRenderBatch();manager.endRenderBatch(19);assert.equal(sounds.active.get(manager.id),voice);assert.deepEqual(voice.position,[0,0,200]);assert.equal(voice.near,0);assert.equal(voice.far,0);assert.ok(sounds.drain().every(e=>e.type==='update'));
 manager.range=300;manager.dispose(20);manager.start(20);events=sounds.drain();assert.deepEqual(events.map(e=>e.type),['stop','play']);assert.equal(events[1].near,300);assert.equal(events[1].far,450);assert.deepEqual(events[1].position,[-65535,-65535,65535]);
});
