/** Original-instruction banking fixtures against the current source port. */
import fs from 'node:fs';
import {NativeVehicleMotion} from '../src/game/vehicles.js';
const fixture='evidence/native/vehicle-banking-emulated.json';
const input=JSON.parse(fs.readFileSync(fixture));
const model=c=>{const m=new NativeVehicleMotion(c.profile,c.definition,c.initial.yaw);m.pitch=c.initial.pitch;return m;};
const normal=a=>({x:a[0],y:a[1],z:a[2]});
const delta=(a,b)=>Math.abs(((a-b+32768)&65535)-32768);
const results=[];
for(const c of input.cases){
 if(c.nullObject)continue; // Port adapter never calls an unattached motion object.
 const m=model(c);m.banking(normal(c.normal));
 results.push({id:c.id,actual:m.pitch,expected:c.native.pitch,error:delta(m.pitch,c.native.pitch)});
}
const sequences=[];
for(const c of input.sequences){
 const m=model(c);let maximum=0,differentSamples=0,firstDifference=null;
 for(const r of c.samples){m.yaw=r.yaw;m.banking(normal(r.normal));const error=delta(m.pitch,r.native.pitch);
  maximum=Math.max(maximum,error);if(error){differentSamples++;firstDifference??={tick:r.tick,actual:m.pitch,expected:r.native.pitch,error};}}
 sequences.push({id:c.id,samples:c.samples.length,maximum,differentSamples,firstDifference});
}
const report={fixture,cases:results.length,exactCases:results.filter(r=>!r.error).length,
 maximum:Math.max(...results.map(r=>r.error)),differences:results.filter(r=>r.error),sequences,
 scope:'Independent isolated native x86 arithmetic; differences remain explicit. No ordinary route or integrated floor collision claim.'};
fs.writeFileSync('evidence/native/vehicle-banking-comparison.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({...report,differences:report.differences.slice(0,8)},null,2));
