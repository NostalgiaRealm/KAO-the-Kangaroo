import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeSoundEvents,nativeSpatialSound} from '../src/game/sound-events.js';
const read=file=>JSON.parse(fs.readFileSync(new URL('../public/assets/'+file,import.meta.url)));
const assets=read('manifest.json').audio;
const scenes=['level.17','level.18','level.29','level.28','boss.02','boss.03'];

test('native4a8810 starts all six shipped scene ambient zones once, including far virtual loops',()=>{
 for(const id of scenes){
  const scene=read('scenes/'+id+'.json'),sounds=new NativeSoundEvents(assets);
  // Named geometry autoplay is a separate existing producer; this fixture
  // isolates the unchanged shipped zone rows and their actual sample map.
  sounds.setScene({...scene,soundObjects:[]});sounds.startAutoPlay(0);
  const expected=scene.zones.filter(z=>z.sample>=0&&(z.type&0x10));
  const plays=sounds.drain();assert.equal(plays.length,expected.length,id);
  for(const [i,z]of expected.entries()){
   const p=plays[i];assert.equal(p.sample,scene.ambientSamples[z.sample].name.toLowerCase());
   assert.equal(p.loop,true);assert.deepEqual(p.bounds,{min:z.min,max:z.max});assert.equal(p.far,0);
  }
  const listener=scene.spawn.position.map((v,i)=>i===1?Math.fround(v+100):v);
  assert(plays.some(p=>nativeSpatialSound(p,{position:listener}).volume===1),id+' spawn ambience');
  sounds.startAutoPlay(1);assert.equal(sounds.drain().length,0,'no duplicate while live');
  sounds.reset(20);sounds.drain();sounds.startAutoPlay(20);
  assert.equal(sounds.drain().length,expected.length,'full-reset restarts zones');
 }
});

test('type bit0x10 controls automatic zone start; explicit script sound stays available',()=>{
 const sample=assets.find(a=>a.source==='waves.win/a_grecja.wav');assert(sample);
 const bounds={min:[0,0,0],max:[1,1,1]},sounds=new NativeSoundEvents(assets);
 sounds.setScene({soundObjects:[],ambientSamples:[{name:'A_GRECJA'}],zones:[
  {name:'automatic',sample:0,type:0x90,...bounds},{name:'manual',sample:0,type:0,...bounds},
  {name:'silent',sample:-1,type:0x10,...bounds}]});
 sounds.startAutoPlay(0);assert.deepEqual(sounds.drain().map(e=>e.id),['object:z_automatic']);
 sounds.resolveScript({object:'z_manual',method:'vplaysound',args:[1]},()=>1)();
 assert.deepEqual(sounds.drain().map(e=>e.id),['object:z_manual']);
 sounds.resolveScript({object:'z_automatic',method:'vplaysound',args:[0]},()=>2)();
 assert.deepEqual(sounds.drain(),[],'script/autoplay share the active native handle');
});

test('shipped scenery cue uses360/1200 while same animation API retains hero0/100000',()=>{
 const model=read('models/objects/kolyska/output.bin.json'),cue=model.soundEvents[0],sounds=new NativeSoundEvents(assets);
 const state={source:cue.motion,sourceFrame:cue.frame,position:[0,0,-1201]};
 sounds.proxyAnimation('a_kolyska1',model,state,0);
 const proxy=sounds.drain().find(e=>e.type==='play');assert(proxy);
 assert.deepEqual([proxy.near,proxy.far],[360,1200]);assert.equal(nativeSpatialSound(proxy,{position:[0,0,0]}).audible,false);
 sounds.animation('hero',model,state,1);
 const hero=sounds.drain().find(e=>e.type==='play');assert.deepEqual([hero.near,hero.far],[0,100000]);
 assert.equal(nativeSpatialSound(hero,{position:[0,0,0]}).audible,true);
});

test('character sound center matches original43cb50/4161c0/466840 at14 source frames and yaws',async()=>{
 const {nativeEnemySoundPosition}=await import('../src/game/sound-events.js');
 const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/enemy-sound-center-emulated.json',import.meta.url)));
 for(const c of fixture.cases){
  const model={motions:[0,1].map(i=>({name:'motion'+i,frameCount:2,frameBoundsRaw:c.frameBounds.slice(i*2,i*2+2)}))};
  for(const coordinateZ of[1,-1]){
   const actor={id:'source-fixture',model,position:{x:c.position[0],y:c.position[1],z:c.position[2]*coordinateZ},yawIndex:((c.yawUnits>>>3)-4096)&8191,
    scale:9,pitchIndex:100,rollIndex:200,blendFrames:8,visualState:{source:'motion'+c.sourceMotion,sourceFrame:c.sourceFrame,target:'motion'+(1-c.sourceMotion),targetFrame:0}};
   assert.deepEqual(nativeEnemySoundPosition(actor,{coordinateZ}),c.nativePosition.map((v,i)=>i===2?v*coordinateZ:v),JSON.stringify({yaw:c.yawUnits,source:c.sourceMotion,coordinateZ}));
  }
 }
});

test('shipped menu shark splash is outside native character range; hero range remains separate',()=>{
 const model=read('models/charact/rekin-m/output.bin.json'),cue=model.soundEvents.find(e=>e.sample==='charact/splashb');assert(cue);
 const actor={index:2,id:'rekin-m',model,flags:3,yawIndex:0,blendFrames:0,position:{x:3417.5146484375,y:-243,z:-2090.2763671875},
  visualState:{source:cue.motion,sourceFrame:cue.frame,target:cue.motion,targetFrame:cue.frame}};
 const sounds=new NativeSoundEvents(assets);sounds.enemyAnimation(actor,0);
 const event=sounds.drain().find(e=>e.type==='play');assert(event);
 assert.deepEqual([event.near,event.far],[256,1200]);assert.notDeepEqual(event.position,Object.values(actor.position));
 const listener={position:[9358.837890625,1959.2510986328125,723.2879638671875],yawUnits:15770};
 assert.equal(nativeSpatialSound(event,listener).audible,false,'actual old-xk menu camera cannot hear distant shark');
 assert.equal(nativeSpatialSound({...event,near:0,far:100000},listener).audible,true,'regression reproduces old range leak');
 sounds.animation('hero',model,{source:cue.motion,sourceFrame:cue.frame,position:actor.position},1);
 assert.deepEqual(sounds.drain().filter(e=>e.type==='play').map(e=>[e.near,e.far]),[[0,100000]]);
});
