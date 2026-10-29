/** Source-only optional-area survey. No game, profile or original writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const source='public/assets/scenes/bonus.08.json',data=JSON.parse(fs.readFileSync(source));
const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
const zones=data.zones.filter(z=>/^zone_tnt\d+$/.test(z.name));
const inside=(x,z,box,margin=0)=>x>=box.min[0]-margin&&x<=box.max[0]+margin&&z>=box.min[2]-margin&&z<=box.max[2]+margin;
const floor=(x,z)=>{const hit=world.floorAt({x,y:-738,z},{above:0,objectMask:1});return hit?{y:hit.y,material:(hit.surfaceFlags&60)>>2,sourceOffset:hit.sourceOffset,normal:hit.normal}:null;};
const groups=[];
for(let first=0;first<data.bonuses.length;first+=6){
 const coins=data.bonuses.slice(first,first+6).map((c,i)=>({...c,index:first+i}));
 const center=[0,2].map(axis=>coins.reduce((sum,c)=>sum+c.position[axis],0)/coins.length);
 const hazard=zones.reduce((a,b)=>Math.hypot(center[0]-(a.min[0]+a.max[0])/2,center[1]-(a.min[2]+a.max[2])/2)<Math.hypot(center[0]-(b.min[0]+b.max[0])/2,center[1]-(b.min[2]+b.max[2])/2)?a:b);
 const observations=coins.map(c=>{
  const [x,,z]=c.position,dx=x-center[0],dz=z-center[1],length=Math.hypot(dx,dz);
  // A geometric target within the original30-unit pickup square, displaced
  // away from the bomb. This does not simulate inertia, turns or body contact.
  const target=[x+dx/length*25,z+dz/length*25];
  return {index:c.index,position:c.position,floor:floor(x,z),pointInsideTrigger:inside(x,z,hazard),candidateTarget:target,targetFloor:floor(...target),targetInsideExpandedTrigger:inside(...target,hazard,15)};
 });
 groups.push({first,last:first+5,center,hazard,coins:observations});
}
const materials={};for(const part of data.collisions)for(const type of part.types)materials[(type&60)>>2]=(materials[(type&60)>>2]??0)+1;
const files=[source,'src/game/collision.js','src/game/pickups.js','src/game/vehicles.js','tools/survey_bonus08_route.mjs'];
const report={scope:'Read-only authored bonus.08 geometry/data survey. Initial static floor only; animated TNT proxy/body collision, inertia and actual timed traversal are not simulated. Candidate targets are geometric leads, not verified inputs. No browser, native process, saved-state mutation or earned optional-content claim.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),
 spawn:data.spawn,spawnFloor:floor(data.spawn.position[0],data.spawn.position[2]),materials,
 timer:{source:data.scripts.prog_ini,scriptFrames:1800,logicalTicks:7200,secondsAt125Hz:57.6,returnToken:'bonus_3'},
 enemyRecords:data.enemies.map(e=>({id:e.id,enemyname:e.enemyname,enabledWin:e.enabledWin,flags:e.flags,disabledReason:e.disabledReason})),
 triggerBehavior:{source:data.scripts.prog_run,count:zones.length,damage:20,referencePoint:'hero position plus64 on Y; no radius expansion in bInside',oneShot:true},groups};
fs.writeFileSync('evidence/browser/bonus08-source-survey.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({groups:groups.length,coins:data.bonuses.length,materials,spawnFloor:report.spawnFloor,unsafeCandidates:groups.flatMap(g=>g.coins).filter(c=>c.targetInsideExpandedTrigger||!c.targetFloor).map(c=>c.index),activeEnemies:report.enemyRecords.filter(e=>e.enabledWin).length},null,2));
