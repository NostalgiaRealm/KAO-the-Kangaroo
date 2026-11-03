import fs from 'node:fs';import path from 'node:path';import {spawn} from 'node:child_process';
const [,,url,profile]=process.argv;fs.mkdirSync(profile,{recursive:true});
fs.writeFileSync(path.join(profile,'user.js'),'user_pref("browser.shell.checkDefaultBrowser", false);\n');
const ff=spawn('distrobox-host-exec',['/usr/bin/firefox','--headless','--no-remote','--profile',profile,'--remote-debugging-port','0','about:blank'],{stdio:['ignore','pipe','pipe']});
const endpoint=await new Promise((res,rej)=>{let t='';const on=d=>{t+=d;const m=t.match(/WebDriver BiDi listening on (ws:\/\/\S+)/);if(m)res(m[1]);};ff.stderr.on('data',on);ff.stdout.on('data',on);setTimeout(()=>rej(Error('no BiDi')),40000);});
const ws=new WebSocket(endpoint+'/session');await new Promise(r=>ws.onopen=r);let seq=0;const pending=new Map();
ws.onmessage=e=>{const r=JSON.parse(e.data);if(r.id){const p=pending.get(r.id);pending.delete(r.id);r.type==='error'?p.rej(Error(r.message)):p.res(r.result);}};
const cmd=(method,params={})=>new Promise((res,rej)=>{const id=++seq;pending.set(id,{res,rej});ws.send(JSON.stringify({id,method,params}));});
await cmd('session.new',{capabilities:{alwaysMatch:{}}});const context=(await cmd('browsingContext.getTree')).contexts[0].context;
await cmd('browsingContext.setViewport',{context,viewport:{width:1280,height:720}}).catch(()=>{});
const ev=async expr=>{const r=await cmd('script.evaluate',{expression:`(async()=>JSON.stringify(await (${expr})))()`,target:{context},awaitPromise:true});return r.result?.value===undefined?undefined:JSON.parse(r.result.value);};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
const click=async()=>cmd('input.performActions',{context,actions:[{type:'pointer',id:'mouse',parameters:{pointerType:'mouse'},actions:[{type:'pointerMove',x:640,y:300},{type:'pointerDown',button:0},{type:'pause',duration:60},{type:'pointerUp',button:0}]}]});
async function launch(label,clickAt){
 await cmd('browsingContext.navigate',{context,url,wait:'complete'});const t0=Date.now(),modes=[];let clicked=false,full=null;
 while(Date.now()-t0<70000){const m=await ev('window.__kao?.mode').catch(()=>null);if(m&&modes.at(-1)!==m)modes.push(m);
  if(!clicked&&m&&m===clickAt){clicked=true;await click();await sleep(700);full=await ev("document.fullscreenElement?.id??null");}
  if(m==='intro'||m==='gate')break;await sleep(150);}
 const stored=await ev("localStorage.getItem('kao-port-v1:startupLogos')");
 console.log(label,JSON.stringify({seconds:Math.round((Date.now()-t0)/1000),modes,stored,fullscreenAfterClick:full}));
}
await cmd('browsingContext.navigate',{context,url,wait:'complete'});await sleep(1500);
await ev("(window.__fs=[],document.addEventListener('fullscreenchange',()=>__fs.push('change:'+(document.fullscreenElement?.id??null))),document.addEventListener('fullscreenerror',()=>__fs.push('error')),window.addEventListener('pointerup',e=>__fs.push('pointerup:'+e.isTrusted+':'+e.button),true),true)");
await click();await sleep(800);console.log('fresh page click',JSON.stringify({enabled:await ev('document.fullscreenEnabled'),events:await ev('window.__fs'),now:await ev("document.fullscreenElement?.id??null"),mode:await ev('window.__kao?.mode')}));
await ev("document.exitFullscreen?.().catch(()=>{})");
await cmd('browsingContext.navigate',{context,url,wait:'complete'});
await new Promise(r=>setTimeout(r,2500));
console.log('before hold',JSON.stringify(await ev("({mode:window.__kao.mode,stored:localStorage.getItem('kao-port-v1:startupLogos')})")));
await cmd('input.performActions',{context,actions:[{type:'key',id:'k',actions:[{type:'keyDown',value:'e'},{type:'pause',duration:1000}]}]});
const shot=await cmd('browsingContext.captureScreenshot',{context,origin:'viewport'});fs.writeFileSync(process.argv[4],Buffer.from(shot.data,'base64'));
console.log('during hold',JSON.stringify(await ev("({mode:window.__kao.mode,offset:document.querySelector('#movie-skip-progress').style.strokeDashoffset,now:document.querySelector('.skip-circle').getAttribute('aria-valuenow'),hidden:document.querySelector('#movie-skip').hidden})")));
await cmd('input.performActions',{context,actions:[{type:'key',id:'k',actions:[{type:'pause',duration:1200},{type:'keyUp',value:'e'}]}]});
const t0=Date.now(),modes=[];while(Date.now()-t0<12000){const m=await ev('window.__kao.mode');if(modes.at(-1)!==m)modes.push(m);if(m==='intro')break;await new Promise(r=>setTimeout(r,150));}
console.log('after the hold',JSON.stringify({modes,secondsToIntro:(Date.now()-t0)/1000,stored:await ev("localStorage.getItem('kao-port-v1:startupLogos')"),movie:await ev("document.querySelector('#movie').getAttribute('src')")}));
await cmd('input.performActions',{context,actions:[{type:'key',id:'k',actions:[{type:'keyDown',value:'e'},{type:'pause',duration:1500},{type:'keyUp',value:'e'}]}]});
console.log('1.5 s hold on the intro does not skip it',JSON.stringify(await ev("({mode:window.__kao.mode,scene:window.__kao.scene})")));
await cmd('browser.close').catch(()=>{});ff.kill();process.exit(0);
