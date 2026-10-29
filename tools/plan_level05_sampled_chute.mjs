/** CPU-only hypothetical continuation initialized from a saved read-only plateau
 * observation. This process never connects to the browser or writes saved games.
 * It is not a native archive restoration or a claim of an earned traversal. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p)),base=(process.argv[2]||'public/assets/').replace(/\/?$/,'/');
const observedPath='evidence/browser/level05-course1-plateau-state.json',observed=json(observedPath);
const data=json(base+'scenes/level.05.json'),model=json(base+'models/charact/denis.win/output.bin.json'),definition=read(base+'text/charact/denis.win/anim3.def');
const path=[[observed.state.x,observed.state.z],...data.enemies.find(e=>e.enemyname==='ENEMY0').path.map(v=>[v[0],v[2]]),[-400,-9970],[0,-10100],[450,-10250],[750,-10250]];
const lengths=[0];for(let i=1;i<path.length;i++)lengths.push(lengths.at(-1)+Math.hypot(path[i][0]-path[i-1][0],path[i][1]-path[i-1][1]));
function along(distance){let i=0;while(i<path.length-2&&lengths[i+1]<distance)i++;const t=Math.min(1,(distance-lengths[i])/(lengths[i+1]-lengths[i]));return [path[i][0]+t*(path[i+1][0]-path[i][0]),path[i][1]+t*(path[i+1][1]-path[i][1])];}
const configs=[];for(const lookahead of[200,300,400])for(const holdTicks of[4,8,16,24])configs.push({name:`observed-${lookahead}-hold${holdTicks}`,lookahead,holdTicks,throttle:'backward'});
if(process.argv[3])configs.splice(0,configs.length,...configs.filter(c=>c.name===process.argv[3]));
const results=[];
for(const config of configs){
 const objects=new NativeObjectStates(data);objects.restore(observed.objects);const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
 const p=new NativePlayer(model,definition,{initialAnimation:'stop',position:{x:observed.state.x,y:observed.state.y,z:observed.state.z},yawUnits:observed.state.yawUnits,coordinateZ:-1});
 Object.assign(p,structuredClone(observed.playerPhysics));p.restorePhase(observed.playerPhase);p.rootScale=1;p.health=observed.state.health;
 const sliding=new NativePlayerSliding(p);sliding.restore(observed.sliding);const effects=new NativePlayerEffects(p);
 let progress=0,index=0,missing=0,maxCrossTrack=0,completed=false,reason='tick limit',lastKeys='',command;
 const samples=[],commands=[],milestones=[];let held=new Set(),previousObservation=null,observedHeading=p.yawUnits,nearest,target,delta;
 for(let tick=0;tick<18000;tick++){
  if(tick%config.holdTicks===0){
  nearest=null;
  for(let i=index;i<Math.min(index+3,path.length-1);i++){
   const a=path[i],b=path[i+1],dx=b[0]-a[0],dz=b[1]-a[1],t=Math.max(0,Math.min(1,((p.position.x-a[0])*dx+(p.position.z-a[1])*dz)/(dx*dx+dz*dz)));
   const distance=Math.hypot(p.position.x-a[0]-t*dx,p.position.z-a[1]-t*dz);
   if(!nearest||distance<nearest.distance)nearest={index:i,progress:lengths[i]+t*(lengths[i+1]-lengths[i]),distance};
  }
  if(nearest.index>index){index=nearest.index;milestones.push({index,tick:p.tick,position:{...p.position},heading:p.yawUnits,mode:sliding.mode});}
  progress=Math.max(progress,nearest.progress);maxCrossTrack=Math.max(maxCrossTrack,nearest.distance);
  target=along(progress+config.lookahead);const dx=target[0]-p.position.x,dz=target[1]-p.position.z;
  const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535;
  let heading=p.yawUnits;
  if(sliding.mode&&previousObservation){
   const dx=p.position.x-previousObservation.x,dz=p.position.z-previousObservation.z;
   if(Math.hypot(dx,dz)>.05)observedHeading=Math.atan2(-dx,dz)*32768/Math.PI;
   heading=observedHeading;
  }else observedHeading=heading;
  previousObservation={...p.position};
  delta=((Math.round(desired-heading))<<16)>>16;held=new Set();
  if(delta<-500)held.add('turnLeft');if(delta>500)held.add('turnRight');
  if(!sliding.mode){if(Math.abs(delta)<4096)held.add('forward');}
  else if(config.throttle!=='neutral')held.add(config.throttle);
  }
  const key=[...held].sort().join('+');if(key!==lastKeys||!command){command={tick:p.tick,held:[...held],ticks:0,position:{...p.position},guideIndex:index};commands.push(command);lastKeys=key;}command.ticks++;
  const result={tick:p.tick,position:{...p.position},yaw:p.yawUnits,animation:p.animation,mode:sliding.mode,material:p.surfaceMaterial,floorHeight:p.floorHeight,grounded:p.grounded,crossTrack:nearest.distance,progress,target,held:[...held]};
  if(!(tick&7))samples.push(result);
  const end=data.zones.find(z=>z.name==='zone_the_end');if(['x','y','z'].every((k,i)=>p.position[k]>=end.min[i]&&p.position[k]<=end.max[i])){completed=true;reason='origin inside authored exit volume; no script dispatch simulated';break;}
  p.update({held},{move:(from,to,player,context)=>world.move(from,to,player,{...context,afterFloor:(position,surface)=>{effects.applySurface({...surface,position});context.afterFloor?.(position,surface);}})});
  missing=Number.isFinite(p.floorHeight)?0:missing+1;
  if(missing>=80||p.position.y< -8500){reason='lost chute support';break;}
  if(p.health<=0){reason='health';break;}
 }
 results.push({config,completed,reason,progress,maxCrossTrack,end:{tick:p.tick,position:p.position,mode:sliding.mode,health:p.health,yaw:p.yawUnits},milestones,commands,samples});
}
const sources=[observedPath,base+'scenes/level.05.json','src/game/player.js','src/game/player-effects.js','src/game/sliding.js','src/game/vehicles.js','tools/plan_level05_sampled_chute.mjs'];
const report={scope:'CPU-only hypothetical local continuation using authored geometry and source-backed player/sliding kernels. Initial pose/phase is copied into an isolated new process from a read-only CSd plateau observation; this is not a native archive restoration, new-build earned state, live injection, complete game simulation or completed course. Static object flags are initialized from that same observation. No enemy AI, source event scripts, active particles, pickup collection, fall lifecycle, camera or historical RNG is simulated. All native guide heights are ignored. Control decisions use only sampled XYZ, yaw and sliding mode, with keys held unchanged between observations; internal velocity/strafe are never read by the controller. The monotonic XZ tracker and lookahead controller are candidate input policies only. Exit membership is geometric, not a vNext dispatch or campaign commit.',sources:Object.fromEntries(sources.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),path,results};
const suffix=process.argv[3]?'-'+process.argv[3]:'';fs.writeFileSync(`evidence/browser/level05-sampled-chute${suffix}.json`,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify(results.map(({commands,samples,milestones,...r})=>({...r,guideSegments:milestones.length})),null,2));
