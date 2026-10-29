/** Ordinary trusted keyboard navigation on the existing owned Playwright page.
 * Retains held keys between observed waypoints. No game/state/save writes. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import {execFileSync} from 'node:child_process';
import {parseContinuousRoute,readOnlySceneHandle,createObservedRouteController,routeCompletionFailure} from './observed_route_controller.mjs';
import {createBonus09Controller} from './bonus09_route_controller.mjs';
import {validateLevel11ExitRoute,createLevel11ExitObserver} from './level11_exit_observer.mjs';
const [label,routeFile,section,reportTag,exitOption,exitReceipt]=process.argv.slice(2);
if(exitOption&&exitOption!=='--expect-original-exit')throw Error('Unknown route driver option');
if(!!exitOption!==!!exitReceipt)throw Error('Explicit exit observation requires its source-bound wrapper receipt');
if(!/^earned-[a-zA-Z0-9_-]+$/.test(label)||!section)throw Error('Expected owned label, route JSON and section');
if(reportTag&&!/^[a-zA-Z0-9_-]+$/.test(reportTag))throw Error('Invalid report tag');
const routeBytes=await fs.readFile(routeFile),route=JSON.parse(routeBytes),controllerConfig=parseContinuousRoute(route,section);
const expectedExit=exitOption?validateLevel11ExitRoute(route,section):null;
const exitAdmission=expectedExit?JSON.parse(execFileSync('python3',['tools/level11_exit_admission.py',exitReceipt,label,routeFile,section],{encoding:'utf8'})):null;
const climbSteps=route.sections[section].filter(step=>step.climbOnHang!==undefined);
if(climbSteps.some(step=>typeof step.climbOnHang!=='boolean'))throw Error('climbOnHang must be an explicit boolean');
const useBonusClimb=climbSteps.some(step=>step.climbOnHang);
if(useBonusClimb&&controllerConfig.scene!=='bonus.09')throw Error('The explicit Bonus09 climb controller requires bonus.09');
if(useBonusClimb)controllerConfig.requiresGrounded=true;
// Landing must use the actual read-only player field, never animation-name or
// height inference. Legacy routes need no inspector handle.
const sceneObjectId=controllerConfig.requiresGrounded?readOnlySceneHandle(JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`))):null;
const info=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(info[0].webSocketDebuggerUrl),pending=new Map();let next=1;
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
ws.onmessage=e=>{const m=JSON.parse(e.data);if(pending.has(m.id)){pending.get(m.id)(m);pending.delete(m.id);}};
const call=(method,params)=>new Promise(resolve=>{const id=next++;pending.set(id,resolve);ws.send(JSON.stringify({id,method,params}));});
async function run(config,createController,createBonusController,completionFailure,createExitObserver){
 const page=globalThis.__referencePage;if(!page||!page.url().startsWith('http://127.0.0.1:4179/'))throw Error('Owned page missing or wrong origin');
 const ordinaryPublicPeek=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle}));
 const exitPublicPeek=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle,playerLeave:__kao.playerLeave,map:__kao.map,loading:!document.querySelector('#loading').hidden}));
 const publicPeek=config.expectedExit?exitPublicPeek:ordinaryPublicPeek;
 const peek=async()=>{
  if(!config.sceneObjectId)return publicPeek();
  if(!globalThis.__referenceCDP)throw Error('Owned read-only CDP session missing');
  const result=await globalThis.__referenceCDP.send('Runtime.callFunctionOn',{objectId:config.sceneObjectId,returnByValue:true,
   functionDeclaration:'function(){const p=this.id===__kao.scene?this.events?.player:null;return {tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,sampledScene:this.id,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle,animation:p?.animation??null,grounded:p?.grounded??null,groundObject:p?.groundObject??null,groundKind:p?this.objectStates?.records.get(p.groundObject)?.kind??null:null,directionDelay:p?{...p.directionDelay}:null,rootScale:p?.rootScale??null,cachedControls:p?.cachedControls?structuredClone(p.cachedControls):undefined};}'});
  if(result.exceptionDetails||!result.result?.value)throw Error(`Read-only scene observation failed: ${JSON.stringify(result)}`);
  if(config.expectedExit){
   // Transition and hero coordinates are sampled together in the public read.
   // The support read immediately preceding it is only used for walking.
   return {...result.result.value,...await exitPublicPeek()};
  }
  return result.result.value;
 };
 const before=await peek();if(before.scene!==config.scene||before.state?.health<=0||!['paused','playing'].includes(before.mode))throw Error(`Live ${config.scene} must be alive and paused/playing`);
 if(config.sceneObjectId&&before.sampledScene!==before.scene)throw Error('Stale read-only scene handle');
 if(config.requiresGrounded&&typeof before.grounded!=='boolean')throw Error('Actual player grounded field missing');
 if(config.useBonusClimb&&(typeof before.animation!=='string'||(before.grounded&&typeof before.groundKind!=='string')))throw Error('Explicit climb requires actual animation and grounded owner kind');
 const report=globalThis.__referenceContinuousRun={scope:'Ordinary trusted keyboard/UI only on the existing earned profile. Detached engine data are read-only. Continuous steering retains keys across walk boundaries, honors explicit neutral waits and releases timed jumps on the first observation at/after their logical deadline; no runtime or checkpoint injection.',label:config.label,section:config.section,routeSha256:config.routeSha256,controllerConfig:config,before,actions:[],samples:[],milestones:[],ended:false};
 const keys=['ArrowLeft','ArrowRight','ArrowUp','ArrowDown','Space','ControlLeft','ShiftRight'],held=new Set();
 const set=async(k,on)=>{if(on&&!held.has(k)){await page.keyboard.down(k);held.add(k);report.actions.push({tick:report.samples.at(-1)?.tick??before.tick,key:k,type:'down'});}if(!on&&held.has(k)){await page.keyboard.up(k);held.delete(k);report.actions.push({tick:report.samples.at(-1)?.tick??before.tick,key:k,type:'up'});}};
 const controller=config.useBonusClimb?createBonusController(config,config.climbRoute,before,createController):createController(config,before);let startWall=Date.now();
 const exitObserver=config.expectedExit?createExitObserver():null;
 let exitPending=false;
 try{
  if(before.mode==='paused')await page.locator('#resume').click();
  while(Date.now()-startWall<180000){
   const observation=await peek(),exit=exitObserver?.update(observation);
   if(exit?.kind==='pending'){exitPending=true;report.exitObservation={scope:'Actual request and map observation only; ordinary named save/export remains required.',request:exit.request,samples:[],mapObserved:false};report.reason='expected Level11 exit request observed';report.success=false;break;}
   if(exit?.kind==='error')throw Error(exit.reason);
   const steering=controller.update(observation);report.samples.push({...observation,waypoint:steering.index,steering,wall:Date.now()});
   report.milestones.push(...steering.milestones);
   if(steering.done){report.reason=steering.reason;report.success=steering.success;break;}
   const wanted=new Set(steering.keys);
   for(const key of keys)await set(key,wanted.has(key));
   await page.waitForTimeout(32);
  }
  report.reason??='bounded wall duration exceeded';
 }catch(error){report.error=String(error.stack||error);report.reason='runner error';}
 finally{
  for(const key of keys)await set(key,false);
  // A scene transition may retire the inspector object. Cleanup still reads
  // public state and releases/pauses through the ordinary UI.
  // During asynchronous scene replacement the public state can be null.
  // Pausing that loading interval is not a pause of the arriving scene; its
  // caller observes the actual parent/map arrival separately.
  const current=await peek().catch(()=>publicPeek());
  // The leave request can arrive between final steering and key release.
  // Never pause its original125tick transition when explicitly observing exit.
  const finalExit=exitObserver?.update(current);
  if(finalExit?.kind==='error'){report.success=false;report.error??=finalExit.reason;report.reason='exit observation rejected';}
  if(finalExit?.kind==='pending'){
   exitPending=true;report.success=false;
   report.exitObservation??={scope:'Actual request and map observation only; ordinary named save/export remains required.',request:finalExit.request,samples:[],mapObserved:false};
  }
  if(exitPending){
   const deadline=Date.now()+15000;
   while(Date.now()<deadline){
    const observation=await exitPublicPeek(),exit=exitObserver.update(observation);
    report.exitObservation.samples.push(observation);
    if(exit.kind==='map-observed'){report.exitObservation.mapObserved=true;report.exitObservation.map=exit.mapObservation;report.reason='expected Level11 exit observed; completion export required';break;}
    if(exit.kind==='error'){report.exitObservation.error=exit.reason;report.reason='exit observation rejected';break;}
    await page.waitForTimeout(32);
   }
   if(!report.exitObservation.mapObserved&&!report.exitObservation.error){report.exitObservation.error='Bounded15second map arrival timeout';report.reason='exit observation timed out';}
  }else if(current.mode==='playing'&&current.scene&&current.state)await page.getByRole('button',{name:'Pause',exact:true}).click();
  report.after=await peek().catch(()=>publicPeek());
  if(report.success){const failure=completionFailure(config,report.after,{previousHealth:report.samples.at(-1)?.state?.health??before.state.health});
   if(failure){report.success=false;report.reason=failure;}}
  report.ended=true;
 }
 return report;
}
// Optional output tag preserves prior observations when replaying the same
// ordinary route after a native checkpoint retry. It never changes controls.
const output=`evidence/browser/${label}-${section}${reportTag?'-'+reportTag:''}-continuous.json`;
const config={...controllerConfig,label,section,reportTag:reportTag??null,sceneObjectId,useBonusClimb,...(expectedExit?{expectedExit,exitAdmission,exitReceipt}:{}),
 ...(useBonusClimb?{climbRoute:{sections:{collection:route.sections[section]}}}:{}),routeSha256:crypto.createHash('sha256').update(routeBytes).digest('hex')};
let settled=false;
const execution=call('Runtime.evaluate',{expression:`(${run.toString()})(${JSON.stringify(config)},${createObservedRouteController.toString()},${createBonus09Controller.toString()},${routeCompletionFailure.toString()},${createLevel11ExitObserver.toString()})`,awaitPromise:true,returnByValue:true}).then(result=>{settled=true;return result;});
while(!settled){await new Promise(r=>setTimeout(r,1000));const partial=await call('Runtime.evaluate',{expression:'globalThis.__referenceContinuousRun',returnByValue:true});const value=partial.result?.result?.value;if(value?.label===label&&value.section===section)await fs.writeFile(output,JSON.stringify(value,null,2)+'\n');}
const result=await execution;ws.close();if(result.result?.exceptionDetails)throw Error(JSON.stringify(result.result.exceptionDetails));
const report=result.result?.result?.value;if(!report)throw Error(JSON.stringify(result));
report.runnerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL(import.meta.url))).digest('hex');
if(useBonusClimb)report.bonusControllerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL('./bonus09_route_controller.mjs',import.meta.url))).digest('hex');
if(expectedExit)report.exitObserverSha256=crypto.createHash('sha256').update(await fs.readFile(new URL('./level11_exit_observer.mjs',import.meta.url))).digest('hex');
report.controllerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL('./observed_route_controller.mjs',import.meta.url))).digest('hex');await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,reason:report.reason,milestones:report.milestones,after:report.after,error:report.error},null,2));
if(report.reason!=='all observed targets reached'&&(!report.exitObservation?.mapObserved||report.error))process.exitCode=1;
