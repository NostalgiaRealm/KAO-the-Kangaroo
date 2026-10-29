/** Bounded read-only route planning with original pendulum geometry and animation. */
import fs from 'node:fs';
import {Object3D} from 'three';
import {poseModel} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerLedge} from '../src/game/ledge.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const data=JSON.parse(fs.readFileSync('public/assets/scenes/level.03.json'));
const hero=JSON.parse(fs.readFileSync('public/assets/models/charact/denis.win/output.bin.json'));
const def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8');
const placements=data.proxies.filter(p=>/wahadlo2[abc]/i.test(p.name));
const models=placements.map(p=>{const model=JSON.parse(fs.readFileSync(`public/assets/models/objects/${p.model.toLowerCase()}/output.bin.json`));const object=new Object3D();object.position.fromArray(p.position);object.scale.setScalar(p.scale);applyNativeProxyRotation(object,p.rotationRaw);object.updateMatrixWorld();const proxy=new NativeProxyCollision(model,p),vertices=new Float32Array(model.mesh.sourcePositions.length);return {placement:p,model,object,proxy,vertices,phase:p.name.endsWith('a')?0:p.name.endsWith('b')?33:67};});
const runs=[];
for(const route of ['left-edge'])for(const phase of [0,50,100,150,200,250,300,350]){
 const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)}),p=new NativePlayer(hero,def,{position:{x:-11484.56,y:223,z:-7855.96},yawUnits:13000,coordinateZ:-1,initialAnimation:'stop'});new NativePlayerLedge(p,{world});
 let tick=0;const hits=[],samples=[];
 const commands=route==='left-edge'?[[-11640,-7820],[-11930,-7960],[-12350,-7650],[-12500,-7200],[-12320,-6860]]:route==='right-edge'?[[-11640,-7750],[-11590,-7480],[-12000,-7150],[-12320,-6860]]:[[-11640,-7750],[-11900,-7540],[-12300,-7200],[-12320,-6860]];
 for(const target of commands){for(let t=0;t<700;t++){
  if(Math.hypot(target[0]-p.position.x,target[1]-p.position.z)<25)break;
  const parts=models.map(m=>{poseModel(m.model,m.model.motions[0],(Math.floor((tick+phase)/4)+m.phase)%100,m.vertices);return m.proxy.update(m.vertices,m.object.matrixWorld)});world.setDynamicParts(parts);
  const desired=Math.round(Math.atan2(-(target[0]-p.position.x),target[1]-p.position.z)*32768/Math.PI)&65535,delta=((desired-p.yawUnits)<<16)>>16,held=new Set();if(Math.abs(delta)<4096)held.add('forward');if(delta<-650)held.add('turnLeft');if(delta>650)held.add('turnRight');if(target===commands[0])held.add('jump');
  p.update({held},{move:(...args)=>{const r=world.move(...args);for(const c of r.contacts)if(placements.some(m=>m.sourceOffset===c.item.sourceOffset)&&!hits.some(h=>h.sourceOffset===c.item.sourceOffset))hits.push({tick,sourceOffset:c.item.sourceOffset,position:{...p.position}});return r;}});
  if(tick%4===0)samples.push({tick,...p.position,animation:p.animation});tick++;
  if(p.position.y<0)break;
 }if(p.position.y<0)break;}
 runs.push({route,phase,tick,hits,end:{...p.position},samples});
}
fs.writeFileSync('evidence/browser/level03-pendulum-planning.json',JSON.stringify({scope:'Offline original collision geometry/three 100-frame pendulum loops and current controller, arbitrary initial phase. No live writes; excludes damage impulses, enemies, camera and electrical beams. Planning guides trusted input and does not prove live completion.',placements:placements.map(p=>({name:p.name,sourceOffset:p.sourceOffset,damage:p.damage})),runs},null,2)+'\n');
console.log(JSON.stringify(runs.map(({route,phase,tick,hits,end})=>({route,phase,tick,hits,end})),null,2));
