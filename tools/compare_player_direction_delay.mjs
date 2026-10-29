import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {advanceDirectionDelay,delayedForwardDisplacement} from '../src/game/player-direction-delay.js';
export function compareDirectionDelay(evidence){
 const f=Math.fround,errors=[];let compared=0;
 const step=(c,state)=>{
  const flags=new Set(c.held??[]);if(c.advance!==false)advanceDirectionDelay(state,flags);
  const fspeed=f(c.forwardSpeed??2.3),bspeed=f(c.backwardSpeed??1.15),sspeed=f(c.strafeSpeed??.8);
  let forward=flags.has('FORW')?fspeed:0;if(flags.has('BACK'))forward=f(forward-bspeed);
  if(evidence.delayedAnimations.includes(c.source??'jmp2'))forward=delayedForwardDisplacement(state,fspeed,bspeed);
  let strafe=flags.has('STRR')?sspeed:0;if(flags.has('STRL'))strafe=f(strafe-sspeed);
  return {counts:{...state},forward,strafe};
 };
 const check=(name,actual,expected)=>{compared++;if(JSON.stringify(actual)!==JSON.stringify(expected))errors.push({name,actual,expected});};
 for(const c of evidence.cases)check(c.name,step(c,{...c.counts}),c.native);
 for(const s of evidence.sequences){const state={...s.initial};for(const row of s.rows)check(`${s.name}-${row.wrap}`,step(row,state),row.native);}
 return {scope:'Direction counter and PC24 displacement helpers against original counter slice/full465740. Source-animation selection, immediate strafe and sequential release/repress covered; whole controller integration is tested separately.',compared,errors};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const result=compareDirectionDelay(JSON.parse(fs.readFileSync('evidence/native/player-direction-delay-emulated.json')));
 fs.writeFileSync('evidence/native/player-direction-delay-comparison.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify(result,null,2));
 if(result.errors.length)process.exitCode=1;
}
