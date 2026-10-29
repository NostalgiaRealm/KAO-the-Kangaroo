import fs from 'node:fs';
import {NativeEnemies} from '../src/game/enemies.js';
import {NativeEvents} from '../src/game/events.js';
import {nativeActorEmitterVertices} from '../src/game/actor-anchors.js';
import {createNativeDisabledPlayerContext} from '../src/game/disabled-player.js';
const read=p=>JSON.parse(fs.readFileSync(p)),tracePath=process.argv[2]||'evidence/reference/menu-actors-32bit.json';
const trace=read(tracePath),scene=read('public/assets/scenes/menu.json'),models={},definitions={},f=Math.fround;
for(const {id}of scene.enemies){models[id]??=read(`public/assets/models/charact/${id}/output.bin.json`);definitions[id]??=fs.readFileSync(`public/assets/text/charact/${id}/enemy.def`,'utf8');}
const flip=a=>a.map((v,i)=>i===2?-v:v),placements=scene.enemies.map(p=>({...p,position:flip(p.position),path:p.path.map(flip)}));
const make=()=>new NativeEnemies(placements,{models,definitions,coordinateZ:1}),point=a=>({x:a[0],y:a[1],z:a[2]});
const aliases={slot:'animationSlot',blockedTimer:'pathBlockedTicks'},first=trace.samples[0],player=createNativeDisabledPlayerContext({coordinateZ:1});
const enemies=make();enemies.random.state=first.rngState;enemies.previousPlayerPosition=point(first.playerPosition);enemies.tick=first.tick+1;
for(const n of first.enemies){const a=enemies.actors[n.index];for(const[k,v]of Object.entries(n))if(k!=='position')a[aliases[k]||k]=v;a.position=point(n.position);a.pendingMotion=n.pendingFlag?{slot:n.pendingSlot,frame:n.pendingFrame}:null;}
const history=new Map(),fields=['motion','frame','sourceMotion','sourceFrame','blendFrames','blendProgress','state','clock','flags','alpha','slot','sourceSlot','randomReady','pathIndex','pathFraction','speed','cooldown'];
const actors=enemies.actors.map(a=>({index:a.index,id:a.id,maxRawXYZ:0,maxAlignedXYZ:0,maxAlignedYaw:0,positionAdjustments:0,rawFieldMismatches:{},unexplainedFieldMismatches:{}}));let rngMismatches=0;
for(const s of trace.samples.slice(1)){
 while(enemies.tick<=s.tick){enemies.update(player,{tick:enemies.tick,culling:!!s.culling,farClip:s.farClip,playerEnabled:false});history.set(enemies.tick-1,enemies.snapshot().actors);if(history.size>8)history.delete(history.keys().next().value);}
 if(enemies.random.state!==s.rngState)rngMismatches++;
 for(const n of s.enemies){const r=actors[n.index],current=enemies.actors[n.index],options=[0,-1,-2].map(dt=>({tick:s.tick+dt,a:history.get(s.tick+dt)?.[n.index]})).filter(q=>q.a);
  const error=a=>Math.hypot(a.position.x-n.position[0],a.position.y-n.position[1],a.position.z-n.position[2]);
  const best=options.reduce((a,b)=>error(a.a)<=error(b.a)?a:b);r.maxRawXYZ=Math.max(r.maxRawXYZ,error(current));r.maxAlignedXYZ=Math.max(r.maxAlignedXYZ,error(best.a));
  r.maxAlignedYaw=Math.max(r.maxAlignedYaw,Math.min(...options.map(q=>Math.abs(q.a.yawDegrees-n.yawDegrees))));if(best.tick!==s.tick)r.positionAdjustments++;
  for(const field of fields){const key=aliases[field]||field;if(Number(current[key])!==Number(n[field])){r.rawFieldMismatches[field]=(r.rawFieldMismatches[field]||0)+1;if(!options.some(q=>Number(q.a[key])===Number(n[field])))r.unexplainedFieldMismatches[field]=(r.unexplainedFieldMismatches[field]||0)+1;}}
 }
}
let poseRawMax=0,poseAlignedMax=0,groupAlignedMax=0,poseAdjustments=0,poseCount=0;
for(const s of trace.samples)for(const attachment of s.attachments){const n=s.enemies[attachment.actorIndex],model=models[enemies.actors[n.index].id],a={...n,position:point(n.position),model,scale:1,motion:attachment.sourceMotion};
 const options=[0,-1,1].map(delta=>{a.frame=(attachment.sourceFrame+delta+model.motions[a.motion].frameCount)%model.motions[a.motion].frameCount;const v=nativeActorEmitterVertices(a,0,{coordinateZ:1});return{delta,position:[0,1,2].map(k=>f(f(f(v[2][k]+v[1][k])+v[0][k])*f(1/3)))};});
 const error=(p,target)=>Math.hypot(...p.map((v,k)=>v-target[k]));poseCount++;poseRawMax=Math.max(poseRawMax,error(options[0].position,attachment.position));
 const best=options.reduce((a,b)=>error(a.position,attachment.position)<=error(b.position,attachment.position)?a:b);if(best.delta)poseAdjustments++;
 poseAlignedMax=Math.max(poseAlignedMax,error(best.position,attachment.position));if(attachment.group)groupAlignedMax=Math.max(groupAlignedMax,Math.min(...options.map(q=>error(q.position,attachment.group.position))));
}
// Independent unseeded startup diagnostic. Initial enemy script commands are
// included; menu proxy-only commands are inert boundaries for this comparison.
const initial=make();initial.initialize(player);const events=new NativeEvents(fs.readFileSync('public/assets/text/world/menu/prog_ini.def','utf8'),'',{resolve:c=>initial.resolve(c)||(()=>true)});events.start(0);
for(let tick=0;tick<=first.tick;tick++){if(!(tick&3))events.update(tick);initial.update(player,{tick,playerEnabled:false,culling:true,farClip:30000});}
const startup=initial.actors.map((a,i)=>({index:i,id:a.id,frame:a.frame,nativeFrame:first.enemies[i].frame,clock:a.clock,nativeClock:first.enemies[i].clock,position:[a.position.x,a.position.y,a.position.z],nativePosition:first.enemies[i].position}));
const report={trace:tracePath,samples:trace.samples.length,ticks:[first.tick,trace.samples.at(-1).tick],rngMismatches,actors,attachments:{samples:poseCount,rawMaximumDistance:poseRawMax,maximumDistanceWithinOneKeyReadWindow:poseAlignedMax,maximumGroupDistanceWithinOneKeyReadWindow:groupAlignedMax,readWindowAdjustments:poseAdjustments},startup,
 scope:'Subsequent enemy simulation seeded from first native sample, allXYZ/yaw and fields compared with preceding0..2tick read window. Raw mismatch counts retained; same-array CPU updates can straddle pread. Attachment pose is independently computed from native captured actor fields/original model, with adjacent-key window for separately read sourceFrame/descriptor. Residual model arithmetic is reported, not rounded away. Startup diagnostic is unseeded and separate from subsequent-motion validation.'};
fs.writeFileSync('evidence/native/menu-reference-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
