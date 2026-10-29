/** Read-only static endpoints for the authored route above podest90. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../evidence/browser/build-CRP2wjzP/src/game/collision.js';
const source='.local/reference/validated-CRP2wjzP-site/assets/scenes/level.09.json';
const data=JSON.parse(fs.readFileSync(source)),world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'));
const rows=[];
for(const [x,z] of [[3802,-2035],[3860,-2070],[3900,-2100],[3950,-2130],[4000,-2170],[4050,-2200],[4100,-2230],[4151,-2259],[4260,-2350],[4360,-2440],[4460,-2530],[4564,-2626],[4660,-2720],[4764,-2818],[4860,-2920],[4960,-3012],[5060,-3110],[5160,-3210],[5260,-3310],[5360,-3410],[5460,-3510],[5560,-3610],[5580,-3800],[5580,-3980]]){
 const hit=world.floorAt({x,y:3200,z},{above:0,below:1400});
 rows.push({x,z,y:hit?.y??null,normalY:hit?.normalY??null,owner:hit?.object??null,blocked:hit?world.sphereBlocked({x,y:hit.y+64,z},26):null});
}
const out={scope:'Authored static endpoints only, not swept reachability or hazards; excludes posed/moving geometry.',sources:Object.fromEntries([source,'tools/survey_level09_exit_bank.mjs'].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),rows};
fs.writeFileSync('evidence/browser/level09-exit-bank-static-CRP2wjzP.json',JSON.stringify(out,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify(rows,null,2));
