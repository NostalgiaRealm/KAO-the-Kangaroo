/** Offline source moving ledges, approximate trigger timing and player route. */
import fs from'node:fs';import{Matrix4,Quaternion,Vector3}from'three';import{TriangleWorld}from'../src/game/collision.js';import{NativeObjectStates}from'../src/object-state.js';import{NativePlayer}from'../src/game/player.js';import{NativePlayerLedge}from'../src/game/ledge.js';import{NativeFallRecovery}from'../src/game/fall-recovery.js';import{OriginalMotion}from'../src/object-motion.js';
const data=JSON.parse(fs.readFileSync('.local/reference/earned-level04-site/assets/scenes/level.04.json')),hero=JSON.parse(fs.readFileSync('.local/reference/earned-level04-site/assets/models/charact/denis.win/output.bin.json')),def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8'),runs=[];
for(const gap of[0,20,30])for(const jump of[false,true]){
 const states=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:states}),records=new Map(data.motionObjects.map(m=>[m.id,{...m,motion:new OriginalMotion(m.tracks,{playing:false}),matrix:new Matrix4(),previousMatrix:new Matrix4(),started:false}])),player=new NativePlayer(hero,def,{position:{x:-3865.129,y:1693.0814,z:-147.514},yawUnits:45249,coordinateZ:-1,initialAnimation:'stop'});new NativePlayerLedge(player,{world});const fall=new NativeFallRecovery(player,{objects:()=>data.collisions.filter(x=>x.bounds).map(x=>({id:x.sourceOffset,...x.bounds})),sea:{enabled:true,height:1600}});let tick=3821,minY=Infinity,maxFallTicks=0;const samples=[],triggers=[],ended=[];
 const targets=[[-3690,30],[-3550,280],[-3280,350],[-3010,245],[-2840,-60]];
 function step(held){
  for(const r of records.values()){
   const z=data.zones.find(z=>z.name==='zone-'+r.name);
   if(!r.started&&z&&player.position.x>=z.min[0]&&player.position.x<=z.max[0]&&player.position.y>=z.min[1]&&player.position.y<=z.max[1]&&player.position.z>=z.min[2]&&player.position.z<=z.max[2]){r.started=true;r.motion.playing=true;triggers.push({name:r.name,tick,position:{...player.position}})}
   r.previousMatrix.copy(r.matrix);const pose=r.motion.step(tick);r.matrix.compose(new Vector3(...pose.position),new Quaternion(...pose.quaternion),new Vector3(1,1,1));
   if(r.motion.complete&&!ended.includes(r.name)){ended.push(r.name);states.activate(r.id,{tick,flags:0x400});}
  }
  world.setMotionTransforms(records,2);player.update({held},{move:(...args)=>{const result=world.move(...args);fall.update({position:result.floorProbePosition,floorFound:Number.isFinite(result.floorHeight)});return result;}});maxFallTicks=Math.max(maxFallTicks,player.fallTicks);minY=Math.min(minY,player.position.y);if(tick%4===0)samples.push({tick,...player.position,animation:player.animation,fallTicks:player.fallTicks});tick++;
 }
 for(const target of targets){for(let t=0;t<gap;t++)step(new Set());for(let t=0;t<500;t++){
  const dx=target[0]-player.position.x,dz=target[1]-player.position.z;if(Math.hypot(dx,dz)<20)break;const desired=Math.round(Math.atan2(-dx,dz)*32768/Math.PI)&65535,delta=((desired-player.yawUnits)<<16)>>16,held=new Set();if(Math.abs(delta)<4096)held.add('forward');if(delta<-650)held.add('turnLeft');if(delta>650)held.add('turnRight');if(jump&&t%125<50)held.add('jump');step(held);if(player.position.y<1450)break;
 }if(player.position.y<1450)break;}
 runs.push({gap,jump,tick,minY,maxFallTicks,end:{...player.position},triggers,ended,samples});
}
fs.writeFileSync('evidence/browser/level04-ledge-planning.json',JSON.stringify({scope:'Offline Bwyomq3N frozen original geometry, current controller and moving-track evaluation. Simplified once-per-zone Normal collapse triggers; excludes source full event loop, enemies, camera, retry execution and explosions. Sea-counter estimate uses authored static bounds for any missing-floor scan. No live state or route completion is established.',runs},null,2)+'\n');console.log(runs.map(({gap,jump,minY,maxFallTicks,end,triggers})=>({gap,jump,minY,maxFallTicks,end,triggers})));
