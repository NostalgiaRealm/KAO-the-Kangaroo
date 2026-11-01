// Isolated Firefox over BiDi: repeated startup on one profile, logging media calls.
import fs from 'node:fs';import path from 'node:path';import {spawn} from 'node:child_process';
const [,,url,profile,prefsJson='{}',runsArg='3',gesture='1']=process.argv;const runs=+runsArg;
fs.mkdirSync(profile,{recursive:true});
const prefs={'browser.shell.checkDefaultBrowser':false,'browser.startup.homepage_override.mstone':'ignore','datareporting.policy.dataSubmissionEnabled':false,'toolkit.telemetry.reportingpolicy.firstRun':false,...JSON.parse(prefsJson)};
fs.writeFileSync(path.join(profile,'user.js'),Object.entries(prefs).map(([k,v])=>`user_pref(${JSON.stringify(k)}, ${JSON.stringify(v)});`).join('\n')+'\n');
const ff=spawn('distrobox-host-exec',['/usr/bin/firefox','--headless','--no-remote','--profile',profile,'--remote-debugging-port','0','about:blank'],{env:{...process.env,MOZ_CRASHREPORTER_DISABLE:'1'},stdio:['ignore','pipe','pipe']});
const endpoint=await new Promise((res,rej)=>{let t='';const to=setTimeout(()=>rej(Error('no BiDi '+t.slice(-300))),40000);const on=d=>{t+=d;const m=t.match(/WebDriver BiDi listening on (ws:\/\/\S+)/);if(m){clearTimeout(to);res(m[1]);}};ff.stderr.on('data',on);ff.stdout.on('data',on);ff.once('exit',c=>rej(Error('exit '+c+' '+t.slice(-300))));});
const ws=new WebSocket(endpoint+'/session');await new Promise((r,j)=>{ws.onopen=r;ws.onerror=j;});
let seq=0;const pending=new Map();ws.onmessage=e=>{const r=JSON.parse(e.data);if(r.id){const p=pending.get(r.id);pending.delete(r.id);r.type==='error'?p.rej(Error(r.error+': '+r.message)):p.res(r.result);}};
const cmd=(method,params={})=>new Promise((res,rej)=>{const id=++seq;pending.set(id,{res,rej});ws.send(JSON.stringify({id,method,params}));});
await cmd('session.new',{capabilities:{alwaysMatch:{}}});
const tree=await cmd('browsingContext.getTree');const context=tree.contexts[0].context;
await cmd('script.addPreloadScript',{functionDeclaration:`()=>{const L=window.__mediaLog=[];const t=()=>Math.round(performance.now());const nm=e=>(e.currentSrc||e.src||'').split('/').pop()||'(none)';const P=HTMLMediaElement.prototype;
 for(const m of ['pause','load']){const o=P[m];P[m]=function(...a){L.push([t(),m,this.id||this.tagName,nm(this),new Error().stack.split('\\n').slice(1,4).join('<')]);return o.apply(this,a);};}
 const op=P.play;P.play=function(){const e=this,i=L.length;L.push([t(),'play',e.id||e.tagName,nm(e)]);const r=op.call(e);r.then(()=>L.push([t(),'play-ok',e.id||e.tagName,nm(e)]),x=>L.push([t(),'play-REJECT',e.id||e.tagName,nm(e),x.name,x.message.slice(0,50)]));return r;};
 const d=Object.getOwnPropertyDescriptor(P,'src');Object.defineProperty(P,'src',{get(){return d.get.call(this);},set(v){L.push([t(),'src=',this.id||this.tagName,String(v).split('/').pop()]);d.set.call(this,v);}});
 for(const ev of ['abort','error','emptied','stalled','suspend'])document.addEventListener(ev,x=>{L.push([t(),'ev:'+ev,x.target.id||x.target.tagName,nm(x.target)]);},true);}`});
const ev=async expr=>{const r=await cmd('script.evaluate',{expression:`(async()=>JSON.stringify(await (${expr})))()`,target:{context},awaitPromise:true});return r.result?.value===undefined?undefined:JSON.parse(r.result.value);};
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
const key=async(value,duration=80)=>cmd('input.performActions',{context,actions:[{type:'key',id:'k',actions:[{type:'keyDown',value},{type:'pause',duration},{type:'keyUp',value}]}]});
for(let run=1;run<=runs;run++){
 await cmd('browsingContext.navigate',{context,url,wait:'complete'});
 const t0=Date.now();let state=null;
 if(gesture==='1'){await sleep(500);await key('a');}
 while(Date.now()-t0<70000){state=await ev(`({mode:window.__kao?.mode,scene:window.__kao?.scene,gate:!document.querySelector('#gate').hidden,status:document.querySelector('#status')?.textContent||'',autoplay:null})`).catch(()=>null);if(state&&(state.gate||(state.mode==='intro'&&state.scene)))break;await sleep(300);}
 const log=await ev('window.__mediaLog');
 console.log(`run ${run}: ${Math.round((Date.now()-t0)/1000)}s`,JSON.stringify(state));
 if(state?.gate||process.env.SHOW_LOG)console.log(log.filter(x=>!/^ev:(suspend|stalled)/.test(x[1])).slice(-30).map(x=>x.join(' ').slice(0,190)).join('\n'));
 else console.log(' music:',JSON.stringify(log.filter(x=>x[2]==='AUDIO'&&/play|REJECT/.test(x[1])).slice(-4).map(x=>x.slice(0,6).join(' '))));
}
await cmd('browser.close').catch(()=>{});await sleep(500);ff.kill();process.exit(0);
