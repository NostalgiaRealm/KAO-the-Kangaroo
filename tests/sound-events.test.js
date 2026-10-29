import test from 'node:test';
import assert from 'node:assert/strict';
import {NativeSoundEvents, PICKUP_SAMPLES, nativeEffectGain, nativeSpatialSound, nativeChannelGains} from '../src/game/sound-events.js';
const entry = (sample, loop = false) => ({source: `waves.win/${sample}.wav`, url: `/assets/audio/waves.win/${sample}.wav`, duration: 1, loop});
const samples = [...new Set([...PICKUP_SAMPLES, 'engine/flaga', 'charact/foot', 'charact/jump', 'door'])].map(s => entry(s));
test('native per-voice volume scales spatial output and survives component replay',()=>{
 const sound=new NativeSoundEvents([entry('door',true)]);sound.play('door',0,{id:'fire',position:[0,0,-200],near:100,far:300});sound.volume('fire',.5,4);
 assert.equal(nativeSpatialSound(sound.active.get('fire'),{position:[0,0,0]}).volume,.25);
 const snapshot=sound.capture(4);sound.restore(snapshot,20);assert.equal(sound.drain().find(e=>e.type==='play').volume,.5);
 assert.equal(nativeSpatialSound({volume:.2},{position:[0,0,0]}).volume,.2);
});

test('pickup uses original type including random item; checkpoint and coin life use original samples', () => {
  const sounds = new NativeSoundEvents(samples);
  const events = [{type: 'extra-life', coins: 50, tick: 4}, {type: 'pickup', item: 2, sourceType: 0, tick: 4}, {type: 'pickup', item: 3, sourceType: 8, effectType: 9, tick: 4}, {type: 'checkpoint-placed', tick: 4}];
  sounds.pickupEvents(events);
  assert.deepEqual(sounds.drain().map(e => e.sample), ['engine/zycie', 'engine/coin', 'engine/qmark', 'engine/flaga']);
  sounds.pickupEvents(events); assert.equal(sounds.drain().length, 0);
});

test('animation scheduler selects target during transition, floors time, and preserves prior one-shot tail', () => {
  const sounds = new NativeSoundEvents(samples);
  const model = {motions: [{name: 'run', frameCount: 15}, {name: 'jump', frameCount: 2}], soundEvents: [{motion: 'run', frame: 0, sample: 'charact/foot'}, {motion: 'jump', frame: 0, sample: 'charact/jump'}]};
  const state = {source: 'run', sourceFrame: 0.75, target: 'jump', targetFrame: 0, blendFrames: 0};
  sounds.animation('hero', model, state, 0); assert.equal(sounds.drain()[0].sample, 'charact/foot');
  sounds.animation('hero', model, state, 1); assert.equal(sounds.drain().length, 0);
  sounds.animation('hero', model, {...state, blendFrames: 3}, 2);
  assert.deepEqual(sounds.drain().map(e => [e.type, e.sample]), [['play', 'charact/jump']]);
  assert.equal(sounds.active.size, 2);
  sounds.animation('hero', model, {...state, sourceFrame: 15.25}, 8);
  assert.equal(sounds.drain().at(-1).sample, 'charact/foot');
});

test('same loop sample assigned to a different cue stops the original loop at that event', () => {
  const sounds = new NativeSoundEvents([entry('door', true)]);
  const model = {motions: [{name: 'open', frameCount: 3}], soundEvents: [{motion: 'open', frame: 0, sample: 'door'}, {motion: 'open', frame: 1, sample: 'door'}]};
  sounds.animation('a', model, {source: 'open', sourceFrame: 0}, 0); assert.equal(sounds.drain()[0].loop, true);
  sounds.animation('a', model, {source: 'open', sourceFrame: 1}, 4);
  assert.deepEqual(sounds.drain().map(e => e.type), ['stop']);
});

test('script mapping follows source object ranges, ignores legacy integer argument, and prevents duplicate playback', () => {
  const sounds = new NativeSoundEvents([entry('door', true)]);
  sounds.setScene({soundObjects: [{object: 'o_gate', sample: 'door', flags: 2, local: true, near: 300, far: 700}], zones: [], ambientSamples: []}, {getPosition: () => [12, 34, 56]});
  const play = sounds.resolveScript({object: 'o_gate', method: 'vplaysound', args: [0]}, () => 10);
  play(); play(); const command = sounds.drain(); assert.equal(command.length, 1);
  assert.deepEqual(command[0].position, [12, 34, 56]); assert.equal(command[0].near, 300); assert.equal(command[0].far, 700);
  sounds.resolveScript({object: 'o_gate', method: 'vstopsound', args: [1]}, () => 11)();
  assert.equal(sounds.drain()[0].type, 'stop');
});

test('native nonlinear volume and one-sided DirectSound pan have correct endpoints', () => {
  assert.equal(nativeEffectGain(0), 0.00001); assert.equal(nativeEffectGain(1), 1);
  assert.ok(nativeEffectGain(1, 0.5) < 0.14 && nativeEffectGain(1, 0.5) > 0.12);
  assert.deepEqual(nativeChannelGains(0), [1, 1]);
  assert.deepEqual(nativeChannelGains(-1), [0.00001, 1]);
  assert.deepEqual(nativeChannelGains(1), [1, 0.00001]);
});

test('point falloff, rear attenuation, yaw and zone fade use original distances', () => {
  const listener = {position: [0, 0, 0], yawUnits: 0};
  assert.deepEqual(nativeSpatialSound({}, listener), {volume: 1, pan: 0, audible: true});
  assert.equal(nativeSpatialSound({position: [0, 0, -200], near: 100, far: 300}, listener).volume, 0.5);
  assert.equal(nativeSpatialSound({position: [0, 0, 200], near: 100, far: 300}, listener).volume, 0.45);
  assert.equal(nativeSpatialSound({position: [0, 0, -301], near: 100, far: 300}, listener).audible, false);
  const right = nativeSpatialSound({position: [200, 0, 0], near: 100, far: 300}, listener);
  assert.ok(right.pan < 0); assert.ok(nativeChannelGains(right.pan)[0] < 1);
  const zone = {bounds: {min: [-1, -1, -1], max: [1, 1, 1]}};
  assert.equal(nativeSpatialSound(zone, listener).volume, 1);
  assert.equal(nativeSpatialSound(zone, {position: [351, 0, 0]}).volume, 0.5);
});

test('checkpoint sound snapshots restore offsets and cue history without replaying pending commands twice', () => {
  const sounds = new NativeSoundEvents([entry('door', true), entry('charact/foot')]);
  sounds.play('door', 20, {id: 'loop'}); sounds.play('charact/foot', 30, {id: 'short'});
  const snapshot = sounds.capture(40);
  assert.equal(snapshot.queue.length, 2);
  sounds.restore(snapshot, 100);
  const events = sounds.drain(), plays = events.filter(e => e.type === 'play');
  assert.equal(plays.length, 2); assert.equal(plays[0].tick, 80); assert.equal(plays[1].tick, 90);
  assert.equal((100 - plays[0].tick) * 0.008, 0.16);
  assert.equal(sounds.capture(100).active.length, 2);
  sounds.ended('short'); assert.equal(sounds.capture(100).active.length, 1);
});

test('native pitch conversion matches all27 original x86 frequency calls',async()=>{
 const {readFile}=await import('node:fs/promises');const {nativeSoundFrequency}=await import('../src/game/sound-events.js');
 const fixture=JSON.parse(await readFile(new URL('../evidence/native/sound-frequency-emulated.json',import.meta.url)));
 for(const c of fixture.cases)assert.deepEqual([nativeSoundFrequency(c.multiplier,c.rate)],c.frequency);
});
test('changing pitch preserves source time across checkpoints and extends one-shot duration',async()=>{
 const {nativeSoundOffset}=await import('../src/game/sound-events.js');
 const sounds=new NativeSoundEvents([entry('door')]);sounds.play('door',0,{id:'fall'});
 sounds.pitch('fall',.5,25);sounds.move('fall',[10,20,30],25,{near:128,far:2000});
 assert.equal(nativeSoundOffset(sounds.active.get('fall'),100),.5);
 const saved=sounds.capture(100);sounds.restore(saved,200);const restored=sounds.drain().find(e=>e.type==='play');
 assert.equal(nativeSoundOffset(restored,200),.5);assert.equal(restored.playbackRate,.5);
 assert.deepEqual(restored.position,[10,20,30]);assert.equal(restored.far,2000);
 sounds.update(300);assert.equal(sounds.active.size,1);sounds.update(326);assert.equal(sounds.active.size,0);
});
test('invalid DirectSound pitch keeps the last accepted rate and zero restores original frequency',()=>{
 const sounds=new NativeSoundEvents([entry('door',true)]);sounds.play('door',0,{id:'fall'});
 sounds.pitch('fall',.5,1);sounds.pitch('fall',-.2,2);assert.equal(sounds.active.get('fall').playbackRate,.5);
 sounds.pitch('fall',.001,3);assert.equal(sounds.active.get('fall').playbackRate,.5);
 sounds.pitch('fall',0,4);assert.equal(sounds.active.get('fall').playbackRate,1);
});
test('manual pan composes with source position and matches sixty original DirectSound balances',async()=>{
 const {readFile}=await import('node:fs/promises'),fixture=JSON.parse(await readFile(new URL('../evidence/native/sound-pan-emulated.json',import.meta.url)));
 for(const c of fixture.cases){
  const sound={pan:c.pan,far:300,...(c.flags===4?{position:c.position.map((n,i)=>i===2?-n:n)}:c.flags===1?{bounds:{min:[0,0,0],max:[0,0,0]}}:{})};
  const pan=nativeSpatialSound(sound,{position:[0,0,0],yawUnits:0}).pan;
  assert.ok(Math.abs(pan-c.native.combinedPan)<=6e-8,'less than one float32 ulp for spatial arithmetic');
  assert.deepEqual([Math.trunc(-10000*pan)||0],c.native.directSoundBalance);
 }
});
test('manual sound pan survives replay and later movement without restarting the voice',()=>{
 const sounds=new NativeSoundEvents([entry('door',true)]);sounds.play('door',0,{id:'engine',position:[0,0,0],near:100,far:300});sounds.pan('engine',.1,4);
 assert.deepEqual(sounds.drain().at(-1),{type:'update',id:'engine',pan:Math.fround(.1),tick:4});
 const saved=sounds.capture(4);sounds.restore(saved,20);assert.equal(sounds.drain().find(e=>e.type==='play').pan,Math.fround(.1));
 sounds.move('engine',[10,0,0],21);assert.equal(nativeSpatialSound(sounds.active.get('engine'),{position:[0,0,0]}).pan,Math.fround(.1));
});
