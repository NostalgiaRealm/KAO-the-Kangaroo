import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {isDeepStrictEqual} from 'node:util';
import {NativePlayerActionAudio} from '../src/game/player-action-audio.js';
import {NativePushables} from '../src/game/pushables.js';
import {NativePlayer} from '../src/game/player.js';
import {NativeSoundEvents} from '../src/game/sound-events.js';
import {NativeSoundRuntime} from '../src/game/sound-runtime.js';
import {captureNativePlayerArchive,restoreNativePlayerArchive} from '../src/game/player-archive.js';

const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root),'utf8'),json=p=>JSON.parse(read(p)),f=Math.fround;
const model=json('public/assets/models/charact/denis.win/output.bin.json'),definition=read('public/assets/text/charact/denis.win/anim3.def');
const assets=json('public/assets/manifest.json').audio.filter(a=>['waves.win/engine/push.wav','waves.win/engine/impact.wav'].includes(a.source));
assets.push({source:'waves.win/reserved.wav',url:'/reserved.wav',duration:1,loop:false});
const sampleIds=new Map([['engine/push',11],['engine/impact',12],['reserved',99]]),PUSH=0x30010000,NEW_PUSH=0x30011000;
const vec=p=>Array.isArray(p)?p:[p.x,p.y,p.z];
const bits=n=>{const b=Buffer.alloc(4);b.writeFloatLE(n);return b.readUInt32LE().toString(16).padStart(8,'0');};
const xyz=[12.25,34.5,56.75];
function setup(c,coordinateZ,{realPlayer=false,reserve=false}={}){
  const position={x:xyz[0],y:xyz[1],z:xyz[2]*coordinateZ};
  const p=realPlayer?new NativePlayer(model,definition,{initialAnimation:c.target??'stop',position,coordinateZ}):{
    position,tick:100,phase:c.phase??4,animation:c.target??'stop',sourceAnimation:c.source??'stop',
    noGndAnimations:new Set(['jmp4']),noGndFrames:c.noGndFrames??0};
  Object.assign(p,{enabled:c.enabled??1,health:c.health??100,blendFrames:c.blend??0,pushBlocked:false});
  const sounds=new NativeSoundEvents(assets),runtime=new NativeSoundRuntime();sounds.attachRuntime(runtime);
  const calls=[],handleSlots=new Map(),original={};
  for(const method of ['play','move','stop','volume'])original[method]=sounds[method].bind(sounds);
  const nativePosition=value=>{if(!value)return null;const a=vec(value);return [a[0],a[1],a[2]*coordinateZ];};
  const slot=id=>handleSlots.get(id)??id;
  sounds.play=(sample,tick,options={})=>{
    calls.push({call:'sound-create',sample:sampleIds.get(sample),position:nativePosition(options.position),near:options.near??0,far:options.far??0});
    // The native fixture controls the process-wide sound-disable flag. This
    // adapter models admission, not a new production settings/API claim.
    if(c.soundDisabled)return 0;
    const id=original.play(sample,tick,options),emitter=runtime.pool.get(runtime.key(sounds,id));handleSlots.set(id,emitter.slot);return id;
  };
  sounds.move=(id,position,tick,options={})=>{calls.push({call:'sound-position',handle:slot(id),position:nativePosition(position),near:options.near,far:options.far});original.move(id,position,tick,options);};
  sounds.stop=(id,tick)=>{calls.push({call:'sound-stop',handle:slot(id)});original.stop(id,tick);};
  sounds.volume=(id,volume,tick)=>{calls.push({call:'sound-volume',handle:slot(id),volume,volumeBits:bits(volume)});original.volume(id,volume,tick);};
  const audio=new NativePlayerActionAudio(p,{sounds});audio.pushHandle=77;
  if(reserve)sounds.play('reserved',99,{near:0,far:0});
  if(c.live)audio.pushHandle=sounds.play('engine/push',99,{position:[-100,-200,-300*coordinateZ],near:256,far:1024});
  const parts=[[PUSH,c.boundsOrigin??[100,200,300]],[NEW_PUSH,[700,800,900]]].map(([sourceOffset,[x,y,z]])=>{
    const native=[f(x-10),f(y),f(z-20),f(x+10),f(y+20),f(z+20)];
    return {kind:'pushable',sourceOffset,positions:coordinateZ===1?native:[native[0],native[1],-native[5],native[3],native[4],-native[2]]};
  });
  const push=new NativePushables({collisions:parts},{isBlocked:()=>!!c.blocked,isCollidable:r=>!(c.ownerDisabled&&r.id===PUSH)});
  if(c.push){
    // Accepted-owner reference fields, not an invented proximity admission.
    // ownerDisabled applies during466de0, after an owner was acquired.
    push.active={id:PUSH,origin:[xyz[0]-4,xyz[1],xyz[2]*coordinateZ],direction:[1,0,0],baseOffset:[0,0,0],progress:c.minimumPush??0};
  }
  p.pushables=push;calls.length=0;
  const state=()=>({pushLive:Number(audio.pushActive),pushHandle:slot(audio.pushHandle),emitters:runtime.pool.emitters.filter(e=>e.active).map(e=>({
    slot:e.slot,sample:sampleIds.get(e.sample),position:e.position?nativePosition(e.position):[0,0,0],near:e.near,far:e.far,
    flags:e.flags,volume:e.volume,volumeBits:bits(e.volume),physicalSlot:e.physical}))});
  return {p,sounds,runtime,audio,push,calls,state};
}

/**Replay the *input* configuration of the original fixture. Its movement,
 * graph/ledge/control leaves were controlled; preserve those same leaves here.
 * No native output predicate or expected sound event drives the product helper.
 * Full NativePlayer hook coverage is separately tested by the integration suite. */
export function replayActionAudioCase(c,coordinateZ=1){
  const h=setup(c,coordinateZ),{p,audio,push,calls}=h,steps=[];
  for(let step=0;step<(c.steps??1);step++){
    p.tick=100+step;calls.length=0;
    if(p.enabled!==0&&p.enabled!==false){
      const wrap=p.phase>3;if(wrap)p.phase=0;audio.beginTick();audio.probePush(p.position,p.tick);
      const bodyEligible=!(c.attached??false)&&p.health>0;
      if(bodyEligible&&c.acquireInBody)push.begin(NEW_PUSH,vec(p.position),[1,0,0]);
      if(bodyEligible&&c.bodySuccess===false)p.noGndFrames=0;
      if(wrap){
        p.noGndFrames=p.noGndAnimations.has(p.animation)?p.noGndFrames+1:0;
        if(c.forward===false)push.release();
        if(c.controlTarget)p.animation=c.controlTarget;
        const wasNoGnd=p.noGndAnimations.has(p.animation),mode=c.mode??0;
        if(p.health<=0){if(c.graphTarget)p.animation=c.graphTarget;}
        else if(mode!==1&&mode!==2&&mode!==3){
          if(c.ledgeTarget)p.animation=c.ledgeTarget;
          if(!c.ledge&&c.graphTarget)p.animation=c.graphTarget;
        }
        audio.impact(wasNoGnd,p.tick);
      }
      if(!p.pushBlocked)push.advance(vec(p.position),{testOnly:false});
      p.phase++;
    }
    steps.push({tick:p.tick,calls:structuredClone(calls),state:h.state()});
  }
  return steps;
}

function expectedCalls(trace){return trace.filter(e=>['sound-create','sound-position','sound-stop','sound-volume','sound-clear'].includes(e.call)).map(e=>{
  if(e.call==='sound-create')return {call:e.call,sample:e.sample,position:e.position,near:e.near,far:e.far};
  if(e.call==='sound-position')return {call:e.call,handle:e.handle,position:e.position,near:e.near,far:e.far};
  if(e.call==='sound-volume')return {call:e.call,handle:e.handle,volume:e.volume,volumeBits:e.volumeBits};
  return e.call==='sound-stop'?{call:e.call,handle:e.handle}:{call:e.call};
});}
function expectedState(s){return {pushLive:s.pushLive,pushHandle:s.pushHandle,emitters:s.emitters.map(({counterPointer,...e})=>e)};}

export function replayActionAudioBoundary(c,coordinateZ=1){
  // NativePlayer cannot be constructed without a model. Keep this native
  // boundary in the report instead of inventing a production unloaded path.
  if(!c.modelLoaded)return {nativeOnly:true,reason:'Original modelLoaded=0 reset guard; production NativePlayer construction requires a model.'};
  const h=setup({...c,push:true,live:true},coordinateZ,{realPlayer:true,reserve:true}),{p,audio,calls,sounds,runtime}=h;
  p.tick=100;
  const handle=audio.pushHandle,snapshot=captureNativePlayerArchive(p);
  if(c.operation==='clear-then-reset'){calls.push({call:'sound-clear'});runtime.clear();p.reset(p.position);}
  else if(c.operation==='reset')p.reset(p.position);
  else if(c.operation==='archive-load')restoreNativePlayerArchive(p,{position:{x:10,y:20,z:30*coordinateZ},angles:[0,12345,0],gloves:7,cameraInvertY:1});
  // archive-save deliberately performs only the real capture above.
  return {calls:structuredClone(calls),state:h.state(),handleRetained:audio.pushHandle===handle,
    archiveOmitsAudio:!('actionAudio'in snapshot)&&!('pushHandle'in snapshot),activeLogicalCount:sounds.active.size};
}

export function comparePlayerActionAudio(evidence=json('evidence/native/player-action-audio-emulated.json')){
  const rows=[],boundaries=[],errors=[];
  function check(name,actual,expected){if(!isDeepStrictEqual(actual,expected))errors.push({name,actual,expected});}
  for(const c of evidence.cases)for(const coordinateZ of [1,-1]){
    const actual=replayActionAudioCase(c,coordinateZ);
    for(let i=0;i<actual.length;i++){
      const name=`${c.name}/Z${coordinateZ}/step${i}`,expected={calls:expectedCalls(c.native.steps[i].trace),state:expectedState(c.native.steps[i].state)},observed={calls:actual[i].calls,state:actual[i].state};
      check(name,observed,expected);rows.push({name,coordinateZ,tick:actual[i].tick,actual:observed,expected,exact:isDeepStrictEqual(observed,expected)});
    }
  }
  for(const c of evidence.resetArchiveBoundaries)for(const coordinateZ of [1,-1]){
    const actual=replayActionAudioBoundary(c,coordinateZ),name=`${c.name}/Z${coordinateZ}`;
    if(actual.nativeOnly){boundaries.push({name,coordinateZ,...actual,native:c.native});continue;}
    const expected={calls:expectedCalls(c.native.trace),state:expectedState(c.native.state)};
    const observed={calls:actual.calls,state:actual.state};check(name,observed,expected);
    check(`${name}/handleRetained`,actual.handleRetained,true);check(`${name}/archiveOmitsAudio`,actual.archiveOmitsAudio,true);
    boundaries.push({name,coordinateZ,actual,expected,exact:isDeepStrictEqual(observed,expected)});
  }
  return {scope:'64 controlled original dispatcher cases (66 updates), replayed in both Z conventions through product action-audio, real pushables rollback/commit and real managed sound metadata. Control/graph/ledge leaves are input-driven substitutes, not a full player-dispatch comparison. 12 native reset/archive endpoints retained: eight loaded endpoints run real NativePlayer reset/archive in both Z conventions; four unloaded-model endpoints remain explicitly native-only. No audio clock, physical allocation, audible output, or device-rate claim. Native journal and counter-pointer ABI are evidenced by the original capture but have no direct JS ABI equivalent.',
    nativeCases:evidence.cases.length,nativeUpdates:evidence.cases.reduce((n,c)=>n+c.native.steps.length,0),comparedUpdates:rows.length,
    nativeBoundaryCases:evidence.resetArchiveBoundaries.length,comparedBoundaries:boundaries.filter(x=>!x.nativeOnly).length,nativeOnlyBoundaries:boundaries.filter(x=>x.nativeOnly).length,
    rows,boundaries,errors};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
  const report=comparePlayerActionAudio();fs.writeFileSync(process.argv[2]??new URL('evidence/native/player-action-audio-comparison.json',root),JSON.stringify(report,null,2)+'\n');
  console.log(JSON.stringify({nativeCases:report.nativeCases,nativeUpdates:report.nativeUpdates,comparedUpdates:report.comparedUpdates,comparedBoundaries:report.comparedBoundaries,nativeOnlyBoundaries:report.nativeOnlyBoundaries,errors:report.errors.length}));
  if(report.errors.length)process.exitCode=1;
}
