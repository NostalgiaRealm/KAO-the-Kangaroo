import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {nativeSoundCopyCount,nativeSpatialSound,nativeEffectGain} from '../src/game/sound-events.js';
import {GameAudio} from '../src/audio.js';
const fixture=JSON.parse(readFileSync(new URL('../evidence/native/sound-spatial-emulated.json',import.meta.url)));
const xyz=p=>p.map((v,i)=>Math.fround(i===2?-v:v));
function descriptor(c){
 const sound={sample:3,near:c.near??100,far:c.far??300,fade:c.fade??1,volume:c.volume??1};
 if(c.flags&2)return sound;
 if(c.flags&1){const min=c.min??[-1,-1,-1],max=c.max??[1,1,1];return {...sound,bounds:{min:[min[0],min[1],-max[2]],max:[max[0],max[1],-min[2]]}};}
 return {...sound,position:xyz(c.position??[0,0,200])};
}
const listener=c=>({position:xyz(c.listener??[0,0,0]),yawUnits:c.yaw??0});
test('point/nonpositional/zone falloff and full physical-table copy counts match85 original calls',()=>{
 for(const c of fixture.spatial){
  const voices=(c.voices??[]).map(v=>({...v,sample:v.sample??3}));
  const copies=nativeSoundCopyCount(voices,3),result=nativeSpatialSound(descriptor(c),listener(c),copies);
  // Native49f060 is called only after audibility in actual playback. Outside
  // its radius it may return negative; browser's explicit silence is retained.
  assert.ok(Math.abs(result.volume-Math.max(0,c.native.spatialVolume))<=1e-7,JSON.stringify(c));
  if(copies<7||c.physical!==-1)assert.equal(result.audible,c.native.admitted);
 }
});
test('source32-slot scan includes self/lastslot and uses allocation plus strict double0.1 threshold',()=>{
 assert.equal(nativeSoundCopyCount([{sample:3,volume:Math.fround(.1)}],3),1);
 assert.equal(nativeSoundCopyCount([{sample:3,volume:.09999999}],3),0);
 assert.equal(nativeSoundCopyCount([{sample:3,volume:1,allocated:false}],3),0);
 assert.equal(nativeSoundCopyCount([{sample:3,volume:1,playing:false}],3),1);
 assert.equal(nativeSoundCopyCount(Array.from({length:32},(_,i)=>({sample:3,volume:i===31?1:0})),3),1);
 assert.equal(nativeSoundCopyCount(Array.from({length:33},(_,i)=>({sample:3,volume:i===32?1:0})),3),0);
});
test('per-emitter user volume follows spatial fade in54 original49f750+49f880 updates',()=>{
 for(const c of fixture.updates){
  const result=nativeSpatialSound(descriptor({...c,fade:c.native.fade}),listener(c),c.previousVolume>.1?1:0);
  const output=c.native.calls.find(v=>v.volume!==undefined);
  assert.ok(output);assert.ok(Math.abs(Math.fround(result.volume)-output.volume)<=3e-8,JSON.stringify(c));
  assert.equal(c.native.storedVolume,Math.fround(c.volume));
 }
 assert.equal(nativeSpatialSound({volume:.25,bounds:{min:[-1,-1,-1],max:[1,1,1]},far:300},{position:[501,0,0]}).volume,.125);
});
test('native nonlinear gain agrees with48 finite original DirectSound volume outputs',()=>{
 for(const c of fixture.gains){
  const hundredthDb=Math.round(Math.log10(nativeEffectGain(c.slider,c.volume))*2000)||0;
  assert.equal(hundredthDb,c.native.hundredthDb,JSON.stringify(c));
 }
});
test('browser mixer matches sequential previous-volume counting across16 original update batches',()=>{
 for(const c of fixture.sequences){
  const a=Object.create(GameAudio.prototype);a.settings={masterVolume:1,effectsVolume:1};a.voices=new Map();
  for(let i=0;i<c.volumes.length;i++)a.voices.set(i,{descriptor:{sample:3,position:[0,0,0],near:100,far:300,volume:Math.fround(c.volumes[i])},nativeState:{sample:3,volume:Math.fround(c.previous[i]),allocated:true},left:{gain:{}},right:{gain:{}}});
  for(const step of c.native){
   a.spatial({position:[0,0,0],yawUnits:0});
   for(const row of step){const voice=a.voices.get(row.slot);assert.ok(Math.abs(voice.nativeState.volume-row.volume)<=6e-8);assert.equal(voice.left.gain.value,voice.right.gain.value);}
  }
 }
});

test('unity-gain exceptional x87 path still passes zero hundredth-dB in the original low32 argument',()=>{
 const host=JSON.parse(readFileSync(new URL('../evidence/native/sound-gain-host-x87.json',import.meta.url)));
 for(const c of host.cases)assert.equal(Math.round(Math.log10(nativeEffectGain(1,c.volume))*2000)||0,c.setVolumeInt32);
});
