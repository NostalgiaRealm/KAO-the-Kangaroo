/** Authored static support only; no control simulation, browser, or save writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const source='public/assets/scenes/level.08.json',snapshot='evidence/browser/level08-course1-retry1-bonus-bank-state.json';
const data=JSON.parse(fs.readFileSync(source)),observed=JSON.parse(fs.readFileSync(snapshot));
const objects=new NativeObjectStates(data);objects.restore(observed.objects);
const world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'),256,{objectStates:objects});
const south=process.argv[2]==='south';
const rows=[];
for(let z=south?8700:8325;z<=(south?9100:8650);z+=25)for(let x=south?5600:5850;x<=(south?6300:6375);x+=25){
  const hit=world.floorAt({x,y:250,z},{above:0,objectMask:1});
  rows.push({x,z,y:hit?.y??null,normal:hit?.normal??null,owner:hit?.object??null});
}
const report={scope:'Authored static floor support with observed16502 object visibility/collision state. No body sweep, jump trajectory, enemy timing, native reference, or earned bonus-entry claim. No browser or original/save writes.',sourceBundle:process.env.KAO_PLANNING_SOURCE_BUNDLE??null,planningManifest:process.env.KAO_PLANNING_MANIFEST??null,rows,sources:Object.fromEntries([source,snapshot,'src/game/collision.js','tools/plan_level08_bonus_approach_survey.mjs'].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))};
fs.writeFileSync(`evidence/browser/level08-bonus-${south?'south':'approach'}-floor-survey.json`,JSON.stringify(report,null,2)+'\n');
for(const z of south?[8750,8800,8850,8900,8950,9000,9050]:[8375,8425,8475,8525,8575,8625])console.log(z,rows.filter(p=>p.z===z).map(p=>`${p.x}:${p.y===null?'none':p.y.toFixed(1)}(${p.owner??'-'})`).join(' '));
