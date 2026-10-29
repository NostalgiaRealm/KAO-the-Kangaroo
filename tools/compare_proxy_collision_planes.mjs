/** Read-only component comparison; no product/source/state writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Vector3} from 'three';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';

const input='evidence/native/proxy-collision-planes-original-20261026.json';
const output=process.argv[2];
if(!output||fs.existsSync(output))throw Error('Supply a fresh output path');
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const report=JSON.parse(fs.readFileSync(input));
const f=Math.fround;
// Original004acaf5..004acbd9. This is a diagnostic candidate, not product code.
function candidate(a,b,c){
  const u=c.map((v,i)=>f(v-a[i])),v=b.map((x,i)=>f(x-a[i]));
  let n=[f(f(u[1]*v[2])-f(u[2]*v[1])),f(f(u[2]*v[0])-f(u[0]*v[2])),f(f(u[0]*v[1])-f(u[1]*v[0]))];
  const squared=f(f(f(n[1]*n[1])+f(n[0]*n[0]))+f(n[2]*n[2]));
  const length=f(Math.sqrt(squared));
  if(length>0){const inverse=f(1/length);n=n.map(x=>f(x*inverse));}
  const d=f(-f(f(f(n[2]*a[2])+f(a[1]*n[1]))+f(a[0]*n[0])));
  return [n[0],n[1],-n[2],d];
}
const bit=x=>{const b=new ArrayBuffer(4);new Float32Array(b)[0]=x;return new Uint32Array(b)[0];};
const summary={cases:0,faces:0,exactDoubleFaces:0,float32EqualFaces:0,candidateExactFaces:0,normalComponentsDifferent:0,planeDistancesDifferent:0,maxNormalDifference:0,maxDistanceDifference:0,maxCandidateDifference:0,degenerateFaces:0,classificationDifferences:0,controlledInteriorFloorProbes:0,controlledFloorDifferences:0,maxControlledFloorDifference:0};
const cases=[];
for(const c of report.cases){
  const world=new TriangleWorld([]),prepared=c.nativeWorldVertices.map(([x,y,z])=>[x,y,-z]);
  const part={sourceOffset:c.placement.sourceOffset,name:c.name,kind:'proxy',positions:new Float32Array(prepared.flat()),indices:c.faceIndices.flat(),types:c.faceTypes};
  const bucket=world.updateDynamicPart(part),differences=[],floorDifferences=[];
  let exact=0,rounded=0,candidateExact=0;
  for(let i=0;i<bucket.items.length;i++){
    const item=bucket.items[i],expected=c.preparedPlanes[i],actual=[...item.normal.toArray(),item.planeDistance];
    const local=candidate(...c.faceIndices[i].map(index=>c.nativeWorldVertices[index]));
    const delta=actual.map((value,j)=>Math.abs(value-expected[j]));
    const candidateDelta=local.map((value,j)=>Math.abs(value-expected[j]));
    const isExact=delta.every(v=>v===0),isRounded=actual.every((value,j)=>bit(value)===bit(expected[j]));
    const isCandidateExact=local.every((value,j)=>bit(value)===bit(expected[j]));
    if(isExact)exact++;if(isRounded)rounded++;if(isCandidateExact)candidateExact++;
    summary.normalComponentsDifferent+=delta.slice(0,3).filter(x=>x!==0).length;
    if(delta[3])summary.planeDistancesDifferent++;
    summary.maxNormalDifference=Math.max(summary.maxNormalDifference,...delta.slice(0,3));
    summary.maxDistanceDifference=Math.max(summary.maxDistanceDifference,delta[3]);
    summary.maxCandidateDifference=Math.max(summary.maxCandidateDifference,...candidateDelta);
    const nativeLength=expected.slice(0,3).reduce((sum,n)=>sum+n*n,0);
    if(nativeLength===0)summary.degenerateFaces++;
    const classify=plane=>({enabled:plane.slice(0,3).reduce((sum,n)=>sum+n*n,0)>=.9,positive:plane[1]>1e-5,negative:plane[1]<-1e-5,bodyWall:Math.abs(plane[1])<f(.8)});
    if(JSON.stringify(classify(actual))!==JSON.stringify(classify(expected)))summary.classificationDifferences++;
    if(!isExact||!isCandidateExact)differences.push({face:i,expected,actual,candidate:local,delta,candidateDelta,float32PortEqual:isRounded,candidateBitsEqual:isCandidateExact});
    if(Math.abs(expected[1])>.05&&!(item.type&0x4000)){
      const center=new Vector3().add(item.triangle.a).add(item.triangle.b).add(item.triangle.c).multiplyScalar(1/3);
      const nativeItem={...item,normal:new Vector3(...expected.slice(0,3)),planeDistance:expected[3]};
      const oldHit=nativeFloorHit(item,center,Infinity),nativePlaneHit=nativeFloorHit(nativeItem,center,Infinity);
      if(oldHit&&nativePlaneHit){
        summary.controlledInteriorFloorProbes++;
        const difference=Math.abs(oldHit.y-nativePlaneHit.y);
        if(difference){summary.controlledFloorDifferences++;summary.maxControlledFloorDifference=Math.max(summary.maxControlledFloorDifference,difference);floorDifferences.push({face:i,query:center.toArray(),currentPlaneY:oldHit.y,originalPlaneY:nativePlaneHit.y,difference});}
      }
    }
  }
  summary.cases++;summary.faces+=bucket.items.length;summary.exactDoubleFaces+=exact;summary.float32EqualFaces+=rounded;summary.candidateExactFaces+=candidateExact;
  cases.push({scene:c.scene,name:c.name,frame:c.frame,quarter:c.quarter,controlledInput:c.controlledInput,faces:bucket.items.length,exactDoubleFaces:exact,float32EqualFaces:rounded,candidateExactFaces:candidateExact,differences,controlledInteriorFloorDifferences:floorDifferences});
}
const result={schema:1,scope:'Compare current production TriangleWorld.updateDynamicPart planes against original PC24 plane refresh using identical retained PD016 world vertices.',summary,cases,inputs:Object.fromEntries([input,'tools/compare_proxy_collision_planes.mjs','src/game/collision.js','src/proxy-collision.js','src/scene.js','src/proxy-world-pose.js'].map(p=>[p,sha(p)])),limitations:['Controlled face-centroid floor queries use the same existing port floor evaluator with only the plane substituted; they isolate downstream numeric effects and are not a full original floor-query or live player comparison.','No observed visible defect, changed support classification or campaign outcome is inferred from numeric differences.','Vehicle plane arithmetic, static/moving map planes, camera/narrowphase arithmetic and callback timing are outside this numeric probe.']};
fs.writeFileSync(output,JSON.stringify(result,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,...summary}));
