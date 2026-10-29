/** Static late-Level11 candidate preparation; no game/runtime state access. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {parseContinuousRoute} from './observed_route_controller.mjs';
const source='public/assets/scenes/level.11.json',bytes=fs.readFileSync(source),scene=JSON.parse(bytes);
const world=new TriangleWorld(scene.collisions.filter(p=>p.kind==='static'));
const hazards=scene.collisions.filter(p=>p.damage&&p.bounds&&p.bounds.max[0]>11000);
const specifications={
 'late-third-ice-south':{start:[12000,-1100],points:[[12200,-1100],[12330,-1240],[12450,-1350],[12600,-1480],[12850,-1500]],queryY:-250},
 'late-penguin-approach':{start:[12850,-1500],points:[[13010,-1740],[13030,-1900]],queryY:-250},
 'late-penguin-random-item':{start:[13030,-1900],points:[[13090,-2092],[12940,-2250],[12700,-2500]],queryY:-250,attack:true},
 'late-lower-bend':{start:[12700,-2500],points:[[12450,-2520],[12150,-2520],[11850,-2550],[11650,-2800],[11550,-2950],[11500,-3100]],queryY:-250,attack:true},
 'late-gap-stage':{start:[11500,-3100],points:[[11450,-3190],[11400,-3220]],queryY:-250},
 'late-gap-jump':{start:[11400,-3220],points:[[11400,-3500]],queryY:-250,jump:true},
 'late-upper-bank':{start:[12000,-3800],points:[[12150,-3750],[12250,-3730]],queryY:0,attack:true},
 'late-final-snowman':{start:[13750,-3730],points:[[13870,-3720],[14050,-3680],[14180,-3700]],queryY:0,attack:true},
 'late-final-ice-one':{start:[14180,-3700],points:[[14300,-3750],[14350,-3840],[14500,-3860],[14620,-3800],[14740,-3720],[14870,-3710]],queryY:0},
 'late-final-ice-two':{start:[14870,-3710],points:[[14980,-3810],[15000,-3940],[15100,-4100],[15240,-4160],[15380,-4170],[15510,-4210]],queryY:0},
 'late-final-health-detour':{start:[15510,-4210],points:[[15500,-4320],[15485,-4430],[15382,-4416]],queryY:0},
 'late-final-health-return':{start:[15382,-4416],points:[[15485,-4430],[15630,-4390],[15700,-4490]],queryY:0},
 'late-final-health-bypass':{start:[15510,-4210],points:[[15680,-4250],[15700,-4370],[15700,-4490]],queryY:0},
 'late-final-ice-three':{start:[15700,-4490],points:[[15690,-4630],[15710,-4790],[15880,-4800],[15980,-4710],[16100,-4580],[16240,-4550]],queryY:0},
 'late-final-ice-four':{start:[16240,-4550],points:[[16370,-4620],[16480,-4780],[16620,-4800],[16730,-4700],[16740,-4530],[16740,-4400],[16765,-4350]],queryY:0},
 'late-finish-ramp':{start:[16765,-4350],points:[[16775,-4230],[16775,-4100],[16900,-3940],[17000,-3780]],queryY:500},
 'late-finish-volume':{start:[17000,-3780],points:[[17168,-3536]],queryY:500},
 'late-finish-volume-hop':{start:[17000,-3780],points:[[17168,-3536]],queryY:500,jump:true,jumpTicks:35},
};
const route={scene:'level.11',scope:'Untested static-supported candidates only. Fresh actual context and exact-build detached validation required per section; no dynamic enemy safety, inertia/braking or jump success claim.',driverContract:{stopOnDamage:true,minimumY:-500,maxObservationGapTicks:32,forwardCone:3072},reviewExpectations:{},sections:{}};
const floor=(x,z,y)=>{const f=world.floorAt({x,y,z},{above:0});return f?{y:f.y,normalY:f.normalY,object:f.object,material:(f.surfaceFlags&60)>>2,damage:f.objectDamage}:null;};
const clearance=(x,z)=>Math.min(...hazards.map(h=>Math.hypot(Math.max(h.bounds.min[0]-x,0,x-h.bounds.max[0]),Math.max(h.bounds.min[2]-z,0,z-h.bounds.max[2]))));
const sections={};
for(const [name,s]of Object.entries(specifications)){
 const steps=s.points.map(target=>({kind:'walk',target,radius:s.jump?18:20,maxTicks:s.jump?650:1400,land:true,...(s.attack?{attack:true}:{}),...(s.jump?{jump:true,jumpTicks:s.jumpTicks??75}:{})}));
 if(s.jump)steps.unshift({kind:'face',target:s.points[0],tolerance:350,maxTicks:200},{kind:'wait',ticks:12});
 steps.push({kind:'wait',ticks:32,pauseAfter:true});route.sections[name]=steps;
 const endpoint=s.points.at(-1),endpointFloor=floor(endpoint[0],endpoint[1],s.queryY);
 route.reviewExpectations[name]={startXZ:s.start,grounded:true,floorQueryFound:true,groundObject:endpointFloor?.object??null,warning:name==='late-upper-ascent-jump'?'Unresolved264-unit ascent and narrow shoulders: do not send before fresh model proves admission/clearance/landing.':s.jump?'Jump trajectory and landing unverified; do not chain.':'Neutral wait is candidate braking only; verify actual ice inertia and pause coast.'};
 parseContinuousRoute(route,name);
 const samples=[];let from=s.start;
 for(const to of s.points){
   const distance=Math.hypot(to[0]-from[0],to[1]-from[1]),count=Math.ceil(distance/20),nx=-(to[1]-from[1])/distance,nz=(to[0]-from[0])/distance;
   for(let j=0;j<=count;j++){const t=j/count,x=from[0]+t*(to[0]-from[0]),z=from[1]+t*(to[1]-from[1]);
     samples.push({x,z,floor:floor(x,z,s.queryY),pillarClearance:clearance(x,z),shoulders:[-40,40].map(q=>floor(x+nx*q,z+nz*q,s.queryY))});}
   from=to;
 }
 sections[name]={...s,waypoints:s.points.map(([x,z])=>({x,z,floor:floor(x,z,s.queryY),pillarClearance:clearance(x,z)})),minimumPillarClearance:Math.min(...samples.map(s=>s.pillarClearance)),
   missingSupport:samples.filter(s=>!s.floor).length,below500:samples.filter(s=>s.floor?.y< -500).length,steepSupport:samples.filter(s=>s.floor&&s.floor.normalY<.7).length,missingShoulderSupport:samples.filter(s=>s.shoulders.some(f=>!f)).length,samples};
}
const out='evidence/native/level11-rest/late-route-static-survey.json',routeOut='tools/routes/level11-late-static-candidates.json';
fs.writeFileSync(routeOut,JSON.stringify(route,null,2)+'\n');
fs.writeFileSync(out,JSON.stringify({scope:'Static source floor samples every at most20 units and40-unit side probes; point/AABB checks only, no swept body clearance, animated hazards, AI, player integration, phase or runtime validation.',source,sha256:crypto.createHash('sha256').update(bytes).digest('hex'),sections},null,2)+'\n');
console.log(JSON.stringify({routeOut,out,sections:Object.fromEntries(Object.entries(sections).map(([k,{samples,waypoints,points,...v}])=>[k,v]))},null,2));
