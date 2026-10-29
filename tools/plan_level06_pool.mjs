/** Hypothetical final-pool geometry test only. No browser or real save writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
const base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/'),read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p));
const outer=process.argv[3]==='outer';
const data=json(base+'scenes/level.06.json'),objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});
// Original zone_dziura disables this floor. Apply it only to this isolated
// hypothetical world; no historical or running level state is modified.
objects.resolve({object:'x_dziura',method:'vCollide',args:[false]})();
const p=new NativePlayer(json(base+'models/charact/denis.win/output.bin.json'),read(base+'text/charact/denis.win/anim3.def'),{position:{x:-300,y:1712,z:-6000},yawUnits:32768,coordinateZ:-1,initialAnimation:'stop'});
const effects=new NativePlayerEffects(p);new NativePlayerSliding(p);new NativePlayerLedge(p,{world,objects});
const samples=[],milestones=[],zone=data.zones.find(z=>z.name==='zone_the_end');let inside=false;
const step=(held=new Set())=>{p.update({held},{move:(from,to,player,context)=>world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}})});const point=[p.position.x,p.position.y+64,p.position.z];inside||=point.every((v,i)=>v>=zone.min[i]&&v<=zone.max[i]);if(!(p.tick&7))samples.push({tick:p.tick,position:{...p.position},animation:p.animation,material:p.surfaceMaterial,floor:p.floorHeight,phase:p.capturePhase()});};
for(let i=0;i<20;i++)step();
const targets=outer?json('evidence/browser/level06-shark-clearance.json').conservativeGrid.corners.slice(1).map(p=>[p[0],p[2]]).concat([[500,-7420]]):[[-300,-6400],[-100,-6500],[150,-6600],[150,-6750],[150,-7000],[150,-7250],[500,-7420]];
for(let index=0;index<targets.length;index++){
 const target=targets[index],jump=index===targets.length-1;let reached=false,elapsed=0,reason=null;
 for(;elapsed<1200;elapsed++){
  if(p.position.y<1600){reason='below-pool-support';break;}
  const dx=target[0]-p.position.x,dz=target[1]-p.position.z;if(Math.hypot(dx,dz)<15){reached=true;break;}
  const desired=Math.atan2(-dx,dz)*32768/Math.PI,delta=((Math.round(desired)-p.yawUnits)<<16)>>16,held=new Set();
  if(delta< -650)held.add('turnLeft');if(delta>650)held.add('turnRight');if(Math.abs(delta)<4096)held.add('forward');if(jump)held.add('jump');step(held);
 }
 milestones.push({target,jump,reached,reason,elapsed,tick:p.tick,position:{...p.position},animation:p.animation});if(!reached)break;
}
for(let i=0;i<120&&p.position.y>=1600;i++)step();
const files=[base+'scenes/level.06.json','src/game/player.js','src/game/player-effects.js','src/game/collision.js','tools/plan_level06_pool.mjs'];
if(outer)files.push('evidence/browser/level06-shark-clearance.json');
const report={scope:'Isolated synthetic start at the final pool, not actual earned progression. Uses source player/floor/body collision with original lower-hole collision disabled. Tests static clearance and held-jump reach only; no shark AI, zone scripts, particles, model-proxy collision, camera, RNG or campaign commit. The direct candidate crosses shark paths; the outer candidate follows a conservative contact grid but still needs actual timing/AI validation. Neither is an approved complete live route. Native exit predicate uses heroY+64.',variant:outer?'outer':'direct',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),targets,milestones,everInsideNativeExit:inside,end:{tick:p.tick,position:p.position,animation:p.animation,health:p.health},sharkPaths:data.enemies.filter(e=>e.id==='rekin').map(e=>({name:e.enemyname,position:e.position,path:e.path})),samples};
fs.writeFileSync('evidence/browser/level06-pool-'+(outer?'outer-':'')+'geometry-candidate.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({...report,sources:undefined,samples:undefined,sharkPaths:undefined},null,2));
