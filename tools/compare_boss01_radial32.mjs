/** Bounded captured-operand Boss1 replay. No input/camera/full-AI replay.
 * Uses immutable C4 product sources and matching archived prepared assets.
 * The old119-observation comparison remains untouched. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {pathToFileURL,fileURLToPath} from 'node:url';
const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'..');
const json=p=>JSON.parse(fs.readFileSync(path.join(root,p),'utf8'));
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(path.join(root,p))).digest('hex');
const indexPath='evidence/browser/C4EJp4cE-validation-index.json',index=json(indexPath),productHashes=[];
for(const item of index.files.filter(x=>x.source.startsWith('src/'))){
 if(sha(item.archive)!==item.sha256)throw Error(`Changed archived product: ${item.source}`);
 productHashes.push({path:item.source,sha256:item.sha256});
}
const source=relative=>pathToFileURL(path.join(root,'evidence/browser/build-C4EJp4cE',relative)).href;
const {NativeEnemies}=await import(source('src/game/enemies.js'));
const {NativeBosses}=await import(source('src/game/bosses.js'));
const assetHashes=[];
function asset(relative,text=false){
 const item=index.runtime.files.find(x=>x.source===`dist/assets/${relative}`);
 if(!item||sha(item.archive)!==item.sha256)throw Error(`Missing/changed C4 asset: ${relative}`);
 if(!assetHashes.some(x=>x.path===relative))assetHashes.push({path:relative,sha256:item.sha256});
 const data=fs.readFileSync(path.join(root,item.archive),'utf8');return text?data:JSON.parse(data);
}
const metadataPath='evidence/reference/boss01-radial32-20261024.json';
const tracePath='evidence/reference/boss01-radial32-20261024.samples.jsonl';
const metadata=json(metadataPath),raw=fs.readFileSync(path.join(root,tracePath),'utf8').trim().split('\n').map(JSON.parse);
const stable=raw.filter(r=>r.tickStable&&r.tickBefore===r.tickAfter&&r.worldTick===r.tickBefore);
const byTick=new Map(stable.map(r=>[r.worldTick,r])); // Last stable read supplies external operands.
const observations=[...byTick.values()].sort((a,b)=>a.worldTick-b.worldTick);
const scene=asset('scenes/boss.01.json'),models={},definitions={};
for(const p of scene.enemies){models[p.id]=asset(`models/charact/${p.id}/output.bin.json`);definitions[p.id]=asset(`text/charact/${p.id}/enemy.def`,true);}
const f=Math.fround,vec=a=>({x:a[0],y:a[1],z:a[2]}),arr=v=>[v.x,v.y,v.z];
const flip=a=>[a[0],a[1],-a[2]];
const placements=scene.enemies.map(p=>({...p,position:flip(p.position),path:p.path.map(flip)}));
const alias={slot:'animationSlot',fade:'anvilFade',fadeStart:'anvilFadeStart',chaseTicks:'bossChaseTicks',wait:'anvilWait',floor:'anvilFloor',velocity:'anvilVelocity',push:'anvilPush',direction:'anvilDirection'};
const fields=['state','motion','frame','sourceMotion','sourceFrame','slot','sourceSlot','blendFrames','blendProgress','cooldown','contactCooldown','speed','speedDelta','clock','flags','alpha','attackPower','wait','fade','fadeStart','velocity','push'];
const exact=['state','motion','frame','sourceMotion','sourceFrame','slot','sourceSlot','blendFrames','blendProgress','cooldown','contactCooldown','clock','flags','alpha','attackPower','wait','fade','fadeStart'];
const rawExtra={scale:[0x20,'float'],bobScale:[0x12c,'float'],pathDirection:[0x21c,'int'],pathBlockedTicks:[0x220,'int'],randomReady:[0x2a4,'int'],noRespawn:[0x2ac,'int'],chaseBlockedTicks:[0x2c8,'int'],avoidTicks:[0x2cc,'int'],avoidAngle:[0x2d0,'int']};
function seedActor(a,r,s){
 for(const[k,v]of Object.entries(r))if(!['index','position','direction','pendingSlot','pendingFrame','pendingFlag'].includes(k))a[alias[k]||k]=v;
 a.position=vec(r.position);a.anvilDirection=vec(r.direction);
 a.pendingMotion=r.pendingFlag?{slot:r.pendingSlot,frame:r.pendingFrame}:null;
 const bytes=Buffer.from(s.actorBytesHex,'hex'),base=r.index*0x2e0;
 for(const[k,[offset,type]]of Object.entries(rawExtra))a[k]=type==='float'?bytes.readFloatLE(base+offset):bytes.readInt32LE(base+offset);
}
function bracket(tick){
 let lo=0,hi=observations.length-1;
 while(lo<hi){const mid=Math.ceil((lo+hi)/2);if(observations[mid].worldTick<=tick)lo=mid;else hi=mid-1;}
 return [observations[lo],observations[Math.min(lo+1,observations.length-1)]];
}
function external(tick,mode){
 const [a,b]=bracket(tick),weight=mode==='linear'&&b.worldTick>a.worldTick?(tick-a.worldTick)/(b.worldTick-a.worldTick):0;
 const interpolate=(x,y)=>x.map((v,i)=>f(v+(y[i]-v)*weight));
 return {position:vec(interpolate(a.position,b.position)),camera:vec(interpolate(a.cameraSmoothPosition,b.cameraSmoothPosition)),yaw:a.yaw,
  bossPosition:vec(interpolate(a.actors[1].position,b.actors[1].position)),bossYaw:f(a.actors[1].yawDegrees+(b.actors[1].yawDegrees-a.actors[1].yawDegrees)*weight),
  bossYawIndex:a.actors[1].yawIndex,from:a.worldTick,to:b.worldTick,weight};
}
function snapshot(e,b,p){return {actors:e.actors.map(a=>({position:arr(a.position),direction:arr(a.anvilDirection),...Object.fromEntries(fields.map(k=>[k,a[alias[k]||k]]))})),hits:b.hits,anvilHitLock:b.anvilHitLock,health:p.health,contactCounter:Math.max(0,(p.enemyContactUntil??0)-p.tick)};}
function replay(start,kind,mode){
 const first=byTick.get(start);if(!first)throw Error(`Missing seed ${start}`);
 let camera=vec(first.cameraSmoothPosition),tick=start;
 const p={position:vec(first.position),yawUnits:first.yaw,health:first.health,tick:start,releaseVersion:1,config:{NoHurtTime:62},enemyContactUntil:start+first.contactCounter};
 const e=new NativeEnemies(placements,{models,definitions,coordinateZ:1,difficulty:2,floorAt:()=>-350.0894775390625,canSeePlayer:()=>false});
 const b=new NativeBosses(e,p,{cameraPosition:()=>camera,floorAt:()=>-350.0894775390625});
 for(const r of first.actors)seedActor(e.actors[r.index],r,first);
 Object.assign(b,{hits:first.hits,requiredHits:first.requiredHits,anvilHitLock:!!first.anvilHitLock,winLock:!!first.winLock,celebrated:!!first.celebration});
 e.random.state=first.rngState;e.previousPlayerPosition=vec(first.position);e.tick=start+1;
 // Anvil-cycle variant controls only boss movement/heading. Its state and
 // animation still execute; these external positions are never claimed as
 // predicted actor motion. After-stun variant supplies no actor pose updates.
 if(kind==='anvil-cycle'){
  e.patrol=e.chase=a=>{const x=external(tick,mode);a.position={...x.bossPosition};a.yawDegrees=x.bossYaw;a.yawIndex=x.bossYawIndex;};
 }
 const history=new Map([[start,snapshot(e,b,p)]]),events=[];let injection=null;
 for(tick=start+1;tick<=1024;tick++){
  const x=external(tick,mode);p.tick=tick;p.position=x.position;p.yawUnits=x.yaw;camera=x.camera;
  if(kind==='anvil-cycle'){
   // Original actor0/anvil tests actor1's preceding-update position before
   // actor1 moves. Preserve that ordering with the supplied sampled operand.
   const previous=external(tick-1,mode);e.actors[1].position=previous.bossPosition;e.actors[1].yawDegrees=previous.bossYaw;e.actors[1].yawIndex=previous.bossYawIndex;
  }
  if(tick===1024){
   injection={tick,reason:'Explicit observed successful punch boundary; not predicted input/attack timing',before:snapshot(e,b,p),accepted:b.attack(e.actors[1])};
  }
  e.update(p,{tick,culling:true,farClip:first.farClip,playerEnabled:true});
  for(const event of e.events)events.push({tick,type:event.type,index:event.actor?.index,hits:b.hits,health:p.health});
  history.set(tick,snapshot(e,b,p));
 }
 const sampled=observations.filter(s=>s.worldTick>start&&s.worldTick<=1024),comparisons=[],summary=[0,1].map(index=>({index,positionIsExternal:kind==='anvil-cycle'&&index===1,maxPositionError:0,maxDirectionError:0,exactFieldMismatches:{},maxScalarError:{}}));
 for(const s of sampled){
  const got=history.get(s.worldTick),row={tick:s.worldTick,actors:[],shared:{expected:{hits:s.hits,anvilHitLock:!!s.anvilHitLock,health:s.health,contactCounter:s.contactCounter},actual:{hits:got.hits,anvilHitLock:got.anvilHitLock,health:got.health,contactCounter:got.contactCounter}}};
  for(const expected of s.actors){
   const actual=got.actors[expected.index],r=summary[expected.index],differences={};
   const positionError=Math.hypot(...actual.position.map((v,i)=>v-expected.position[i]));
   const directionError=Math.max(...actual.direction.map((v,i)=>Math.abs(v-expected.direction[i])));
   r.maxPositionError=Math.max(r.maxPositionError,positionError);r.maxDirectionError=Math.max(r.maxDirectionError,directionError);
   for(const key of fields){
    if(exact.includes(key)&&actual[key]!==expected[key]){r.exactFieldMismatches[key]=(r.exactFieldMismatches[key]||0)+1;differences[key]={expected:expected[key],actual:actual[key]};}
    else if(!exact.includes(key)){const error=Math.abs(actual[key]-expected[key]);r.maxScalarError[key]=Math.max(r.maxScalarError[key]||0,error);if(error)differences[key]={expected:expected[key],actual:actual[key]};}
   }
   row.actors.push({index:expected.index,positionError,directionError,differences,expected,actual});
  }
  comparisons.push(row);
 }
 return {kind,externalPoseTreatment:mode,start,end:1024,seedSequence:first.sequence,observations:sampled.length,simulatedTicks:1024-start,
  summary,events,injection,sharedMismatches:comparisons.filter(x=>JSON.stringify(x.shared.expected)!==JSON.stringify(x.shared.actual)).map(x=>({tick:x.tick,...x.shared})),comparisons};
}
const offsets=[0,1].map(i=>(observations[0].actors[i].clock-observations[0].worldTick+1024)%1024);
const clockMismatches=stable.filter(s=>s.actors.some((a,i)=>(a.clock-s.worldTick+1024)%1024!==offsets[i]));
const duplicateActorVariants=[...byTick.keys()].filter(t=>new Set(stable.filter(s=>s.worldTick===t).map(s=>s.actorBytesHex)).size>1);
const runs=[];for(const kind of['anvil-cycle','post-stun'])for(const mode of['linear','held'])runs.push(replay(kind==='anvil-cycle'?633:812,kind,mode));
const report={schema:1,bundle:index.bundle,scope:'Captured-operand component comparison only. Anvil633→1024 receives sampled player/camera and boss position/heading; boss positions are external, not predicted. Post-stun812→1024 advances both actors from observed state with only external player/camera poses. Explicit observed punch injection1024. Linear and previous-observation-held inputs are sensitivity treatments, not measured intermediate motion. No full control/AI/AV parity.',
 provenance:{metadata:{path:metadataPath,sha256:sha(metadataPath)},rawTrace:{path:tracePath,sha256:sha(tracePath)},archiveIndex:{path:indexPath,sha256:sha(indexPath)},productSources:productHashes,assets:assetHashes,tool:{path:'tools/compare_boss01_radial32.mjs',sha256:sha('tools/compare_boss01_radial32.mjs')}},
 capture:{rawRows:raw.length,stableRows:stable.length,crossedTickRows:raw.length-stable.length,distinctTicks:observations.length,firstTick:observations[0].worldTick,lastTick:observations.at(-1).worldTick,
  maxGap:Math.max(...observations.slice(1).map((s,i)=>s.worldTick-observations[i].worldTick)),actorClockOffsets:offsets,actorClockMismatches:clockMismatches.map(s=>s.sequence),sameTickActorByteVariants:duplicateActorVariants,
  selection:'Last stable raw row per world tick; no clock-window fitting. Separate reads remain non-atomic even with equal before/after ticks.',reportedStatus:metadata.status},runs};
const output=process.argv[2]||'evidence/native/boss01-radial32-component-comparison.json';
fs.writeFileSync(path.resolve(root,output),JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,capture:report.capture,runs:runs.map(({kind,externalPoseTreatment,observations,summary,events,injection,sharedMismatches})=>({kind,externalPoseTreatment,observations,summary,events,injectedPunchAccepted:injection.accepted,sharedMismatchCount:sharedMismatches.length}))},null,2));
