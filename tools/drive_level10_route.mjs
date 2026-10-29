/** Ordinary trusted keyboard navigation on the existing owned Playwright page.
 * Retains held keys between observed waypoints. No game/state/save writes. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import {readOnlySceneHandle} from './observed_route_controller.mjs';
import {createLevel10RouteController} from './level10_route_controller.mjs';
const [label,routeFile,reportTag]=process.argv.slice(2);
if(!/^earned-level10-[a-z0-9-]+$/.test(label||'')||!/^[a-z0-9-]+$/.test(reportTag||''))throw Error('Owned Level10 label and new report tag required');
const routeBytes=await fs.readFile(routeFile),route=JSON.parse(routeBytes),sceneObjectId=readOnlySceneHandle(JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`)));
const modelBytes=await fs.readFile(route.sourceModel),model=JSON.parse(modelBytes);
if(crypto.createHash('sha256').update(modelBytes).digest('hex')!==route.sourceModelSha256||!model.result.ok||model.bundle!==route.bundle)throw Error('Passed exact source model required');
const output=`evidence/browser/${label}-${reportTag}-vehicle-route.json`;
try{await fs.access(output);throw Error('Refusing to overwrite route evidence');}catch(error){if(error.code!=='ENOENT')throw error;}
const info=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(info[0].webSocketDebuggerUrl),pending=new Map();let next=1;
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
ws.onmessage=e=>{const m=JSON.parse(e.data);if(pending.has(m.id)){pending.get(m.id)(m);pending.delete(m.id);}};
const call=(method,params)=>new Promise(resolve=>{const id=next++;pending.set(id,resolve);ws.send(JSON.stringify({id,method,params}));});
async function run(config,createController){
 const page=globalThis.__referencePage;if(!page||!page.url().startsWith('http://127.0.0.1:4179/'))throw Error('Owned page missing or wrong origin');
 const publicPeek=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle}));
 const peek=async()=>{
  if(!config.sceneObjectId)return publicPeek();
  if(!globalThis.__referenceCDP)throw Error('Owned read-only CDP session missing');
  const result=await globalThis.__referenceCDP.send('Runtime.callFunctionOn',{objectId:config.sceneObjectId,returnByValue:true,
   functionDeclaration:'function(){const p=this.id===__kao.scene?this.events?.player:null;return {tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,sampledScene:this.id,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle,animation:p?.animation??null,grounded:p?.grounded??null,groundObject:p?.groundObject??null,groundKind:p?this.objectStates?.records.get(p.groundObject)?.kind??null:null,directionDelay:p?{...p.directionDelay}:null,rootScale:p?.rootScale??null,cachedControls:p?.cachedControls?structuredClone(p.cachedControls):undefined,vehicle:this.vehicles?.snapshot()};}'});
  if(result.exceptionDetails||!result.result?.value)throw Error(`Read-only scene observation failed: ${JSON.stringify(result)}`);
  return result.result.value;
 };
 const before=await peek();if(before.scene!==config.scene||before.state?.health<=0||!['paused','playing'].includes(before.mode))throw Error(`Live ${config.scene} must be alive and paused/playing`);
 if(config.sceneObjectId&&before.sampledScene!==before.scene)throw Error('Stale read-only scene handle');
 if(config.requiresGrounded&&typeof before.grounded!=='boolean')throw Error('Actual player grounded field missing');
 if(!['x','y','z'].every(k=>before.state[k]===config.expectedStart.position[k])||before.tick!==config.startTick||before.state.coins!==config.expectedStart.coins||before.state.health!==config.expectedStart.health||JSON.stringify(before.vehicle)!==JSON.stringify(config.expectedStart.vehicle))throw Error('Actual paused vehicle context differs from reviewed model start');
 const report=globalThis.__referenceContinuousRun={scope:'Ordinary trusted keyboard/UI snowboard steering on the existing earned profile, reading actual vehicle velocity and optional residual-turn estimate. No game/save/physics writes; pauses on completion, damage, detach, clock/cadence or bounded route failure.',label:config.label,section:config.section,routeSha256:config.routeSha256,controllerConfig:config,before,actions:[],samples:[],milestones:[],ended:false};
 const keys=['ArrowLeft','ArrowRight','ArrowUp','ArrowDown','Space','ControlLeft','ShiftRight'],held=new Set();
 const set=async(k,on)=>{if(on&&!held.has(k)){await page.keyboard.down(k);held.add(k);report.actions.push({tick:report.samples.at(-1)?.tick??before.tick,key:k,type:'down'});}if(!on&&held.has(k)){await page.keyboard.up(k);held.delete(k);report.actions.push({tick:report.samples.at(-1)?.tick??before.tick,key:k,type:'up'});}};
 const controller=createController(config,before);let startWall=Date.now();
 try{
  if(before.mode==='paused')await page.getByRole('button',{name:'Continue',exact:true}).click();
  while(Date.now()-startWall<180000){
   const observation=await peek(),steering=controller.update(observation);report.samples.push({...observation,waypoint:steering.index,steering,wall:Date.now()});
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
  const current=await peek().catch(()=>publicPeek());if(current.mode==='playing'&&current.scene&&current.state)await page.getByRole('button',{name:'Pause',exact:true}).click();
  report.after=await peek().catch(()=>publicPeek());report.ended=true;
 }
 return report;
}
const config={...route,label,section:reportTag,reportTag,sceneObjectId,routeSha256:crypto.createHash('sha256').update(routeBytes).digest('hex')};
let settled=false;
const execution=call('Runtime.evaluate',{expression:`(${run.toString()})(${JSON.stringify(config)},${createLevel10RouteController.toString()})`,awaitPromise:true,returnByValue:true}).then(result=>{settled=true;return result;});
while(!settled){await new Promise(r=>setTimeout(r,1000));const partial=await call('Runtime.evaluate',{expression:'globalThis.__referenceContinuousRun',returnByValue:true});const value=partial.result?.result?.value;if(value?.label===label&&value.section===reportTag)await fs.writeFile(output,JSON.stringify(value,null,2)+'\n');}
const result=await execution;ws.close();if(result.result?.exceptionDetails)throw Error(JSON.stringify(result.result.exceptionDetails));
const report=result.result?.result?.value;if(!report)throw Error(JSON.stringify(result));
report.runnerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL(import.meta.url))).digest('hex');
report.vehicleControllerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL('./level10_route_controller.mjs',import.meta.url))).digest('hex');
report.controllerSha256=crypto.createHash('sha256').update(await fs.readFile(new URL('./level10_route_controller.mjs',import.meta.url))).digest('hex');await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({output,reason:report.reason,milestones:report.milestones,after:report.after,error:report.error},null,2));
if(!report.success)process.exitCode=1;
