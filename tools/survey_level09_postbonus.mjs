/** Authored geometry/recovery inventory only; never advances a player or world. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../evidence/browser/build-BJtlFwMf/src/game/collision.js';

const bundle='index-BJtlFwMf.js';
const scenePath='.local/reference/validated-BJtlFwMf-site/assets/scenes/level.09.json';
const beforePath='evidence/browser/level09-course1-retry1-lower-cave-context.json';
const data=JSON.parse(fs.readFileSync(scenePath));
const before=JSON.parse(fs.readFileSync(beforePath));
if(before.bundle!==bundle||before.tick!==13542)throw Error('Unexpected pre-bonus observation');
const world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'));
const points=[
  ['coin20-bank',-790,554,862],['western-box10-approach',-710,555,740],
  ['western-box10-launch-area',-710,555,618],['box10-center',-610,657,618],
  ['upper-bank-west-edge',-520,773,618],['upper-bank-interior',-470,773,618],
  ['upper-bank-eastward',-150,773,618],
];
const probes=points.map(([name,x,y,z])=>{
  const hit=world.floorAt({x,y:y+2,z},{above:0,below:10});
  return {name,position:[x,y,z],floor:hit?{y:hit.y,normalY:hit.normalY,object:hit.object,material:(hit.surfaceFlags&60)>>2}:null,
    staticBodySphereBlocked:hit?world.sphereBlocked({x,y:hit.y+64,z},26):null};
});
const pickups=data.bonuses.map((p,index)=>({...p,index,normal:!!(p.difficulty&2)}));
const inputs=[scenePath,beforePath,'evidence/browser/build-BJtlFwMf/src/game/collision.js',
  'evidence/browser/build-BJtlFwMf/src/game/pickups.js','tools/survey_level09_postbonus.mjs'];
const sources=Object.fromEntries(inputs.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]));
const box=data.objectStates.find(o=>o.id===9510);
const report={scope:'Read-only authored geometry and pickup rules on the same immutable BJ source as the earned Level09 run. No player/world stepping, guessed bonus-return state, timing search, browser, save write, or traversal claim. Static sphere probes exclude posed proxies, actors, moving geometry and future activation; isolated endpoints do not prove a body sweep or a jump.',bundle,sources,
  lastPreBonusTick:before.tick,
  recoveryItems:pickups.filter(p=>[1,2,3,4,8].includes(p.type)),
  recoveryConclusion:'No authored Normal life/checkpoint pickup. The only Normal fixed healing item is index50/rawtype4 (+25), already consumed on the current retry. Index77/rawtype1 (+50) is Easy-only. Distant random49 has no guaranteed healing outcome.',
  coinLifeRule:'Archived pickups.js increments lives only when the post-pickup campaign coin count is exactly divisible by50. Future opportunities depend on the actual bonus-return count; neither400 nor a particular bonus coin yield is assumed.',
  nextCoin:pickups.find(p=>p.index===20),laterTenCoin:pickups.find(p=>p.index===67),
  box10:{...box,center:box.bounds.min.map((v,i)=>(v+box.bounds.max[i])/2),topY:box.bounds.max[1],
    lowerFloorY:probes[2].floor.y,firstRise:box.bounds.max[1]-probes[2].floor.y,
    upperFloorY:probes[5].floor.y,secondRise:probes[5].floor.y-box.bounds.max[1]},
  probes,
  nearbyActors:data.enemies.filter(e=>['ESKIMOS3','PINGWIN1'].includes(e.enemyname)),
  nearbyPosedObstacles:data.proxies.filter(p=>p.position[0]>-1500&&p.position[0]<800&&p.position[2]>400&&p.position[2]<1300),
  laterGeometryNote:'Upper bank nearY773 then central bank nearY1064 is a separate unverified ascent. Do not infer a continuous walking ramp or bypass from the higher floor samples. Box11/top1164.923 and box13/top1265.186 are still farther east, before the bridge approach.',
};
const output='evidence/browser/level09-postbonus-static-BJtlFwMf.json';
if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,box10:report.box10,probes:report.probes,recoveryConclusion:report.recoveryConclusion},null,2));
