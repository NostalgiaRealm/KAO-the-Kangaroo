/** Original launch durations; separately label the proved singular-formula correction. */
import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {gloveFlightTicks} from '../src/game/combat.js';
export const correctedGloveCases=new Map([
 ['axes-0-100',20],['axes-100-0',20],['axes-1000-0',200],
 ['axes-1000-0.01',200],['axes-1000-0.1',200],['axes-5000-1',1000],
]);
export function compareGloveLaunch(fixture=JSON.parse(fs.readFileSync('evidence/native/glove-launch-emulated.json'))){
 const exact=[],corrections=[],errors=[];
 for(const c of fixture.cases){
  const actual=gloveFlightTicks(...c.native.axes),row={name:c.name,axes:c.native.axes,native:c.native.duration,actual};
  if(correctedGloveCases.has(c.name)){
   const operands=c.native.arcOperands;
   //Captured original PC24 sqrt operands must prove the log(0) path. Merely
   //observing a short duration does not establish an original defect.
   const zeroLogOperand=operands&&((operands.root-operands.a)*operands.a===0||(operands.b+operands.root)*operands.b===0);
   if(!zeroLogOperand||c.native.duration!==5||c.native.conversion?.eax!==0||actual!==correctedGloveCases.get(c.name))errors.push(row);
   corrections.push(row);
  }else if(actual!==c.native.duration)errors.push(row);else exact.push(row);
 }
 return {scope:'Complete original465cb0 with controlled target point and particle allocation;63 matching duration cases and6 separately documented singular/cancellation corrections. No arbitrary target-selection, trajectory, native pixel or live-level claim.',compared:fixture.cases.length,exact,corrections,errors};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const report=compareGloveLaunch();fs.writeFileSync('evidence/native/glove-launch-comparison.json',JSON.stringify(report,null,2)+'\n');
 console.log(JSON.stringify({compared:report.compared,exact:report.exact.length,corrections:report.corrections.length,errors:report.errors}));if(report.errors.length)process.exitCode=1;
}
