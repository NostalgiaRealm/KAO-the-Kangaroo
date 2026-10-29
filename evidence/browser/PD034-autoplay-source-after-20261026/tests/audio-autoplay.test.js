import test from 'node:test';
import assert from 'node:assert/strict';
import {GameAudio} from '../src/audio.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';

const policy=()=>Object.assign(new Error('Browser permission required'),{name:'NotAllowedError'});
const listener={position:[0,0,0],yawUnits:0};
function backend(state='suspended'){
  const calls=[],sources=[],a=Object.create(GameAudio.prototype);
  const param=()=>({value:1,cancelScheduledValues(){},setValueAtTime(value){this.value=value;}});
  const node=()=>({gain:param(),playbackRate:param(),connect(){},disconnect(){},stop(when){this.stopTime=when;},start(when,offset){this.startTime=when;this.offset=offset;}});
  Object.assign(a,{settings:{masterVolume:1,effectsVolume:1,musicVolume:1},musicGeneration:0,generation:0,track:null,buffers:new Map(),voices:new Map(),music:{pause(){calls.push('pause music');},play(){calls.push('play music');return Promise.resolve();}},
    context:{state,currentTime:0,destination:{},resume(){calls.push('resume');this.state='running';return Promise.resolve();},suspend(){calls.push('suspend');this.state='suspended';return Promise.resolve();},createBufferSource(){const source=node();sources.push(source);return source;},createGain:node,createChannelSplitter:node,createChannelMerger:node}});
  return{a,calls,sources};
}
test('pre-gesture resume never waits for a permission-pending AudioContext and music policy refusal is nonfatal',async()=>{
  const {a,calls}=backend();a.context.resume=()=>{calls.push('resume');return new Promise(()=>{});};a.track='/intro.wav';a.music.play=()=>Promise.reject(policy());
  await a.resume();assert.deepEqual(calls,[]);assert.equal(a.musicBlocked,true);assert.equal(a.audioUnlocked,undefined);assert.equal(a.outputPaused,false);
});
test('prepare can create a suspended device-rate context without requesting permission',async t=>{
  const original=globalThis.AudioContext,constructed=[];t.after(()=>{if(original===undefined)delete globalThis.AudioContext;else globalThis.AudioContext=original;});
  globalThis.AudioContext=class{constructor(...args){constructed.push(args);this.state='suspended';this.sampleRate=96000;}resume(){throw new Error('Preparation must not request activation');}};
  const a=Object.create(GameAudio.prototype),decoded={duration:3};a.buffers=new Map([['/prepared',Promise.resolve(decoded)]]);
  await a.prepare(['/prepared','/prepared']);assert.deepEqual(constructed,[[]]);assert.equal(a.context.sampleRate,96000);assert.equal(await a.buffer('/prepared'),decoded);
});
test('trusted unlock starts context and eligible music within the same synchronous activation',async()=>{
  const {a,calls}=backend();a.track='/intro.wav';let resolve;a.context.resume=()=>{calls.push('resume');return new Promise(ok=>{resolve=()=>{a.context.state='running';ok();};});};
  const pending=a.unlock();assert.deepEqual(calls,['resume','play music']);assert.equal(a.audioUnlocked,undefined);resolve();await pending;assert.equal(a.audioUnlocked,true);
});
test('trusted events do not restart focus-paused music and focus loss during unlock remains suspended',async()=>{
  const {a,calls}=backend();a.track='/intro.wav';a.pause();await a.unlock();assert(!calls.includes('play music'));assert.equal(a.context.state,'suspended');
  await a.resume();assert.equal(a.context.state,'running');assert.equal(calls.filter(v=>v==='play music').length,1);
  let resolve;a.context.state='suspended';a.context.resume=()=>new Promise(ok=>{resolve=()=>{a.context.state='running';ok();};});
  const pending=a.unlock();a.pause();resolve();await pending;assert.equal(a.context.state,'suspended');
});
test('music policy block is retried on unlock but unsupported media remains an error',async()=>{
  const {a}=backend();a.track='/intro.wav';a.music.play=()=>Promise.reject(policy());await a.playCurrentMusic();assert.equal(a.musicBlocked,true);
  a.music.play=()=>Promise.resolve();await a.unlock();assert.equal(a.musicBlocked,false);
  const error=Object.assign(new Error('Bad media'),{name:'NotSupportedError'});a.music.play=()=>Promise.reject(error);await assert.rejects(a.playCurrentMusic(),error);
});
const assets=[{source:'waves.win/short.wav',url:'/short.wav',duration:.024,loop:false},{source:'waves.win/loop.wav',url:'/loop.wav',duration:1,loop:true}];
test('locked intro histories retain current native phase without a backlog; post-unlock short cues remain lossless',async()=>{
  const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);a.buffer=async()=>({duration:1});
  sounds.play('short',0,{id:'expired'});sounds.play('loop',0,{id:'loop'});
  for(let i=0;i<12;i++){a.tickNative(listener);await a.presentNative();}
  assert.equal(sources.length,0);assert.equal(a.nativeHistories.size,1);const live=[...a.nativeRuntime.physical.values()][0];assert.equal(live.descriptor.logicalId,'loop');
  const phase=live.playheadSeconds;await a.unlock();await a.presentNative();assert.equal(sources.length,1);assert.equal(sources[0].offset,phase);
  sounds.play('short',12,{id:'after'});for(let i=0;i<5;i++)a.tickNative(listener);
  await a.presentNative();assert.equal(sources.length,2,'A post-unlock cue entirely inside a catch-up batch is still presented');assert.equal(sources[1].offset,0);
});
test('unlock trims the final unseen locked interval and does not revive paused native voices',async()=>{
  const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);a.buffer=async()=>({duration:1});
  sounds.play('short',0,{id:'expired'});sounds.play('loop',0,{id:'paused'});a.tickNative(listener);await a.presentNative();
  for(let i=0;i<5;i++)a.tickNative(listener);a.nativeRuntime.pauseBuffers();await a.unlock();await a.presentNative();assert.equal(sources.length,0);
  a.nativeRuntime.resumeBuffers();await a.presentNative();assert.equal(sources.length,1);
});
test('unlock before the first display still drops expired pre-permission cues and retains the live phase',async()=>{
  const {a,sources}=backend(),sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);a.buffer=async()=>({duration:1});
  sounds.play('short',0,{id:'expired'});sounds.play('loop',0,{id:'loop'});for(let i=0;i<12;i++)a.tickNative(listener);
  const phase=[...a.nativeRuntime.physical.values()][0].playheadSeconds;
  await a.unlock();await a.presentNative();assert.equal(sources.length,1);assert.equal(sources[0].offset,phase);
});
test('already-running contexts and legacy state-less backends preserve first catch-up cues',async()=>{
  for(const state of ['running',undefined]){
    const {a,sources}=backend(state);if(state===undefined)delete a.context.state;
    const sounds=new NativeSoundEvents(assets);a.attachSounds(sounds);a.buffer=async()=>({duration:1});
    sounds.play('short',0);for(let i=0;i<5;i++)a.tickNative(listener);await a.presentNative();assert.equal(sources.length,1);
  }
});
