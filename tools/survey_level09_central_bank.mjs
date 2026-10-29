/** Read-only authored static probes after actual CRP box10 upper-bank arrival. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../evidence/browser/build-CRP2wjzP/src/game/collision.js';
const source='.local/reference/validated-CRP2wjzP-site/assets/scenes/level.09.json';
const data=JSON.parse(fs.readFileSync(source)),world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'));
const grid=[];
for(const z of [400,500,600,700,800,900,1000,1100])for(const x of [-470,-350,-230,-110,10,130,250,370,490,610,730,850]){
 const f=world.floorAt({x,y:1100,z},{above:500,below:1000});
 grid.push({x,z,y:f?.y??null,owner:f?.object??null,normalY:f?.normalY??null,blocked:f?world.sphereBlocked({x,y:f.y+64,z},26):null});
}
const inputs=[source,'evidence/browser/level09-course2-crp-box10-upper-bank-context.json','tools/survey_level09_central_bank.mjs'];
const out={scope:'Authored static endpoint probes only; excludes moving/posed actors and does not establish traversability.',sources:Object.fromEntries(inputs.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),grid};
fs.writeFileSync('evidence/browser/level09-central-bank-static-CRP2wjzP.json',JSON.stringify(out,null,2)+'\n',{flag:'wx'});
for(const z of [...new Set(grid.map(p=>p.z))])console.log(z,grid.filter(p=>p.z===z).map(p=>`${p.x}:${p.y?.toFixed(0)}${p.blocked?'!':''}`).join(' '));
