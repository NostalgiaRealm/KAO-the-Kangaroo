/** Compare captured465740 outputs with the port's PC24 delay helper.
 * Memory observations are asynchronous. Report every comparable row and the
 * separately declared subset whose control operands stay fixed across three
 * observations no more than5ticks apart; never discard a mismatch silently.
 * At the reference30FPS cap, observed ticks arrive in4/5-tick batches. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {pathToFileURL} from 'node:url';
import {delayedForwardDisplacement} from '../src/game/player-direction-delay.js';
const f=Math.fround;
const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url)));
const names=model.motions.map(m=>m.name),delayed=new Set(['jmp1','jmp2','jmp3','jmp4']);
const operandKeys=['sourceAnimation','forwardDelay','backwardDelay','forwardSpeed','backwardSpeed','forward','backward'];
const signature=row=>JSON.stringify(operandKeys.map(key=>row[key]));
export function compareLiveDirectionDelay(reports){
 const captures=[];
 for(const {path,report} of reports){
  const result={path,status:report.status,case:report.case,totalRows:report.samples.length,compared:0,stableCompared:0,delayedCompared:0,stableDelayedCompared:0,nonzeroDelayedCompared:0,stableNonzeroDelayedCompared:0,maximumForwardCounter:0,mismatches:[],stableMismatches:[],skipped:[]};
  if(report.status!=='completed'){result.skipped.push('Capture did not complete');captures.push(result);continue;}
  for(let i=0;i<report.samples.length;i++){
   const row=report.samples[i],previous=report.samples[i-1],next=report.samples[i+1];
   if(![...operandKeys,'forwardDisplacement'].every(key=>Number.isFinite(row[key]))){result.skipped.push({tick:row.worldTick,reason:'Missing cached control operands'});continue;}
   const source=names[row.sourceAnimation],isDelayed=delayed.has(source);
   if(!source)throw new Error(`Unknown source motion${row.sourceAnimation}`);
   let expected=row.forward?row.forwardSpeed:0;if(row.backward)expected=f(expected-row.backwardSpeed);
   if(isDelayed)expected=delayedForwardDisplacement({forward:row.forwardDelay,backward:row.backwardDelay},row.forwardSpeed,row.backwardSpeed);
   const gapBefore=previous?row.worldTick-previous.worldTick:Infinity,gapAfter=next?next.worldTick-row.worldTick:Infinity;
   const stable=gapBefore>0&&gapBefore<=5&&gapAfter>0&&gapAfter<=5&&signature(previous)===signature(row)&&signature(row)===signature(next);
   result.compared++;if(stable)result.stableCompared++;if(isDelayed)result.delayedCompared++;if(isDelayed&&stable)result.stableDelayedCompared++;
   if(isDelayed&&row.forwardDisplacement!==0){result.nonzeroDelayedCompared++;if(stable)result.stableNonzeroDelayedCompared++;}
   result.maximumForwardCounter=Math.max(result.maximumForwardCounter,row.forwardDelay);
   if(expected!==row.forwardDisplacement){const mismatch={tick:row.worldTick,phase:row.livePhase,source,expected,actual:row.forwardDisplacement,operands:Object.fromEntries(operandKeys.map(k=>[k,row[k]]))};result.mismatches.push(mismatch);if(stable)result.stableMismatches.push(mismatch);}
  }
  result.comparisonStatus=result.mismatches.length?'mismatch':result.compared?'all-observed-rows-match':'no-comparable-rows';
  result.stableDelayCoverage=result.stableDelayedCompared?'observed':'not-observed';
  captures.push(result);
 }
 return {scope:'Live32bpp original465740 forward-displacement globals versus runtime helper. All rows retained; stable subset requires identical operands in the immediately preceding and following observations, each at most5ticks apart. The30FPS reference presents4/5-tick batches; this does not supply every-tick coverage, atomic memory capture or complete controller/geometry parity.',maximumStabilityGapTicks:5,captures};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const paths=process.argv.slice(2);if(!paths.length)throw new Error('Supply completed capture JSON paths');
 const result=compareLiveDirectionDelay(paths.map(path=>({path,report:JSON.parse(fs.readFileSync(path))})));
 result.inputs=Object.fromEntries([...paths,'public/assets/models/charact/denis.win/output.bin.json','src/game/player-direction-delay.js','src/game/native-float.js'].map(path=>[path,crypto.createHash('sha256').update(fs.readFileSync(path)).digest('hex')]));
 fs.writeFileSync('evidence/reference/live-direction-delay-comparison.json',JSON.stringify(result,null,2)+'\n');
 console.log(JSON.stringify(result,null,2));
 // Reversal can change operands on every observed quarter tick, so it has no
 // stable delayed plateau. Report that absence; it is not a numeric mismatch.
 // Fail on every observed mismatch, including those outside the stable subset.
 if(result.captures.some(c=>!c.compared||c.mismatches.length))process.exitCode=1;
}
