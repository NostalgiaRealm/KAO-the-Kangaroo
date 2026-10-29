/** Layered static support graph; candidate geometry only, not player physics. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {parseContinuousRoute} from './observed_route_controller.mjs';
const scene=JSON.parse(fs.readFileSync('public/assets/scenes/level.11.json')),world=new TriangleWorld(scene.collisions.filter(p=>p.kind==='static'));
const spacing=20,nodes=[],cells=new Map();
for(let x=10500;x<=12400;x+=spacing)for(let z=-4800;z<=-3460;z+=spacing){
 const list=[];let ceiling=600;
 for(let layer=0;layer<8;layer++){
  const floor=world.floorAt({x,y:ceiling,z},{above:0});if(!floor||floor.y< -490)break;ceiling=floor.y-.05;
  if(floor.normalY<.7||floor.objectDamage)continue;
  if(world.sphereBlocked({x,y:floor.y+34,z},25)||world.sphereBlocked({x,y:floor.y+75,z},25))continue;
  const node={index:nodes.length,x,z,y:floor.y,object:floor.object,normalY:floor.normalY};nodes.push(node);list.push(node);
 }
 cells.set(`${x},${z}`,list);
}
const start=nodes.find(p=>p.x===11400&&p.z===-3500&&p.y< -300);if(!start)throw Error('No supported start');
const targets=nodes.filter(p=>p.x>=12000&&p.z>=-3800&&p.z<=-3600&&p.y> -150);
const runs=[];
for(const maximumRise of [15,30,60,100,150,200]){
 const distance=new Map([[start.index,0]]),previous=new Map(),open=[start];let found;
 while(open.length){open.sort((a,b)=>distance.get(b.index)-distance.get(a.index));const p=open.pop();
  if(targets.some(t=>t.index===p.index)){found=p;break;}
  for(const [dx,dz]of [[20,0],[-20,0],[0,20],[0,-20],[20,20],[20,-20],[-20,20],[-20,-20]])for(const q of cells.get(`${p.x+dx},${p.z+dz}`)||[]){
   const dy=q.y-p.y;if(dy>maximumRise||dy< -30)continue;
   const cost=distance.get(p.index)+Math.hypot(dx,dz)+Math.max(0,dy)*2;
   if(cost>=(distance.get(q.index)??Infinity))continue;distance.set(q.index,cost);previous.set(q.index,p.index);open.push(q);
  }
 }
 const path=[];if(found){let n=found;while(n){path.unshift(n);n=nodes[previous.get(n.index)];}}
 runs.push({maximumRise,reachable:distance.size,path});
}
const result={scope:'20-unit layered static support graph, floor normal>=.7, two radius25 body sphere probes, max30 downward step. Larger up-step cases diagnose ledges and do not prove jump ability/trajectory.',source:'public/assets/scenes/level.11.json',sourceSha256:crypto.createHash('sha256').update(fs.readFileSync('public/assets/scenes/level.11.json')).digest('hex'),nodes:nodes.length,start,runs};
fs.writeFileSync('evidence/native/level11-rest/ascent-layered-survey.json',JSON.stringify(result,null,2)+'\n');
const route={scene:'level.11',scope:'Untested static ramp bypass; no live traversal, enemy clearance or player steering proof. Straight collinear graph runs compressed without cutting graph corners. No264-unit jump.',driverContract:{stopOnDamage:true,minimumY:-500,forwardCone:2048,maxObservationGapTicks:32},reviewExpectations:{},sections:{}};
const selected=runs.find(r=>r.maximumRise===15);if(selected.path.length!==123)throw Error('Review changed ramp geometry before generating fixed sections');
for(const [name,a,b,attack]of [['ascent-lower-corridor',0,35,true],['ascent-west-ramp',35,64,false],['ascent-return-upper',64,88,false],['ascent-east-bank',88,122,true]]){
 const path=selected.path.slice(a,b+1),corners=[];
 for(let i=1;i<path.length-1;i++){const p=path[i],before=path[i-1],after=path[i+1];if(p.x-before.x!==after.x-p.x||p.z-before.z!==after.z-p.z)corners.push(p);}
 corners.push(path.at(-1));
 route.sections[name]=[...corners.map(p=>({kind:'walk',target:[p.x,p.z],radius:10,maxTicks:1800,land:true,...(attack?{attack:true}:{})})),{kind:'wait',ticks:32,pauseAfter:true}];
 route.reviewExpectations[name]={start:[path[0].x,path[0].y,path[0].z],endpoint:[path.at(-1).x,path.at(-1).y,path.at(-1).z],grounded:true,floorQueryFound:true,groundObject:path.at(-1).object,sourceGraphIndices:[a,b],warning:'Metadata only; verify actual support/enemies and pause coast. Static body probes do not establish swept clearance.'};
 parseContinuousRoute(route,name);
}
fs.writeFileSync('tools/routes/level11-ascent-ramp-candidates.json',JSON.stringify(route,null,2)+'\n');
console.log(JSON.stringify({nodes:nodes.length,runs:runs.map(r=>({maximumRise:r.maximumRise,reachable:r.reachable,pathLength:r.path.length})),sections:Object.keys(route.sections)},null,2));
