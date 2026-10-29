/** Static exact-D7 bank-target preparation. No model or live control input. */
import fs from 'node:fs';import crypto from 'node:crypto';import assert from 'node:assert/strict';
import {Matrix4} from 'three';
import {TriangleWorld} from '../evidence/browser/build-D7-wt8RR/src/game/collision.js';
import {NativeObjectStates} from '../evidence/browser/build-D7-wt8RR/src/object-state.js';
import {parseContinuousRoute} from './observed_route_controller.mjs';
const asset='.local/reference/validated-D7-wt8RR-site/assets/scenes/level.11.json',bytes=fs.readFileSync(asset),data=JSON.parse(bytes),world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
world.setMotionTransforms(new Map(data.motionObjects.map(m=>[m.id,{...m,matrix:new Matrix4().makeTranslation(...m.position),previousMatrix:new Matrix4().makeTranslation(...m.position)}])),2);
const specifications=[{chain:'first',from:'pal8',owner:69930,y:-355.4,old:[10253.74,-1853.31],lateral:35},{chain:'second',from:'pal13',owner:14552,y:-357.86,old:[11887,-1100.36],lateral:0},{chain:'upper',from:'pal17',owner:1490,y:-96.6,old:[13605.73,-3730.09],lateral:0}];
const route={scene:'level.11',scope:'UNVERIFIED static-bank jump alternatives. Targets moved30 units deeper along the old jump ray; pal8 additionally35 units laterally toward owner69930 interior to avoid coplanar owner61484 seam. Exact support samples do not prove a successful jump or swept clearance. Fresh actual context, phase screen, full model and actual owner verification required. Combined minimumY is-510; use the upper-only companion with-305 for pal17.',driverContract:{stopOnDamage:true,minimumY:-510,maxObservationGapTicks:32},reviewExpectations:{},sections:{}},rows=[];
for(const spec of specifications){
 const m=data.motionObjects.find(m=>m.name===spec.from),v=[spec.old[0]-m.position[0],spec.old[1]-m.position[2]],length=Math.hypot(...v),u=v.map(n=>n/length),perp=[-u[1],u[0]],target=spec.old.map((x,i)=>x+30*u[i]+spec.lateral*perp[i]),samples=[];
 for(const radius of [0,8,16,28,41])for(let i=0;i<(radius?64:1);i++){
  const angle=i*Math.PI/32,x=target[0]+radius*Math.cos(angle),z=target[1]+radius*Math.sin(angle),floor=world.floorAt({x,y:500,z},{above:0,objectMask:9});
  assert.equal(floor?.object,spec.owner,`${spec.from} ring${radius} owner`);assert.ok(floor.normalY>.8&&Math.abs(floor.y-spec.y)<2,`${spec.from} floor height/normal`);assert.equal((floor.surfaceFlags&60)>>2,0);
  samples.push({radius,angle,x,z,y:floor.y,owner:floor.object,normalY:floor.normalY,material:0});
 }
 for(const hold of [60,75]){
  const name=`${spec.chain}-water-${spec.from}-to-bank-jump${hold}-settled`;
  route.sections[name]=[{kind:'face',target,tolerance:650,maxTicks:400},{kind:'wait',ticks:32},{kind:'walk',target,radius:16,maxTicks:400,jump:true,jumpTicks:hold,land:true,settleOnLanding:true,landingOwner:spec.owner},{kind:'wait',ticks:24,pauseAfter:true}];
  route.reviewExpectations[name]={grounded:true,floorQueryFound:true,groundObject:spec.owner};
  const parsed=parseContinuousRoute(route,name);assert.equal(parsed.completionOwner,spec.owner);assert.ok(parsed.requiresGrounded);
 }
 rows.push({...spec,target,forwardDepth:30,samples});
}
const report={scope:'Frozen-D7 static bank support only. Four concentric rings through41 units,64 angular probes each pluscenter.41 illustrates arrival16+braking25, not a braking guarantee or swept collision proof. No model, browser or Wine run.',asset,assetSha256:crypto.createHash('sha256').update(bytes).digest('hex'),rows};
fs.writeFileSync('tools/routes/level11-bank-settlement-candidates.json',JSON.stringify(route,null,2)+'\n',{flag:'wx'});
const upper={...route,scope:route.scope+' Upper-only subset retains the earlier-305 fall guard.',driverContract:{...route.driverContract,minimumY:-305},sections:Object.fromEntries(Object.entries(route.sections).filter(([n])=>n.startsWith('upper-')))};
fs.writeFileSync('tools/routes/level11-upper-bank-settlement-candidates.json',JSON.stringify(upper,null,2)+'\n',{flag:'wx'});
fs.writeFileSync('evidence/native/level11-rest/bank-settlement-support.json',JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({sections:Object.keys(route.sections),targets:rows.map(r=>({from:r.from,target:r.target,owner:r.owner,probes:r.samples.length}))},null,2));
