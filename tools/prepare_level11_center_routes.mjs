/** Frozen-D7 route correction only. No browser or live input. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Matrix4} from 'three';
import {TriangleWorld} from '../evidence/browser/build-D7-wt8RR/src/game/collision.js';
import {NativeObjectStates} from '../evidence/browser/build-D7-wt8RR/src/object-state.js';
const asset='.local/reference/validated-D7-wt8RR-site/assets/scenes/level.11.json';
const bytes=fs.readFileSync(asset),data=JSON.parse(bytes),world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
world.setMotionTransforms(new Map(data.motionObjects.map(m=>[m.id,{...m,matrix:new Matrix4().makeTranslation(...m.position),previousMatrix:new Matrix4().makeTranslation(...m.position)}])),2);
const centers=new Map(data.motionObjects.filter(m=>/^pal(?:[4-9]|1[0-7])$/.test(m.name)).map(m=>{
 const part=data.collisions.find(p=>p.sourceOffset===m.id),target=[m.position[0]+(part.bounds.min[0]+part.bounds.max[0])/2,m.position[2]+(part.bounds.min[2]+part.bounds.max[2])/2];
 const probes=[{radius:0,angle:0},...Array.from({length:32},(_,i)=>({radius:41,angle:i*Math.PI/16}))].map(p=>{
  const x=target[0]+p.radius*Math.cos(p.angle),z=target[1]+p.radius*Math.sin(p.angle),f=world.floorAt({x,y:500,z},{above:0,objectMask:9});
  if(f?.object!==m.id||f.normalY<.8||f.y<m.position[1]+150)throw Error('Center/interior support check failed '+m.name);
  return{x,z,y:f.y,owner:f.object,normalY:f.normalY};
 });
 return[m.name,{id:m.id,target,localBounds:part.bounds,probes}];
}));
const files=[['first-water-detached','first-water-center'],['second-water-braking','second-water-center'],['upper-water-braking','upper-water-center']],report={scope:'Static target correction, not jump validation. 41-unit ring = 16 arrival radius + illustrative 25 braking drift, point queries only; no swept/player guarantee.',asset,assetSha256:crypto.createHash('sha256').update(bytes).digest('hex'),centers:Object.fromEntries(centers),files:[]};
for(const [source,dest] of files){
 const from=`tools/routes/level11-${source}-candidates.json`,to=`tools/routes/level11-${dest}-candidates.json`,original=fs.readFileSync(from),route=JSON.parse(original),changed=[];
 for(const [name,steps] of Object.entries(route.sections)){
  const match=name.match(/-to-(pal\d+)-(?:jump\d+|edge|stage)$/);if(!match)continue;
  const center=centers.get(match[1]);if(!center)throw Error('Missing platform '+match[1]);
  for(const step of steps){
   if(step.kind==='face')step.target=[...center.target];
   if(step.kind==='walk'&&step.jump){step.target=[...center.target];step.radius=16;step.settleOnLanding=true;step.landingOwner=center.id;changed.push(name);}
  }
 }
 route.scope='UNVERIFIED center-target replacements after the pal10-to-pal11 postlanding reversal. Moving jumps use radius16, settleOnLanding and landingOwner. Existing braking stages preserved except their facing target now points to the destination center. Requires updated controller, fresh paused context, detached model and actual support verification. Historical phase waits must be regenerated.';
 route.correctionProvenance={source:from,sourceSha256:crypto.createHash('sha256').update(original).digest('hex'),geometryEvidence:'evidence/native/level11-rest/center-route-correction.json',failure:'Actual pal11 grounded at29026, then reversed toward old leading-edge target and fell; no product physics defect established.'};
 fs.writeFileSync(to,JSON.stringify(route,null,2)+'\n',{flag:'wx'});report.files.push({from,to,movingJumpSections:changed});
}
fs.writeFileSync('evidence/native/level11-rest/center-route-correction.json',JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify(report.files.map(f=>({file:f.to,jumps:f.movingJumpSections.length})),null,2));
