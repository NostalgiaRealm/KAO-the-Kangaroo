import fs from 'node:fs';
import {createHash} from 'node:crypto';
const root='evidence/reference/keyed-renderer32-lighttable-20261026-a',livePath=`${root}/model-light-table.bin`,capturePath=`${root}/report.json`,originalPath='evidence/native/model-lighting-arithmetic-original-20261026.json',output=process.argv[2];
if(!output)throw new Error('Expected exclusive output path');
const live=fs.readFileSync(livePath),capture=JSON.parse(fs.readFileSync(capturePath)),original=JSON.parse(fs.readFileSync(originalPath)),hash=p=>createHash('sha256').update(fs.readFileSync(p)).digest('hex');
if(live.length!==2048||hash(livePath)!==capture.modelLightTable.sha256||capture.modelLightTable.initializedGuard!==1||capture.status!=='captured'||!capture.ownedProcessExited)throw new Error('Capture identity/lifecycle failed');
const bits=n=>{const b=Buffer.alloc(4);b.writeFloatLE(n);return b.readUInt32LE();},f=Math.fround;
const comparisons=Object.fromEntries(Object.entries(original.tables).map(([mode,values])=>[mode,{compared:505,differentBits:values.flatMap((n,i)=>bits(n)===live.readUInt32LE((i+4)*4)?[]:[{index:i-252,nativeBits:live.readUInt32LE((i+4)*4),emulatedBits:bits(n)}])}]));
const proposed=[],current=[];
for(let index=-256;index<256;index++){
  const x=f(index*(1/252));
  const angle=Math.atan2(f(Math.sqrt(f(f(1+x)*f(1-x)))),x);
  // Native unordered comparison falls through to the minimum0.25 for invalid
  // acos padding; valid normalized normals use only the central505 entries.
  proposed.push(Number.isNaN(angle)?.25:f(Math.max(.25,Math.min(.98,f(Math.abs(f(angle*.31830987732601135))+.25)))));
  current.push(f(Math.max(.25,Math.min(.98,Math.abs(Math.acos(Math.max(-1,Math.min(1,f(index/252)))))*.31830987732601135+.25))));
}
const mismatch=values=>values.flatMap((n,i)=>bits(n)===live.readUInt32LE(i*4)?[]:[{index:i-256,live:live.readFloatLE(i*4),candidate:n}]);
const report={scope:'Bit comparison against the read-only original32 menu table. Table agreement identifies the matching arithmetic result, not a direct observation of initialization FPU control word.',inputs:{[livePath]:hash(livePath),[capturePath]:hash(capturePath),[originalPath]:hash(originalPath),tool:hash(new URL(import.meta.url))},capture:{address:capture.modelLightTable.address,initializedGuard:1,colorProof:capture.colorProof.requested,ownedProcessExited:true,originalPreserved:capture.protectedAfter.allUnchanged,cloneRestored:capture.cloneRestored,driveLinksRestored:capture.driveLinksRestored},emulatedTableComparisons:comparisons,proposedInstructionFormula:{compared:512,differences:mismatch(proposed)},currentFormula:{compared:512,differences:mismatch(current)},validIndices:[-252,252],padding:[-256,-255,-254,-253,253,254,255].map(index=>({index,value:live.readFloatLE((index+256)*4)})),proposedPD011:['Keep full-color RGB and existing shader hooks.','Use original PC24 table arithmetic including CRTacos product/sqrt/atan2, rounded multiplication/addition and0.25 padding.','Use original PC24 subtraction/cross/reciprocal/summation in nativeModelColors after the existing position transform.','Use source X²+Z² thenY², roundednormal ratio, and nearest-even FISTP after subtracting exact0.5 for index and byte conversion.','Return opaque black for degenerate normals, as415803 writes0xff000000.'],excluded:['No change to model pose, camera transform, matrix composition or original asset arrays.','No claim of an observed whole-scene visual difference. The sampled three shipped meshes agree in visible RGB despite internal normal-rounding differences.'],productChanged:false};
if(report.proposedInstructionFormula.differences.length)throw new Error('Instruction formula does not match live table');
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,liveSha256:hash(livePath),tableComparisons:Object.fromEntries(Object.entries(comparisons).map(([mode,result])=>[mode,result.differentBits.length])),proposed512Differences:report.proposedInstructionFormula.differences.length,current512Differences:report.currentFormula.differences.length}));
