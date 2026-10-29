/** Compare retained native map-face queries without product/source mutation. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Vector3} from 'three';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';

const input='evidence/native/map-floor-queries-original-20261026.json',output=process.argv[2];
if(!output||fs.existsSync(output))throw Error('Supply a fresh output path');
const sha=path=>crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex');
const original=JSON.parse(fs.readFileSync(input)),f=Math.fround;
const bits=value=>{const a=new Float32Array([value]);return new Uint32Array(a.buffer)[0];};
function candidate(c,query){
  const corners=c.nativePlane[1]<0?[...c.nativeCorners].reverse():c.nativeCorners;
  const p=query.nativePosition,n=c.nativePlane;
  for(let i=0;i<corners.length;i++){
    const a=corners[i],b=corners[(i+1)%corners.length];
    if(!(f(f(p[0]-a[0])*f(a[2]-b[2]))<=f(f(p[2]-a[2])*f(a[0]-b[0]))))return null;
  }
  const y=-f(f(f(f(n[0]*p[0])+f(n[2]*p[2]))+n[3])/n[1]);
  return (c.kind==='quad'?y<query.maximumY:y<=query.maximumY)?y:null;
}
const paths=new Set([input,'tools/compare_map_floor_queries.mjs','src/game/collision.js']);
const summary={faces:0,queries:0,originalAccepted:0,portAdmissionDifferences:0,portHeightDifferences:0,maxPortHeightDifference:0,candidateAdmissionDifferences:0,candidateHeightDifferences:0};
const cases=[];
for(const c of original.cases){
  const scenePath=`public/assets/scenes/${c.scene}.json`;paths.add(scenePath);
  const scene=JSON.parse(fs.readFileSync(scenePath)),part=scene.collisions[c.partIndex];
  if(part.sourceOffset!==c.sourceOffset)throw Error('Source owner mismatch');
  const items=new TriangleWorld([part]).triangles.filter(item=>item.faceIndex===c.face);if(!items.length)throw Error('No prepared face');
  const differences=[];
  for(const q of c.queries){
    const [x,y,z]=q.nativePosition,position=new Vector3(x,y,-z);
    let current=null;for(const item of items){const hit=nativeFloorHit(item,position,q.maximumY);if(hit&&(current===null||hit.y>current))current=hit.y;}
    const next=candidate(c,q),portAdmission=(current!==null)!==q.accepted,candidateAdmission=(next!==null)!==q.accepted;
    const portHeight=current!==null&&q.accepted&&bits(current)!==q.heightBits,candidateHeight=next!==null&&q.accepted&&bits(next)!==q.heightBits;
    summary.queries++;summary.originalAccepted+=q.accepted;summary.portAdmissionDifferences+=portAdmission;summary.candidateAdmissionDifferences+=candidateAdmission;
    summary.portHeightDifferences+=portHeight;summary.candidateHeightDifferences+=candidateHeight;
    if(current!==null&&q.accepted)summary.maxPortHeightDifference=Math.max(summary.maxPortHeightDifference,Math.abs(current-q.height));
    if(portAdmission||candidateAdmission||portHeight||candidateHeight)differences.push({...q,current,candidate:next,portAdmission,candidateAdmission,portHeight,candidateHeight});
  }
  summary.faces++;cases.push({scene:c.scene,name:c.name,face:c.face,kind:c.kind,differences});
}
const report={schema:1,scope:'Compare per-original-map-face floor results with actual TriangleWorld items and unchanged source polygons/planes. Current adapter combines all display triangles belonging to the same source face; owner masks/broadphase/ranking against other faces are excluded.',summary,cases,inputs:Object.fromEntries([...paths].sort().map(path=>[path,sha(path)])),limitations:['Controlled24-face/300-query sample, not full-scene or gameplay evidence.','Native quad maximum is strict; native triangle maximum is inclusive.','Candidate uses original full polygon and PC24 edge/height arithmetic, not product code.','Static source data only; moving transforms and vehicle/proxy paths are outside scope.']};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,...summary}));
