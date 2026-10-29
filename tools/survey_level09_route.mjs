/** Read-only Level09 source inventory; no simulation, browser or saved state. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {NativeEvents} from '../src/game/events.js';
import {NativeObjectStates} from '../src/object-state.js';
import {TriangleWorld} from '../src/game/collision.js';
const scenePath='public/assets/scenes/level.09.json',data=JSON.parse(fs.readFileSync(scenePath));
const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'),256,{objectStates:objects});
const events=new NativeEvents(data.scripts.prog_ini,data.scripts.prog_run);
if(events.diagnostics.length)throw Error(JSON.stringify(events.diagnostics));
const normal=rules=>rules.filter(r=>r.mask&2);
const bounds=positions=>{const min=[Infinity,Infinity,Infinity],max=[-Infinity,-Infinity,-Infinity];for(let i=0;i<positions.length;i++){const a=i%3;min[a]=Math.min(min[a],positions[i]);max[a]=Math.max(max[a],positions[i]);}return {min,max};};
const materials={};for(const p of data.collisions)for(const t of p.types)materials[(t&60)>>2]=(materials[(t&60)>>2]||0)+1;
const floor=(position)=>{const hit=world.floorAt({x:position[0],y:position[1],z:position[2]},{above:50,objectMask:9});return hit?{y:hit.y,material:(hit.surfaceFlags&60)>>2,normal:hit.normal,owner:hit.object}:null;};
const pickupCounts={};for(const p of data.bonuses)if(p.difficulty&2)pickupCounts[p.type]=(pickupCounts[p.type]||0)+1;
const inputs=[scenePath,'public/assets/progression.json','src/game/events.js','src/game/collision.js','src/object-state.js','tools/survey_level09_route.mjs','evidence/native/pseudocode/00441df0.c','evidence/native/pseudocode/00441410.c','evidence/native/pseudocode/00441610.c'];
const report={scope:'Authored Level09 inventory and source parser inspection only. Static-only floor queries omit moving and posed-proxy collision and do not execute initial scripts, enemies, physics or a route. No browser, Wine, original/profile writes or earned-progress claim.',sources:Object.fromEntries(inputs.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),
 progression:JSON.parse(fs.readFileSync('public/assets/progression.json')).levels.find(x=>x.scene===data.id),spawn:data.spawn,spawnStaticFloor:floor(data.spawn.position),config:data.config,materialCounts:materials,normalPickupCounts:pickupCounts,
 zones:data.zones.filter(z=>!z.name.startsWith('zone_amb')),proxies:data.proxies.map(({name,model,position,flags,sourceOffset})=>({name,model,position,flags,sourceOffset})),
 enemies:data.enemies.map(e=>({...e,normalEnabled:!!e.enabledWin&&!!(e.difficultyMask&2)})),
 moving:data.motionObjects,objects:data.objectStates,
 collisions:data.collisions.map(p=>({name:p.name,kind:p.kind,flags:p.flags,damage:p.damage,sourceOffset:p.sourceOffset,bounds:bounds(p.positions)})),
 pickups:data.bonuses.map((p,index)=>({...p,index})),normalInitialRules:normal(events.initial.rules),normalRunningRules:normal(events.running.rules),diagnostics:events.diagnostics,
 macroScope:'Original441df0 calls41410 for every DEFINE regardless of current conditional mask.41410 replaces earlier case-insensitive names;41610 expands the current map. Skill conditionals attach masks to action rules, not macro definitions. Level09 therefore uses the final authored define values in all later rules. This is static original-code evidence, not a new emulated/live timing trace.'};
const output='evidence/browser/level09-source-survey.json';if(fs.existsSync(output))throw Error(`Refusing to overwrite ${output}`);fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,spawn:report.spawn,spawnStaticFloor:report.spawnStaticFloor,materials,pickupCounts,activeEnemies:report.enemies.filter(e=>e.normalEnabled).length,zones:report.zones.length,moving:report.moving.length,diagnostics:report.diagnostics},null,2));
