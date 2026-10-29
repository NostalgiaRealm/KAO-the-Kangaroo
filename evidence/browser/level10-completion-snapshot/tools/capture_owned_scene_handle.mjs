/** Promote the existing .local/reference/read-platform-state.mjs workflow.
 * Reads Node/page inspector scopes; writes only harness globals and a local
 * handle file. No game/storage writes, browser launch or input commands. */
import fs from 'node:fs/promises';

const [label,expectedScene='level.08']=process.argv.slice(2);
if(!/^earned-[a-zA-Z0-9_-]+$/.test(label??'')||!/^(?:level|boss|bonus)\.\d{2}$/.test(expectedScene))throw Error('Expected owned earned label and scene id');
const output=`.local/reference/${label}/scene-scopes.json`;
await fs.access(`.local/reference/${label}`);
const source=await fs.readFile('tools/interactive_playthrough.mjs','utf8');
const lineNumber=source.split('\n').findIndex(line=>line.includes('last=await page.evaluate'));
if(lineNumber<0)throw Error('Owned harness observation line not found');
const targets=await(await fetch('http://127.0.0.1:9229/json/list')).json();
const target=targets.find(t=>String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if(!target?.webSocketDebuggerUrl)throw Error('Node inspector for interactive_playthrough.mjs is not running on127.0.0.1:9229');
const ws=new WebSocket(target.webSocketDebuggerUrl),pending=new Map();let seq=0,pausedEvent,resolvePause,breakpointId;
const paused=new Promise(resolve=>resolvePause=resolve);
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
ws.onmessage=({data})=>{
  const m=JSON.parse(data);
  if(m.id&&pending.has(m.id)){const q=pending.get(m.id);pending.delete(m.id);clearTimeout(q.timer);m.error?q.reject(Error(JSON.stringify(m.error))):q.resolve(m.result);}
  if(m.method==='Debugger.paused'){pausedEvent=m.params;resolvePause(m.params);}
};
const call=(method,params={})=>new Promise((resolve,reject)=>{
  const id=++seq,timer=setTimeout(()=>{pending.delete(id);reject(Error(`Inspector timeout: ${method}`));},15000);
  pending.set(id,{resolve,reject,timer});ws.send(JSON.stringify({id,method,params}));
});
let pauseTimeout;
try{
  // A long-running earned page can outlive edits to the on-disk harness.
  // Refresh its scene through the already verified page rather than setting
  // a source-line breakpoint against a different version of that file.
  const reuse=await call('Runtime.evaluate',{returnByValue:true,expression:`Boolean(globalThis.__referencePage&&globalThis.__referenceContinuousRun?.label===${JSON.stringify(label)}&&globalThis.__referencePage.url().startsWith('http://127.0.0.1:4179/'))`});
  if(reuse.result?.value!==true){
  await call('Debugger.enable');
  ({breakpointId}=await call('Debugger.setBreakpointByUrl',{urlRegex:'interactive_playthrough\\.mjs$',lineNumber}));
  const event=await Promise.race([paused,new Promise((_,reject)=>pauseTimeout=setTimeout(()=>reject(Error('Owned harness did not reach its observation loop')),15000))]);
  clearTimeout(pauseTimeout);
  let captured=false;const captureAttempts=[];
  for(const frame of event.callFrames){
    const r=await call('Debugger.evaluateOnCallFrame',{callFrameId:frame.callFrameId,returnByValue:true,
      expression:`(()=>{if(process.argv[3]!==${JSON.stringify(label)})throw Error('Wrong owned run label');if(!page.url().startsWith('http://127.0.0.1:4179/'))throw Error('Wrong owned page origin');globalThis.__referencePage=page;return true;})()`});
    if(!r.exceptionDetails&&r.result?.value===true){captured=true;break;}
    captureAttempts.push({functionName:frame.functionName,location:frame.location,error:r.exceptionDetails?.exception?.description??r.result?.description??null});
  }
  if(!captured)throw Error('Could not capture the requested owned Playwright page: '+JSON.stringify(captureAttempts));
  await call('Debugger.removeBreakpoint',{breakpointId});breakpointId=null;
  await call('Debugger.resume');pausedEvent=null;
  }
  const r=await call('Runtime.evaluate',{awaitPromise:true,returnByValue:true,expression:`(${capture.toString()})(${JSON.stringify({label,expectedScene})})`});
  if(r.exceptionDetails||!r.result?.value)throw Error(`Scene handle capture failed: ${JSON.stringify(r)}`);
  const result=r.result.value;await fs.writeFile(output,JSON.stringify(result,null,2)+'\n');
  console.log(JSON.stringify({output,scope:result.scope,observation:result.observation},null,2));
}finally{
  clearTimeout(pauseTimeout);
  if(breakpointId)await call('Debugger.removeBreakpoint',{breakpointId}).catch(()=>{});
  if(pausedEvent)await call('Debugger.resume').catch(()=>{});
  await call('Debugger.disable').catch(()=>{});ws.close();
}

async function capture({label,expectedScene}){
  const page=globalThis.__referencePage;
  const before=await page.evaluate(()=>({mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,state:__kao.state}));
  if(before.mode!=='paused'||before.scene!==expectedScene)throw Error('Requested scene must already be paused through the ordinary UI');
  const existing=globalThis.__referenceCDP,c=existing??await page.context().newCDPSession(page);
  try{
    const g=await c.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
    if(g.exceptionDetails||!g.result?.objectId)throw Error('Read-only scene getter unavailable');
    const getter=g.result.description,name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter)?.[1];
    if(!name)throw Error('Scene getter has an unrecognized shape');
    const props=await c.send('Runtime.getProperties',{objectId:g.result.objectId});
    const scopesId=props.internalProperties?.find(p=>p.name==='[[Scopes]]')?.value?.objectId;
    if(!scopesId)throw Error('Read-only scene getter scopes unavailable');
    const list=await c.send('Runtime.getProperties',{objectId:scopesId});let found;
    for(const scope of list.result.filter(p=>p.value?.objectId)){
      const vars=await c.send('Runtime.getProperties',{objectId:scope.value.objectId});
      const variable=vars.result.find(v=>v.name===name&&v.value?.objectId);
      if(variable){found={name:scope.name,vars:[{name,type:variable.value.type,description:variable.value.description,objectId:variable.value.objectId}]};break;}
    }
    if(!found)throw Error('Scene variable missing from read-only scopes');
    const check=await c.send('Runtime.callFunctionOn',{objectId:found.vars[0].objectId,returnByValue:true,
      functionDeclaration:'function(){return {scene:this.id,currentScene:__kao.scene,mode:__kao.mode,tick:__kao.tick,grounded:this.events?.player?.grounded,state:__kao.state};}'});
    const observation=check.result?.value;
    if(check.exceptionDetails||observation?.scene!==expectedScene||observation.currentScene!==expectedScene||observation.mode!=='paused'||typeof observation.grounded!=='boolean')throw Error('Scene handle verification failed');
    globalThis.__referenceCDP=c;
    return {scope:'Read-only inspector handle from the existing owned paused scene. Only Node harness globals retain page/CDP handles; no game or storage writes.',label,getter,scopes:[found],observation};
  }catch(error){if(!existing)await c.detach().catch(()=>{});throw error;}
}
