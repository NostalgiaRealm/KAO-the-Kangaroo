import test from 'node:test';
import assert from 'node:assert/strict';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeSoundRuntime} from '../src/game/sound-runtime.js';
import {readFileSync} from 'node:fs';
import {GameAudio,cachedAudioBuffer} from '../src/audio.js';
const listener={position:[0,0,0],yawUnits:0};
const asset=(sample,{loop=false,duration=1}={})=>({source:`waves.win/${sample}.wav`,url:`/${sample}.wav`,loop,duration});
const assets=[asset('short',{duration:.024}),asset('long'),asset('loop',{loop:true}),...Array.from({length:32},(_,i)=>asset(`hold${i}`,{loop:true}))];
function setup(){const sounds=new NativeSoundEvents(assets),runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);return{sounds,runtime};}
const voiceFor=(runtime,id)=>[...runtime.physical.values()].find(v=>v.descriptor.logicalId===id);

test('late attachment migrates initial play/update/stop commands in exact order',()=>{
 const sounds=new NativeSoundEvents(assets);sounds.play('loop',0,{id:'gone'});sounds.stop('gone',0);
 sounds.play('loop',0,{id:'survivor'});sounds.volume('survivor',.25,0);
 const runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);runtime.update(listener);
 assert.deepEqual([...sounds.active.keys()],['survivor']);assert.equal(runtime.pool.emitters[0].logicalId,'survivor');
 assert.equal(runtime.pool.emitters[0].volume,.25);assert.equal(runtime.physical.size,1);assert.deepEqual(sounds.drain(),[]);
});
test('a one-shot waiting behind32 buffers starts its lifetime at physical allocation',()=>{
 const {sounds,runtime}=setup();for(let i=0;i<32;i++)sounds.play(`hold${i}`,0,{id:`hold${i}`});
 sounds.play('short',0,{id:'delayed'});runtime.update(listener);
 for(let tick=1;tick<=20;tick++){sounds.update(tick);runtime.update(listener);}
 assert.ok(sounds.active.has('delayed'));assert.equal(voiceFor(runtime,'delayed'),undefined);
 sounds.play('short',20,{id:'delayed'});assert.equal(runtime.pool.ids.size,33,'duplicate id remains blocked while waiting');
 sounds.stop('hold0',20);runtime.update(listener);assert.equal(voiceFor(runtime,'delayed').playheadSeconds,0);
 runtime.update(listener);runtime.update(listener);assert.ok(sounds.active.has('delayed'));
 runtime.update(listener);assert.equal(sounds.active.has('delayed'),false);
});
test('out-of-range one-shot retains an orphan buffer and cannot delete a reused logical id',()=>{
 const {sounds,runtime}=setup();sounds.play('long',0,{id:'reuse',position:[0,0,0],near:10,far:20});runtime.update(listener);
 const orphan=voiceFor(runtime,'reuse').token;runtime.update({position:[100,0,0]});assert.equal(sounds.active.has('reuse'),false);
 sounds.play('loop',2,{id:'reuse'});runtime.update(listener);const live=[...runtime.physical.values()].find(v=>v.token!==orphan);
 assert.ok(live);runtime.observeEnded(orphan);assert.ok(sounds.active.has('reuse'),'device observations never expire logical state');
 runtime.pool.complete(0);runtime.update(listener);assert.ok(sounds.active.has('reuse'));assert.ok(runtime.physical.has(live.token));
});
test('native scene clear preserves orphan completion, ambient counter and slot-range residue',()=>{
 const {sounds,runtime}=setup();sounds.play('long',0,{id:'orphan',position:[0,0,0],near:10,far:20});runtime.update(listener);
 runtime.update({position:[100,0,0]});sounds.play('loop',2,{id:'zone',bounds:{min:[-1,-1,-1],max:[1,1,1]}});runtime.update(listener);
 const far=runtime.pool.emitters[0].far;assert.equal(runtime.pool.offsetCounter,1);
 runtime.clear();assert.equal(runtime.physical.size,1);assert.equal(runtime.pool.offsetCounter,1);assert.equal(runtime.pool.emitters[0].far,far);
 runtime.updateIdle(listener,1000);assert.equal(runtime.physical.size,0);assert.equal(runtime.pool.offsetCounter,1);
});
test('virtual zone loops restart with the original deterministic byte phase, independent of RNG',()=>{
 const {sounds,runtime}=setup();sounds.play('loop',0,{id:'zone',bounds:{min:[-1,-1,-1],max:[1,1,1]}});
 runtime.update(listener);assert.equal(voiceFor(runtime,'zone').playheadSeconds,0);
 runtime.update({position:[2000,0,0]});assert.equal(runtime.physical.size,0);assert.ok(sounds.active.has('zone'));
 runtime.update(listener);assert.equal(voiceFor(runtime,'zone').playheadSeconds,2052/44100);assert.equal(runtime.pool.offsetCounter,2);
});
test('managed pitch changes duration only after the native update accepts its frequency',()=>{
 const {sounds,runtime}=setup();sounds.play('short',0,{id:'short'});sounds.pitch('short',.5,0);runtime.update(listener);
 const voice=voiceFor(runtime,'short');assert.equal(voice.playbackRate,.5);runtime.update(listener);assert.equal(voice.playheadSeconds,.004);
 sounds.pitch('short',-.2,2);runtime.update(listener);assert.equal(voice.playbackRate,.5);
 sounds.pitch('short',0,3);runtime.update(listener);assert.equal(voice.playbackRate,1);
 runtime.update(listener);assert.ok(sounds.active.has('short'));runtime.update(listener);assert.equal(sounds.active.has('short'),false);
});
test('component replay preserves physical playheads and canonical metadata; it invalidates old callbacks',()=>{
 const {sounds,runtime}=setup();sounds.play('loop',0,{id:'loop'});runtime.update(listener);runtime.update(listener);sounds.pan('loop',.2,2);
 const saved=sounds.capture(2),oldEpoch=runtime.epoch,token=voiceFor(runtime,'loop').token;
 runtime.update(listener);sounds.restore(saved,2);assert.deepEqual(sounds.capture(2),saved);
 const commands=runtime.drain();assert.equal(commands.filter(c=>c.type==='play').length,1);assert.equal(commands.at(-1).offsetSeconds,.008);
 runtime.observeEnded(token,oldEpoch);assert.equal(runtime.observedEnded.size,0);
});
test('render-drain schedules do not change source pools, admission, phase or completion',()=>{
 function replay(schedule){const {sounds,runtime}=setup();let commandCount=0;
  for(let tick=0;tick<1000;tick++){
   runtime.update({position:[tick%200<100?0:1500,0,0],yawUnits:tick*117});
   if(tick%3===0)sounds.play('long',tick,{position:[100,0,0],near:10,far:400});
   if(tick===0)sounds.play('loop',tick,{id:'zone',bounds:{min:[-1,-1,-1],max:[1,1,1]}});
   if(tick===300)runtime.clear();
   if(tick===301)sounds.play('loop',tick,{id:'zone',bounds:{min:[-1,-1,-1],max:[1,1,1]}});
   if(schedule(tick))commandCount+=runtime.drain().length;
  }
  commandCount+=runtime.drain().length;return{state:sounds.capture(1000),commandCount};
 }
 const expected=replay(()=>true);for(const schedule of [n=>n%4===0,n=>n%17===0,n=>n%29===0,n=>n%5===1||n%11===0,()=>false])assert.deepEqual(replay(schedule),expected);
});

function backend(){
 const nodes=[],sources=[],a=Object.create(GameAudio.prototype);
 const param=()=>({value:1,calls:[],cancelScheduledValues(time){this.calls=this.calls.filter(c=>c.time<time);},setValueAtTime(value,time){this.value=value;this.calls.push({value,time});}});
 const node=()=>{const n={gain:param(),playbackRate:param(),connect(){},disconnect(){this.disconnected=true;},stop(when=0){if(!this.started)throw new Error('stop before start');this.stopped=true;this.stopTime=when;},start(when,offset){this.startTime=when;this.offset=offset;this.started=true;}};nodes.push(n);return n;};
 Object.assign(a,{settings:{masterVolume:1,effectsVolume:1,musicVolume:1},music:{},generation:0,buffers:new Map(),voices:new Map(),nativePresentation:Promise.resolve(),context:{currentTime:0,destination:{},createBufferSource(){const n=node();sources.push(n);return n;},createGain:node,createChannelSplitter:node,createChannelMerger:node}});
 a.buffer=async()=>({duration:1,sampleRate:96000});return{a,sources,nodes};
}
test('ordinary pause retains game buffers and playheads while new menu cues use the same pool',()=>{
 const {sounds,runtime}=setup();sounds.play('long',0,{id:'game'});runtime.update(listener);runtime.update(listener);
 const original=voiceFor(runtime,'game'),offset=original.playheadSeconds,slot=original.physicalSlot;
 runtime.pauseBuffers();assert.equal(runtime.pool.voices[slot].paused,true);
 sounds.play('short',2,{id:'menu'});runtime.updateIdle(listener,8000);
 assert.equal(runtime.physical.get(original.token),original);assert.equal(original.playheadSeconds,offset);
 assert(sounds.active.has('game'));assert(!sounds.active.has('menu'));assert.equal(runtime.physical.size,1);
 runtime.resumeBuffers();assert.equal(runtime.pool.voices[slot].paused,false);
 const resumed=runtime.drain().filter(e=>e.type==='play'&&e.id===original.token).at(-1);
 assert.equal(resumed.offsetSeconds,offset);assert.equal(resumed.tick,runtime.timeMilliseconds/8);
 runtime.update(listener);assert.equal(original.playheadSeconds,offset+.008);
});
test('pause cancels pending game decode and resumes exactly one source at its retained phase',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);
 a.music={pause(){},play(){return Promise.resolve();}};a.musicGeneration=0;
 let resolve;a.buffer=()=>new Promise(r=>{resolve=r;});
 sounds.play('long',0,{id:'game'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();a.tickNative(listener);a.pauseGameplay();
 resolve({duration:1});await pending;assert.equal(sources.length,0);
 a.buffer=async()=>({duration:1,sampleRate:48000});a.tickIdle(8000);await a.presentNative();assert.equal(sources.length,0);
 a.resumeGameplay();await a.presentNative();assert.equal(sources.length,1);assert.equal(sources[0].offset,.008);
});
test('repeated gameplay pause leaves new UI cues alone and scene replacement releases frozen game owners',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);a.music={pause(){}};a.musicGeneration=0;
 sounds.play('long',0,{id:'game'});a.tickNative(listener);await a.presentNative();const oldSource=sources[0],oldEnded=oldSource.onended;
 a.pauseGameplay();assert.equal(oldSource.stopped,true);assert.equal(a.voices.size,0);
 sounds.play('long',1,{id:'menu'});a.tickIdle(8);await a.presentNative();const menu=voiceFor(a.nativeRuntime,'menu');
 a.pauseGameplay();assert.equal(a.nativeRuntime.pool.voices[menu.physicalSlot].paused,false);assert.equal(a.voices.size,1);
 a.resumeGameplay();await a.presentNative();assert.equal(a.voices.size,2);oldEnded();assert.equal(a.voices.size,2);
 a.pauseGameplay();a.sceneReset();assert.equal(a.gameplayPaused,false);assert.equal(a.nativeRuntime.owners.size,0);
 assert.equal(a.nativeRuntime.physical.size,0);assert.equal(a.voices.size,0);assert.equal(a.nativeHistories.size,0);
});
test('paused physical snapshots stay silent until their explicit buffer resume',()=>{
 const {sounds,runtime}=setup();sounds.play('long',0,{id:'game'});runtime.update(listener);runtime.pauseBuffers();
 const snapshot=runtime.capture();runtime.restore(snapshot);const events=runtime.drain();assert(!events.some(e=>e.type==='play'));
 runtime.resumeBuffers();assert.equal(runtime.drain().filter(e=>e.type==='play').length,1);
});
test('managed presentation refreshes after decoding, does not remix, and keeps device sample rates',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);
 sounds.play('long',0,{id:'one'});a.tickNative(listener);const state=a.nativeRuntime.capture();await a.presentNative();
 assert.equal(sources[0].buffer.sampleRate,96000);assert.equal(sources[0].offset,0);
 for(let i=0;i<5;i++){await a.presentNative();a.spatial(listener);a.volumes({...a.settings});}
 assert.deepEqual(a.nativeRuntime.capture(),state);assert.equal(sources.length,1);
});
test('a decode finishing after logical stop cannot resurrect a physical voice',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('long',0,{id:'one'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();sounds.stop('one',1);resolve({duration:1});await pending;assert.equal(sources.length,0);
});
test('replay epoch blocks a stale decode even when physical token ids are restored',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('long',0,{id:'one'});a.tickNative(listener);const saved=sounds.capture(1),pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();sounds.restore(saved,1);resolve({duration:1});await pending;assert.equal(sources.length,0);
 a.buffer=async()=>({duration:1});await a.presentNative();assert.equal(sources.length,1);
});
test('slow decoding retains the unpresented cue beginning and old ended callbacks cannot end a reused buffer',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('long',0,{id:'one'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();a.tickNative(listener);a.tickNative(listener);resolve({duration:1});await pending;assert.equal(sources[0].offset,0);
 const callback=sources[0].onended;sounds.stop('one',3);a.buffer=async()=>({duration:1});sounds.play('long',3,{id:'one'});a.tickNative(listener);await a.presentNative();callback();
 assert.equal(a.voices.size,1);assert.ok(sounds.active.has('one'));
});
test('hard output stop cancels pending native decode while scene reset retains only native orphans',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('long',0,{id:'one'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();a.stopEffects();resolve({duration:1});await pending;assert.equal(sources.length,0);assert.equal(a.nativeRuntime.physical.size,0);assert.equal(sounds.active.size,0);
});
test('scene reset releases old owner closures and disposing an aborted candidate cannot stop another owner',()=>{
 const {a}=backend(),old=new NativeSoundEvents(assets);a.attachSounds(old);old.getPosition=()=>({oldScene:true});
 old.play('long',0,{id:'orphan',position:[0,0,0],near:10,far:20});a.tickNative(listener);a.tickNative({position:[100,0,0]});
 a.sceneReset();assert.equal(a.nativeRuntime.owners.size,0);assert.equal(old.runtime,null);assert.equal(a.nativeRuntime.physical.size,1);
 const candidate=new NativeSoundEvents(assets),current=new NativeSoundEvents(assets);a.attachSounds(candidate);a.attachSounds(current);
 candidate.play('loop',0,{id:'same'});current.play('loop',0,{id:'same'});candidate.dispose();a.tickNative(listener);
 assert.equal(a.nativeRuntime.owners.size,1);assert.equal(candidate.getPosition,null);assert.ok(current.active.has('same'));
 assert.equal([...a.nativeRuntime.pool.emitters].filter(e=>e.active).length,1);
});
test('a failed audio fetch/decode is evicted so a later scene can retry the same source',async()=>{
 const cache=new Map();let loads=0;
 const load=async()=>{loads++;if(loads===1)throw Object.assign(new Error('aborted'),{name:'AbortError'});return{duration:1,sampleRate:44100};};
 await assert.rejects(cachedAudioBuffer(cache,'/retry.wav',load),{name:'AbortError'});assert.equal(cache.has('/retry.wav'),false);
 assert.equal((await cachedAudioBuffer(cache,'/retry.wav',load)).sampleRate,44100);await cachedAudioBuffer(cache,'/retry.wav',load);assert.equal(loads,2);
});
test('an older rejected buffer load does not evict a replacement cache entry',async()=>{
 const cache=new Map();let reject;
 const pending=cachedAudioBuffer(cache,'/retry.wav',()=>new Promise((_,r)=>{reject=r;}));await Promise.resolve();
 cache.delete('/retry.wav');const replacement=cachedAudioBuffer(cache,'/retry.wav',async()=>({duration:1}));
 reject(new Error('old aborted load'));await assert.rejects(pending);assert.equal(cache.get('/retry.wav'),replacement);await replacement;
});
test('slow decode schedules recorded gain and pitch changes at their source-time offsets',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('loop',0,{id:'loop'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();await Promise.resolve();sounds.volume('loop',.25,1);sounds.pitch('loop',.5,1);a.tickNative(listener);
 resolve({duration:1});await pending;
 const voice=[...a.voices.values()][0];assert.equal(voice.history.updates.at(-1).nativeMixVolume,.25);assert.equal(sources[0].playbackRate.value,.5);
});
test('shipped31.84ms tick cue remains audible when all five lifecycle ticks arrive in one frame',async()=>{
 const tickAsset=JSON.parse(readFileSync(new URL('../public/assets/manifest.json',import.meta.url))).audio.find(a=>a.source==='waves.win/charact/tick.wav');
 async function run(batch){const {a,sources}=backend(),sounds=new NativeSoundEvents([tickAsset]);a.attachSounds(sounds);
  a.buffer=async()=>({duration:tickAsset.duration,sampleRate:tickAsset.sampleRate});sounds.play('charact/tick',0);
  for(let i=0;i<5;i++){a.tickNative(listener);a.context.currentTime=(i+1)*.008;if(!batch)await a.presentNative();}
  await a.presentNative();assert.equal(a.nativeRuntime.physical.size,0);assert.equal(sources.length,1);
  return{offset:sources[0].offset,interval:sources[0].stopTime-sources[0].startTime,rate:sources[0].playbackRate.value};
 }
 const realtime=await run(false),batched=await run(true);
 assert.equal(realtime.offset,0);assert.equal(batched.offset,0);assert.ok(Math.abs(realtime.interval-.032)<1e-10);assert.ok(Math.abs(batched.interval-.032)<1e-10);assert.equal(batched.rate,realtime.rate);
});
test('one failed dynamic sample cannot strand later voices and is retried after bounded backoff',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let attempts=0;
 a.buffer=async url=>{if(url==='/hold0.wav'&&++attempts===1)throw new Error('temporary decode failure');return{duration:1};};
 sounds.play('hold0',0,{id:'first'});sounds.play('hold1',0,{id:'second'});a.tickNative(listener);
 await assert.rejects(a.presentNative(),/temporary decode failure/);assert.equal(sources.length,1);assert.equal(a.nativeRuntime.physical.size,2);
 await a.presentNative();assert.equal(sources.length,1);assert.equal(attempts,1);
 for(let i=0;i<32;i++)a.tickNative(listener);await a.presentNative();assert.equal(sources.length,2);assert.equal(attempts,2);
});
test('scene reset cancels a pending active history but preserves an orphan history for presentation',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});sounds.play('long',0,{id:'active'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();a.tickNative(listener);a.sceneReset();resolve({duration:1});await pending;assert.equal(sources.length,0);
 const next=new NativeSoundEvents(assets);a.attachSounds(next);a.buffer=async()=>({duration:1});next.play('long',0,{id:'orphan',position:[0,0,0],near:10,far:20});
 a.tickNative(listener);a.tickNative({position:[100,0,0]});a.sceneReset();await a.presentNative();assert.equal(sources.length,1);assert.equal(a.nativeRuntime.physical.size,1);
});
test('component replay initializes restored loop gain/pan/rate from saved physical mix without another update',async()=>{
 const {a}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);
 sounds.play('loop',0,{id:'loop',position:[200,0,0],near:100,far:300});sounds.volume('loop',.5,0);sounds.pitch('loop',.5,0);a.tickNative(listener);await a.presentNative();
 const before=[...a.voices.values()][0],mix=[before.left.gain.value,before.right.gain.value,before.source.playbackRate.value],saved=sounds.capture(1);
 sounds.restore(saved,1);await a.presentNative();const after=[...a.voices.values()][0];
 assert.deepEqual([after.left.gain.value,after.right.gain.value,after.source.playbackRate.value],mix);assert.equal(after.history.updates.length,0);
});
test('disposing an aborted owner cancels a positive-duration pending decode while other scenes remain attached',async()=>{
 const {a,sources}=backend(),cancelled=new NativeSoundEvents(assets),current=new NativeSoundEvents(assets);a.attachSounds(cancelled);a.attachSounds(current);let resolve;
 a.buffer=()=>new Promise(r=>{resolve=r;});cancelled.play('long',0,{id:'cancelled'});a.tickNative(listener);const pending=a.presentNative();
 await Promise.resolve();a.tickNative(listener);cancelled.dispose();resolve({duration:1});await pending;
 assert.equal(sources.length,0);assert.equal(a.nativeHistories.size,0);assert.equal(a.nativeRuntime.owners.size,1);assert.equal(a.nativeRuntime.physical.size,0);
});
test('failed completed one-shots are reported then retired instead of accumulating or bursting on recovery',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let attempts=0;
 a.buffer=async()=>{attempts++;throw new Error('missing sample');};
 for(let i=0;i<20;i++){
  sounds.play('short',i*4);a.tickNative(listener);await assert.rejects(a.presentNative(),/missing sample/);
  for(let j=0;j<3;j++){a.tickNative(listener);await a.presentNative();}
 }
 assert.equal(attempts,20);assert.equal(a.nativeHistories.size,0);assert.equal(a.nativeRuntime.physical.size,0);
 a.buffer=async()=>({duration:1});await a.presentNative();assert.equal(sources.length,0);
});
test('failed moving loops keep bounded history and recover at current phase/mix rather than replaying stale automation',async()=>{
 const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);let attempts=0,maxUpdates=0;
 a.buffer=async()=>{attempts++;throw new Error('temporary outage');};sounds.play('loop',0,{id:'loop',position:[100,0,0],near:0,far:500});
 for(let i=0;i<1000;i++){
  sounds.volume('loop',(i%10+1)/10,i);sounds.move('loop',[100+i%40,0,0],i);a.tickNative(listener);
  await a.presentNative().catch(()=>{});
  for(const history of a.nativeHistories.values())maxUpdates=Math.max(maxUpdates,history.updates.length);
 }
 assert.ok(attempts<10);assert.ok(maxUpdates<=1);assert.equal(a.nativeHistories.size,1);
 a.buffer=async()=>({duration:1});for(let i=0;i<250&&sources.length===0;i++){a.tickNative(listener);await a.presentNative();}
 assert.equal(sources.length,1);const physical=[...a.nativeRuntime.physical.values()][0];assert.equal(sources[0].offset,physical.playheadSeconds);
 assert.equal([...a.voices.values()][0].descriptor.nativeMixVolume,physical.volume);
});
