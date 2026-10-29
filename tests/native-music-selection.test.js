import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {GameAudio,nativeMusicURL,nativeMusicTrack,nativeMusicLoops} from '../src/audio.js';

const manifest=JSON.parse(fs.readFileSync(new URL('../public/assets/manifest.json',import.meta.url),'utf8'));
const scenes=new URL('../public/assets/scenes/',import.meta.url);
const sceneTracks=fs.readdirSync(scenes).filter(n=>n.endsWith('.json')).map(n=>[n,fs.readFileSync(new URL(n,scenes),'utf8').match(/"sound_track":"(\d+)"/)?.[1]]).filter(([,t])=>t!==undefined);

//45d22f-45d241: CMP ESI,1000; JLE; IDIV 1000; SUB ESI,EDX.
test('45d210 reduces tracks above 1000 to the lower thousand',()=>{
  for(const [input,expected]of [[1,1],[999,999],[1000,1000],[1001,1000],[1005,1000],[2002,2000],[3001,3000],[4002,4000],[5003,5000],[80,80]])assert.equal(nativeMusicTrack(input),expected);
});
test('every shipped scene track selects a shipped stream',()=>{
  const bonus=sceneTracks.filter(([,t])=>+t>1000&&+t%1000);
  assert.equal(bonus.length,14);
  for(const [scene,track]of sceneTracks)assert.ok(nativeMusicURL(manifest,+track),`${scene} track ${track}`);
  assert.match(nativeMusicURL(manifest,1003),/\/1000\.adp\.wav$/);assert.match(nativeMusicURL(manifest,5002),/\/5000\.adp\.wav$/);
});
//45d2a0 passes loop=0 to406b00 only for tracks 80 and 81.
test('film tracks 80 and 81 do not loop; level tracks do',()=>{
  assert.equal(nativeMusicLoops(80),false);assert.equal(nativeMusicLoops(81),false);
  for(const track of [1,31,100,101,1000,5000])assert.equal(nativeMusicLoops(track),true);
});
function backend(track){const a=Object.create(GameAudio.prototype);let plays=0;Object.assign(a,{musicGeneration:0,settings:{},volumes(){},track,music:{currentTime:12.5,loop:true,src:'',pause(){},play(){plays++;return Promise.resolve();}}});return {a,plays:()=>plays};}
//44a96f and44abcc call45d2a0, whose406b00 rewinds to sample0.
test('a scene load of the open track rewinds it; retry rewinds without pausing',async()=>{
  const {a,plays}=backend('/assets/audio/waves.win/stracks/5.adp.wav');
  await a.playMusic('/assets/audio/waves.win/stracks/5.adp.wav',{restart:true,loop:true});
  assert.equal(a.music.currentTime,0);assert.equal(plays(),1);
  a.music.currentTime=30;a.restartMusic();assert.equal(a.music.currentTime,0);assert.equal(plays(),1);
  a.track='/assets/audio/waves.win/stracks/80.adp.wav';await a.playMusic(a.track,{restart:true,loop:false});assert.equal(a.music.loop,false);
});
test('ordinary playMusic keeps the position of an already-open track',async()=>{
  const {a}=backend('/t.wav');await a.playMusic('/t.wav');assert.equal(a.music.currentTime,12.5);assert.equal(a.music.loop,true);
});
