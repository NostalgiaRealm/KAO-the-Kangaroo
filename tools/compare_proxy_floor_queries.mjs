/** Read-only original per-triangle floor comparison; no product edits. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Vector3,Triangle} from 'three';
import {nativeFloorHit} from '../src/game/collision.js';

const source='evidence/native/proxy-floor-queries-original-20261026.json';
const geometry='evidence/native/proxy-collision-planes-original-20261026.json';
const output=process.argv[2];
if(!output||fs.existsSync(output))throw Error('Supply a fresh output path');
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const original=JSON.parse(fs.readFileSync(source)),shapes=JSON.parse(fs.readFileSync(geometry));
const f=Math.fround;
const bits=value=>{const array=new Float32Array([value]);return new Uint32Array(array.buffer)[0];};
function candidate(corners,plane,position,maximumY){
  const ordered=[corners[0],corners[2],corners[1]];
  if(plane[1]<0)ordered.reverse();
  for(let i=0;i<3;i++){
    const a=ordered[i],b=ordered[(i+1)%3];
    const left=f(f(position[0]-a[0])*f(a[2]-b[2]));
    const right=f(f(position[2]-a[2])*f(a[0]-b[0]));
    if(!(left<=right))return null;
  }
  const height=-f(f(f(f(plane[0]*position[0])+f(plane[2]*position[2]))+plane[3])/plane[1]);
  return height<=maximumY?height:null;
}
const summary={cases:0,queries:0,originalAccepted:0,portAdmissionDifferences:0,portHeightDifferences:0,maxPortHeightDifference:0,candidateAdmissionDifferences:0,candidateHeightDifferences:0};
const cases=[];
for(const c of original.cases){
  const shape=shapes.cases[c.inputCase],differences=[];
  for(const q of c.queries){
    const plane=shape.nativePlanes[q.face],corners=shape.faceIndices[q.face].map(i=>shape.nativeWorldVertices[i]);
    const toPrepared=([x,y,z])=>new Vector3(x,y,-z);
    const item={triangle:new Triangle(...corners.map(toPrepared)),normal:toPrepared(plane),planeDistance:plane[3],type:shape.faceTypes[q.face]};
    const current=nativeFloorHit(item,toPrepared(q.nativePosition),q.maximumY);
    const next=candidate(corners,plane,q.nativePosition,q.maximumY);
    const portAdmission=(current!==null)!==q.accepted,candidateAdmission=(next!==null)!==q.accepted;
    const portHeight=!!current&&q.accepted&&bits(current.y)!==q.heightBits;
    const candidateHeight=next!==null&&q.accepted&&bits(next)!==q.heightBits;
    summary.queries++;summary.originalAccepted+=q.accepted;
    summary.portAdmissionDifferences+=portAdmission;summary.candidateAdmissionDifferences+=candidateAdmission;
    summary.portHeightDifferences+=portHeight;summary.candidateHeightDifferences+=candidateHeight;
    if(current&&q.accepted)summary.maxPortHeightDifference=Math.max(summary.maxPortHeightDifference,Math.abs(current.y-q.height));
    if(portAdmission||candidateAdmission||portHeight||candidateHeight)differences.push({...q,current:current?.y??null,candidate:next,portAdmission,candidateAdmission,portHeight,candidateHeight});
  }
  summary.cases++;cases.push({inputCase:c.inputCase,scene:c.scene,name:c.name,controlledInput:c.controlledInput,differences});
}
const report={schema:1,scope:'Compare original444990 per-face floor arithmetic using identical original planes/vertices and controlled float32 query positions.',summary,cases,
  inputs:Object.fromEntries([source,geometry,'tools/compare_proxy_floor_queries.mjs','src/game/collision.js'].map(path=>[path,sha(path)])),
  limitations:['No new plane generation or pose pipeline run; only retained native geometry is used.',
    'Centroid, edge, vertex and outside probes are controlled positions, not observed player contacts.',
    'Original owner admission, broadphase, triangle ordering and floor ranking are outside this per-face comparison.',
    'A diagnostic candidate matches source arithmetic only if its explicit comparison counts are zero; no product correction is applied.']};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,...summary}));
