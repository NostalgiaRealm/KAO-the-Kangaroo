/** Source/profile-bound Level15 observations and short ordinary-key sections.
 * Only use on the existing owned paused earned page; never creates/restores it. */
import fs from 'node:fs/promises';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {readReviewedSource,sha} from './campaign_contract.mjs';
import {readEarnedBoundary} from './earned_boundary.mjs';
import {readOnlySceneHandle} from './observed_route_controller.mjs';
import {captureLevel15VehicleHandles} from './level15_vehicle_guard.mjs';

const [label,profile,bundle,boundaryFile,planFile,tag]=process.argv.slice(2);
if(!/^earned-[\w-]+$/.test(label??'')||!/^[-\w]+$/.test(profile??'')||!/^[-\w]+$/.test(tag??''))throw Error('Usage: node tools/campaign_level15_vehicle.mjs earned-label expected-profile exact-bundle earned-boundary-summary plan.json unique-tag');
const root=process.cwd(),review=readReviewedSource(root,bundle),boundary=await readEarnedBoundary(boundaryFile,15);
if(boundary.summary.map.sceneId!=='level.15')throw Error('Actual Level14 completion must select Level15');
await fs.access(path.join(root,'.local/reference',profile,'profile'));
for(const row of review.product)if(sha(await fs.readFile(row.source))!==row.sha256)throw Error('Current product source differs from reviewed archive: '+row.source);
const planBytes=await fs.readFile(planFile),plan=JSON.parse(planBytes);
if(!['observe','board','ride'].includes(plan.mode))throw Error('Explicit observe/board/ride plan required');
const output=`evidence/browser/${label}-${tag}-level15-vehicle.json`;
const handle=JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`));
if(handle.label!==label||handle.observation?.scene!=='level.15')throw Error('Refresh the owned paused Level15 handle');
const status=JSON.parse(await fs.readFile(`.local/reference/${label}/status.json`));
if(status.command!==null||!Array.isArray(status.held)||status.held.length||status.last?.scene!=='level.15'||status.last?.mode!=='paused')throw Error('Harness must be paused with no command or held keys');
const sceneRow=review.index.runtime.files.find(x=>x.source==='dist/assets/scenes/level.15.json');
if(!sceneRow)throw Error('Reviewed Level15 asset absent');
const sources=['tools/campaign_level15_vehicle.mjs','tools/level15_vehicle_guard.mjs','tools/observed_slide_controller.mjs','tools/observed_route_controller.mjs','tools/earned_boundary.mjs','tools/campaign_contract.mjs','tools/campaign_push_context.mjs'];
const sourceHashes=Object.fromEntries(await Promise.all(sources.map(async file=>[file,sha(await fs.readFile(file))])));
let origin=null;
if(plan.mode!=='observe'){
 if(!/^evidence\/browser\/earned-[-\w]+-level15-vehicle\.json$/.test(plan.observation??''))throw Error('Board/ride plan requires a saved Level15 vehicle observation');
 const bytes=await fs.readFile(plan.observation);origin=JSON.parse(bytes);
 if(origin.format!=='kao-earned-level15-vehicle-run-v1'||origin.config?.label!==label||origin.config?.profile!==profile||origin.config?.bundle!==bundle||origin.config?.plan.mode!=='observe'||!origin.success||origin.after?.mode!=='paused')throw Error('Wrong or incomplete source observation');
 origin={path:plan.observation,sha256:sha(bytes),observation:origin.after};
}
const config={label,profile,bundle,tag,plan,origin,objectId:readOnlySceneHandle(handle),sourceHashes,planFile,planSha256:sha(planBytes),
 boundary:{path:boundaryFile,sha256:sha(await fs.readFile(boundaryFile)),slot:boundary.summary.slot,saveSha256:boundary.summary.nativeSave.sha256,storagePath:boundary.storagePath,storageSha256:sha(boundary.storageBytes)},
 bundleSha256:review.review.bundleSha256,indexSha256:review.review.indexSha256,sceneSha256:sceneRow.sha256,
 guardURL:pathToFileURL(path.join(root,'tools/level15_vehicle_guard.mjs')).href+'?sha='+sourceHashes['tools/level15_vehicle_guard.mjs']};
await fs.writeFile(output,JSON.stringify({status:'prepared',config},null,2)+'\n',{flag:'wx'});
const targets=await(await fetch('http://127.0.0.1:9229/json/list')).json(),target=targets.find(t=>String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if(!target?.webSocketDebuggerUrl)throw Error('Owned interactive harness inspector missing');
const ws=new WebSocket(target.webSocketDebuggerUrl);await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
async function run(c,observerSource){
 const page=globalThis.__referencePage,cdp=globalThis.__referenceCDP;
 if(process.argv[3]!==c.label||process.argv[4]!==c.profile||!page||new URL(page.url()).origin!=='http://127.0.0.1:4179'||!cdp)throw Error('Wrong earned run/profile, page or inspector handle');
 if(globalThis.__referenceVehicleAttempt?.running||globalThis.__referenceBoss02Attempt?.running||globalThis.__referenceContinuousRun?.ended===false)throw Error('Another owned input driver is active');
 const {createLevel15VehicleController,validateLevel15VehicleObservation}=await import(c.guardURL);
 const publicPeek=()=>page.evaluate(()=>({tick:__kao.tick,scene:__kao.scene,mode:__kao.mode,state:__kao.state,map:__kao.map,lifecycle:__kao.lifecycle,scripts:[...document.scripts].map(s=>s.src).filter(Boolean)}));
 const observe=async(full=false)=>{const r=await cdp.send('Runtime.callFunctionOn',{objectId:c.objectId,functionDeclaration:observerSource,arguments:[{value:{full}}],returnByValue:true});if(r.exceptionDetails||!r.result?.value)throw Error('Vehicle scene observation failed');return r.result.value;};
 const saveHashes=()=>page.evaluate(async slot=>{const result={};for(const i of[0,slot]){const key=`kao-port-v1:campaign:${i}`,value=localStorage.getItem(key);if(value===null)throw Error('Earned saved boundary missing');const envelope=JSON.parse(value);if(envelope.version!==1||envelope.data?.format!=='kao-save-v4')throw Error('Unexpected saved boundary format');result[key]=[...new Uint8Array(await crypto.subtle.digest('SHA-256',Uint8Array.from(envelope.data.bytes)))].map(v=>v.toString(16).padStart(2,'0')).join('');}return result;},c.boundary.slot);
 const beforePublic=await publicPeek();
 if(beforePublic.scene!=='level.15'||beforePublic.mode!=='paused'||!beforePublic.scripts.some(s=>new URL(s).pathname==='/assets/'+c.bundle))throw Error('Paused Level15/exact bundle required');
 const served=await page.evaluate(async c=>{const hash=async url=>{const r=await fetch(url);if(!r.ok)throw Error('Asset fetch failed');return [...new Uint8Array(await crypto.subtle.digest('SHA-256',await r.arrayBuffer()))].map(v=>v.toString(16).padStart(2,'0')).join('');};const raw=localStorage.getItem('kao-port-v1:settings');return{bundle:await hash('/assets/'+c.bundle),scene:await hash('/assets/scenes/level.15.json'),settings:raw===null?null:JSON.parse(raw)};},c);
 if(served.bundle!==c.bundleSha256||served.scene!==c.sceneSha256)throw Error('Served source identity mismatch');
 const savesBefore=await saveHashes();if(Object.values(savesBefore).some(hash=>hash!==c.boundary.saveSha256))throw Error('Profile saved bytes differ from genuine Level14 completion receipt');
 const initial=await observe(true),afterPublic=await publicPeek();
 if(JSON.stringify(beforePublic)!==JSON.stringify(afterPublic)||initial.tick!==beforePublic.tick)throw Error('Paused state changed during capture');
 const report={format:'kao-earned-level15-vehicle-run-v1',scope:'Detached owned earned-profile observation and optional bounded ordinary keyboard/UI only. No state/pose/attachment setters, simulation stepping, save writes or snapshot restoration. Not full course/replay/completion verification.',config:c,before:initial,savesBefore,settings:served.settings,actions:[],samples:[],running:false,success:false,campaignCompletionVerified:false,replaySupported:false,startedAt:new Date().toISOString()};
 globalThis.__referenceVehicleAttempt=report;
 if(c.plan.mode==='observe'){report.after=await observe(true);report.savesAfter=await saveHashes();report.success=JSON.stringify(report.before)===JSON.stringify(report.after)&&JSON.stringify(report.savesBefore)===JSON.stringify(report.savesAfter);report.reason=report.success?'unchanged paused vehicle observation':'observation changed';report.endedAt=new Date().toISOString();return report;}
 const old=c.origin.observation;
 if(old.tick!==initial.tick||JSON.stringify(old.player)!==JSON.stringify(initial.player)||JSON.stringify(old.vehicle)!==JSON.stringify(initial.vehicle)||JSON.stringify(old.lifecycle)!==JSON.stringify(initial.lifecycle))throw Error('Plan observation is stale');
 if(served.settings!==null&&(served.settings.version!==1||Object.keys(served.settings.data?.bindings??{}).length))throw Error('Bounded vehicle controls currently require unchanged default bindings');
 const controller=createLevel15VehicleController(c.plan,initial),keys=['ArrowUp','ArrowDown','ArrowLeft','ArrowRight','Space'],held=new Set();
 const setKeys=async(wanted,tick)=>{if(wanted.some(k=>!keys.includes(k)))throw Error('Unknown ride control');for(const key of keys)if(held.has(key)!==wanted.includes(key)){const type=wanted.includes(key)?'down':'up';await page.keyboard[type](key);type==='down'?held.add(key):held.delete(key);report.actions.push({tick,key,type});}};
 let current=initial;
 try{
  report.running=true;await page.locator('#resume').click({timeout:2000});const deadline=Date.now()+c.plan.maxWallMs;
  while(Date.now()<deadline){
   const peek=await publicPeek();if(peek.scene!=='level.15'||peek.mode!=='playing'){report.reason='scene or mode changed';report.transition=peek;break;}
   current=await observe();const decision=controller.update(current);report.samples.push({...current,decision,wall:Date.now()});
   if(decision.done){report.reason=decision.reason;report.success=decision.success;break;}
   await setKeys(decision.keys,current.tick);await page.waitForTimeout(16);
  }
  report.reason??='bounded wall limit reached';
 }catch(error){report.error=String(error.stack||error);report.reason='runner error';}
 finally{
  report.cleanupErrors=[];
  for(const key of keys)try{await page.keyboard.up(key);held.delete(key);}catch(error){report.cleanupErrors.push(String(error));}
  const end=await publicPeek().catch(()=>null);
  if(end?.scene==='level.15'&&end.mode==='playing')try{await page.getByRole('button',{name:'Pause',exact:true}).click({timeout:2000});}catch(error){report.cleanupErrors.push(String(error));}
  report.after=await observe(true).catch(()=>publicPeek()).catch(error=>{report.cleanupErrors.push(String(error));return null;});
  report.savesAfter=await saveHashes().catch(error=>{report.cleanupErrors.push(String(error));return null;});
  report.heldAfter=[...held];report.running=false;report.endedAt=new Date().toISOString();
  if(report.cleanupErrors.length||held.size||JSON.stringify(report.savesAfter)!==JSON.stringify(savesBefore))report.success=false;
  if(report.success){const result=controller.update({...report.after,mode:'playing'});if(report.after?.mode!=='paused'||validateLevel15VehicleObservation(report.after,{paused:true})||!result.success){report.success=false;report.reason='Post-release vehicle boundary rejected: '+result.reason;}}
 }
 return report;
}
try{
 const result=await new Promise((resolve,reject)=>{const timer=setTimeout(()=>reject(Error('Vehicle response timed out; owned attempt has its own10second maximum and cleanup')),45000);ws.onmessage=({data})=>{const m=JSON.parse(data);if(m.id!==1)return;clearTimeout(timer);resolve(m);};ws.send(JSON.stringify({id:1,method:'Runtime.evaluate',params:{expression:`(${run.toString()})(${JSON.stringify(config)},${JSON.stringify(captureLevel15VehicleHandles.toString())})`,awaitPromise:true,returnByValue:true}}));});
 if(result.error||result.result?.exceptionDetails||!result.result?.result?.value)throw Error(JSON.stringify(result));
 const report=result.result.result.value;await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,reason:report.reason,success:report.success,tick:report.after?.tick,vehicle:report.after?.vehicle?.activeId,error:report.error},null,2));if(!report.success)process.exitCode=1;
}finally{ws.close();}
