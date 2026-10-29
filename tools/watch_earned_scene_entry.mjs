/** Read-only entry observations plus ordinary Pause on the first requested animation.
 * Does not move the player, set scene state, or write browser storage. */
import fs from 'node:fs/promises';
const [label,scene,animation,tag]=process.argv.slice(2);
if(!/^earned-[\w-]+$/.test(label||'')||!/^(?:bonus|level)\.\d\d$/.test(scene||'')||!['ice','stop'].includes(animation)||! /^[\w-]+$/.test(tag||''))throw Error('Expected owned earned run, bonus.NN or level.NN, ice or stop and unique tag');
const output=`evidence/browser/${label}-${tag}-entry-watch.json`;
await fs.writeFile(output,JSON.stringify({status:'prepared',scene,animation})+'\n',{flag:'wx'});
const info=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(info[0].webSocketDebuggerUrl);
await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
async function watch(config){
 const page=globalThis.__referencePage;
 if(!page||!page.url().startsWith('http://127.0.0.1:4179/'))throw Error('Owned earned page missing');
 const report={scope:'Read-only owned-page observations and ordinary Pause at first requested animation. No game/storage writes. Target arrival deadline45seconds; no target means no additional input.',...config,startedUnix:Date.now()/1000,samples:[],actions:[]};
 const peek=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,lifecycle:__kao.lifecycle}));
 report.before=await peek();const deadline=Date.now()+45000;let first=null;
 while(Date.now()<deadline){
  const s=await peek();
  if(s.scene===config.scene){
   // Scene construction exposes its id before the parent archive/lifecycle
   // is restored. Those temporary tick0 objects are not the entry clock.
   if(first===null&&s.state&&s.lifecycle)first=s.tick;
   report.samples.push({...s,wallUnix:Date.now()/1000});
   const reason=s.mode==='playing'&&s.lifecycle&&s.state?.animation===config.animation?'first requested animation':s.mode==='playing'&&first!==null&&(s.state?.health<=0||s.state?.fallTicks>0||s.tick-first>400)?'entry safety boundary':null;
   if(reason){report.trigger=s;report.reason=reason;report.actions.push({kind:'ordinary Pause click',wallUnix:Date.now()/1000});await page.getByRole('button',{name:'Pause',exact:true}).click();report.after=await peek();report.status=reason==='first requested animation'?'captured':'guarded';report.endedUnix=Date.now()/1000;return report;}
   if(s.mode==='paused'){report.reason='target already paused';report.after=s;report.status='captured-paused';return report;}
  }
  await page.waitForTimeout(8);
 }
 report.status='target-not-observed';report.after=await peek();report.endedUnix=Date.now()/1000;return report;
}
const result=await new Promise((resolve,reject)=>{ws.onerror=reject;ws.onmessage=e=>{const r=JSON.parse(e.data);if(r.id===1)resolve(r)};ws.send(JSON.stringify({id:1,method:'Runtime.evaluate',params:{expression:`(${watch.toString()})(${JSON.stringify({label,scene,animation,tag})})`,awaitPromise:true,returnByValue:true}}));});ws.close();
if(result.result?.exceptionDetails)throw Error(JSON.stringify(result.result.exceptionDetails));const report=result.result?.result?.value;if(!report)throw Error(JSON.stringify(result));await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,status:report.status,reason:report.reason,trigger:report.trigger,after:report.after},null,2));if(!report.status.startsWith('captured'))process.exitCode=1;
