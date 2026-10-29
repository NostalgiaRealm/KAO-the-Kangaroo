/** Installed Firefox through standard WebDriver BiDi; isolated owned profile.
 * https://developer.mozilla.org/en-US/docs/Web/WebDriver/How_to/Create_BiDi_connection
 * No patched Playwright Firefox or geckodriver required. */
import fs from 'node:fs';import path from 'node:path';import crypto from 'node:crypto';import {spawn,spawnSync} from 'node:child_process';import assert from 'node:assert/strict';
const root=process.cwd(),tag=process.env.FIREFOX_TEST_TAG||`firefox-current-${crypto.randomUUID()}`,out=path.join(root,'evidence/browser'),work=fs.mkdtempSync(path.join(root,'.local/reference/firefox-'));
const site=path.join(work,'site'),profile=path.join(work,'profile');fs.mkdirSync(profile);fs.mkdirSync(out,{recursive:true});
if(!/^[A-Za-z0-9_-]+$/.test(tag))throw Error('Unsafe FIREFOX_TEST_TAG');
if(fs.readdirSync(out).some(name=>name.startsWith(tag+'-')))throw Error('Refusing existing Firefox evidence tag');
const copied=spawnSync('cp',['-a','--reflink=auto',path.join(root,'dist'),site]);if(copied.status)throw Error(copied.stderr.toString());
const report={startedAt:new Date().toISOString(),browserPath:'/usr/bin/firefox',isolatedProfile:profile,productionSnapshot:site,method:'Standard WebDriver BiDi with trusted pointer/key input; script evaluation observes state only.',steps:[],errors:[],networkFailures:[],mediaCancellations:[],console:[],scope:'Linux installed Firefox, isolated profile, natural AVI startup, original Options/Controls, new game/scene/movement/checkpoint/native pause/map/named save/reload. No full campaign, physical device or pixel/audio parity.'};
const index=fs.readFileSync(path.join(site,'index.html'));report.indexSha256=crypto.createHash('sha256').update(index).digest('hex');report.bundles=[...index.toString().matchAll(/(?:src|href)="((?:\.\/|\/)?assets\/[^"]+\.(?:js|css))"/g)].map(m=>({path:m[1],sha256:crypto.createHash('sha256').update(fs.readFileSync(path.join(site,m[1]))).digest('hex')}));
const expectedBundle=process.env.FIREFOX_EXPECTED_BUNDLE;if(!expectedBundle)throw Error('Set FIREFOX_EXPECTED_BUNDLE to the explicitly frozen bundle filename');assert(report.bundles.some(item=>item.path.endsWith('/'+expectedBundle)),'Frozen bundle mismatch');report.expectedBundle=expectedBundle;
fs.writeFileSync(path.join(profile,'user.js'),'user_pref("browser.shell.checkDefaultBrowser", false);\nuser_pref("browser.startup.homepage_override.mstone", "ignore");\n');
const logs=fs.createWriteStream(path.join(out,tag+'-process.log'));let server,firefox,ws,context,sequence=0;const pending=new Map();
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
function command(method,params={}){const id=++sequence;return new Promise((resolve,reject)=>{const timer=setTimeout(()=>{pending.delete(id);reject(Error(`BiDi timeout ${method}`));},30000);pending.set(id,{resolve:r=>{clearTimeout(timer);resolve(r);},reject:e=>{clearTimeout(timer);reject(e);}});ws.send(JSON.stringify({id,method,params}));});}
async function evaluate(expression){const r=await command('script.evaluate',{expression:`(async()=>JSON.stringify(await (${expression})))()`,target:{context},awaitPromise:true});if(r.type==='exception')throw Error(r.exceptionDetails.text);return r.result.type==='undefined'?undefined:JSON.parse(r.result.value);}
async function until(expression,label,timeout=30000){const start=Date.now();let last;while(Date.now()-start<timeout){last=await evaluate(expression);if(last)return last;await sleep(100);}throw Error(`Timeout ${label}; mode=${await evaluate('window.__kao?.mode')}`);}
async function click(expression,label){const point=await evaluate(`(()=>{const e=${expression};if(!e)throw Error('Missing element');const r=e.getBoundingClientRect();if(e.disabled||e.closest('[inert]')||!r.width||!r.height||getComputedStyle(e).visibility!=='visible')throw Error('Element unavailable');return{x:Math.floor(r.x+r.width/2),y:Math.floor(r.y+r.height/2)};})()`);await command('input.performActions',{context,actions:[{type:'pointer',id:'mouse',parameters:{pointerType:'mouse'},actions:[{type:'pointerMove',x:point.x,y:point.y,origin:'viewport'},{type:'pointerDown',button:0},{type:'pointerUp',button:0}]}]});report.steps.push({action:'click',label});}
const selector=s=>`document.querySelector(${JSON.stringify(s)})`;
async function key(value,duration=100){await command('input.performActions',{context,actions:[{type:'key',id:'keyboard',actions:[{type:'keyDown',value},{type:'pause',duration},{type:'keyUp',value}]}]});report.steps.push({action:'key',value,duration});}
async function screenshot(name){const r=await command('browsingContext.captureScreenshot',{context,origin:'viewport',format:{type:'image/png'}});fs.writeFileSync(path.join(out,`${tag}-${name}.png`),Buffer.from(r.data,'base64'));}
async function settled(selectorName,kind){
 const e=selector(selectorName);
 await until(`(()=>{const e=${e};return e&&!e.hidden&&!e.inert&&e.getBoundingClientRect().height>0&&getComputedStyle(e).visibility==='visible'&&${kind?`e.dataset.page===${JSON.stringify(kind)}`:'true'};})()`,`${selectorName} settled`);
 await evaluate('new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(()=>resolve(true))))');
}
async function menu(reload=false){
 await command(reload?'browsingContext.reload':'browsingContext.navigate',reload?{context,wait:'complete'}:{context,url:report.url,wait:'complete'});
 await until('!!window.__kao','app initialized');await key('a'); // Neutral trusted sound-unlock gesture; startup is automatic.
 // Supplied AVI playback completes naturally; only the separate in-engine
 // introduction is skipped with a trusted Escape edge.
 await until('window.__kao.mode==="intro"&&document.querySelector("#loading").hidden','natural AVIs then in-engine intro',60000);
 await key('\uE00C');await until('window.__kao.mode==="menu"&&window.__kao.scene==="menu"&&window.__kao.transitionPresentation.mask.mode===0','settled menu scene');
}
async function ready(){await until('window.__kao.mode==="playing"&&window.__kao.tick>=300&&window.__kao.state?.animation==="stop"&&document.querySelector("#loading").hidden&&window.__kao.transitionPresentation.mask.mode===0&&window.__kao.transitionPresentation.fade.mode===0','settled playable level',45000);}

try{
 const port=process.env.FIREFOX_HTTP_PORT||'4183';assert(/^\d+$/.test(port)&&![4179,9229].includes(Number(port)),'Refusing invalid or earned port');report.url=`http://127.0.0.1:${port}/`;
 try{await fetch(report.url);throw Error('Requested Firefox HTTP port is occupied');}catch(error){if(error.message==='Requested Firefox HTTP port is occupied')throw error;}
 server=spawn('python3',['-m','http.server',port,'--bind','127.0.0.1','--directory',site],{stdio:['ignore','ignore','pipe']});server.stderr.on('data',d=>logs.write(d));
 let serverReady=false;for(let i=0;i<50;i++){try{if((await fetch(report.url)).ok){serverReady=true;break;}}catch{}await sleep(100);}assert(serverReady,'Owned Firefox HTTP server did not become ready');
 const args=['--no-remote','--profile',profile,'--remote-debugging-port','0','about:blank'];
 if(process.env.FIREFOX_HEADLESS!=='0')args.unshift('--headless');report.launchArguments=args;
 firefox=spawn(report.browserPath,args,{env:{...process.env,MOZ_CRASHREPORTER_DISABLE:'1'},stdio:['ignore','pipe','pipe']});
 const endpoint=await new Promise((resolve,reject)=>{let text='';const timer=setTimeout(()=>reject(Error('Firefox did not expose BiDi')),30000);firefox.once('exit',code=>{clearTimeout(timer);reject(Error('Firefox exited '+code));});for(const stream of [firefox.stdout,firefox.stderr])stream.on('data',d=>{logs.write(d);text+=d;const m=text.match(/WebDriver BiDi listening on (ws:\/\/127\.0\.0\.1:\d+)/);if(m){clearTimeout(timer);resolve(m[1]+'/session');}});});
 ws=new WebSocket(endpoint);await new Promise((resolve,reject)=>{ws.onopen=resolve;ws.onerror=reject;});
 ws.onmessage=event=>{const r=JSON.parse(event.data);if(r.id){const p=pending.get(r.id);pending.delete(r.id);if(p)r.type==='error'?p.reject(Error(`${r.error}: ${r.message}`)):p.resolve(r.result);}else if(r.method==='log.entryAdded'){const p=r.params;report.console.push({level:p.level,type:p.type,text:p.text});if(p.level==='error')report.errors.push({type:p.type,text:p.text});}else if(r.method==='network.responseCompleted'&&r.params.response.status>=400)report.networkFailures.push({status:r.params.response.status,url:r.params.request.url});else if(r.method==='network.fetchError'){const failure={url:r.params.request.url,error:r.params.errorText};if(failure.error==='NS_BINDING_ABORTED'&&/\/assets\/audio\/waves\.win\/stracks\/\d+\.adp\.wav$/.test(failure.url))report.mediaCancellations.push(failure);else report.networkFailures.push(failure);}};
 report.session=await command('session.new',{capabilities:{alwaysMatch:{acceptInsecureCerts:false}}});
 await command('session.subscribe',{events:['log.entryAdded','network.responseCompleted','network.fetchError']});
 context=(await command('browsingContext.create',{type:'tab'})).context;await command('browsingContext.activate',{context});
 await command('browsingContext.setViewport',{context,viewport:{width:1280,height:960},devicePixelRatio:1});
 await menu();
 report.menu=await evaluate('(()=>{const c=document.querySelector("#view"),g=c.getContext("webgl2"),d=g?.getExtension("WEBGL_debug_renderer_info");return{mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,resources:__kao.resources,userAgent:navigator.userAgent,webgl:g?{version:g.getParameter(g.VERSION),renderer:g.getParameter(g.RENDERER),unmaskedRenderer:d?g.getParameter(d.UNMASKED_RENDERER_WEBGL):null,contextLost:g.isContextLost()}:null,continueDisabled:[...document.querySelectorAll("button")].find(e=>(e.getAttribute("aria-label")||e.textContent).trim()==="CONTINUE")?.disabled};})()');
 assert.ok(report.menu.webgl&&!report.menu.webgl.contextLost);assert.equal(report.menu.continueDisabled,true);await screenshot('menu');
 await click(selector('[data-menu=options]'),'Original OPTIONS');await settled('#frontend-options','options');
 assert.equal(await evaluate('document.activeElement.dataset.frontendAction'),'customize');
 await click(selector('#frontend-options [data-frontend-action=customize]'),'CUSTOMIZE');await settled('#frontend-options','controls');
 assert.equal(await evaluate('document.activeElement.dataset.frontendAction'),'back');
 report.controls=await evaluate(`({title:${selector('#frontend-options')}.getAttribute('aria-label'),jump:${selector('#frontend-options [data-menu-row="13"]')}.getAttribute('aria-label')})`);
 assert.match(report.controls.jump,/JUMP: SPACE/i);await screenshot('native-controls');
 await click(selector('#frontend-options [data-frontend-action=back]'),'Controls MENU');await settled('#frontend-options','options');
 await click(selector('#frontend-options [data-frontend-action=back]'),'Options MENU');await until('!document.querySelector("#frontend-options").open','closed native options');
 await click(selector('[data-menu=new]'),'NEW GAME');await settled('#difficulty');await click(selector('[data-difficulty=normal]'),'NORMAL');await ready();await screenshot('level01');
 report.entry=await evaluate('({scene:__kao.scene,state:__kao.state,resources:__kao.resources,missingModels:__kao.missingModels})');assert.equal(report.entry.scene,'level.01');assert.equal(report.entry.state.health,100);
 report.output=await evaluate('(()=>{const gl=document.querySelector("#view").getContext("webgl2");return{colorBits:[gl.RED_BITS,gl.GREEN_BITS,gl.BLUE_BITS].map(p=>gl.getParameter(p)),stencilBits:gl.getParameter(gl.STENCIL_BITS),sampleRate:__kao.outputSampleRate,listener:__kao.audioListener,state:__kao.state};})()');
 assert.deepEqual(report.output.colorBits,[8,8,8]);assert.ok(report.output.stencilBits>=8);assert.ok(report.output.sampleRate>22050);assert.deepEqual(report.output.listener,{position:[Math.fround(report.output.state.x),Math.fround(report.output.state.y+100),Math.fround(report.output.state.z)],yawUnits:report.output.state.yawUnits});
 await key('\uE006',160);await until('__kao.state.checkpoints===0','checkpoint placement');
 report.beforeMove=await evaluate('__kao.state');await key('\uE013',500);report.afterMove=await evaluate('__kao.state');
 assert.ok(Math.hypot(report.beforeMove.x-report.afterMove.x,report.beforeMove.z-report.afterMove.z)>1);
 await click(selector('#pause-button'),'Pause');await settled('#pause','pause');await screenshot('native-pause');await click(selector('#back-map'),'Back to map');await until('!document.querySelector("#world-map").hidden','world map');
 await click(selector('[data-map=menu]'),'Map menu');await settled('#pause','mapPause');await click(selector('#save-slot'),'Save game');await settled('#save-slots','save');await click(selector('#save-slots [data-menu-row="1"]'),'Save slot1');
 await until('!document.querySelector("#save-slots").open&&document.querySelector("#pause").hidden','save returns bare map');await screenshot('saved-map');
 report.saved=await evaluate('({map:__kao.map,statusText:document.querySelector("#status").textContent,localStorage:Object.fromEntries(Object.entries(localStorage).map(([k,v])=>[k,v.length]))})');
 assert.equal(report.saved.statusText,'','Expected music cancellation must not show an error status');await menu(true);await click(selector('[data-menu=continue]'),'CONTINUE after reload');await until('!document.querySelector("#world-map").hidden','persisted world map');
 await click(selector('[data-map=menu]'),'Map menu after reload');await settled('#pause','mapPause');await click(selector('#back-menu'),'Main menu after reload');await until('__kao.mode==="menu"&&__kao.transitionPresentation.mask.mode===0','main menu after reload');await click(selector('[data-menu=load]'),'LOAD GAME after reload');await settled('#save-slots','load');report.manualSlotLabel=await evaluate(`${selector('#save-slots [data-menu-row="1"]')}.getAttribute('aria-label')`);assert.ok(!report.manualSlotLabel.includes('EMPTY'));await click(selector('#save-slots [data-menu-row="1"]'),'Load persisted slot1');await until('__kao.mode==="worldmap"','map after manual load');
 await click(selector('.map-regions button[aria-label="LEVEL.01"]'),'LEVEL.01');await ready();report.reloaded=await evaluate('({scene:__kao.scene,state:__kao.state})');assert.equal(report.reloaded.state.checkpoints,1);assert.equal(report.reloaded.state.health,100);
 await screenshot('reloaded');assert.equal(report.errors.length,0,JSON.stringify(report.errors));assert.equal(report.networkFailures.length,0,JSON.stringify(report.networkFailures));report.passed=true;
}catch(error){report.passed=false;report.failure=error.stack;console.error(error.stack);if(ws&&context){try{report.failureState=await evaluate('({mode:window.__kao?.mode,scene:window.__kao?.scene,text:document.body.innerText})');await screenshot('failure');}catch{}}process.exitCode=1;}
finally{
 if(ws){try{await command('session.end');}catch{}ws.close();}
 if(firefox&&firefox.exitCode===null&&firefox.signalCode===null){firefox.kill('SIGTERM');await Promise.race([new Promise(r=>firefox.once('exit',r)),sleep(5000)]);if(firefox.exitCode===null&&firefox.signalCode===null){firefox.kill('SIGKILL');await sleep(200);}}
 if(server&&server.exitCode===null){server.kill('SIGTERM');await Promise.race([new Promise(r=>server.once('exit',r)),sleep(1000)]);}logs.end();report.finishedAt=new Date().toISOString();report.ownedProcessCleanup={firefoxPid:firefox?.pid,firefoxExitCode:firefox?.exitCode,firefoxSignal:firefox?.signalCode,serverPid:server?.pid,terminationRequested:true};for(const [name,proc]of [['firefox',firefox],['server',server]]){let alive=false;if(proc){try{process.kill(proc.pid,0);alive=true;}catch{}}report.ownedProcessCleanup[name+'StillRunning']=alive;}
 report.harnessSha256=crypto.createHash('sha256').update(fs.readFileSync(new URL(import.meta.url))).digest('hex');fs.writeFileSync(path.join(out,tag+'-validation.json'),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify({passed:report.passed,browser:report.session?.capabilities?.browserVersion,steps:report.steps.length,errors:report.errors.length,networkFailures:report.networkFailures.length,report:path.join(out,tag+'-validation.json')}));
}
