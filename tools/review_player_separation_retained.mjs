import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Vector3,Triangle} from 'three';
import {nativePlayerCollision} from '../src/game/native-player-collision.js';

const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const source='evidence/native/player-collision-emulated.json',evidence=JSON.parse(fs.readFileSync(source)),f=Math.fround;
assert.equal(evidence.binarySha256,hash('recovered-source/inputs/installed-kao.exe/kao.exe'));
const vector=a=>new Vector3(...a.map(f)),point=a=>({x:a[0],y:a[1],z:a[2]}),array=p=>[p.x,p.y,p.z].map(n=>n===0?0:n);
const cases=[],lineDifferences=[];let nondegenerateLineCount=0,directionContacts=0,perimeterDirectionContacts=0;
for(const fixture of evidence.cases){
 const items=fixture.faces.map((face,index)=>{const polygon=face.vertices.map(vector);return{polygon,triangle:new Triangle(...polygon.slice(0,3)),normal:vector(face.plane.slice(0,3)),planeDistance:f(face.plane[3]),type:face.type||0,sourceOffset:index,faceIndex:0};});
 // Retain the established harness boundary: its broadphase candidates are
 // controlled. This is the production solver, not a modified diagnostic copy.
 const actual=nativePlayerCollision({nearby:()=>items},point(fixture.current),point(fixture.previous||fixture.current));
 const result={success:actual.success,offset:array(actual.offset),contacts:actual.contacts.map(c=>({direction:c.direction?array(c.direction):null,mode:c.mode}))};
 const expected={...fixture.native,offset:fixture.native.offset.map(n=>n===0?0:n),contacts:fixture.native.contacts.map(c=>({...c,direction:c.direction?.map(n=>n===0?0:n)??null}))};
 assert.deepEqual(result,expected,fixture.name);
 const branches=actual.contacts.filter(c=>c.direction).map(c=>({faceSourceIndex:c.item.sourceOffset,normalY:c.item.normal.y,branch:Math.abs(c.item.normal.y)<f(.8)?'wall-source-plane':'near-horizontal-perimeter'}));
 directionContacts+=branches.length;perimeterDirectionContacts+=branches.filter(b=>b.branch==='near-horizontal-perimeter').length;
 cases.push({name:fixture.name,exactRetainedResultMatch:true,result,directionBranches:branches});
 for(let faceIndex=0;faceIndex<fixture.faces.length;faceIndex++){
  const face=fixture.faces[faceIndex],points=face.vertices.map(p=>p.map(f));
  for(let i=0;i<points.length;i++){
   const a=points[i],b=points[(i+1)%points.length],x=f(a[2]-b[2]),z=f(b[0]-a[0]);if(!x&&!z)continue;
   nondegenerateLineCount++;
   const currentLength=f(Math.hypot(x,z)),nativeStagedLength=f(Math.sqrt(f(f(z*z)+f(x*x))));
   const current=[f(x/currentLength),f(z/currentLength)],staged=[f(x/nativeStagedLength),f(z/nativeStagedLength)];
   current.push(f(-(current[0]*a[0]+current[1]*a[2])));staged.push(-f(f(staged[0]*a[0])+f(staged[1]*a[2])));
   if(current.some((n,k)=>n!==staged[k]))lineDifferences.push({case:fixture.name,faceIndex,edge:i,current,sourceStaged:staged,
    faceNormalY:f(face.plane[1]),directionBranchUsesLine:Math.abs(f(face.plane[1]))>=f(.8)});
  }
 }
}
const paths=[source,'tools/review_player_separation_retained.mjs','tools/native/emulate_player_collision.py','tests/native-player-collision.test.js',
 'src/game/native-player-collision.js','src/game/native-camera-collision.js','recovered-source/inputs/installed-kao.exe/kao.exe'];
const report={schema:1,scope:'Bounded read-only comparison against20 retained original narrowphase results; no new native run, product edit or test-suite invocation.',
 originalMethod:evidence.method,caseCount:cases.length,exactResultMatches:cases.length,directionContactCount:directionContacts,perimeterDirectionContactCount:perimeterDirectionContacts,
 cases,lineDiagnostic:{scope:'Source-derived PC24 staging of452370 over existing retained polygon edges only; not a new original execution or proof these line values are consumed.',nondegenerateLineCount,differences:lineDifferences},
 conclusion:'No actual retained observable separation result difference is established. Four tiny line constants differ only on wall-normal fixtures whose direction branch uses the source plane, not perimeter lines. No correction is proposed.',
 limits:['Retained fixtures use controlled synthetic faces, not captured shipped player contacts. Original sphere candidate enumeration was hooked; original narrowphase and CRT sort executed.',
         'Exact current replay covers final success/offset/contact direction/mode. The retained original artifact does not expose each internal separation distance, bracket or root decision.',
         'No retained direction contact uses the near-horizontal perimeter branch. Zero contact coverage is not proof that no internal preference call ever entered it.',
         'Arbitrary cylinder/cone root arithmetic, non-float32 API inputs, other geometry and full campaign remain outside this result.'],
 inputs:Object.fromEntries(paths.map(p=>[p,hash(p)]))};
const output=process.argv[2];if(!output)throw new Error('Output path required');fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:hash(output),caseCount:cases.length,directionContacts,perimeterDirectionContacts,lineCount:nondegenerateLineCount,lineDifferences:lineDifferences.length},null,2));
