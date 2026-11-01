import test from 'node:test';import assert from 'node:assert/strict';
import {GameAudio} from '../src/audio.js';
test('audio output follows the browser device rate without a reference-rate constraint',async()=>{
 const original=globalThis.AudioContext,calls=[];
 try{globalThis.AudioContext=class{constructor(...args){calls.push(args);this.sampleRate=96000;this.state='suspended';}async resume(){this.state='running';}};
  const a=Object.create(GameAudio.prototype);a.context=null;await a.unlock();await a.unlock();assert.deepEqual(calls,[[]]);assert.equal(a.context.sampleRate,96000);assert.equal(a.context.state,'running');
 }finally{if(original===undefined)delete globalThis.AudioContext;else globalThis.AudioContext=original;}
});
function backend(){const a=Object.create(GameAudio.prototype);let reject;a.musicGeneration=0;a.music={play:()=>new Promise((_,r)=>{reject=r;}),pause(){}};return {a,cancel:()=>reject(Object.assign(new Error('cancelled'),{name:'AbortError'}))};}
test('intentional pause cancels a pending music play without reporting a load failure',async()=>{const {a,cancel}=backend();const pending=a.playCurrentMusic();a.pause();cancel();await pending;});
test('music playback errors other than an interruption remain visible',async()=>{const a=Object.create(GameAudio.prototype);a.musicGeneration=0;a.music={play:()=>Promise.reject(Object.assign(new Error('bad file'),{name:'NotSupportedError'})),pause(){}};await assert.rejects(a.playCurrentMusic(),{name:'NotSupportedError'});});
const interrupted=()=>Object.assign(new Error('aborted'),{name:'AbortError'});
test('PD156: an outside interruption of wanted music is retried and never fails the caller',async()=>{
 const a=Object.create(GameAudio.prototype);let plays=0;a.musicGeneration=0;a.music={paused:true,pause(){},play(){plays++;if(plays===1)return Promise.reject(interrupted());a.music.paused=false;return Promise.resolve();}};
 await a.playCurrentMusic();assert.equal(plays,2);assert.equal(a.music.paused,false);assert.equal(a.musicBlocked,false);
 const always=Object.create(GameAudio.prototype);let tries=0;always.musicGeneration=0;always.music={paused:true,pause(){},play(){tries++;return Promise.reject(interrupted());}};
 await always.playCurrentMusic();assert.equal(tries,2,'a second interruption gives up quietly');
});
test('PD156: no retry when the game moved on or the music is already playing',async()=>{
 const a=Object.create(GameAudio.prototype);let plays=0,reject;a.musicGeneration=0;a.music={paused:true,pause(){},play(){plays++;return new Promise((_,r)=>{reject=r;});}};
 const pending=a.playCurrentMusic();a.musicGeneration++;reject(interrupted());await pending;assert.equal(plays,1);
 const playing=Object.create(GameAudio.prototype);let calls=0;playing.musicGeneration=0;playing.music={paused:false,pause(){},play(){calls++;return Promise.reject(interrupted());}};
 await playing.playCurrentMusic();assert.equal(calls,1);
});

test('browser backend applies moving sound ranges and pitch to an active source',async()=>{
 const a=Object.create(GameAudio.prototype),voice={descriptor:{},source:{playbackRate:{value:1}}};a.generation=0;a.voices=new Map([['bomb',voice]]);a.spatial=()=>{};
 await a.dispatch([{type:'update',id:'bomb',position:[1,2,3],near:128,far:2000,playbackRate:.75,pan:.1}],40,{});
 assert.equal(voice.source.playbackRate.value,.75);assert.deepEqual(voice.descriptor.position,[1,2,3]);assert.equal(voice.descriptor.near,128);assert.equal(voice.descriptor.far,2000);assert.equal(voice.descriptor.pan,.1);
});

test('prepared film music can remain stopped after focus loss',async()=>{
 const a=Object.create(GameAudio.prototype);let plays=0;a.musicGeneration=0;a.track='/assets/audio/80.wav';a.settings={};
 a.music={pause(){},play(){plays++;return Promise.resolve();}};a.volumes=()=>{};
 await a.playMusic('/assets/audio/80.wav',{start:false});assert.equal(a.track,'/assets/audio/80.wav');assert.equal(plays,0);
 await a.playCurrentMusic();assert.equal(plays,1);
});
test('game pause keeps music held through submenu resume except explicit music-row preview',async()=>{
 const a=Object.create(GameAudio.prototype);let plays=0,stops=0,suspends=0,resumes=0;
 Object.assign(a,{musicGeneration:0,track:'/track1.wav',music:{currentTime:7.5,pause(){stops++;},play(){plays++;return Promise.resolve();}},context:{suspend(){suspends++;return Promise.resolve();},resume(){resumes++;return Promise.resolve();}}});
 a.pauseGameplay();assert.equal(suspends,0,'Manual pause permits new UI sounds');assert.equal(a.music.currentTime,7.5);
 await a.resume();assert.equal(plays,0,'Opening a submenu must not restart music');assert.equal(resumes,1);
 await a.previewPausedMusic(true);assert.equal(plays,1);a.music.currentTime=8.5;
 await a.previewPausedMusic(false);assert.equal(a.music.currentTime,8.5);assert.equal(plays,1);
 a.pause();assert.equal(suspends,1,'Focus loss suspends every output');
 a.resumeGameplay();await a.resume();assert.equal(plays,2);assert.equal(a.music.currentTime,8.5);assert(stops>=3);
});
