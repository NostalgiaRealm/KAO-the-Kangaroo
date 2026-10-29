import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
const root=new URL('../',import.meta.url),read=p=>fs.readFileSync(new URL(p,root),'utf8');
const evidence=JSON.parse(read('evidence/native/player-turnaround-emulated.json'));
const model=JSON.parse(read('public/assets/models/charact/denis.win/output.bin.json')),definition=read('decoded/charact/denis.win/anim3.def');
export function replayTurnaround(c,coordinateZ=1){
 const position=c.position??[0,100,0],p=new NativePlayer(model,definition,{initialAnimation:c.source,position:{x:position[0],y:position[1],z:position[2]*coordinateZ},coordinateZ});
 Object.assign(p,{tick:100,phase:c.phase,yawUnits:c.yaw,animation:c.target,sourceFrame:c.sourceFrame??0,targetFrame:c.targetFrame??1,blendFrames:c.blend??0,blendProgress:c.progress??0});
 if(c.targetCount!==undefined)p.motions=new Map([...p.motions].map(([name,m])=>[name,name===c.target?{...m,frameCount:c.targetCount}:m]));
 p.multipliers=[(c.forward??0)/(p.config.ForwardSpeed||2.3),0,1,1];
 p.sampledFlags=new Set([...(c.forward?['FORW']:[]),...(c.strafe?[(c.strafe>0?'STRR':'STRL')]:[]),...(c.cachedTurn?['TRNR']:[])]);
 //The original fixture seeds465740's stored globals directly. A flag/profile
 //description is not a substitute for that retained previous-wrap cache.
 p.cachedControls={turn:c.cachedTurn??0,forward:Math.fround(c.forward??0),strafe:Math.fround(c.strafe??0)};
 const observed={};p.update({held:new Set()},{move:(from,to,player)=>{
  if(!c.noCollision){observed.bodyYaw=player.yawUnits;observed.bodyPosition={...to};}
  if(c.collisionYaw!==undefined)player.yawUnits=c.collisionYaw;
  const offset=c.collisionOffset??[0,0,0];
  return {position:c.collisionSuccess===false?from:{x:to.x+offset[0],y:to.y+offset[1],z:to.z+offset[2]*coordinateZ},floorHeight:-Infinity,bodyCollisionRan:!c.noCollision,collisionSucceeded:c.collisionSuccess!==false};
 }});
 return {bodyYaw:observed.bodyYaw??null,position:[p.position.x,p.position.y,p.position.z*coordinateZ],yaw:p.yawUnits,phase:p.phase};
}
export function compareTurnaround(){
 const rows=[];
 for(const c of evidence.cases)for(const coordinateZ of [1,-1]){
  const actual=replayTurnaround(c,coordinateZ),body=c.native.trace.find(t=>t.call==='body'),expected={bodyYaw:body?.yaw??null,position:c.native.position,yaw:c.native.yaw,phase:c.native.phase};
  rows.push({name:c.name,coordinateZ,actual,expected,bodyYawExact:actual.bodyYaw===expected.bodyYaw,finalYawExact:actual.yaw===expected.yaw,phaseExact:actual.phase===expected.phase,
   positionResidual:Math.max(...actual.position.map((x,i)=>Math.abs(x-expected.position[i])))});
 }
 return {scope:'Original dispatcher versus one real NativePlayer update with the same controlled collision leaf, in both Z conventions. Reports every XYZ, phase and yaw row including cardinal/non-cardinal headings and authored blends; no full-scene or cumulative arithmetic claim.',rows,
  bodyYawMismatches:rows.filter(r=>!r.bodyYawExact).length,finalYawMismatches:rows.filter(r=>!r.finalYawExact).length,phaseMismatches:rows.filter(r=>!r.phaseExact).length,positionMismatches:rows.filter(r=>r.positionResidual!==0).length,maxPositionResidual:Math.max(...rows.map(r=>r.positionResidual))};
}
if(process.argv[1]&&import.meta.url===new URL(process.argv[1],'file:').href){const report=compareTurnaround();fs.writeFileSync(process.argv[2]??new URL('evidence/native/player-turnaround-comparison.json',root),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({cases:report.rows.length,bodyYawMismatches:report.bodyYawMismatches,finalYawMismatches:report.finalYawMismatches,maxPositionResidual:report.maxPositionResidual}));}
