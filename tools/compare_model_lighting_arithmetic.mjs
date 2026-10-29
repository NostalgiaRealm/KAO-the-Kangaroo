import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Matrix4} from 'three';
import {nativeModelColors,nativeNormalIntensity} from '../src/model-lighting.js';
const input='evidence/native/model-lighting-arithmetic-original-20261026.json',output=process.argv[2];
if(!output)throw new Error('Expected exclusive output path');
const raw=fs.readFileSync(input),original=JSON.parse(raw),sha=p=>createHash('sha256').update(fs.readFileSync(p)).digest('hex');
if(original.sourceSha256!==sha('src/model-lighting.js'))throw new Error('Source changed since native fixture');
const shadeTable=[];
for(let i=-252;i<=252;i++){const input=Math.fround(i/252);shadeTable.push(Math.fround(Math.max(.25,Math.min(.98,Math.abs(Math.acos(Math.max(-1,Math.min(1,input)))*.31830987732601135)+.25))));}
const tableDifferences=Object.fromEntries(Object.entries(original.tables).map(([key,values])=>[key,values.flatMap((native,i)=>native===shadeTable[i]?[]:[{index:i-252,native,port:shadeTable[i]}])]));
const normalRows=[];let at=0;
for(let i=0;i<original.normalArithmetic.inputs.length;i++){
  const n=original.normalArithmetic.inputs[i],native=original.normalArithmetic.native.rgba[i],shade=nativeNormalIntensity(...n);
  const port=n.some(Boolean)?original.normalArithmetic.base.map(v=>Math.floor(Math.fround(v*shade))).concat(255):[255,255,255,255];
  const index=n.some(Boolean)?original.normalArithmetic.native.nondegenerateTableIndices[at++]:null;
  const portIndex=n.some(Boolean)?Math.max(-252,Math.min(252,Math.floor(Math.fround(n[0]*252/Math.hypot(...n))))):null;
  if(native.some((x,c)=>x!==port[c])||index!==portIndex)normalRows.push({inputIndex:i,input:n,nativeIndex:index,portIndex,native,port});
}
const models=original.models.map(m=>{
  const count=m.positions.length/3,indices=Array.from({length:count},(_,i)=>i),colors=nativeModelColors(m.positions,m.faces,new Matrix4(),indices,m.base),displayed=new Set(m.sourceIndices??indices);
  const differences=[];
  for(let i=0;i<count;i++){
    const port=Array.from(colors.subarray(i*3,i*3+3),x=>Math.round(x*255)),native=m.native.rgba[i].slice(0,3);
    if(native.some((x,c)=>x!==port[c]))differences.push({index:i,displayed:displayed.has(i),native,port,nativeNormal:m.native.normalSums[i]});
  }
  return {name:m.name,vertices:count,displayedSourceVertices:displayed.size,differentVertices:differences.length,differentDisplayedVertices:differences.filter(x=>x.displayed).length,differences};
});
const report={scope:'Direct current nativeModelColors/nativeNormalIntensity comparison against bounded original instruction outputs. Identity model matrix isolates normal/shade arithmetic from transform precision.',inputs:{[input]:createHash('sha256').update(raw).digest('hex'),'src/model-lighting.js':sha('src/model-lighting.js'),tool:sha(new URL(import.meta.url))},tableDifferences,normalArithmetic:{cases:original.normalArithmetic.inputs.length,differentRows:normalRows.length,indexDifferences:normalRows.filter(x=>x.nativeIndex!==x.portIndex).length,rgbaDifferences:normalRows.filter(x=>x.native.some((v,c)=>v!==x.port[c])).length,rows:normalRows},models,productChanged:false,tableInitializationBoundary:'Original model output uses its PC24-generated table; PC53/64 table values are retained separately and have not been established by a new runtime capture.'};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,tableDifferences:Object.fromEntries(Object.entries(tableDifferences).map(([k,v])=>[k,v.length])),normal:report.normalArithmetic.cases,indexDifferences:report.normalArithmetic.indexDifferences,rgbaDifferences:report.normalArithmetic.rgbaDifferences,models:models.map(({differences,...rest})=>rest)}));
