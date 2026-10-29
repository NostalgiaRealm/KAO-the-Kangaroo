/** Focused extraction check using retained observations, never a game simulation. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {parseContinuousRoute,createObservedRouteController} from './observed_route_controller.mjs';
import {createBonus09Controller} from './bonus09_route_controller.mjs';
const previous='evidence/browser/bonus09-collection-pre-shared-controller-tool.mjs';
const text=fs.readFileSync(previous,'utf8'),begin=text.indexOf('function createBonus09Controller('),end=text.indexOf('\nconst bundle=',begin);
assert.ok(begin>=0&&end>begin);
const oldFactory=new Function('createObservedRouteController',`${text.slice(begin,end)}; return createBonus09Controller;`)(createObservedRouteController);
const serializedFactory=new Function('generic','bonus','route','return (config,before)=>bonus(config,route,before,generic);');
const cases=[
 'evidence/browser/bonus09-collection-candidate7-trap4-climb-BJtlFwMf.json',
 'evidence/browser/bonus09-collection-actual-static6-trap3-pickup-quarter-BJtlFwMf.json',
 'evidence/browser/bonus09-collection-actual-trap3-to-static1-BJtlFwMf.json',
];
const files=new Set([previous,'tools/check_bonus09_route_controller.mjs','tools/bonus09_route_controller.mjs','tools/observed_route_controller.mjs']);
const results=[];
for(const file of cases){
 files.add(file);const report=JSON.parse(fs.readFileSync(file));files.add(report.routeFile);
 const route=JSON.parse(fs.readFileSync(report.routeFile)),config=parseContinuousRoute(route,'collection');
 const moving=new Set(report.finalTraps.map(x=>x.id));
 const toObservation=(row,nearest)=>({tick:row.tick,mode:'playing',scene:'bonus.09',
  grounded:row.grounded??(row.groundObject!==undefined),
  groundKind:row.groundObject===undefined?undefined:moving.has(row.groundObject)?'moving':'static',
  animation:row.animation??nearest.animation,
  state:{...row.position,yawUnits:row.yaw,health:nearest.health,fallTicks:nearest.fallTicks}});
 const before=toObservation(report.settledEntry,report.settledEntry);
 const legacy=oldFactory(config,route,before),current=createBonus09Controller(config,route,before);
 // This is the same explicit dependency injection needed by the live runner.
 const serialized=serializedFactory(
  new Function(`return (${createObservedRouteController.toString()});`)(),
  new Function(`return (${createBonus09Controller.toString()});`)(),route)(config,before);
 let nearest=report.settledEntry,sampleIndex=0,forward=0,neutral=0,accepted=0;
 for(const row of report.controls){
  while(sampleIndex<report.samples.length&&report.samples[sampleIndex].tick<=row.tick)nearest=report.samples[sampleIndex++];
  const observed=toObservation(row,nearest),saved=structuredClone(observed);
  const expected=legacy.update(observed),actual=current.update(observed),wire=serialized.update(observed);
  assert.deepEqual(actual,expected,`${file} tick${row.tick}`);assert.deepEqual(wire,expected,`serialized tick${row.tick}`);
  assert.deepEqual(observed,saved,'Input observations remain detached and unchanged');
  if(actual.climbStage==='ordinary-forward')forward++;
  if(actual.climbStage==='wait-for-static-support')neutral++;
  accepted+=actual.milestones.filter(m=>m.kind==='ledge-climb').length;
 }
 results.push({file,observations:report.controls.length,exact:true,serializedExact:true,ordinaryForward:forward,neutralWait:neutral,staticSupportMilestones:accepted});
}
assert.ok(results[0].ordinaryForward>0&&results[0].neutralWait>0&&results[0].staticSupportMilestones===1);
assert.equal(results[1].ordinaryForward,0);assert.equal(results[2].ordinaryForward,0);
const route={scene:'bonus.09',driverContract:{stopOnDamage:true,maxObservationGapTicks:32},sections:{collection:[{kind:'walk',target:[100,100],radius:5,maxTicks:20,jump:true,jumpTicks:8,land:true,climbOnHang:true}]}};
const before={tick:100,mode:'playing',scene:'bonus.09',animation:'hang',grounded:false,groundKind:undefined,state:{x:0,y:0,z:0,yawUnits:0,health:25,fallTicks:0}};
const guardInputs=[['damage',{tick:101,state:{...before.state,health:24}}],['fall',{tick:101,state:{...before.state,fallTicks:1}}],['rewind',{tick:99}],['gap',{tick:133}],['timeout',{tick:121}],['mode',{tick:101,mode:'paused'}]];
const guards=[];
for(const[name,patch]of guardInputs){const c=createBonus09Controller(parseContinuousRoute(route,'collection'),route,before);c.update(before);const result=c.update({...before,...patch});assert.equal(result.done,true,name);assert.deepEqual(result.keys,[]);guards.push({name,reason:result.reason});}
const output='evidence/browser/bonus09-shared-controller-extraction.json';assert.ok(!fs.existsSync(output),'Preserve prior comparison');
const hash=p=>{const b=fs.readFileSync(p);return{path:p,bytes:b.length,sha256:crypto.createHash('sha256').update(b).digest('hex')}};
const report={scope:'Pure external-controller extraction comparison only. No game simulation/browser/native runtime. Recorded5-tick control observations supply position/yaw/ground owner; missing animation and health use the latest preceding retained8-tick sample, while explicit climb-stage rows retain their actual animation. Both old and new wrappers receive identical declared observations; this does not reproduce unrecorded state or prove live route timing.',cases:results,guards,files:[...files].map(hash)};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,cases:results,guards},null,2));
