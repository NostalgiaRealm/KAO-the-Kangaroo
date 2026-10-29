import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4} from 'three';
import {nativeModelColors} from '../src/model-lighting.js';
const input='evidence/native/model-lighting-transformed-original-20261026.json',raw=fs.readFileSync(input),native=JSON.parse(raw),output=process.argv[2];
if(!output)throw new Error('Expected exclusive output path');
const f=Math.fround;
const nearestEven=n=>{const low=Math.floor(n),fraction=n-low;return fraction<.5?low:fraction>.5?low+1:low%2===0?low:low+1;};
const integer=n=>nearestEven(f(n-.5));
const table=Array.from({length:505},(_,j)=>{const x=f((j-252)/252),root=f(Math.sqrt(f(f(1+x)*f(1-x)))),angle=Math.atan2(root,x);return f(Math.max(.25,Math.min(.98,f(Math.abs(f(angle*.31830987732601135))+.25))));});
const tableDifferences=table.flatMap((value,j)=>value===native.table[j]?[]:[{index:j-252,value,native:native.table[j]}]);
function proposed(positions,faces,base){
  const normals=new Float32Array(positions.length);
  for(const face of faces){const[a,b,c]=face.map(i=>i*3),u=[0,1,2].map(j=>f(positions[b+j]-positions[a+j])),v=[0,1,2].map(j=>f(positions[c+j]-positions[a+j]));let n=[f(f(u[1]*v[2])-f(u[2]*v[1])),f(f(u[2]*v[0])-f(u[0]*v[2])),f(f(u[0]*v[1])-f(u[1]*v[0]))];const lengthSquared=f(f(f(n[2]*n[2])+f(n[1]*n[1]))+f(n[0]*n[0]));if(lengthSquared>0){const inverse=f(1/f(Math.sqrt(lengthSquared)));n=n.map(x=>f(x*inverse));}for(const p of[a,b,c])for(let j=0;j<3;j++)normals[p+j]+=n[j];}
  const colors=[];for(let i=0;i<normals.length;i+=3){const[x,y,z]=normals.subarray(i,i+3),length=f(Math.sqrt(f(f(f(x*x)+f(z*z))+f(y*y))));if(!(length>0)){colors.push([0,0,0]);continue;}const idx=integer(f(f(x*252)/length)),shade=table[idx+252];colors.push(base.map(x=>integer(f(x*shade))));}return{normals,colors};
}
const models=native.models.map(m=>{
  const count=m.positions.length/3,indices=Array.from({length:count},(_,i)=>i),actual=nativeModelColors(m.positions,m.faces,new Matrix4(),indices,m.base),candidate=proposed(m.positions,m.faces,m.base),visible=new Set(m.sourceIndices),differences=[];let candidateDifferences=0,normalComponentDifferences=0;
  for(let i=0;i<count;i++){const port=Array.from(actual.subarray(i*3,i*3+3),x=>Math.round(x*255)),expected=m.native.rgba[i].slice(0,3);if(port.some((v,j)=>v!==expected[j]))differences.push({index:i,displayed:visible.has(i),native:expected,port});if(candidate.colors[i].some((v,j)=>v!==expected[j]))candidateDifferences++;for(let j=0;j<3;j++)if(candidate.normals[i*3+j]!==m.native.normalSums[i][j]*(j===2?-1:1))normalComponentDifferences++;}
  return{name:m.name,vertices:count,displayedSourceVertices:visible.size,differentVertices:differences.length,differentDisplayedVertices:differences.filter(d=>d.displayed).length,candidateDifferences,candidateNormalComponentDifferences:normalComponentDifferences,differences};
});
const hash=p=>createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const report={scope:'Diagnostic instruction-ordered arithmetic proposal, no product change. Both implementations receive the same prescribed float32 camera-space positions; native pose/camera transform is not tested.',inputSha256:createHash('sha256').update(raw).digest('hex'),sourceSha256:hash('src/model-lighting.js'),toolSha256:hash(new URL(import.meta.url)),tableFpcw:'007f',tableDifferences,models,precisionProof:'The PC24 table formula reproduces original CRTacos via rounded(1+x)*(1−x), roundedsqrt and FPATAN-equivalent atan2, then roundedscale/add/clamp. Native integer conversion is nearest-even after exact0.5 subtraction, not floor.'};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,tableDifferences:tableDifferences.length,models:models.map(({differences,...r})=>r)}));
