/** Ordinary Continue from an observed death; read-only observation until natural respawn. */
import fs from 'node:fs/promises';
const [label,scene,tag]=process.argv.slice(2);
if(!/^earned-[a-z0-9-]+$/.test(label||'')||!/^level\.\d{2}$/.test(scene||'')||!/^[a-z0-9-]+$/.test(tag||''))throw Error('Owned label, level scene and fresh tag required');
const output=`evidence/browser/${label}-${tag}-respawn.json`;await fs.writeFile(output,JSON.stringify({status:'prepared',scene})+'\n',{flag:'wx'});
async function run(config){
 const page=globalThis.__referencePage;if(!page||!page.url().startsWith('http://127.0.0.1:4179/')||globalThis.__referenceContinuousRun?.label!==config.label)throw Error('Wrong owned page');
 const peek=()=>page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,lifecycle:__kao.lifecycle,vehicle:__kao.vehicle}));
 const before=await peek();if(before.mode!=='paused'||before.scene!==config.scene||before.state?.health!==0)throw Error('Expected paused actual death');
 const report={scope:'Observed natural death/respawn via ordinary Continue and Pause; no game/save writes or retries.',...config,before,samples:[]};
 await page.getByRole('button',{name:'Continue',exact:true}).click();let aliveTick=null;
 try{const deadline=Date.now()+45000;while(Date.now()<deadline){const s=await peek();report.samples.push(s);
  if(s.mode==='gameover'||s.mode==='worldmap'){report.reason='game over or world map';break;}
  if(s.mode==='playing'&&s.scene===config.scene&&s.state?.health>0){aliveTick??=s.tick;if(s.state.animation==='stop'||s.tick-aliveTick>400){report.reason=s.state.animation==='stop'?'natural respawn reached idle':'alive safety boundary';break;}}
  await page.waitForTimeout(8);
 }}finally{const s=await peek();if(s.mode==='playing'&&s.state)await page.getByRole('button',{name:'Pause',exact:true}).click();report.after=await peek();}
 report.reason??='bounded wait expired';return report;
}
const ts=await(await fetch('http://127.0.0.1:9229/json/list')).json(),ws=new WebSocket(ts[0].webSocketDebuggerUrl);await new Promise(r=>ws.onopen=r);
const res=await new Promise((resolve,reject)=>{ws.onerror=reject;ws.onmessage=e=>{const r=JSON.parse(e.data);if(r.id===1)resolve(r)};ws.send(JSON.stringify({id:1,method:'Runtime.evaluate',params:{awaitPromise:true,returnByValue:true,expression:`(${run.toString()})(${JSON.stringify({label,scene,tag})})`}}));});ws.close();const report=res.result?.result?.value;if(!report)throw Error(JSON.stringify(res));await fs.writeFile(output,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({output,reason:report.reason,after:report.after},null,2));
