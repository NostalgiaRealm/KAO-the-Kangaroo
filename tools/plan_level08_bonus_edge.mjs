import fs from 'node:fs';
import {TriangleWorld} from '../src/game/collision.js';
const d=JSON.parse(fs.readFileSync('public/assets/scenes/level.08.json'));
const world=new TriangleWorld(d.collisions.filter(p=>p.kind==='static'));
const rows=[];
for(let x=6178;x<=6202;x+=2){const h=world.floorAt({x,y:200,z:8528},{above:0,objectMask:1});rows.push({x,y:h?.y??null,owner:h?.object??null});}
const c=d.collisions.find(p=>p.sourceOffset===54534),marked=c.types.map((type,i)=>({type,polygon:c.polygons[i],faceIndex:c.faceIndices[i]})).filter(p=>p.type&0xf00);
const report={scope:'Static bonus takeoff-edge and authored catchable face inventory only. No trajectory/browser/save changes.',sourceBundle:process.env.KAO_PLANNING_SOURCE_BUNDLE,planningManifest:process.env.KAO_PLANNING_MANIFEST,rows,marked};
fs.writeFileSync('evidence/browser/level08-bonus-takeoff-edge.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
