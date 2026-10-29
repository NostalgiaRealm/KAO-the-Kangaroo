/** Focused offline checks of the explicitly tagged frozen planner state. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {NativePlayer} from '../src/game/player.js';
import {LEVEL09_SOURCE_BUNDLE,LEVEL09_HAS_CAMERA_POLICY,LEVEL09_HAS_ACTION_AUDIO,captureLevel09Player,restoreLevel09Player} from './plan_level09_state.mjs';
if(process.env.KAO_PLANNING_SOURCE_BUNDLE!==LEVEL09_SOURCE_BUNDLE)throw Error(`Use frozen ${LEVEL09_SOURCE_BUNDLE} runner`);
const base=process.argv[2],model=JSON.parse(fs.readFileSync(`${base}/models/charact/denis.win/output.bin.json`)),definition=fs.readFileSync(`${base}/text/charact/denis.win/anim3.def`,'utf8');
const make=()=>new NativePlayer(model,definition,{coordinateZ:-1,initialAnimation:'stop'});
const original=make();original.phase=1;original.drawPhase=0;original.tick=137;
original.cachedControls={turn:196,forward:2.5,strafe:-.25};original.directionDelay={forward:17,backward:2};
original.sampledFlags=new Set(['BACK']);original.inputState.jumpStart=121;original.inputPreviousPosition={x:4,y:5,z:6};
if(LEVEL09_HAS_CAMERA_POLICY)Object.assign(original,{floorQueryFound:true,cameraKillLatched:true,cameraKill2Latched:true});
const captured=captureLevel09Player(original),restored=make();restoreLevel09Player(restored,captured);
assert.deepEqual(captureLevel09Player(restored),captured);
assert.equal(Object.hasOwn(captured.fields,'actionAudio'),false);
assert.equal(Object.hasOwn(captured.fields,'fallVoice'),false);
assert.equal(restored.actionAudio,undefined);assert.equal(restored.fallVoice,undefined);
restored.cachedControls.forward=9;assert.equal(captured.fields.cachedControls.forward,2.5);
restoreLevel09Player(restored,captured);
const before={...restored.position};restored.update({held:new Set()},{move:(from,to)=>({position:to})});
assert.deepEqual(restored.cachedControls,captured.fields.cachedControls);assert.equal(restored.phase,2);
assert.equal(restored.yawUnits,196);assert.ok(Math.hypot(restored.position.x-before.x,restored.position.z-before.z)>2);
const afterTick={cache:{...restored.cachedControls},phase:restored.phase,position:{...restored.position}};
const missing=structuredClone(captured);delete missing.fields.cachedControls;
assert.throws(()=>restoreLevel09Player(make(),missing),/requires finite persistent cachedControls/);
const wrong=structuredClone(captured);wrong.bundle='index-0uLME36y.js';
assert.throws(()=>restoreLevel09Player(make(),wrong),/snapshot must identify frozen/);
const checks=['detached full player roundtrip','cache is not aliased','between-wrap tick consumes persistent cache','missing cache rejected','different build rejected'];
if(LEVEL09_HAS_CAMERA_POLICY){
  const cameraKeys=['floorQueryFound','cameraKillLatched','cameraKill2Latched'];
  assert.deepEqual(Object.fromEntries(cameraKeys.map(k=>[k,captured.fields[k]])),{floorQueryFound:true,cameraKillLatched:true,cameraKill2Latched:true});
  // This adapter supplies no floor-query result. Cw/BJ retain the raw query
  // latch and both camera latches; grounded is not a substitute for that result.
  assert.deepEqual(Object.fromEntries(cameraKeys.map(k=>[k,restored[k]])),{floorQueryFound:true,cameraKillLatched:true,cameraKill2Latched:true});
  checks.push('three camera-policy values survive capture restore and query-free tick');
  for(const key of cameraKeys){
    const missingPolicy=structuredClone(captured);delete missingPolicy.fields[key];
    assert.throws(()=>restoreLevel09Player(make(),missingPolicy),/requires boolean floor-query and camera latches/);
    const malformed=structuredClone(captured);malformed.fields[key]='false';
    assert.throws(()=>restoreLevel09Player(make(),malformed),/requires boolean floor-query and camera latches/);
  }
  checks.push('each absent camera-policy value rejected','each nonboolean camera-policy value rejected');
  const clear=structuredClone(captured);for(const key of cameraKeys)clear.fields[key]=false;
  restoreLevel09Player(restored,clear);
  assert.deepEqual(Object.fromEntries(cameraKeys.map(k=>[k,restored[k]])),{floorQueryFound:false,cameraKillLatched:false,cameraKill2Latched:false});
  checks.push('false camera-policy values restore over existing true latches');
  restoreLevel09Player(restored,captured);
}
const output=`evidence/browser/level09-planner-state-check-${LEVEL09_SOURCE_BUNDLE.slice(6,-3)}.json`;
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
const hashes=Object.fromEntries(['tools/plan_level09_state.mjs','tools/plan_level09_state_check.mjs','src/game/player.js',`${base}/models/charact/denis.win/output.bin.json`,`${base}/text/charact/denis.win/anim3.def`].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]));
const manifest=process.env.KAO_PLANNING_MANIFEST,manifestSha256=crypto.createHash('sha256').update(fs.readFileSync(manifest)).digest('hex');
fs.writeFileSync(output,JSON.stringify({scope:'Focused offline planner-state checks, using the actual archived NativePlayer for one between-wrap tick. Not a browser/native capture or full scene replay. No fall-voice, playerActionAudio or sound owner constructed/restored; active push context is outside this player-only interface.',bundle:LEVEL09_SOURCE_BUNDLE,manifest,manifestSha256,hashes,excludedAudio:{fallVoice:true,playerActionAudio:true,actionAudioAvailableInSource:LEVEL09_HAS_ACTION_AUDIO},checks:checks.length,checkNames:checks,passed:true,cacheBefore:captured.fields.cachedControls,cacheAfter:afterTick.cache,phaseAfter:afterTick.phase,positionAfter:afterTick.position},null,2)+'\n');
console.log(JSON.stringify({output,checks:checks.length,passed:true}));
