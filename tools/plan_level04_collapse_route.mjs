import{restoreRoutePlayerPhase}from'./route_player_phase.mjs';
/** Source-timed bridge candidates; synthetic initial pose, never live injected. */
import fs from'node:fs';import{TriangleWorld}from'../src/game/collision.js';import{NativeObjectStates}from'../src/object-state.js';import{NativePlayer}from'../src/game/player.js';
const input=process.argv[2],output=process.argv[3]||'level04-collapse-route-planning',snap=input?JSON.parse(fs.readFileSync('evidence/browser/'+input+'.json')):null;
const base='.local/reference/earned-level04-course2-site/assets/',d=JSON.parse(fs.readFileSync(base+'scenes/level.04.json')),h=JSON.parse(fs.readFileSync(base+'models/charact/denis.win/output.bin.json')),def=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8'),runs=[];
for(const jump of[false,true])for(const pause of[0,20,40,80]){
 const states=new NativeObjectStates(d),w=new TriangleWorld(d.collisions,256,{objectStates:states}),p=new NativePlayer(h,def,{position:{x:10000,y:2035.4354248046875,z:-425},yawUnits:49152,coordinateZ:-1,initialAnimation:'stop'});if(snap){states.restore(snap.objects);w.setDynamicParts(snap.dynamicParts);Object.assign(p,structuredClone(snap.playerPhysics));p.position={x:snap.state.x,y:snap.state.y,z:snap.state.z};p.yawUnits=snap.state.yawUnits;p.sourceFrame=Math.floor(snap.state.frame);p.targetFrame=p.sourceFrame+1;}p.floorHeight=p.position.y;p.grounded=true;p.tick=snap?snap.tick:30000;restoreRoutePlayerPhase(p,snap);let trigger=null,unsafe=false;const samples=[];let t=0;
 for(;t<1300;t++){
  if(trigger===null&&p.position.x>=10157&&p.position.x<=10285&&p.position.y>=1981&&p.position.y<=2294)trigger=p.tick;
  const age=trigger===null?-1:p.tick-trigger;for(let n=1;n<=33;n++)if(age>=132+n*16)states.get('x_most'+String(n).padStart(2,'0')).runtimeFlags|=1;
  const held=new Set(age>=0&&age<pause?[]:['forward']);if(jump&&held.size)held.add('jump');p.update({held},w);
  if(!(p.tick&3))samples.push({tick:p.tick,age,...p.position,animation:p.animation,grounded:p.grounded});if(p.position.y<1800){unsafe=true;break;}if(p.position.x>11300)break;
 }
 runs.push({jump,pause,elapsed:t,trigger,unsafe,reached:p.position.x>11300,end:{...p.position},minY:Math.min(...samples.map(s=>s.y)),samples});
}
fs.writeFileSync('evidence/browser/'+output+'.json',JSON.stringify({input:input||null,scope:'When input is supplied, the separate simulation is seeded from that actual read-only snapshot. Otherwise hypothetical. Offline original static source geometry and player controller, hypothetical10000,-425 pose never injected. Source collapse132tick pre-delay and16tick section spacing. Omits actor proxies, full scripts, input latency and water/retry. Actual entry state and trusted-input crossing still required.',runs},null,2)+'\n');console.log(runs.map(({samples,...r})=>r));
