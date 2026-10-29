import{restoreRoutePlayerPhase}from'./route_player_phase.mjs';
/** Offline source-controller route candidates. No live state or earned inventory writes. */
import fs from'node:fs';import{Matrix4}from'three';import{poseModel}from'../src/animation.js';import{NativeProxyCollision}from'../src/proxy-collision.js';import{TriangleWorld}from'../src/game/collision.js';import{NativeObjectStates}from'../src/object-state.js';import{NativePlayer}from'../src/game/player.js';import{NativePlayerContacts}from'../src/game/player-contacts.js';
const input=process.argv[2],output=process.argv[3]||'level04-boulder-route-planning';
const base='.local/reference/earned-level04-course2-site/assets/',d=JSON.parse(fs.readFileSync(base+'scenes/level.04.json')),h=JSON.parse(fs.readFileSync(base+'models/charact/denis.win/output.bin.json')),def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8'),m=JSON.parse(fs.readFileSync(base+'models/objects/kula-1_4/output.bin.json')),placement=d.proxies.find(a=>a.name==='kula'),snap=JSON.parse(fs.readFileSync('evidence/browser/'+(input||'level04-course3-tunnel-exit-state')+'.json')),observed=snap.proxies.find(a=>a.name==='kula'),matrix=new Matrix4().fromArray(observed.matrix),runs=[];
const paths=[[[10000,-414]],[[9100,-414],[9160,-640]],[[9050,-414],[9130,-620]],[[9000,-414],[9130,-620]],[[9000,-440],[9100,-620]],[[9050,-470],[9140,-620]]];
for(const jump of[false,true])for(const path of paths){
 const states=new NativeObjectStates(d);if(input)states.restore(snap.objects);const world=new TriangleWorld(d.collisions,256,{objectStates:states});world.setDynamicParts(snap.dynamicParts.filter(a=>a.name!=='kula'));
 const collider=new NativeProxyCollision(m,placement),positions=new Float32Array(m.mesh.sourcePositions.length),floor=world.floorAt({x:7720,y:2150,z:-414},{above:0,objectMask:9});
 const p=new NativePlayer(h,def,{position:{x:7720,y:floor.y,z:-414},yawUnits:49152,coordinateZ:-1,initialAnimation:'stop'});if(input){Object.assign(p,structuredClone(snap.playerPhysics));p.position={x:snap.state.x,y:snap.state.y,z:snap.state.z};p.yawUnits=snap.state.yawUnits;p.sourceFrame=Math.floor(snap.state.frame);p.targetFrame=p.sourceFrame+1;}p.tick=input?snap.tick:27000;restoreRoutePlayerPhase(p,(input?snap:null));p.floorHeight=p.position.y;p.grounded=true;
 let trigger=null,ended=false,index=0,t=0,unsafe=false;const hits=[],samples=[];
 const contact=new NativePlayerContacts(p,{objects:states,hurt:(amount,info)=>{hits.push({tick:p.tick,amount,position:{...p.position},info:{tick:info.tick}});return false;}});
 for(;t<1700;t++){
  if(trigger===null&&p.position.x>=7780&&p.position.x<=7908&&p.position.z>=-524.3&&p.position.z<=-304.3){trigger=p.tick;states.get('x_podest').runtimeFlags|=1;}
  const age=trigger===null?0:p.tick-trigger;
  if(trigger!==null&&age>=988&&!ended){states.get('a_kula').runtimeFlags|=1;states.get('x_totem-kula').runtimeFlags|=1;ended=true;}
  if(!ended){poseModel(m,m.motions[0],age/4,positions);collider.update(positions,matrix);world.updateDynamicPart(collider.part);}
  const target=path[index],held=new Set();
  if(target){const dx=target[0]-p.position.x,dz=target[1]-p.position.z;if(Math.hypot(dx,dz)<18)index++;else{const yaw=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((yaw-p.yawUnits)<<16)>>16;if(Math.abs(delta)<4096)held.add('forward');if(delta<-650)held.add('turnLeft');if(delta>650)held.add('turnRight');if(jump&&index===0)held.add('jump');}}
  p.update({held},{move:(...a)=>{const r=world.move(...a);contact.process(r.contacts,{position:r.position,grounded:r.grounded,tick:p.tick});return r;}});
  if(!(p.tick&3))samples.push({tick:p.tick,age:p.tick-trigger,...p.position,animation:p.animation,index});
  if(hits.length||p.position.y<1900){unsafe=true;break;}if(index>=path.length&&ended)break;
 }
 runs.push({jump,path,elapsed:t,trigger,ended,reached:index>=path.length,unsafe,hits,end:{...p.position},samples});
}
fs.writeFileSync('evidence/browser/'+output+'.json',JSON.stringify({input:input||null,scope:'Separate offline simulation; when input is specified, it seeds only this separate simulation from the read-only state. Otherwise hypothetical offline starting pose7720,-414; never injected. Original model trajectory, static source geometry, source-backed trigger and988tick object removals, source player/contact controller. Current tunnel-exit proxy shapes retained for other objects. Enemy, full script/camera/zone scheduler and live command latency omitted. Candidates require fresh actual runup and trusted input validation.',runs},null,2)+'\n');console.log(runs.map(({samples,...r})=>r));
