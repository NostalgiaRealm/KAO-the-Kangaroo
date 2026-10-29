/** One807→812 normal-actor comparison. No fitted/replaced actor motion.
 * Earlier captured-pose variants remain unchanged. */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {pathToFileURL,fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
import {Object3D,Vector3,Box3} from 'three';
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
function snapshot(e,b,p){return {actors:e.actors.map(a=>({position:arr(a.position),direction:arr(a.anvilDirection),...Object.fromEntries(fields.map(k=>[k,a[alias[k]||k]]))})),hits:b.hits,anvilHitLock:b.anvilHitLock,health:p.health,contactCounter:Math.max(0,(p.enemyContactUntil??0)-p.tick)};}
const {TriangleWorld}=await import(source('src/game/collision.js'));
const {NativeObjectStates}=await import(source('src/object-state.js'));
const {nativeEnemyGeometry}=await import(source('src/game/enemy-geometry.js'));
const {applyNativeProxyRotation}=await import(source('src/proxy-transform.js'));
const {actorBounds}=await import(source('src/game/combat.js'));
const start=807,end=812,first=byTick.get(start),last=byTick.get(end);
assert.ok(first&&last);assert.deepEqual(first.position,last.position);assert.deepEqual(first.position,first.priorQuarterPosition);
assert.equal(scene.motionObjects.length,0);assert.ok(scene.collisions.every(p=>p.kind==='static'));assert.equal(scene.scripts.prog_run.trim(),'');
assert.equal(first.actors[1].state,2);assert.equal(first.actors[1].pendingFlag,0);
const objects=new NativeObjectStates(scene,{difficulty:2}),world=new TriangleWorld(scene.collisions,256,{objectStates:objects});
const proxyBounds=scene.proxies.map(p=>{
 const model=asset(`models/objects/${p.model.toLowerCase()}/output.bin.json`),bbox=model.boundBoxRaw,mesh=new Object3D();assert.ok(bbox?.length>=6);
 mesh.position.fromArray(p.position);mesh.scale.setScalar(p.scale);applyNativeProxyRotation(mesh,p.rotationRaw);mesh.updateMatrixWorld(true);
 const points=[];for(const x of [bbox[0],bbox[3]])for(const y of [bbox[1],bbox[4]])for(const z of [bbox[2],bbox[5]])points.push(new Vector3(x,y,-z).applyMatrix4(mesh.matrixWorld));
 const box=new Box3().setFromPoints(points);return{name:p.name,model:p.model,sourceOffset:p.sourceOffset,flags:p.flags,localAuthoredBounds:bbox,preparedBounds:{min:box.min.toArray(),max:box.max.toArray()}};
});
const spatialChecks=[],baseNearby=world.nearby.bind(world);
world.nearby=(position,radius=26,options={})=>{
 const footprint={min:[position.x-radius,position.z-radius],max:[position.x+radius,position.z+radius]};
 const candidates=proxyBounds.filter(p=>p.preparedBounds.min[0]<=footprint.max[0]&&p.preparedBounds.max[0]>=footprint.min[0]&&p.preparedBounds.min[2]<=footprint.max[1]&&p.preparedBounds.max[2]>=footprint.min[1]);
 spatialChecks.push({footprint,radius,options,overlappingProxyOwners:candidates.map(p=>p.sourceOffset)});
 assert.equal(candidates.length,0,'Missing current proxy animation pose would affect geometry');return baseNearby(position,radius,options);
};
let camera=vec(first.cameraSmoothPosition),tick=start;
const p={position:vec(first.position),yawUnits:first.yaw,health:first.health,tick:start,releaseVersion:1,config:{NoHurtTime:62},enemyContactUntil:start+first.contactCounter};
const preparedPoint=v=>({x:v.x,y:v.y,z:-v.z}),preparedPlayer={get position(){return preparedPoint(p.position);},get health(){return p.health;},get enemyContactUntil(){return p.enemyContactUntil;},get tick(){return p.tick;}};
const geometry=nativeEnemyGeometry(world,preparedPlayer),geometryCalls=[];
const record=(name,args,result)=>{geometryCalls.push({tick,name,args:structuredClone(args),result:structuredClone(result)});return result;};
const callbacks={
 floorAt:(position,a)=>{const v=preparedPoint(position),floor=world.floorAt(v,{above:a.enemyType===1?0:16,objectMask:1});return record('floor',[position,a.index],floor?.y);},
 patrolBlocked:(position,a)=>record('patrolBlocked',[position,a.index],geometry.patrolBlocked(preparedPoint(position),a)),
 chaseBlocked:(position,a)=>record('chaseBlocked',[position,a.index],geometry.chaseBlocked(preparedPoint(position),a)),
 traceRay:(from,to)=>record('traceRay',[from,to],geometry.traceRay(preparedPoint(from),preparedPoint(to))),
 visibilityFloor:position=>record('visibilityFloor',[position],geometry.visibilityFloor(preparedPoint(position))),
};
const e=new NativeEnemies(placements,{models,definitions,coordinateZ:1,difficulty:2,...callbacks});
const b=new NativeBosses(e,p,{cameraPosition:()=>camera,floorAt:position=>world.floorAt(preparedPoint(position),{above:0,objectMask:0})?.y});
for(const r of first.actors)seedActor(e.actors[r.index],r,first);
Object.assign(b,{hits:first.hits,requiredHits:first.requiredHits,anvilHitLock:!!first.anvilHitLock,winLock:!!first.winLock,celebrated:!!first.celebration});
e.random.state=first.rngState;e.previousPlayerPosition=vec(first.position);e.tick=start+1;
const collisionQueries=[],hit=b.hitByAnvil.bind(b);
b.hitByAnvil=a=>{const boss=b.firstBoss,prior={anvilPosition:arr(a.position),anvilBounds:actorBounds(a),bossPosition:arr(boss.position),bossBounds:actorBounds(boss),bossState:boss.state,bossMotion:boss.motion,bossFrame:boss.frame,lock:b.anvilHitLock};const result=hit(a);collisionQueries.push({tick,...prior,result,lockAfter:b.anvilHitLock});return result;};
const history=[{tick:start,...snapshot(e,b,p),rngState:e.random.state,bossYawDegrees:e.actors[1].yawDegrees,bossYawIndex:e.actors[1].yawIndex}],events=[];
for(tick=start+1;tick<=end;tick++){
 const weight=(tick-start)/(end-start);camera=vec(first.cameraSmoothPosition.map((v,i)=>f(v+(last.cameraSmoothPosition[i]-v)*weight)));p.tick=tick;
 e.update(p,{tick,culling:!!first.cullingEnabled,farClip:first.farClip,playerEnabled:!!first.gameplay});
 history.push({tick,camera:arr(camera),...snapshot(e,b,p),rngState:e.random.state,bossYawDegrees:e.actors[1].yawDegrees,bossYawIndex:e.actors[1].yawIndex});
 for(const event of e.events)events.push({tick,type:event.type,index:event.actor?.index});
}
const got=history.at(-1),differences=[];
for(const expected of last.actors){const actual=got.actors[expected.index];for(const key of fields)if(actual[key]!==expected[key])differences.push({actor:expected.index,field:key,expected:expected[key],actual:actual[key],error:typeof actual[key]==='number'?actual[key]-expected[key]:null});
 for(const key of ['position','direction'])for(let axis=0;axis<3;axis++)if(actual[key][axis]!==expected[key][axis])differences.push({actor:expected.index,field:`${key}[${axis}]`,expected:expected[key][axis],actual:actual[key][axis],error:actual[key][axis]-expected[key][axis]});
}
const sharedExpected={hits:last.hits,anvilHitLock:!!last.anvilHitLock,health:last.health,contactCounter:last.contactCounter,rngState:last.rngState},sharedActual={hits:got.hits,anvilHitLock:got.anvilHitLock,health:got.health,contactCounter:got.contactCounter,rngState:got.rngState};
const report={schema:1,bundle:index.bundle,scope:'One normal full-actor807→812 port component update from a stable native actor record. Actor movement/heading/state/animation never replaced after807. Constant observed player XYZ/yaw and seeded previous-player XYZ; camera linearly interpolated across observed807/812 endpoints only. Real archived static geometry callbacks, with authored model bounds excluding all proxy footprints used. No punch injected, control/camera dynamics/AV/native instruction replay, fitting, alternate pose treatment or product correction.',
 provenance:{metadata:{path:metadataPath,sha256:sha(metadataPath)},rawTrace:{path:tracePath,sha256:sha(tracePath)},archiveIndex:{path:indexPath,sha256:sha(indexPath)},productSources:productHashes,assets:assetHashes,tool:{path:'tools/compare_boss01_radial32_crossing.mjs',sha256:sha('tools/compare_boss01_radial32_crossing.mjs')},earlierReport:{path:'evidence/native/boss01-radial32-component-comparison.json',sha256:sha('evidence/native/boss01-radial32-component-comparison.json')}},
 operands:{seed:first,expected:last,previousPlayerPositionAssumption:'Seed from constant observed player position and recorded stationary/prior-quarter/cached-control fields. Native513bd4 history globals were not sampled directly.',geometry:'52 immutable static map parts with Normal load flags; prog_run empty. All actual query broadphase footprints are disjoint from all32 transformed authored model bounds. Current animated proxy poses are not reconstructed.',proxyBounds},history,events,collisionQueries,geometryCalls,spatialChecks,differences,sharedExpected,sharedActual,
 summary:{simulatedTicks:5,observedEndpointTick:812,nativeFirstObservedStun:812,nativeCounterInferredStun:809,predictedFirstStun:events.find(e=>e.type==='boss-vulnerable')?.tick??null,endpointFieldDifferences:differences.filter(d=>!d.field.startsWith('position')&&!d.field.startsWith('direction')).length,bossPositionError:Math.hypot(...got.actors[1].position.map((v,i)=>v-last.actors[1].position[i])),anvilPositionError:Math.hypot(...got.actors[0].position.map((v,i)=>v-last.actors[0].position[i])),anvilDirectionMaxError:Math.max(...got.actors[0].direction.map((v,i)=>Math.abs(v-last.actors[0].direction[i]))),sharedExact:JSON.stringify(sharedExpected)===JSON.stringify(sharedActual),pending:[...e.pending,...b.pending],geometryCalls:geometryCalls.length,proxyOverlapCount:spatialChecks.reduce((n,r)=>n+r.overlappingProxyOwners.length,0)}};
const output='evidence/native/boss01-radial32-crossing-comparison.json';assert.ok(!fs.existsSync(path.join(root,output)),'Refusing to overwrite evidence');fs.writeFileSync(path.join(root,output),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,summary:report.summary,differences,events,geometryCalls},null,2));
