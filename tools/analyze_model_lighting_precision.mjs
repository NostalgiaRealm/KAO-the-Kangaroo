import fs from 'node:fs';
import {createHash} from 'node:crypto';
const input='evidence/native/model-lighting-arithmetic-original-20261026.json',raw=fs.readFileSync(input),original=JSON.parse(raw),output=process.argv[2];
if(!output)throw new Error('Expected exclusive output path');
const f=Math.fround;
function nearestEven(n){const low=Math.floor(n),fraction=n-low;return fraction<.5?low:fraction>.5?low+1:low%2===0?low:low+1;}
const toInteger=n=>nearestEven(f(n-.5));
function index([x,y,z]){const length=f(Math.sqrt(f(f(f(x*x)+f(z*z))+f(y*y))));return length>0?toInteger(f(f(x*252)/length)):null;}
let at=0;const normalMismatches=[];
for(let i=0;i<original.normalArithmetic.inputs.length;i++){
  const vector=original.normalArithmetic.inputs[i],idx=index(vector),expected=vector.some(Boolean)?original.normalArithmetic.native.nondegenerateTableIndices[at++]:null;
  const shade=idx===null?0:original.tables['007f'][idx+252],rgb=original.normalArithmetic.base.map(c=>toInteger(f(c*shade)));
  const native=original.normalArithmetic.native.rgba[i].slice(0,3);
  if(idx!==expected||rgb.some((v,c)=>v!==native[c]))normalMismatches.push({i,vector,idx,expected,rgb,native});
}
function accumulate(positions,faces,pc24){
  const op=pc24?f:n=>n,normals=new Float32Array(positions.length);
  for(const face of faces){
    const[a,b,c]=face.map(n=>n*3);
    const u=[0,1,2].map(j=>op(positions[b+j]-positions[a+j])),v=[0,1,2].map(j=>op(positions[c+j]-positions[a+j]));
    let n=[op(op(u[1]*v[2])-op(u[2]*v[1])),op(op(u[2]*v[0])-op(u[0]*v[2])),op(op(u[0]*v[1])-op(u[1]*v[0]))];
    if(pc24){const squared=f(f(f(n[2]*n[2])+f(n[1]*n[1]))+f(n[0]*n[0]));if(squared>0){const inv=f(1/f(Math.sqrt(squared)));n=n.map(x=>f(inv*x));}}
    else{const length=Math.hypot(...n);if(length)n=n.map(x=>x/length);}
    for(const p of[a,b,c])for(let j=0;j<3;j++)normals[p+j]+=n[j];
  }return normals;
}
const models=original.models.map(m=>{
  const positions=Array.from(new Float32Array(m.positions)),port=accumulate(positions,m.faces,false),candidate=accumulate(positions,m.faces,true);
  const wrong={portComponents:0,candidateComponents:0,examples:[]};
  for(let i=0;i<m.native.normalSums.length;i++)for(let j=0;j<3;j++){
    const expected=m.native.normalSums[i][j]*(j===2?-1:1),n=i*3+j;
    if(port[n]!==expected)wrong.portComponents++;
    if(candidate[n]!==expected){wrong.candidateComponents++;if(wrong.examples.length<8)wrong.examples.push({vertex:i,component:j,expected,port:port[n],candidate:candidate[n]});}
  }return{name:m.name,normalComponents:positions.length,...wrong};
});
const report={scope:'Diagnostic arithmetic models only; no product edit. PC24 proposal follows415580 instruction order,418100 reciprocal sqrt and FISTP nearest-even after subtracting exact0.5. Candidate uses actual native PC24 table, so it does not validate a table reconstruction.',inputSha256:createHash('sha256').update(raw).digest('hex'),toolSha256:createHash('sha256').update(fs.readFileSync(new URL(import.meta.url))).digest('hex'),normalCases:original.normalArithmetic.inputs.length,normalMismatches,models};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,normalCases:report.normalCases,normalMismatches:normalMismatches.length,models}));
