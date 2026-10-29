/** Bounded component witness for the sealed hidden-entry design-c.
 * No state assignments after loader-equivalent initialization. The only
 * controlled branches are the disclosed floor-owner/material and obstacle
 * query replies; all player, graph, vehicle and draw methods are unchanged.
 */
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {NativePlayer} from '../../src/game/player.js';
import {NativeDeathAngel} from '../../src/game/death-angel.js';
import {NativePlayerEffects} from '../../src/game/player-effects.js';
import {NativeVehicles} from '../../src/game/vehicles.js';
import {TriangleWorld} from '../../src/game/collision.js';

const root=path.resolve(path.dirname(fileURLToPath(import.meta.url)),'../..');
process.chdir(root);
const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const read=p=>fs.readFileSync(p,'utf8'),json=p=>JSON.parse(read(p));
const clone=x=>structuredClone(x),vec=p=>[p.x,p.y,p.z];
const designPath='evidence/native/footprint-vehicle-hidden-entry-probe-design-c-20261026.json';
const design=json(designPath);
const destination='evidence/native/footprint-hidden-entry-player-20261026.json';
const traceDestination='evidence/native/footprint-hidden-entry-controls-20261026.json';
const snapshotDestination='evidence/native/footprint-hidden-entry-player-helper-first-run-20261026.mjs';
const helper=path.relative(root,fileURLToPath(import.meta.url));
const listSource=dir=>fs.readdirSync(dir,{withFileTypes:true}).flatMap(e=>e.isDirectory()?listSource(path.join(dir,e.name)):e.name.endsWith('.js')?[path.join(dir,e.name)]:[]);
const sources=Object.fromEntries(listSource('src').sort().map(p=>[p,sha(p)]));
const paths=[helper,designPath,'evidence/native/footprint-vehicle-hidden-entry-independent-design-review-20261026.json',
 'evidence/native/footprint-grounded-dual-trigger-path-20261026.json','public/assets/models/charact/denis.win/output.bin.json',
 'public/assets/models/charact/angel/output.bin.json','public/assets/text/charact/denis.win/anim3.def',
 ...design.selectedOwners.flatMap(o=>[`public/assets/scenes/${o.scene}.json`,`public/assets/models/objects/${o.model.toLowerCase()}/output.bin.json`,`public/assets/text/objects/${o.model.toLowerCase()}/control.def`])];
const inputs=Object.fromEntries(paths.map(p=>[p,sha(p)]));
assert.equal(inputs[designPath],'b2794c3eeac8a000ea88a67ffdc4a0e1ecf9488ec84cbfed98254681b83270e2');
assert.equal(inputs['evidence/native/footprint-grounded-dual-trigger-path-20261026.json'],'ac593d316d1626b55d27ae1c70de1a83e1e3bc303edb2479d013afe62f290625');
for(const p of [destination,traceDestination,snapshotDestination])assert.ok(!fs.existsSync(p),`Exclusive output already exists: ${p}`);
fs.writeFileSync(snapshotDestination,fs.readFileSync(helper),{flag:'wx'});

const hero=json('public/assets/models/charact/denis.win/output.bin.json');
const angel=json('public/assets/models/charact/angel/output.bin.json');
const definition=read('public/assets/text/charact/denis.win/anim3.def');
const dualTick=152,admissionTick=156,lastTick=admissionTick+32;
// Frozen before execution:37 FORW graph advances, BACK at38, then neutral at
// the next natural wrap. Initial/reset local phase0 and world tick0 coincide.
const controls=Array.from({length:lastTick+1},(_,tick)=>({tick,held:tick<=148?['forward']:tick<admissionTick?['backward']:[]}));
const select=p=>({sourceAnimation:p.sourceAnimation,sourceFrame:p.sourceFrame,animation:p.animation,targetFrame:p.targetFrame,blendFrames:p.blendFrames,blendProgress:p.blendProgress});
const isDual=s=>s?.sourceAnimation==='run'&&s.sourceFrame===7&&s.animation==='back'&&s.targetFrame===0&&s.blendFrames===7&&s.blendProgress===0;
const state=p=>({tick:p.tick,phase:p.phase,drawPhase:p.drawPhase,quarterStep:p.quarterStep,live:select(p),completedDraw:clone(p.completedDraw),
 position:vec(p.position),nativePosition:[p.position.x,p.position.y,-p.position.z],yaw:p.yawUnits,health:p.health,deathMode:p.deathMode,deathTicks:p.deathTicks,
 grounded:p.grounded,floorHeight:p.floorHeight,verticalVelocity:p.verticalVelocity,surfaceFlags:p.surfaceFlags,surfaceMaterial:p.surfaceMaterial,
 sampledFlags:[...p.sampledFlags].sort(),inputState:clone(p.inputState),cachedControls:clone(p.cachedControls),activeOwner:p.vehicles?.active?.sourceOffset??null});
const finiteFloor=position=>{
 const[x,y,z]=position,r=2048;
 return {sourceOffset:1,name:'controlled finite ordinary floor',kind:'static',positions:[x-r,y,z-r,x+r,y,z-r,x+r,y,z+r,x-r,y,z+r],
  indices:[0,2,1,0,3,2],polygons:[[0,3,2,1]],faceIndices:[0,0],types:[0,0],planes:[[0,1,0,-y],[0,1,0,-y]]};
};
const report={schema:1,scope:'Unchanged NativePlayer/NativeVehicles synthetic finite-floor component witness. Controlled owner/material/obstacle query replies; not original execution, supplied-world contact, particle scheduling or live gameplay.',
 inputs,sourcesBefore:sources,bounds:{cases:4,warmupUpdates:157,postAdmissionUpdates:32,maximumWarmupUpdates:512,automaticRetries:0},
 frozenControls:{dualTick,admissionTick,lastTick,rows:controls},
 initialization:'New NativePlayer(hero,anim3,{coordinateZ:-1,position:selected original prepared owner position,yawUnits:0}); NativeDeathAngel and NativeVehicles are wired; reset(position,0,enter) executes before the first update. Optional RNG is absent, so unchanged nextIdleDelay chooses authored minimum4; path does not depend on later idle draws. No subsequent assignments to player/vehicle state or methods.',
 controlledBoundaries:['Real TriangleWorld floor/move/body collision throughout the warmup. Production NativePlayerEffects applies the first floor material0 before admission. At tick156 only, beforeFloorTail supplies the selected vehicle owner and the admitted second-query floor tail at the same fixed height (its material3 admission is a controlled assumption). First-floor material0 is retained. This is a forced query winner, not geometric vehicle admission.',
  'After attachment, the vehicle floorAt callback uses the same finite TriangleWorld geometry and explicitly supplies material3. No floor geometry or player position is rewritten.',
  'NativeVehicles sphereContacts returns exactly one nonexplodable contact only on tick156 in hit cases, otherwise empty. NativeVehicles handles attachment, movement, health subtraction and fatal detach itself.',
  'No action/sound/particle manager is installed. No footprint-controller or pool execution occurs. World tick is NativePlayer.tick starting0; every ordinary update advances it.'],
 cases:[],failures:[],sourcesUnchanged:null,status:'running'};
const started=performance.now();
for(const owner of design.selectedOwners)for(const branch of ['miss','hit']){
 const c={scene:owner.scene,owner:owner.sourceOffset,branch,rows:[],failure:null,firstDualTick:null};report.cases.push(c);
 try{
  const scene=json(`public/assets/scenes/${owner.scene}.json`);
  const placements=scene.objects??scene.models??scene.proxies;
  assert.ok(Array.isArray(placements),'Expected supplied scene object list');
  const placement=clone(placements.find(o=>o.sourceOffset===owner.sourceOffset));
  assert.ok(placement,'Selected supplied vehicle owner absent');
  assert.deepEqual(placement.position,owner.preparedPosition);
  assert.deepEqual(placement.rotationRaw,owner.rotationRaw);
  assert.equal(placement.flags,owner.rawFlags);assert.equal(placement.model.toLowerCase(),owner.model.toLowerCase());
  const floorPart=finiteFloor(placement.position),world=new TriangleWorld([floorPart]);
  const p=new NativePlayer(hero,definition,{position:{x:placement.position[0],y:placement.position[1],z:placement.position[2]},coordinateZ:-1,yawUnits:0});
  p.world=world;p.deathAngel=new NativeDeathAngel(p,angel);
  const effects=new NativePlayerEffects(p,{difficulty:2});
  let observations=[];
  const modelId=placement.model.toLowerCase();
  const v=new NativeVehicles(p,[placement],{difficulty:2,sceneId:owner.scene,
   models:{[modelId]:json(`public/assets/models/objects/${modelId}/output.bin.json`)},definitions:{[modelId]:read(`public/assets/text/objects/${modelId}/control.def`)},
   floorAt:(q,options)=>{const floor=world.floorAt(q,options);observations.push({kind:'vehicle-floor-query',position:vec(q),options:clone(options),realFloor:clone(floor),controlledMaterial:3});return floor?{...floor,surfaceFlags:12}:null;},
   onSurface:surface=>effects.applySurface(surface),
   sphereContacts:(center,radius,options)=>{const hit=branch==='hit'&&p.tick===admissionTick,contacts=hit?[{sourceOffset:2,name:'controlled nonexplodable obstacle',faceIndex:0,type:0x40}]:[];
    observations.push({kind:'controlled-obstacle-query',tick:p.tick,center:vec(center),radius,options:clone(options),contacts:clone(contacts)});return contacts;},
   onObjectState:(a,event)=>observations.push({kind:'object-notification',tick:p.tick,event,owner:a.sourceOffset,live:select(p),health:p.health,deathMode:p.deathMode})});
  p.reset(p.position,0,'enter');
  c.initial={state:state(p),placement:clone(placement),floor:floorPart,profile:clone(v.records[0].profile),definitionCollision:{mesh:v.records[0].definition['collide.mesh'],radius:v.records[0].definition['collide.rad']}};
  assert.equal(c.initial.definitionCollision.mesh,false);assert.equal(c.initial.definitionCollision.radius,10);
  for(const control of controls){
   assert.equal(p.tick,control.tick);const before=state(p);observations=[];
   if(control.tick===admissionTick){assert.equal(before.phase,4,'Admission must be a natural wrap');assert.ok(isDual(before.completedDraw),'Dual published snapshot must survive until admission');}
   p.update({held:new Set(control.held)}, {move:(from,to,player,context)=>world.move(from,to,player,{...context,beforeFloorTail:(position,surface)=>{
    effects.applySurface({...surface,position});
    if(player.tick===admissionTick){assert.ok(player.quarterStep);assert.ok(surface.floorQueryFound&&surface.grounded);assert.equal(surface.floorHeight,placement.position[1]);
     observations.push({kind:'controlled-floor-admission',tick:p.tick,position:vec(position),realSurface:clone(surface),selectedOwner:owner.sourceOffset,controlledSecondQueryMaterial:3});
     surface.floorVehicleCandidate=owner.sourceOffset;surface.floorAdmissionQueried=true;surface.floorTailHeight=placement.position[1];
    }
    context.beforeFloorTail?.(position,surface);
   }})});
   const after=state(p);c.rows.push({tick:control.tick,held:[...control.held],before,after,observations:clone(observations),events:p.events.map(e=>({type:e.type,tick:e.tick,vehicle:e.vehicle?.sourceOffset}))});
   if(isDual(after.completedDraw)&&c.firstDualTick===null)c.firstDualTick=control.tick;
   assert.ok(after.position.every(Number.isFinite));
   if(control.tick<admissionTick){assert.equal(after.health,100);assert.equal(after.activeOwner,null);assert.ok(after.grounded);assert.equal(after.position[1],placement.position[1]);
    assert.ok(Math.abs(after.position[0]-placement.position[0])<2048&&Math.abs(after.position[2]-placement.position[2])<2048,'Warmup left finite floor');}
   if(control.tick===dualTick)assert.ok(isDual(after.completedDraw),'Frozen legal controls failed to publish run7/back0 at expected tick');
   if(control.tick===admissionTick){
    assert.equal(observations.filter(o=>o.kind==='controlled-floor-admission').length,1);
    assert.equal(observations.filter(o=>o.kind==='controlled-obstacle-query').length,1);
    if(branch==='hit'){assert.equal(after.health,0);assert.equal(after.deathMode,2);assert.equal(after.activeOwner,null);assert.ok(isDual(after.completedDraw));assert.notDeepEqual(after.live,select(before.completedDraw));}
    else {assert.equal(after.health,100);assert.equal(after.deathMode,0);assert.equal(after.activeOwner,owner.sourceOffset);assert.ok(after.completedDraw.animation.startsWith('decha'));}
   }
  }
  c.status='complete';c.admission=c.rows.find(r=>r.tick===admissionTick);c.final=c.rows.at(-1).after;
 }catch(error){c.status='failed';c.failure={name:error.name,message:error.message,stack:error.stack};report.failures.push({scene:c.scene,branch,error:c.failure});}
}
report.sourcesAfter=Object.fromEntries(Object.keys(sources).map(p=>[p,sha(p)]));
report.sourcesUnchanged=JSON.stringify(report.sourcesAfter)===JSON.stringify(sources);
report.inputsUnchanged=Object.entries(inputs).every(([p,h])=>sha(p)===h);
report.elapsedMilliseconds=performance.now()-started;
report.status=!report.failures.length&&report.sourcesUnchanged&&report.inputsUnchanged?'complete':'failed';
fs.writeFileSync(destination,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
const controlReport={schema:1,sourceReceipt:{path:destination,sha256:sha(destination)},status:report.status,
 scope:'Frozen exact legal controls and unchanged-player observations for later original replay. A complete component result is not original replay or supplied-world reachability.',
 controls,dualTick,admissionTick,lastTick,cases:report.cases.map(c=>({scene:c.scene,owner:c.owner,branch:c.branch,status:c.status,initial:c.initial,firstDualTick:c.firstDualTick,
  rows:c.rows.map(r=>({tick:r.tick,held:r.held,before:r.before,after:r.after})),failure:c.failure}))};
fs.writeFileSync(traceDestination,JSON.stringify(controlReport,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({status:report.status,cases:report.cases.map(c=>({scene:c.scene,branch:c.branch,status:c.status,firstDualTick:c.firstDualTick,error:c.failure?.message})),sourcesUnchanged:report.sourcesUnchanged,output:destination,sha256:sha(destination),controls:traceDestination,controlsSha256:sha(traceDestination)}));
if(report.status!=='complete')process.exitCode=1;
