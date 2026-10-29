/** Compare independent native-instruction fixtures to current port kernels. */
import fs from 'node:fs';
import {NativeVehicleMotion} from '../src/game/vehicles.js';
const input=JSON.parse(fs.readFileSync('evidence/native/vehicle-motion-emulated.json'));
const axes=['x','y','z'],results=[];let maxFloatError=0,maxAngleError=0;
for(const c of input.cases){
 const m=new NativeVehicleMotion(c.profile,c.definition,c.initial.yaw);
 m.restore({...c.initial,velocity:Object.fromEntries(axes.map((k,i)=>[k,c.initial.velocity[i]])),control:{}});
 m.advanceControls(c.control);const control=m.snapshot(),delta=m.displacement(c.movement),movement=m.snapshot();
 const actual=[control,movement],expected=[c.nativeAfterControl,c.nativeAfterMovement],errors={};
 for(let stage=0;stage<2;stage++){
  const prefix=stage?'movement':'control',a=actual[stage],b=expected[stage];
  for(const key of ['strafe','bank']){const error=Math.abs(a[key]-b[key]);maxFloatError=Math.max(maxFloatError,error);if(error)errors[prefix+'.'+key]={actual:a[key],expected:b[key],error};}
  for(const key of ['yaw','pitch','roll']){const error=Math.abs(((a[key]-b[key]+32768)&65535)-32768);maxAngleError=Math.max(maxAngleError,error);if(error)errors[prefix+'.'+key]={actual:a[key],expected:b[key],error};}
  for(const [i,k]of axes.entries()){const error=Math.abs(a.velocity[k]-b.velocity[i]);maxFloatError=Math.max(maxFloatError,error);if(error)errors[prefix+'.velocity.'+k]={actual:a.velocity[k],expected:b.velocity[i],error};}
 }
 for(const [i,k]of axes.entries()){const error=Math.abs(delta[k]-c.nativeAfterMovement.position[i]);maxFloatError=Math.max(maxFloatError,error);if(error)errors['movement.delta.'+k]={actual:delta[k],expected:c.nativeAfterMovement.position[i],error};}
 results.push({id:c.id,errors});
}
const sequences=[];
for(const c of input.sequences??[]){
 const m=new NativeVehicleMotion(c.profile,c.definition,c.initial.yaw);
 m.restore({...c.initial,velocity:Object.fromEntries(axes.map((k,i)=>[k,c.initial.velocity[i]])),control:{}});
 const position=[...c.initial.position],maximum={position:0,velocity:0,strafe:0,bank:0,yaw:0,roll:0,pitch:0};let firstDifference=null;
 for(const r of c.samples){
  m.yaw=(m.yaw+r.externalYawDelta)&65535;const delta=m.displacement(r.movement);for(const[i,k]of axes.entries())position[i]=Math.fround(position[i]+delta[k]);
  if(!(r.tick&3))m.advanceControls(r.control);
  const a=m.snapshot(),b=r.native,errors={};
  for(const k of ['strafe','bank'])errors[k]=Math.abs(a[k]-b[k]);
  for(const k of ['yaw','roll','pitch'])errors[k]=Math.abs(((a[k]-b[k]+32768)&65535)-32768);
  errors.position=Math.max(...axes.map((k,i)=>Math.abs(position[i]-b.position[i])));errors.velocity=Math.max(...axes.map((k,i)=>Math.abs(a.velocity[k]-b.velocity[i])));
  for(const[k,v]of Object.entries(errors))maximum[k]=Math.max(maximum[k],v);
  if(!firstDifference&&Object.values(errors).some(Boolean))firstDifference={tick:r.tick,errors};
 }
 sequences.push({id:c.id,samples:c.samples.length,maximum,firstDifference});
}
const report={fixture:'evidence/native/vehicle-motion-emulated.json',cases:results.length,exactCases:results.filter(r=>!Object.keys(r.errors).length).length,maxFloatError,maxAngleError,results,sequences,scope:'Independent isolated native x86 kernel arithmetic. This report records discrepancies; it is not a passing test by itself.'};
fs.writeFileSync('evidence/native/vehicle-motion-comparison.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({...report,results:results.filter(x=>Object.keys(x.errors).length).slice(0,3)},null,2));
