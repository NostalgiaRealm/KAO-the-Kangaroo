/** Read-only retained endpoint comparison; no native execution or product edit. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Object3D} from 'three';
import {NativeProxySoundBounds} from '../src/proxy-sound.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {selectNativeProxyPose} from '../src/proxy-animation.js';

const output=process.argv[2];assert(output&&!fs.existsSync(output),'Fresh output path required');
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex'),read=p=>JSON.parse(fs.readFileSync(p));
const audioPath='evidence/native/proxy-sound-center-emulated.json',posePath='evidence/native/proxy-pose-arithmetic-original-20261026.json',queryPath='evidence/native/proxy-query-bounds-original-20261026-b.json';
const files=new Set([audioPath,posePath,queryPath,'tools/analyze_proxy_sound_endpoints.mjs','src/proxy-sound.js','src/animation.js','src/proxy-transform.js','src/proxy-world-pose.js','src/proxy-animation.js','src/game/player-support.js','src/scene-events.js']);
const nativeBox=b=>({min:[b[0],b[1],-b[5]],max:[b[3],b[4],-b[2]]});
const rounded=b=>({min:b.min.map(Math.floor),max:b.max.map(Math.ceil)});
const midpoint=b=>b.min.map((v,i)=>Math.fround(Math.fround(v+b.max[i])*.5));
const delta=(a,b)=>{const left=[...a.min,...a.max],right=[...b.min,...b.max];return {components:left.filter((v,i)=>v!==right[i]).length,max:Math.max(0,...left.map((v,i)=>Math.abs(v-right[i])))};};
function bound(vertices){const b={min:[Infinity,Infinity,Infinity],max:[-Infinity,-Infinity,-Infinity]};for(let i=0;i<vertices.length;i++){const a=i%3;b.min[a]=Math.min(b.min[a],vertices[i]);b.max[a]=Math.max(b.max[a],vertices[i]);}return b;}
function setup(p,modelPath,motionIndex){
  files.add(modelPath);const data=read(modelPath),mesh=new Object3D();mesh.position.fromArray(p.position);mesh.scale.setScalar(p.scale);applyNativeProxyRotation(mesh,p.rotationRaw);
  const actor={mesh,data,flags:p.flags|0x100000,frame:0,reverse:false,playing:true,animation:{motion:data.motions[motionIndex]}};
  return {actor,cache:new NativeProxySoundBounds(new Map([[p.name,actor]]))};
}
function canonical(actor,p,frame){
  const motion=actor.animation.motion,selection=selectNativeProxyPose({frame,frameCount:motion.frameCount,flags:0x100000});
  return bound(poseNativeProxyWorld(actor.data,motion,motion,selection,nativeSupportPlacement(p),new Float32Array(actor.data.mesh.sourcePositions.length)));
}
const audio=read(audioPath),historical=[];
for(const c of audio.cases){
  const modelPath=`public/assets/models/objects/${c.proxy.model.toLowerCase()}/output.bin.json`;
  assert.equal(sha(modelPath),c.modelSha256);const {actor,cache}=setup(c.proxy,modelPath,c.motionIndex),rows=[];
  for(const[frame,b]of c.bounds.entries()){
    const original=nativeBox(b.raw),current=cache.frameBounds(actor,actor.animation.motion,frame,false),candidate=canonical(actor,c.proxy,frame);
    rows.push({frame,currentRaw:delta(current,original),currentRounded:delta(rounded(current),nativeBox(b.short)),candidateVersus416440Raw:delta(candidate,original),candidateVersus416440Rounded:delta(rounded(candidate),nativeBox(b.short))});
  }
  let selectionsDifferent=0;
  for(const s of c.selections){actor.frame=s.frame;actor.reverse=s.reverse;actor.flags=(c.proxy.flags|0x100000)&~0x200000;if(s.wrapBounds)actor.flags|=0x200000;cache.refresh(s.priorPhase);selectionsDifferent+=delta(cache.current.get(c.proxy.name),nativeBox(s.selectedBounds)).components>0;}
  historical.push({scene:c.scene,name:c.proxy.name,modelPath,motion:c.motionIndex,rows,selections:c.selections.length,currentSelectionsDifferent:selectionsDifferent});
}
const actual=[];const primary=read(posePath);
for(const[index,c]of primary.cases.entries()){
  if(c.quarter!==0||c.selected.weight!==0)continue;
  const {actor,cache}=setup({...c.placement,name:c.name},c.modelPath,c.selected.sourceMotion),expected=bound(c.nativeWorldVertices.flatMap(([x,y,z])=>[x,y,-z]));
  const current=cache.frameBounds(actor,actor.animation.motion,c.frame,false),candidate=canonical(actor,c.placement,c.frame);
  actual.push({source:posePath,sourceCase:index,scene:c.scene,name:c.name,frame:c.frame,soundEvents:actor.data.soundEvents.length,expected,current,candidate,currentRaw:delta(current,expected),currentRounded:delta(rounded(current),rounded(expected)),candidateRaw:delta(candidate,expected),currentRawMidpoint:midpoint(current),expectedRawMidpoint:midpoint(expected)});
}
const query=read(queryPath),planeSource=read(query.sourceCase.report),c=planeSource.cases[query.sourceCase.case];files.add(query.sourceCase.report);
for(const endpoint of query.endpointPoses){
  const {actor,cache}=setup({...c.placement,name:c.name},c.modelPath,0),expected=nativeBox(endpoint.rawBounds),current=cache.frameBounds(actor,actor.animation.motion,endpoint.frame,false),candidate=canonical(actor,c.placement,endpoint.frame);
  actual.push({source:queryPath,scene:c.scene,name:c.name,frame:endpoint.frame,soundEvents:actor.data.soundEvents.length,expected,current,candidate,currentRaw:delta(current,expected),currentRounded:delta(rounded(current),nativeBox(endpoint.shortBounds)),candidateRaw:delta(candidate,expected),currentRawMidpoint:midpoint(current),expectedRawMidpoint:midpoint(expected)});
}
for(const address of ['00416440','004ad250','004aa890','004aac30','004aab00','004ac6e0','004485b0','004a7e80'])for(const[kind,ext]of[['functions','c'],['assembly','asm']])files.add(`recovered-source/modules/installed-kao.exe/attempt-0003/export/${kind}/${address}.${ext}`);
const summary={historical416440Frames:historical.reduce((n,c)=>n+c.rows.length,0),historicalCurrentRoundedDifferences:historical.reduce((n,c)=>n+c.rows.filter(r=>r.currentRounded.components).length,0),historicalCurrentSelectionsDifferent:historical.reduce((n,c)=>n+c.currentSelectionsDifferent,0),historicalCanonicalVs416440RoundedDifferences:historical.reduce((n,c)=>n+c.rows.filter(r=>r.candidateVersus416440Rounded.components).length,0),actualCallbackSamples:actual.length,actualSoundBearingSamples:actual.filter(c=>c.soundEvents).length,actualCurrentRoundedDifferences:actual.filter(c=>c.currentRounded.components).length,actualCandidateRawDifferences:actual.filter(c=>c.candidateRaw.components).length};
const report={schema:1,scope:'Read-only current audio endpoint arithmetic versus retained native captures. Historical416440 raw-key captures are distinct from actual4ac6e0/4136d0 callback captures; canonical comparisons against416440 are diagnostics, not native correctness judgments.',summary,historical,actual,
 limitations:['No new native execution, live audio, waveform, pan/gain, browser or campaign observation.','Historical354-frame corpus executes416440 raw-key transforms, not the actual4ad250 callback path. It remains a valid control for its original narrower label.','Actual callback samples include one sound-bearing Level3 frame and nonsounding Level8 bridge controls; no all-sound-owner coverage.','Audio previous-box refresh/cue ordering and playback semantics are unchanged.'],files:Object.fromEntries([...files].sort().map(p=>[p,sha(p)]))};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,...summary,actual},null,2));
