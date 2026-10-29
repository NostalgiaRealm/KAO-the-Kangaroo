/** Matched-input current adapter comparison; no player/scheduler execution. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {NativePlayerParticles} from '../../src/game/player-particles.js';
import {NativeRandom} from '../../src/game/pickups.js';

const sha=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const json=p=>JSON.parse(fs.readFileSync(p,'utf8')),clone=x=>structuredClone(x);
const helper='tools/native/compare_retained_player_particle_consumers.mjs';
const source='evidence/native/footprint-retained-consumer-original-before-20261026.json';
const output='evidence/native/footprint-retained-consumer-comparison-before-20261026.json';
const snapshot='evidence/native/footprint-retained-consumer-port-helper-before-20261026.mjs';
const designPath='evidence/native/footprint-retained-consumer-probe-design-20261026.json';
for(const p of[output,snapshot])assert.ok(!fs.existsSync(p),`Immutable output exists:${p}`);
const design=json(designPath),original=json(source);
for(const[p,h]of Object.entries(design.inputs))assert.equal(sha(p),h,`Changed design input:${p}`);
assert.equal(original.status,'complete');assert.equal(original.cases.length,4);
const paths=[helper,source,designPath,'src/game/player-particles.js','src/game/native-float.js','src/game/pickups.js','public/assets/models/charact/denis.win/output.bin.json','public/assets/text/charact/denis.win/anim3.def'];
const inputs=Object.fromEntries(paths.map(p=>[p,sha(p)]));
fs.writeFileSync(snapshot,fs.readFileSync(helper),{flag:'wx'});
const hero=json(paths.at(-2)),text=fs.readFileSync(paths.at(-1),'utf8');
const config=Object.fromEntries([...text.matchAll(/^(\w+)\s*=\s*([^;\r\n]+)/gm)].map(m=>[m[1],m[2].trim()]));
const names=hero.motions.map(m=>m.name.toLowerCase());
const report={schema:1,inputs,scope:'Original48d6b0/48e450 versus unchanged NativePlayerParticles controller/adapter using identical frozen original-b inputs. Captured child-spawn leaves only; no child geometry/aging/reuse or player execution.',
 cases:[],failures:[],definedFieldMismatches:[],emissionMismatches:[],selectorDifferences:[]};
const differences=(a,b,path='')=>{
 if(a===b)return[];
 if(Array.isArray(a)&&Array.isArray(b)){const out=[];for(let i=0;i<Math.max(a.length,b.length);i++)out.push(...differences(a[i],b[i],`${path}[${i}]`));return out;}
 if(a&&b&&typeof a==='object'&&typeof b==='object'){const out=[];for(const k of new Set([...Object.keys(a),...Object.keys(b)]))out.push(...differences(a[k],b[k],path?`${path}.${k}`:k));return out;}
 return[{field:path,native:a??null,port:b??null}];
};
for(const c of original.cases){
 const out={scene:c.scene,branch:c.branch,rows:[],status:'running'};report.cases.push(out);
 try{
  let player=null,spawns=[];
  const random=new NativeRandom(1),manager=new NativePlayerParticles({random,getPlayer:()=>player,coordinateZ:-1});
  const nativeSpawn=manager.spawnEmitter.bind(manager);
  manager.spawnEmitter=record=>{
   if(record.classId===41||record.classId===44)return nativeSpawn(record);
   assert.ok([40,43].includes(record.classId),'Unexpected child class');
   const id=manager.nextId++;assert.ok(id<66,'Synthetic child cap');
   const r={param1:0,param2:0,param3:0,param4:0,flags:0,...clone(record)},defined={classId:r.classId,position:r.min.slice()};
   if(r.classId===40){defined.param1=r.param1;defined.liveYawInput=player.yawUnits;}else defined.velocity=r.velocity.slice();
   spawns.push({slot:id,defined});manager.groups.set(id,{id,slot:id,record:r,life:r.param1});return id;
  };
  const controllers=c.controllers.map(r=>({classId:r.classId,id:manager.spawnEmitter(r.record)}));
  const foot=manager.groups.get(controllers[0].id),breath=manager.groups.get(controllers[1].id);
  const latch=()=>({previousAnimation:manager.previousAnimation,previousFootFrame:manager.previousFootFrame,previousFootPosition:manager.previousFootPosition.slice(),handles:foot.handles.slice(),breathAge:breath.age,randomState:random.state});
  for(const row of c.rows){
   const s=row.input;
   player={motions:new Map(hero.motions.map(m=>[m.name.toLowerCase(),m])),config,
    sourceAnimation:s.sourceAnimation,sourceFrame:s.sourceFrame,animation:s.animation,targetFrame:s.targetFrame,
    completedDraw:clone(s.completedDraw),position:{x:s.positionNative[0],y:s.positionNative[1],z:-s.positionNative[2]},coordinateZ:-1,yawUnits:s.yawUnits};
   const consumed=manager.state(),expected={source:names.indexOf(s.completedDraw.sourceAnimation),sourceFrame:s.completedDraw.sourceFrame,target:names.indexOf(s.completedDraw.animation),targetFrame:s.completedDraw.targetFrame,
    position:s.positionNative.slice(),yaw:s.yawUnits,animations:['RunAni','RStrafeAni','LStrafeAni','BackAni'].map(k=>names.indexOf(config[k].toLowerCase())),ready:names.indexOf(config.ReadyAni.toLowerCase())};
   const selectorDiff=differences(expected,consumed),before=latch();spawns=[];
   const partial={tick:row.tick,phase:row.phase,expected,consumed,selectorDifferences:selectorDiff,latchesBefore:before,status:'running'};out.rows.push(partial);
   try{for(const g of controllers)manager.stepGroup(g.id,row.tick,player);}
   catch(error){Object.assign(partial,{status:'failed',failure:{name:error.name,message:error.message},portSpawns:clone(spawns),latchesAfter:latch(),errors:clone(manager.errors)});throw error;}
   const after=latch(),nativeChildren=row.spawns.map(s=>s.defined),portChildren=spawns.map(s=>s.defined),fields=differences(nativeChildren,portChildren);
   const emissions=nativeChildren.length!==portChildren.length||nativeChildren.some((s,i)=>s.classId!==portChildren[i]?.classId);
   const entry={tick:row.tick,phase:row.phase,expected,consumed,selectorDifferences:selectorDiff,nativeSpawns:row.spawns,portSpawns:clone(spawns),definedFieldMismatches:fields,emissionDiffers:emissions,latchesBefore:before,latchesAfter:after,latchDifferences:differences(row.latchesAfter,after),errors:clone(manager.errors)};
   Object.assign(partial,entry,{status:'complete'});
   if(fields.length)report.definedFieldMismatches.push({scene:c.scene,branch:c.branch,tick:row.tick,phase:row.phase,differences:fields});
   if(emissions)report.emissionMismatches.push({scene:c.scene,branch:c.branch,tick:row.tick,phase:row.phase,nativeCount:nativeChildren.length,portCount:portChildren.length});
   if(selectorDiff.length)report.selectorDifferences.push({scene:c.scene,branch:c.branch,tick:row.tick,phase:row.phase,differences:selectorDiff});
   assert.equal(manager.errors.length,0,'Synthetic active descriptors must not be invalid');
  }
  assert.equal(out.rows.filter(r=>r.phase==='prefix').length,39);assert.equal(out.rows.filter(r=>r.phase==='focus').length,9);out.status='complete';
 }catch(error){out.status='failed';out.failure={name:error.name,message:error.message,stack:error.stack};report.failures.push({scene:c.scene,branch:c.branch,...out.failure});}
}
report.inputsUnchanged=Object.entries(inputs).every(([p,h])=>sha(p)===h);report.status=!report.failures.length&&report.inputsUnchanged?'complete':'failed';
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({status:report.status,output,sha256:sha(output),definedFieldMismatchRows:report.definedFieldMismatches.length,emissionMismatchRows:report.emissionMismatches.length,selectorMismatchRows:report.selectorDifferences.length,failures:report.failures}));
if(report.status!=='complete')process.exitCode=1;
