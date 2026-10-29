/** Explicit Boss2 observation or bounded one-hit ordinary-key attempt.
 * Never launches a browser, loads a save, steps or modifies game state. */
import fs from 'node:fs/promises';
import path from 'node:path';
import {pathToFileURL} from 'node:url';
import {readReviewedSource,sha} from './campaign_contract.mjs';
import {readOnlySceneHandle} from './observed_route_controller.mjs';
import {captureBoss02Handles} from './boss02_earned_guard.mjs';

const [label,bundle,tag,mode]=process.argv.slice(2);
if(!/^earned-[\w-]+$/.test(label??'')||!/^[-\w]+$/.test(tag??'')||!['--observe','--one-hit'].includes(mode))throw Error('Usage: node tools/campaign_boss02_attempt.mjs earned-label exact-bundle unique-tag --observe|--one-hit');
const root=process.cwd(),source=readReviewedSource(root,bundle),output=`evidence/browser/${label}-${tag}-boss02-attempt.json`;
for(const row of source.product){if(sha(await fs.readFile(row.source))!==row.sha256)throw Error('Current product source differs from reviewed build: '+row.source);}
const saved=JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`));
if(saved.label!==label||saved.observation?.scene!=='boss.02')throw Error('Refresh the owned paused Boss2 scene handle first');
const status=JSON.parse(await fs.readFile(`.local/reference/${label}/status.json`));
if(status.command!==null||!Array.isArray(status.held)||status.held.length||status.last?.scene!=='boss.02'||status.last?.mode!=='paused')throw Error('Owned harness must be paused and have no command or held keys');
const sceneRow=source.index.runtime.files.find(row=>row.source==='dist/assets/scenes/boss.02.json');
if(!sceneRow)throw Error('Reviewed Boss2 scene asset missing');
const tools=['tools/campaign_boss02_attempt.mjs','tools/boss02_earned_guard.mjs','tools/observe_boss02.mjs','tools/observed_boss02_candidate.mjs','src/game/combat.js'];
const hashes=Object.fromEntries(await Promise.all(tools.map(async file=>[file,sha(await fs.readFile(file))])));
const config={label,bundle,tag,mode,output,objectId:readOnlySceneHandle(saved),sourceHashes:hashes,
 bundleSha256:source.review.bundleSha256,indexSha256:source.review.indexSha256,sceneSha256:sceneRow.sha256,
 observerURL:pathToFileURL(path.join(root,'tools/observe_boss02.mjs')).href+'?sha='+hashes['tools/observe_boss02.mjs'],
 guardURL:pathToFileURL(path.join(root,'tools/boss02_earned_guard.mjs')).href+'?sha='+hashes['tools/boss02_earned_guard.mjs'],
 maxTicks:3000,maxWallMs:45000};
await fs.writeFile(output,JSON.stringify({scope:'Prepared bounded Boss2 attempt; no success asserted.',config},null,2)+'\n',{flag:'wx'});
const targets=await(await fetch('http://127.0.0.1:9229/json/list')).json();
const target=targets.find(t=>String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if(!target?.webSocketDebuggerUrl)throw Error('Owned interactive harness inspector missing');
const ws=new WebSocket(target.webSocketDebuggerUrl);await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
async function run(c,observeSource){
 const page=globalThis.__referencePage,cdp=globalThis.__referenceCDP;
 if(process.argv[3]!==c.label||!page||new URL(page.url()).origin!=='http://127.0.0.1:4179'||!cdp)throw Error('Wrong owned harness label, page or inspector handle');
 if(globalThis.__referenceBoss02Attempt?.running||globalThis.__referenceContinuousRun?.ended===false)throw Error('Another owned driver is active');
 const {observeBoss02}=await import(c.observerURL),{createBoss02EarnedController,validateBoss02AttemptEntry,boss02EarnedGuard}=await import(c.guardURL);
 const peek=()=>page.evaluate(()=>({tick:__kao.tick,scene:__kao.scene,mode:__kao.mode,state:__kao.state,map:__kao.map,lifecycle:__kao.lifecycle,scripts:[...document.scripts].map(s=>s.src).filter(Boolean)}));
 const observe=async()=>{
  const result=await cdp.send('Runtime.callFunctionOn',{objectId:c.objectId,functionDeclaration:observeSource,returnByValue:true});
  if(result.exceptionDetails||!result.result?.value)throw Error('Boss2 observation failed');
  const raw=result.result.value;return {...observeBoss02(raw),sampledScene:raw.sampledScene,support:raw.support,lifecycle:raw.lifecycle,unsupportedEvents:raw.unsupportedEvents,playerLeave:raw.playerLeave,requests:raw.requests};
 };
 const before=await peek();
 if(before.scene!=='boss.02'||before.mode!=='paused'||!before.scripts.some(s=>new URL(s).pathname==='/assets/'+c.bundle))throw Error('Require paused Boss2 and exact reviewed bundle');
 const served=await page.evaluate(async c=>{const hash=async url=>{const r=await fetch(url);if(!r.ok)throw Error('Asset verification failed');return [...new Uint8Array(await crypto.subtle.digest('SHA-256',await r.arrayBuffer()))].map(v=>v.toString(16).padStart(2,'0')).join('');};const raw=localStorage.getItem('kao-port-v1:settings');return {bundle:await hash('/assets/'+c.bundle),scene:await hash('/assets/scenes/boss.02.json'),settings:raw===null?null:JSON.parse(raw)};},c);
 if(served.bundle!==c.bundleSha256||served.scene!==c.sceneSha256)throw Error('Served bundle/scene hash mismatch');
 const initial=await observe(),afterIdentity=await peek();
 if(JSON.stringify(before)!==JSON.stringify(afterIdentity)||initial.tick!==before.tick)throw Error('Paused state changed during entry observation');
 const report={scope:'Owned Boss2 observation and, only when explicitly selected, ordinary keyboard/UI input. No engine setters, snapshots injected, save writes or simulation stepping. Stops after one accepted hit; campaign/save completion always remains unverified.',config:c,settings:served.settings,before:initial,actions:[],samples:[],campaignCompletionVerified:false,startedAt:new Date().toISOString()};
 globalThis.__referenceBoss02Attempt=report;
 if(c.mode==='--observe'){report.reason='read-only observation complete';report.after=initial;report.success=true;return report;}
 if(served.settings!==null&&(served.settings.version!==1||Object.keys(served.settings.data?.bindings??{}).length))throw Error('One-hit candidate currently requires unchanged default keyboard bindings');
 validateBoss02AttemptEntry(initial);const controller=createBoss02EarnedController(initial,{maxTicks:c.maxTicks});
 const keyMap={turnLeft:'ArrowLeft',turnRight:'ArrowRight',forward:'ArrowUp',backward:'ArrowDown',turnAround:'ShiftLeft',punch:'ControlLeft'},held=new Set();
 const setKeys=async(wanted,tick)=>{const keys=new Set(wanted.map(k=>{if(!keyMap[k])throw Error('Unknown candidate control');return keyMap[k];}));for(const key of Object.values(keyMap))if(held.has(key)!==keys.has(key)){const type=keys.has(key)?'down':'up';await page.keyboard[type](key);if(type==='down')held.add(key);else held.delete(key);report.actions.push({tick,key,type});}};
 let current=initial;
 try{
  report.running=true;
  await page.locator('#resume').click();const start=Date.now();
  while(Date.now()-start<c.maxWallMs){
   const state=await peek();if(state.scene!=='boss.02'||state.mode!=='playing'){report.reason='scene or mode transition';report.transition=state;break;}
   current=await observe();const decision=controller.update(current);report.samples.push({...current,decision,wall:Date.now()});
   if(decision.done){report.reason=decision.reason;report.success=decision.success;break;}
   await setKeys(decision.held,current.tick);await page.waitForTimeout(16);
  }
  report.reason??='bounded wall duration';
 }catch(error){report.error=String(error.stack||error);report.reason='runner error';report.success=false;}
 finally{
  // This cleanup executes in the owned Node harness even if the caller loses
  // its inspector response. The attempt has its own finite wall deadline.
  report.cleanupErrors=[];
  for(const key of Object.values(keyMap))try{await page.keyboard.up(key);held.delete(key);}catch(error){report.cleanupErrors.push(String(error));}
  const end=await peek().catch(()=>null);
  if(end?.scene==='boss.02'&&end.mode==='playing')try{await page.getByRole('button',{name:'Pause',exact:true}).click();}catch(error){report.cleanupErrors.push(String(error));}
  report.after=await observe().catch(()=>peek()).catch(error=>{report.cleanupErrors.push(String(error));return null;});report.endedAt=new Date().toISOString();report.heldAfter=[...held];
  if(report.cleanupErrors.length||report.heldAfter.length)report.success=false;
  if(report.success){const finalReason=boss02EarnedGuard({...report.after,mode:'playing'},initial,{lastTick:current.tick,maxTicks:c.maxTicks});if(report.after?.mode!=='paused'||finalReason!=='first newly accepted hit'){report.success=false;report.reason='Post-release boundary rejected: '+finalReason;}}
  report.running=false;
 }
 return report;
}
try{
 const result=await new Promise((resolve,reject)=>{const timer=setTimeout(()=>reject(Error('Boss2 attempt response timed out; owned attempt has independent45second deadline and cleanup')),70000);ws.onmessage=({data})=>{const r=JSON.parse(data);if(r.id!==1)return;clearTimeout(timer);resolve(r);};ws.send(JSON.stringify({id:1,method:'Runtime.evaluate',params:{expression:`(${run.toString()})(${JSON.stringify(config)},${JSON.stringify(captureBoss02Handles.toString())})`,awaitPromise:true,returnByValue:true}}));});
 if(result.error||result.result?.exceptionDetails||!result.result?.result?.value)throw Error(JSON.stringify(result));
 const report=result.result.result.value;await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,reason:report.reason,success:report.success,after:report.after,error:report.error},null,2));if(!report.success)process.exitCode=1;
}finally{ws.close();}
