/** Read-only authored chute survey. No browser, controls, or saved-state writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';

const source=process.argv[2]||'public/assets/scenes/level.05.json';
const bytes=fs.readFileSync(source),data=JSON.parse(bytes);
const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
const guide=data.enemies.find(e=>e.enemyname==='ENEMY0').path;
const end=data.zones.find(z=>z.name==='zone_the_end');
const points=guide.map(p=>[p[0],p[2]]);
// The last authored guide ends before the exit. These are survey probes only.
points.push([-400,-9970],[0,-10100],[450,-10250],[885,-10355]);
function floors(x,z){
  const out=[];let y=1000;
  for(let i=0;i<10;i++){
    const hit=world.floorAt({x,y,z},{above:0,minimumNormal:.05});
    if(!hit||hit.y< -9000)break;
    out.push({y:hit.y,material:(hit.surfaceFlags&0x3c)>>>2,normalY:hit.normal.y,owner:hit.object});
    y=hit.y-1;
  }
  return out;
}
const sections=[];
for(let i=0;i<points.length;i++){
  const [x,z]=points[i],before=points[Math.max(0,i-1)],after=points[Math.min(points.length-1,i+1)];
  const dx=after[0]-before[0],dz=after[1]-before[1],length=Math.hypot(dx,dz)||1;
  const candidates=floors(x,z),snow=candidates.filter(f=>f.material===5),center=snow[0]||candidates[0]||null;
  const cross=[];
  for(let offset=-500;offset<=500;offset+=25){
    const px=x-dz/length*offset,pz=z+dx/length*offset,near=floors(px,pz).filter(f=>center&&Math.abs(f.y-center.y)<350);
    cross.push({offset,x:px,z:pz,floors:near});
  }
  let left=0,right=0;
  for(const direction of[-1,1])for(let offset=25;offset<=500;offset+=25){
    const row=cross.find(p=>p.offset===direction*offset);
    if(!row.floors.some(f=>f.material===5))break;
    if(direction<0)left=offset;else right=offset;
  }
  sections.push({index:i,kind:i<guide.length?'authored-disabled-guide-XZ':'exit-approach-probe',x,z,authoredGuideY:guide[i]?.[1]??null,candidates,center,cross,continuousMaterial5Offsets:{left:-left,right},ambiguousMaterial5:snow.length>1});
}
const segments=[];
for(let i=0;i<points.length-1;i++){
  const a=points[i],b=points[i+1],length=Math.hypot(b[0]-a[0],b[1]-a[1]);
  const samples=[];
  for(let distance=0;distance<=length;distance+=75){
    const u=distance/length,x=a[0]+(b[0]-a[0])*u,z=a[1]+(b[1]-a[1])*u;
    const candidates=floors(x,z);samples.push({distance,x,z,candidates});
  }
  segments.push({from:i,to:i+1,length,samples,withoutMaterial5:samples.filter(s=>!s.candidates.some(f=>f.material===5)).length});
}
const pickups=data.bonuses.filter(p=>(p.difficulty&2)&&p.position[1]< -1500).map((p,index)=>{
  let best=null;
  for(let i=0;i<points.length-1;i++){
    const a=points[i],b=points[i+1],dx=b[0]-a[0],dz=b[1]-a[1];
    const u=Math.max(0,Math.min(1,((p.position[0]-a[0])*dx+(p.position[2]-a[1])*dz)/(dx*dx+dz*dz)));
    const distance=Math.hypot(p.position[0]-a[0]-u*dx,p.position[2]-a[1]-u*dz);
    if(!best||distance<best.distance)best={segment:i,u,distance};
  }
  return {...p,index,nearestGuideXZ:best,floors:floors(p.position[0],p.position[2])};
});
const exitProbes=[];
for(const x of[700,738,750,780,800,885])for(const z of[-10220,-10250,-10300,-10355]){
  const floor=floors(x,z)[0]||null,y=floor?.y;
  const xzInside=x>=end.min[0]&&x<=end.max[0]&&z>=end.min[2]&&z<=end.max[2];
  exitProbes.push({x,z,floor,originInsideZone:!!floor&&xzInside&&y>=end.min[1]&&y<=end.max[1],nativeTriggerInsideZone:!!floor&&xzInside&&y+64>=end.min[1]&&y+64<=end.max[1]});
}
const report={scope:'CPU-only static authored geometry survey. Disabled ENEMY0 guide XZ is a candidate centerline; its Y is not used for movement. Original TriangleWorld floor queries, 25-unit cross sections and 75-unit along-guide probes do not establish capsule clearance, steering feasibility, landing safety, dynamic state, or earned progression. Exit extension is a survey hypothesis, not an input route. Bare origin membership is listed separately from source0043e3b0 trigger membership at heroY+64; the exit center is valid for the actual trigger. Earlier bare-origin inference that only the western edge was safe was incorrect.',source,sourceSha256:crypto.createHash('sha256').update(bytes).digest('hex'),end,sections,segments,pickups,exitProbes};
fs.writeFileSync('evidence/browser/level05-chute-geometry.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({sections:sections.map(({index,x,z,center,continuousMaterial5Offsets,kind})=>({index,x,z,y:center?.y,material:center?.material,width:continuousMaterial5Offsets,kind})),segmentGaps:segments.filter(s=>s.withoutMaterial5).map(({from,to,withoutMaterial5,samples})=>({from,to,withoutMaterial5,total:samples.length})),pickups:pickups.length},null,2));
