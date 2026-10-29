/** Actual runtime helper/caller comparison. Original executable fixtures include
 * real414910 root sampling, independently checked against the runtime sampler. */
import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {nativeDeathRootSample,advanceDeadBodyRoot,NativeDeathAngel} from '../src/game/death-angel.js';
import {applyIceBodyRoot,advanceIceInertia} from '../src/game/player-ice.js';
const f=Math.fround;
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
export function runtimeIceStep(c,rawRoot){
 const object=a=>({x:a[0],y:a[1],z:a[2]}),p={iceInertia:(c.inertia??[3,4,0]).map(f),iceInertiaActive:c.active??true,position:object((c.position??[123.25,456.5,-789.75]).map(f)),yawUnits:c.yaw??0,coordinateZ:1,rootScale:c.rootScale??1};
 let angelPosition=(c.angelPosition??[11,22,33]).map(f);
 const q=((c.yaw??0)&65535)>>>3,s=sine(q),cos=sine(q+2048);
 if(c.angelActive){
  advanceIceInertia(p);
  const [x,y,z]=rawRoot;
  angelPosition=[f(angelPosition[0]-f(f(f(cos*x)*.25)+f(f(s*z)*.25))),f(angelPosition[1]+f(y*.25)),f(angelPosition[2]-f(f(f(cos*z)*.25)-f(f(s*x)*.25)))];
 }else applyIceBodyRoot(p,p.position,rawRoot);
 return {position:[p.position.x,p.position.y,p.position.z],angelPosition,inertia:p.iceInertia};
}
function callerStep(c,hero,angel){
 const object=a=>({x:f(a[0]),y:f(a[1]),z:f(a[2])}),vector=p=>[p.x,p.y,p.z];
 const p={position:object(c.position??[123.25,456.5,-789.75]),yawUnits:c.yaw??0,coordinateZ:1,iceInertia:(c.inertia??[3,4,0]).map(f),iceInertiaActive:c.active??true,
  phase:c.phase??0,rootScale:c.rootScale??1,sourceAnimation:c.source??'ice',animation:c.target??c.source??'ice',sourceFrame:c.sourceFrame??0,targetFrame:c.targetFrame??1,
  blendFrames:c.blend??0,blendProgress:c.progress??0,motions:new Map(hero.motions.map(m=>[m.name,m])),config:{AngelLoopStart:30,AngelCameraRotTime:180,DeathAni:'falldie'}};
 let angelPosition=c.angelPosition??[11,22,33];
 if(c.angelActive){const a=new NativeDeathAngel(p,angel);a.active=true;a.frame=c.angelFrame??30;a.position=object(angelPosition);a.beforePlayerTick();angelPosition=vector(a.position);}
 else advanceDeadBodyRoot(p,p.phase);
 return {position:vector(p.position),inertia:p.iceInertia,angelPosition};
}
function sample(c,hero,angel){
 const quarter=(c.phase??0)*.25,blend=c.blend?f(f((c.progress??0)+quarter)/c.blend):quarter;
 if(c.angelActive){const m=angel.motions[0],frame=c.angelFrame??30;return nativeDeathRootSample(m,frame,m,frame+1,blend);}
 const source=hero.motions.find(m=>m.name===(c.source??'ice')),target=hero.motions.find(m=>m.name===(c.target??c.source??'ice'));
 return nativeDeathRootSample(source,(c.sourceFrame??0)+(c.blend?quarter:0),target,(c.targetFrame??1)+(c.blend?quarter:0),blend);
}
export function compareIce(evidence){
 const hero=JSON.parse(fs.readFileSync('public/assets/models/charact/denis.win/output.bin.json')),angel=JSON.parse(fs.readFileSync('public/assets/models/charact/angel/output.bin.json'));
 const errors=[];let compared=0,maxError=0;
 const compare=(id,actual,expected,keys)=>{compared++;for(const key of keys)for(let i=0;i<3;i++){const d=Math.abs(actual[key][i]-expected[key][i]);maxError=Math.max(maxError,d);if(d)errors.push({id,key,index:i,actual:actual[key][i],expected:expected[key][i],error:d});}};
 for(const c of evidence.cases){
  const rawRoot=sample(c,hero,angel);compare(c.name,{rawRoot},c.native,['rawRoot']);
  compare(c.name,callerStep(c,hero,angel),c.native,['position','angelPosition','inertia']);
 }
 for(const sequence of evidence.sequences){
  let current={...sequence.initial};
  for(const row of sequence.samples){const c={...current,sourceFrame:row.sourceFrame,targetFrame:row.targetFrame,phase:row.phase},next=callerStep(c,hero,angel);
   compare(`${sequence.name}-${row.tick}`,next,row.native,['position','inertia']);current={...current,...next};}
 }
 return {scope:'Actual runtime material1 helper through dead-body/angel root callers. Original shipped roots and real native4644c0/414910 fixtures; no collision/input graph/fight/level parity claim.',compared,maxError,errors};
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
 const result=compareIce(JSON.parse(fs.readFileSync('evidence/native/player-ice-emulated.json')));
 fs.writeFileSync('evidence/native/player-ice-comparison.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({...result,errors:result.errors.slice(0,10)},null,2));
}
