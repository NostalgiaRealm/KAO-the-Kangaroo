/** Static exact-D7 floor/track survey; no live page or control inputs. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Matrix4} from 'three';
import {TriangleWorld} from '../evidence/browser/build-D7-wt8RR/src/game/collision.js';
import {NativeObjectStates} from '../evidence/browser/build-D7-wt8RR/src/object-state.js';
import {sampleTrackPosition} from '../evidence/browser/build-D7-wt8RR/src/object-motion.js';
const source='.local/reference/validated-D7-wt8RR-site/assets/scenes/level.11.json',data=JSON.parse(fs.readFileSync(source));
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const moving=new Map(data.motionObjects.map(m=>[m.id,{...m,matrix:new Matrix4().makeTranslation(...m.position),previousMatrix:new Matrix4().makeTranslation(...m.position)}]));
world.setMotionTransforms(moving,2);
const platforms=Object.fromEntries(data.motionObjects.filter(m=>/^pal\d+$/.test(m.name)).map(m=>[m.name,{...m,part:data.collisions.find(p=>p.sourceOffset===m.id)}]));
const round=n=>Math.round(n*100)/100;
const center=p=>[p.position[0],p.position[2]];
function floor(xz){const f=world.floorAt({x:xz[0],y:500,z:xz[1]},{above:0,objectMask:9});return f?{y:f.y,id:f.object,normalY:f.normalY,material:(f.surfaceFlags&60)>>2}:null;}
function edge(name,toward,inset=18){const p=platforms[name],c=center(p),d=toward.map((v,i)=>v-c[i]),len=Math.hypot(...d),u=d.map(v=>v/len);let limit=0;
 for(let r=0;r<=110;r+=.25){const xz=c.map((v,i)=>v+u[i]*r),f=floor(xz);if(f?.id!==p.id||f.y<p.position[1]+150)break;limit=r;}
 const xz=c.map((v,i)=>v+u[i]*(limit-inset));return{point:xz.map(round),radius:round(limit),inset,floor:floor(xz)};
}
const chains=[{name:'first',start:[8780,-2320],names:[4,5,6,7,8],end:[10410,-1640]},{name:'second',start:[10410,-1640],names:[9,10,11,12,13],end:[12000,-1100]},{name:'upper',start:[12250,-3730],names:[14,15,16,17],end:[13750,-3730]}];
function bankEdge(name,bank){const p=platforms[name],c=center(p),d=bank.map((v,i)=>v-c[i]),len=Math.hypot(...d),u=d.map(v=>v/len),top=p.position[1]+p.part.bounds.max[1];
 for(let r=90;r<=len+160;r+=1){const xz=c.map((v,i)=>v+u[i]*r),f=floor(xz);if(f&&!platforms[data.collisions.find(q=>q.sourceOffset===f.id)?.name]&&Math.abs(f.y-top)<90&&f.normalY>.8){const inside=xz.map((v,i)=>v+u[i]*18);return{point:inside.map(round),floor:floor(inside),shoreDistance:round(r),inset:18};}}
 throw Error('No bank on surveyed ray '+name);
}
function top(name,phaseTicks){const p=platforms[name],q=((phaseTicks%640)+640)%640;return sampleTrackPosition(p.tracks[0],Math.floor(q/4),q%4)[1]+p.part.bounds.max[1];}
function ranges(values){const out=[];for(const n of values){const last=out.at(-1);if(last&&n===last[1]+1)last[1]=n;else out.push([n,n]);}return out;}
const result=[];
for(const c of chains){const names=c.names.map(n=>'pal'+n),rows=[];
 const add=(from,to,takeoff,landing)=>rows.push({from,to,takeoff,landing,horizontalDistance:round(Math.hypot(...takeoff.point.map((v,i)=>v-landing.point[i])))});
 add('bank',names[0],bankEdge(names[0],c.start),edge(names[0],c.start));
 for(let i=0;i<names.length-1;i++){const a=names[i],b=names[i+1];add(a,b,edge(a,center(platforms[b])),edge(b,center(platforms[a])));const row=rows.at(-1);row.centerDistance=round(Math.hypot(...center(platforms[a]).map((v,k)=>v-center(platforms[b])[k])));row.phaseScreens=[80,100,120].map(flight=>({assumedFlightTicks:flight,departureSourcePhaseTicks:ranges(Array.from({length:640},(_,q)=>q).filter(q=>top(b,q+320+flight)-top(a,q)<=20)),criterion:'destination top at arrival no more than20 above source top at takeoff; geometry screen only, not proven flight timing'}));}
 add(names.at(-1),'bank',edge(names.at(-1),c.end),bankEdge(names.at(-1),c.end));result.push({name:c.name,rows});
}
const report={scope:'Exact frozen-D7 static edge/floor and motion survey.18-unit inset is a candidate foot-position margin, not swept clearance or earned traversal. Phase screens assume nominal half-cycle separation; use observed restored frames for actual planning.',sceneSha256:crypto.createHash('sha256').update(fs.readFileSync(source)).digest('hex'),source:'evidence/browser/build-D7-wt8RR/src',timing:{frameTicks:4,frames:160,periodTicks:640,evenStartScriptDelayFrames:80,evenStartDelayTicks:320,phaseFromObserved:'4 * moving.motion.frame + (globalTick & 3); advance from observed lastTick/playing, not wall time'},chains:result};
fs.writeFileSync('evidence/native/level11-rest/water-edge-candidates.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(result.map(c=>({chain:c.name,edges:c.rows.map(r=>({from:r.from,to:r.to,a:r.takeoff.point,b:r.landing.point,d:r.horizontalDistance}))})),null,2));
