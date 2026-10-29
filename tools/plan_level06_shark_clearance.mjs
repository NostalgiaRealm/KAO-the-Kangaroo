/** CPU-only conservative contact survey. No browser connection or save writes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {playerIntersectsActor} from '../src/game/combat.js';
const base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/'),json=p=>JSON.parse(fs.readFileSync(p,'utf8'));
const data=json(base+'scenes/level.06.json'),model=json(base+'models/charact/rekin/output.bin.json');
const objects=new NativeObjectStates(data);objects.resolve({object:'x_dziura',method:'vCollide',args:[false]})();
const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
const actors=data.enemies.filter(e=>e.id==='rekin').map(e=>({name:e.enemyname,model,motion:1,frame:0,position:{x:e.path[0][0],y:e.path[0][1],z:e.path[0][2]},yawDegrees:e.angle}));
function risks(position){const found=[];for(const actor of actors){const frames=[];for(actor.frame=0;actor.frame<model.motions[1].frameCount;actor.frame++)if(playerIntersectsActor({position,coordinateZ:-1},actor,-16,-1))frames.push(actor.frame);if(frames.length)found.push({name:actor.name,frames});}return found;}
const prior=json('evidence/browser/level06-pool-geometry-candidate.json'),sampleRisks=prior.samples.map(s=>({tick:s.tick,position:s.position,risks:risks(s.position)})).filter(s=>s.risks.length);
const step=25,nx=67,nz=70,x0=-900,z0=-6000,grid=[];
for(let iz=0;iz<nz;iz++)for(let ix=0;ix<nx;ix++){
 const x=x0+ix*step,z=z0-iz*step,hit=world.floorAt({x,y:1900,z},{above:0,objectMask:9});
 const y=hit?.y??null,material=hit?(hit.surfaceFlags&60)>>>2:null;
 const risk=y!==null?risks({x,y,z}):[];
 grid.push({x,z,y,material,risk: risk.map(r=>r.name),walkable:y!==null&&y>=1700&&y<=1760&&material!==6&&material!==7&&!risk.length});
}
const index=(x,z)=>Math.round((z0-z)/step)*nx+Math.round((x-x0)/step),start=index(-300,-6000),goal=index(150,-7250);
const queue=[start],prev=new Map([[start,null]]);
while(queue.length&&!prev.has(goal)){
 const a=queue.shift(),ix=a%nx,iz=Math.floor(a/nx);
 for(const [dx,dz]of [[0,1],[1,0],[-1,0],[0,-1]]){
  const xx=ix+dx,zz=iz+dz,b=zz*nx+xx;if(xx<0||xx>=nx||zz<0||zz>=nz||prev.has(b)||!grid[b].walkable||Math.abs(grid[b].y-grid[a].y)>8)continue;
  prev.set(b,a);queue.push(b);
 }
}
const path=[];if(prev.has(goal))for(let at=goal;at!==null;at=prev.get(at))path.unshift(grid[at]);
const corners=path.filter((p,i)=>i===0||i===path.length-1||p.x-path[i-1].x!==path[i+1].x-p.x||p.z-path[i-1].z!==path[i+1].z-p.z).map(p=>[p.x,p.y,p.z]);
const files=['tools/plan_level06_shark_clearance.mjs','src/game/combat.js',base+'scenes/level.06.json',base+'models/charact/rekin/output.bin.json'];
const report={scope:'Conservative source contact geometry only, not live or earned progression. Each shark is at authored path[0], authored yaw and every one of its51 animation bounds; zero authored walk/attack speed keeps this bounded basis useful, but actual script activation/cooldowns/AI and input latency are not simulated. The isolated world disables x_dziura as its original zone does. Grid tests hero samples+64/+100 with native contact reach−16, floor1700..1760, per-cell step<=8 and no material6/7. No body-radius sweep or animated proxy collision; any path remains an unplayed planning hint.',sources:Object.fromEntries(files.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),actors:actors.map(({model,...a})=>a),geometryCandidate:{sampleCount:prior.samples.length,riskSampleCount:sampleRisks.length,risks:sampleRisks},conservativeGrid:{step,nx,nz,start,goal,pathFound:path.length>0,corners,grid}};
fs.writeFileSync('evidence/browser/level06-shark-clearance.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({riskSampleCount:sampleRisks.length,riskActors:[...new Set(sampleRisks.flatMap(s=>s.risks.map(r=>r.name)))],pathFound:path.length>0,corners},null,2));
