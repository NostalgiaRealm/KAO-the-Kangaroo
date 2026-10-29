import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeSoundRuntime} from '../src/game/sound-runtime.js';

const fixture=JSON.parse(readFileSync(new URL('../evidence/native/animation-sound-overlap-emulated.json',import.meta.url)));
const assets=['first','second','loop','objects/tasmocia'].map(sample=>({source:`waves.win/${sample}.wav`,url:`/${sample}.wav`,loop:sample==='loop',duration:1000}));
const listener={position:[0,0,0],yawUnits:0};

for(const c of fixture.cases)test(`original animation sound overlap: ${c.name}`,()=>{
  const sounds=new NativeSoundEvents(assets),runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);
  const model=fixture.models[c.model];let tick=0;
  for(const step of c.steps){
    if(step.op==='animation')sounds.animation(step.actor,model,step,++tick,{near:360,far:1200});
    else if(step.op==='complete')runtime.pool.complete(step.slot);
    runtime.update(listener);
    const emitters=runtime.pool.emitters.filter(e=>e.active);
    assert.deepEqual(emitters.map(e=>({slot:e.slot,sample:e.sample,position:e.position})),step.native.emitters.map(e=>({slot:e.slot,sample:e.sample,position:e.position})),`${step.op}: retained emitter positions`);
    const voices=runtime.pool.voices.filter(Boolean);
    assert.deepEqual(voices.map(v=>({slot:v.slot,sample:v.sample})),step.native.voices.map(v=>({slot:v.slot,sample:v.sample})),`${step.op}: overlapping physical voices`);
    for(let i=0;i<voices.length;i++)assert.ok(Math.abs(voices[i].volume-step.native.voices[i].volume)<=6e-8,`${c.name}/${step.op}: native attenuation`);
    for(const actor of c.actors){
      const native=step.native.actors[actor];
      const following=[...sounds.active.values()].filter(v=>v.actor===actor&&!v.loop);
      assert.equal(following.length,native.linked,`${step.op}: only latest live cue follows ${actor}`);
      if(following.length)assert.equal(runtime.pool.get(runtime.key(sounds,following[0].id)).slot,native.latestEmitter);
    }
    runtime.drain();
  }
});

test('overlapping animation tails and latest following cue survive replay without duplicate allocation',()=>{
  const sounds=new NativeSoundEvents(assets),runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);
  const model=fixture.models.ordinary;
  sounds.animation('actor',model,{source:'a',sourceFrame:0,position:[0,0,-500]},0);
  runtime.update(listener);
  sounds.animation('actor',model,{source:'a',sourceFrame:1,position:[0,0,-600]},1);
  runtime.update(listener);
  const before=sounds.capture(1);sounds.restore(before,1);
  sounds.animation('actor',model,{source:'a',sourceFrame:1,position:[0,0,-700]},2);
  runtime.update(listener);
  assert.deepEqual(runtime.pool.emitters.filter(e=>e.active).map(e=>e.position),[[0,0,-600],[0,0,-700]]);
  assert.equal(runtime.physical.size,2);
  sounds.animation('actor',model,{source:'b',sourceFrame:0,position:[0,0,-800]},3);
  runtime.update(listener);assert.equal(runtime.physical.size,3);
  assert.equal(new Set([...sounds.active.keys()]).size,3);
});
