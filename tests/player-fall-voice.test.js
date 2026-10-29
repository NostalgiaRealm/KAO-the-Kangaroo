import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayerFallVoice} from '../src/game/player-fall-voice.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeSoundRuntime} from '../src/game/sound-runtime.js';
import {NativePlayer} from '../src/game/player.js';
import {nativePlayerCameraTarget} from '../src/game/camera.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';

const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/camera-kill-zones-emulated.json',import.meta.url)));
const assets=[evidence.fallSoundAsset];
const player=()=>({position:{x:0,y:0,z:0},health:100,tick:1000,config:{FallAni:'fly'},animation:'fly',sourceAnimation:'stop',cameraKill2Latched:false});
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
const definition=fs.readFileSync(new URL('../public/assets/text/charact/denis.win/anim3.def',import.meta.url),'utf8');

test('13 original player-prefix branches match fall voice play/update/stop and attempt state',()=>{
  for(const c of evidence.voices){
    const p=player();Object.assign(p,{health:c.health??100,enabled:c.enabled??1,
      animation:c.target===7?'fly':'stop',sourceAnimation:c.source===7?'fly':'stop',cameraKill2Latched:!!c.kill2});
    const calls=[],sounds=new NativeSoundEvents(assets),play=sounds.play.bind(sounds),move=sounds.move.bind(sounds),stop=sounds.stop.bind(sounds);
    sounds.play=(sample,tick,options)=>{calls.push({event:'voice-play',position:Object.values(options.position),near:options.near,far:options.far});return c.soundDisabled?null:play(sample,tick,options);};
    sounds.move=(id,position,tick,options)=>{calls.push({event:'voice-update',position:Object.values(position)});move(id,position,tick,options);};
    sounds.stop=(id,tick)=>{calls.push({event:'voice-stop'});stop(id,tick);};
    const voice=new NativePlayerFallVoice(p,{sounds,sea:{enabled:!!c.sea,height:10}});
    voice.attempted=!!c.voiceStarted;
    if(c.voiceActive)voice.handle=play('engine/fall',999,{position:p.position,near:512,far:1024});
    voice.update();
    const expected=c.native.events.filter(e=>e.event.startsWith('voice-')).map(e=>({event:e.event,
      ...(e.position?{position:e.position}:{}),...(e.event==='voice-play'?{near:e.near,far:e.far}:{})}));
    assert.deepEqual(calls,expected,c.name);assert.equal(Number(voice.active),c.native.voiceActive,c.name);
    assert.equal(Number(voice.attempted),c.native.voiceStarted,c.name);
  }
});

test('active emitter survives suppression/reset and completion prevents replay until target exit',()=>{
  const p=player(),sounds=new NativeSoundEvents(assets),runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);
  const voice=new NativePlayerFallVoice(p,{sounds}),listener={position:[0,0,0],yawUnits:0};
  voice.update();const handle=voice.handle;assert.ok(voice.active);assert.equal(runtime.pool.ids.size,1);
  runtime.update(listener,8);assert.equal(runtime.physical.size,1);
  p.cameraKill2Latched=true;p.animation='stop';p.position.x=100;voice.update(1001);
  assert.ok(voice.active);assert.deepEqual(sounds.active.get(handle).position,{x:0,y:0,z:0});
  voice.reset();assert.equal(voice.attempted,false);assert.equal(voice.handle,handle);assert.ok(voice.active);
  p.cameraKill2Latched=false;p.animation='fly';voice.update(1002);
  assert.deepEqual(sounds.active.get(handle).position,[100,0,0]);assert.equal(voice.attempted,false);
  // Source reset keeps a playing voice but clears only its one-attempt latch.
  // For completion behavior start a fresh flight, as in the native fixture.
  p.animation='stop';voice.update(1003);assert.equal(voice.active,false);
  p.animation='fly';voice.update(1004);const completedHandle=voice.handle;
  runtime.update(listener,8);
  for(let i=0;i<260;i++)runtime.update(listener,8);
  assert.equal(voice.active,false);assert.equal(runtime.pool.ids.size,0);
  voice.update(1265);assert.equal(voice.handle,completedHandle);assert.equal(runtime.pool.ids.size,0);
  p.animation='stop';voice.update(1266);p.animation='fly';voice.update(1267);
  assert.ok(voice.active);assert.notEqual(voice.handle,completedHandle);
});

test('sea admission is strict and active cue updates without repeating sea admission',()=>{
  const p=player(),sounds=new NativeSoundEvents(assets),sea={enabled:true,active:true,height:0};
  const voice=new NativePlayerFallVoice(p,{sounds,sea});
  p.position.y=-1;voice.update();assert.equal(voice.attempted,false);assert.equal(voice.active,false);
  p.position.y=0;voice.update();assert.ok(voice.active);const handle=voice.handle;
  p.position.y=-1;voice.update();assert.equal(voice.handle,handle);assert.deepEqual(sounds.active.get(handle).position,[0,-1,0]);
  const snapshot=voice.capture();voice.reset();voice.restore(snapshot);assert.deepEqual(voice.capture(),snapshot);
  snapshot.attempted=false;assert.equal(voice.attempted,true);
});

test('actual player prefix then camera policy matches nine original dispatch voice/latch decisions',()=>{
  for(const trace of evidence.dispatches){
    const c=trace.initial,p=new NativePlayer(model,definition,{initialAnimation:c.target===7?'fly':'stop'});
    p.sourceAnimation=c.source===7?'fly':'stop';p.tick=1000;
    const sounds=new NativeSoundEvents(assets),voice=new NativePlayerFallVoice(p,{sounds});
    for(const row of trace.rows){
      p.update({held:new Set()},{move:(from,to)=>({position:{...from},floorQueryFound:!!(c.floorFound??1),floorHeight:(c.floorFound??1)?0:null})});
      const policy=nativePlayerCameraTarget(p,c.zones??[],60,200);
      const commands=sounds.drain().map(e=>`voice-${e.type==='play'?'play':e.type==='update'?'update':'stop'}`);
      assert.deepEqual(commands,row.native.events.filter(e=>e.event.startsWith('voice-')).map(e=>e.event),`${trace.name}:${row.tick}`);
      assert.equal(Number(p.cameraKillLatched),row.native.kill);
      assert.equal(Number(p.cameraKill2Latched),row.native.kill2);
      assert.equal(Number(voice.active),row.native.voiceActive);assert.equal(Number(voice.attempted),row.native.voiceStarted);
      assert.equal(policy.allowEndpointSearch,row.native.events.some(e=>e.event==='candidate-search'));
    }
  }
});

test('real native player archive reset clears attempt while sound owner retains the active cue',()=>{
  const p=new NativePlayer(model,definition,{initialAnimation:'fly'}),sounds=new NativeSoundEvents(assets);
  const voice=new NativePlayerFallVoice(p,{sounds});voice.update();
  const handle=voice.handle,saved=captureNativePlayerArchive(p);sounds.drain();
  p.cameraKill2Latched=true;restoreNativePlayerArchive(p,saved);
  assert.equal(p.cameraKill2Latched,false);assert.equal(voice.attempted,false);
  assert.equal(voice.handle,handle);assert.ok(voice.active);assert.deepEqual(sounds.drain(),[]);
});
