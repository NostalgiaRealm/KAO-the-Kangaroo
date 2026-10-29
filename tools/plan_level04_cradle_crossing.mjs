import{restoreRoutePlayerPhase}from'./route_player_phase.mjs';
/** Phase candidates for an observed cradle approach; no live-state writes. */
import fs from 'node:fs';
import {Matrix4} from 'three';
import {poseModel} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
const base='.local/reference/earned-level04-course2-site/assets/';
const data=JSON.parse(fs.readFileSync(base+'scenes/level.04.json'));
const hero=JSON.parse(fs.readFileSync(base+'models/charact/denis.win/output.bin.json'));
const model=JSON.parse(fs.readFileSync(base+'models/objects/kolyska/output.bin.json'));
const def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8');
const input=process.argv[2]||'level04-course3-cradle-approach-state';
const snap=JSON.parse(fs.readFileSync('evidence/browser/'+input+'.json'));
const name=process.argv[3]||'kolyska1',target=JSON.parse(process.argv[4]||'[1370,-34]');
const placement=data.proxies.find(p=>p.name===name),observed=snap.proxies.find(p=>p.name===name),runs=[];
for(const delay of(process.argv[6]?JSON.parse(process.argv[6]):[0,40,80,120,160,200,240]))for(const offset of(process.argv[5]?JSON.parse(process.argv[5]):[null,-200,-150,-100,-50])){
 const states=new NativeObjectStates(data);states.restore(snap.objects);
 const world=new TriangleWorld(data.collisions,256,{objectStates:states});world.setDynamicParts(snap.dynamicParts);
 const collider=new NativeProxyCollision(model,placement),positions=new Float32Array(model.mesh.sourcePositions.length),matrix=new Matrix4().fromArray(observed.matrix);
 const p=new NativePlayer(hero,def,{position:{x:snap.state.x,y:snap.state.y,z:snap.state.z},yawUnits:snap.state.yawUnits,coordinateZ:-1,initialAnimation:'stop'});
 Object.assign(p,structuredClone(snap.playerPhysics));p.tick=snap.tick;restoreRoutePlayerPhase(p,snap);p.floorHeight=p.position.y;p.sourceFrame=Math.floor(snap.state.frame);p.targetFrame=p.sourceFrame+1;
 new NativePlayerLedge(p,{world});const hits=[],samples=[];
 const contact=new NativePlayerContacts(p,{objects:states,hurt:(amount,{tick})=>{hits.push({tick,amount,position:{...p.position}});return false;}});
 const step=held=>{const frame=observed.frame+((snap.tick&3)+(p.tick-snap.tick))/4;poseModel(model,model.motions[0],frame,positions);collider.update(positions,matrix);world.updateDynamicPart(collider.part);
  p.update({held},{move:(...a)=>{const r=world.move(...a);contact.process(r.contacts,{position:r.position,grounded:r.grounded,tick:p.tick});return r;}});
  if(!(p.tick&3))samples.push({tick:p.tick,...p.position,animation:p.animation});};
 for(let t=0;t<delay;t++)step(new Set());
 let elapsed=0;
 for(;elapsed<500;elapsed++){
  const dx=target[0]-p.position.x,dz=target[1]-p.position.z;if(Math.hypot(dx,dz)<18||hits.length||p.position.y<1800)break;
  const yaw=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((yaw-p.yawUnits)<<16)>>16,held=new Set();
  if(Math.abs(delta)<4096)held.add('forward');if(delta<-650)held.add('turnLeft');if(delta>650)held.add('turnRight');
  if(offset!==null&&p.position.x>=placement.position[0]+offset)held.add('jump');step(held);
 }
 runs.push({delay,jumpOffset:offset,elapsed,reached:Math.hypot(target[0]-p.position.x,target[1]-p.position.z)<18,hits,end:{...p.position},samples});
}
const report={scope:'Offline source-controller candidates seeded from an actual read-only pause, frozenCY6 terrain and dynamic proxy shapes. First cradle follows observed frame plus logical time/4; other proxy shapes remain frozen. Stops at first damaging contact instead of simulating health/knockback. Full renderer/event ordering and live input latency are omitted. No live writes.',snapshot:input,tick:snap.tick,name,target,runs};
fs.writeFileSync('evidence/browser/'+input+'-crossing-planning.json',JSON.stringify(report,null,2)+'\n');
console.log(runs.map(({samples,hits,...r})=>({...r,hits:hits.length})));
