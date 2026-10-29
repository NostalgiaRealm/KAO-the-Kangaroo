import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {GameAudio,nativeMusicGain} from '../src/audio.js';
import {nativeEffectGain} from '../src/game/sound-events.js';
const native=JSON.parse(fs.readFileSync(new URL('../evidence/native/music-gain-emulated.json',import.meta.url)));
const host=JSON.parse(fs.readFileSync(new URL('../evidence/native/music-gain-host-x87.json',import.meta.url)));
test('music slider matches original DirectSound dB at every hundredth, including host x87 unity',()=>{
 assert.equal(native.binarySha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
 assert.equal(host.cases.length,101);assert.equal(native.cases.length,101);
 for(const row of host.cases){
  const expected=10**(row.hundredthDb/2000);assert.equal(nativeMusicGain(row.slider),expected,`slider ${row.slider}`);
  if(row.slider<1){const source=native.cases.find(x=>x.slider===row.slider);assert.equal(source.nativeCalls.length,2);assert(source.nativeCalls.every(x=>x.hundredthDb===row.hundredthDb));}
 }
 assert.equal(nativeMusicGain(1),1);assert.equal(nativeMusicGain(0),.00001);
});
test('music and effects retain distinct native curves; half music is not linear amplitude',()=>{
 assert.equal(nativeMusicGain(.5),.130767553892022);
 assert.notEqual(nativeMusicGain(.5),.5);
 assert.notEqual(nativeMusicGain(.5),nativeEffectGain(.5));
});
test('backend applies native music gain once, preserves explicit mute and master attenuation',()=>{
 const a=Object.create(GameAudio.prototype);a.music={};let updates=0;a.spatial=()=>updates++;
 const settings={masterVolume:1,musicVolume:.5,effectsVolume:1};a.volumes(settings);
 assert.equal(a.music.volume,nativeMusicGain(.5));assert.equal(a.settings,settings);
 a.volumes({...settings,masterVolume:.25});assert.equal(a.music.volume,nativeMusicGain(.5)*.25);
 a.volumes({...settings,musicVolume:0});assert.equal(a.music.volume,0);
 a.volumes({...settings,masterVolume:0});assert.equal(a.music.volume,0);
 a.volumes({...settings,musicVolume:1});assert.equal(a.music.volume,1);assert.equal(updates,5);
});
