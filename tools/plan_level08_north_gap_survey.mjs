/** Static authored support only; does not reproduce visibility, controls or earned traversal. */
import fs from 'node:fs';import crypto from 'node:crypto';import {TriangleWorld} from '../src/game/collision.js';
const file='public/assets/scenes/level.08.json',data=JSON.parse(fs.readFileSync(file)),world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'));
const points=[];for(let z=8550;z<=8930;z+=20)for(let x=9630;x<=9970;x+=20){const h=world.floorAt({x,y:200,z},{above:0,objectMask:1});if(h&&h.y>-300)points.push({x,z,y:h.y,owner:h.object});}
const report={scope:'Static authored floor probes around the gap after actual north-gap24215. No object-visibility, body sweep, jump or live success claim.',sourceBundle:process.env.KAO_PLANNING_SOURCE_BUNDLE,planningManifest:process.env.KAO_PLANNING_MANIFEST,hash:crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex'),points};
fs.writeFileSync('evidence/browser/level08-north-gap-floor-survey.json',JSON.stringify(report,null,2)+'\n');for(let z=8550;z<=8930;z+=20){const a=points.filter(p=>p.z===z);console.log(z,a.map(p=>`${p.x}:${Math.round(p.y)}/${p.owner}`).join(' '));}
