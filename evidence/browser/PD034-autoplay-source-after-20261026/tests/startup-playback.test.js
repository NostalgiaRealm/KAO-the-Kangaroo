import test from 'node:test';
import assert from 'node:assert/strict';
import {StartupVideoPlayback,installStartupAudioUnlock} from '../src/platform/startup-playback.js';

const policy=()=>Object.assign(new Error('Browser permission required'),{name:'NotAllowedError'});
const deferred=()=>{let resolve,reject;const promise=new Promise((a,b)=>{resolve=a;reject=b;});return{promise,resolve,reject};};
function movie(play=()=>Promise.resolve(),options={}){
  const calls=[],element={muted:true,ended:false,paused:true,play(){calls.push(this.muted);return play.call(this);},pause(){this.paused=true;this.pauses=(this.pauses??0)+1;}};
  return{element,calls,control:new StartupVideoPlayback(element,options)};
}
test('startup attempts audible playback without a gate and preserves normal progression ownership',async()=>{
  const f=movie();assert.equal(await f.control.play(),'playing');assert.deepEqual(f.calls,[false]);assert.equal(f.element.muted,false);
  assert.equal(f.element.onended,undefined,'Main retains the ended handler and movie sequencing');
});
test('only browser policy rejection falls back to muted autoplay and a trusted retry restores sound',async()=>{
  const muted=[],f=movie(function(){return this.muted?Promise.resolve():Promise.reject(policy());},{onMuted:value=>muted.push(value)});
  assert.equal(await f.control.play(),'playing');assert.deepEqual(f.calls,[false,true]);assert.deepEqual(muted,[false,true]);
  f.element.play=function(){f.calls.push(this.muted);return Promise.resolve();};
  assert.equal(await f.control.unlock(),'playing');assert.equal(f.element.muted,false);
});
test('a second policy refusal is a nonfatal blocked movie, while actual media errors reject',async()=>{
  const blocked=movie(()=>Promise.reject(policy()));assert.equal(await blocked.control.play(),'blocked');assert.deepEqual(blocked.calls,[false,true]);
  const error=Object.assign(new Error('Unsupported video'),{name:'NotSupportedError'}),bad=movie(()=>Promise.reject(error));
  await assert.rejects(bad.control.play(),error);assert.deepEqual(bad.calls,[false]);
  let calls=0;const badFallback=movie(()=>Promise.reject(++calls===1?policy():error));await assert.rejects(badFallback.control.play(),error);
});
test('disposed or replaced movie promises cannot mute or start the next movie',async()=>{
  for(const dispose of [true,false]){
    let current=true;const pending=deferred(),f=movie(()=>pending.promise,{isCurrent:()=>current});
    const result=f.control.play();if(dispose)f.control.dispose();else current=false;
    f.element.muted=false;pending.reject(policy());assert.equal(await result,'cancelled');assert.deepEqual(f.calls,[false]);assert.equal(f.element.muted,false);
    assert.equal(await f.control.unlock(),'cancelled');
  }
});
test('focus pause cancels pending autoplay and unrelated unlock cannot resume a paused movie',async()=>{
  let permitted=true;const pending=deferred(),f=movie(()=>pending.promise,{canPlay:()=>permitted});
  const result=f.control.play();permitted=false;f.control.pause();pending.resolve();assert.equal(await result,'cancelled');
  assert.equal(f.element.pauses,1);assert.equal(await f.control.unlock(),'cancelled');assert.equal(f.calls.length,1);
  permitted=true;f.element.play=()=>Promise.resolve();assert.equal(await f.control.play(),'playing');
});
test('focus loss while a play promise succeeds pauses only its current movie',async()=>{
  let permitted=true;const pending=deferred(),f=movie(()=>pending.promise,{canPlay:()=>permitted});
  const result=f.control.play();permitted=false;pending.resolve();assert.equal(await result,'cancelled');assert.equal(f.element.pauses,1);
});
test('a trusted audible retry invalidates an older pending muted fallback',async()=>{
  const old=deferred();let count=0;const f=movie(()=>++count===1?old.promise:Promise.resolve());
  const initial=f.control.play();assert.equal(await f.control.unlock(),'playing');old.reject(policy());assert.equal(await initial,'cancelled');
  assert.deepEqual(f.calls,[false,false]);assert.equal(f.element.muted,false);
});
test('ended media cannot restart through an unrelated trusted gesture',async()=>{
  const f=movie();f.element.ended=true;assert.equal(await f.control.unlock(),'cancelled');assert.equal(f.calls.length,0);
});
function targetFixture(){
  const listeners=new Map(),removed=[];
  return{listeners,removed,target:{addEventListener(type,handler,capture){listeners.set(type,{handler,capture});},removeEventListener(type,handler,capture){removed.push([type,handler,capture]);listeners.delete(type);}},
    fire(type,extra={}){listeners.get(type)?.handler({type,isTrusted:true,repeat:false,...extra});}};
}
test('trusted capture starts audio and video synchronously without consuming hold-to-skip input',async()=>{
  const f=targetFixture(),calls=[],audio=deferred();const dispose=installStartupAudioUnlock({target:f.target,document:{hidden:false},unlockAudio:()=>{calls.push('audio');return audio.promise;},getVideo:()=>({unlock(){calls.push('video');}})});
  f.fire('keydown',{code:'KeyE'});assert.deepEqual(calls,['audio','video']);assert([...f.listeners.values()].every(row=>row.capture===true));
  audio.resolve();await Promise.resolve();dispose();assert.equal(f.listeners.size,0);assert.equal(f.removed.length,3);
});
test('untrusted, hidden and repeated events cannot unlock media; each trusted pointer type can',()=>{
  const f=targetFixture(),document={hidden:false};let calls=0;
  installStartupAudioUnlock({target:f.target,document,unlockAudio:()=>calls++});
  f.fire('keydown',{isTrusted:false});f.fire('keydown',{repeat:true});document.hidden=true;f.fire('pointerdown');assert.equal(calls,0);
  document.hidden=false;f.fire('pointerdown');f.fire('pointerup');assert.equal(calls,2);
});
test('one synchronous or asynchronous unlock error does not prevent the other media attempt',async()=>{
  const f=targetFixture(),errors=[],error=new Error('Audio failure');let videos=0;
  installStartupAudioUnlock({target:f.target,document:{hidden:false},unlockAudio:()=>{throw error;},getVideo:()=>({unlock(){videos++;return Promise.reject(new Error('Video failure'));}}),onError:e=>errors.push(e)});
  f.fire('keydown');assert.equal(videos,1);await Promise.resolve();assert.equal(errors.length,2);assert.equal(errors[0],error);
});
