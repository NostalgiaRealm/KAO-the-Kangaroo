/** Explicit read-only capture command; requires an already owned paused page/scene handle. */
import fs from 'node:fs/promises';
import {readOnlySceneHandle} from './observed_route_controller.mjs';
import {CAMPAIGN_PLAYER_FIELDS,replayIdentity,readImmutableInputs,ordinaryAdmission,sha} from './campaign_contract.mjs';
import {observeCampaignContext} from './campaign_observation.mjs';
const [label,scene,observation,bundle]=process.argv.slice(2);
const experimentalPush=process.env.KAO_EXPERIMENTAL_PUSH==='1';
if(process.env.KAO_EXPERIMENTAL_PUSH&&!experimentalPush)throw Error('KAO_EXPERIMENTAL_PUSH must be1 when set');
replayIdentity(bundle,scene,label,observation);
const inputs=readImmutableInputs(process.cwd(),bundle,scene),output=`evidence/browser/campaign-${label}-${observation}.json`;
try{await fs.access(output);throw Error('Refusing to overwrite snapshot');}catch(e){if(e.code!=='ENOENT')throw e;}
const saved=JSON.parse(await fs.readFile(`.local/reference/${label}/scene-scopes.json`));
if(saved.label!==label||saved.observation?.scene!==scene)throw Error('Refresh the owned scene handle for the requested scene');
const config={label,scene,observation,bundle,objectId:readOnlySceneHandle(saved),fields:CAMPAIGN_PLAYER_FIELDS,functionSource:observeCampaignContext.toString(),bundleSha256:inputs.bundleSha256,sceneSha256:inputs.sceneSha256};
const targets=await(await fetch('http://127.0.0.1:9229/json/list')).json(),target=targets.find(t=>String(t.url).endsWith('/tools/interactive_playthrough.mjs'));
if(!target?.webSocketDebuggerUrl)throw Error('Expected owned interactive-playthrough inspector');
const ws=new WebSocket(target.webSocketDebuggerUrl);let sequence=0;const pending=new Map();
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
ws.onmessage=({data})=>{const m=JSON.parse(data),q=pending.get(m.id);if(!q)return;pending.delete(m.id);clearTimeout(q.timer);m.error?q.reject(Error(JSON.stringify(m.error))):q.resolve(m.result);};
const call=(method,params)=>new Promise((resolve,reject)=>{const id=++sequence,timer=setTimeout(()=>{pending.delete(id);reject(Error('Inspector timeout'));},30000);pending.set(id,{resolve,reject,timer});ws.send(JSON.stringify({id,method,params}));});
async function capture(c){
 const page=globalThis.__referencePage,cdp=globalThis.__referenceCDP;
 if(globalThis.__referenceContinuousRun?.label!==c.label||!page?.url().startsWith('http://127.0.0.1:4179/')||!cdp)throw Error('Wrong owned paused page/label');
 const peek=()=>page.evaluate(()=>({mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,state:__kao.state,scripts:[...document.scripts].map(s=>s.src).filter(Boolean)}));
 const before=await peek();
 if(before.mode!=='paused'||before.scene!==c.scene||before.state?.health<=0||!before.scripts.some(s=>new URL(s).pathname.endsWith('/'+c.bundle)))throw Error('Require alive paused named scene and exact immutable bundle');
 const hashes=await page.evaluate(async c=>{const digest=async url=>{const r=await fetch(url);if(!r.ok)throw Error('Source hash fetch failed');return [...new Uint8Array(await crypto.subtle.digest('SHA-256',await r.arrayBuffer()))].map(v=>v.toString(16).padStart(2,'0')).join('');};return{bundle:await digest('/assets/'+c.bundle),scene:await digest('/assets/scenes/'+c.scene+'.json')};},c);
 if(hashes.bundle!==c.bundleSha256||hashes.scene!==c.sceneSha256)throw Error('Served source/scene differs from immutable asset snapshot');
 const result=await cdp.send('Runtime.callFunctionOn',{objectId:c.objectId,returnByValue:true,functionDeclaration:c.functionSource,arguments:[{value:c}]});
 if(result.exceptionDetails||!result.result?.value)throw Error('Read-only component observation failed:'+JSON.stringify(result.exceptionDetails));
 const context=result.result.value,after=await peek();
 if(context.scene!==c.scene||context.tick!==before.tick||JSON.stringify(before)!==JSON.stringify(after))throw Error('Paused scene changed during observation');
 return{...context,label:c.label,observation:c.observation,bundle:c.bundle,before,after,bundleSha256:hashes.bundle,sceneSha256:hashes.scene};
}
try{
 const response=await call('Runtime.evaluate',{expression:`(${capture.toString()})(${JSON.stringify(config)})`,awaitPromise:true,returnByValue:true});
 if(response.exceptionDetails||!response.result?.value)throw Error('Capture failed:'+JSON.stringify(response.exceptionDetails));
 const report=response.result.value,defs=new Map();for(const e of inputs.data.enemies.filter(e=>e.enabledWin))defs.set(e.id,await fs.readFile(`${inputs.assetRoot}/text/charact/${e.id}/enemy.def`,'utf8'));
 report.captureOptions={experimentalPush};
 report.admission=ordinaryAdmission(inputs.data,report,{definitions:defs,experimentalPush});
 if(experimentalPush)report.defaultAdmission=ordinaryAdmission(inputs.data,report,{definitions:defs});
 report.observationSha256=sha(config.functionSource);report.captureHelperSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,tick:report.tick,admission:report.admission},null,2));
}finally{for(const q of pending.values())clearTimeout(q.timer);ws.close();}
