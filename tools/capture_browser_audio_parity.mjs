/** Isolated production audio comparison. No earned browser/profile access.
 * Explicit synthetic scene saves and setting-input fixtures are recorded.
 * All gameplay actions use ordinary keyboard; CDP observes audio read-only.
 */
import fs from 'node:fs/promises';
import {createReadStream,createWriteStream} from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import http from 'node:http';
import {spawn,execFile} from 'node:child_process';
import {promisify} from 'node:util';
import assert from 'node:assert/strict';
import {chromium} from 'playwright';
import {parseNativeSave} from '../src/game/native-save.js';
const run=promisify(execFile),root=process.cwd(),[siteArg,bundle,tag,target,variant]=process.argv.slice(2);
assert(/^index-[\w-]+\.js$/.test(bundle??''));assert(/^[a-z0-9-]+$/.test(tag??''));
assert(['menu','level.17','level.18','level.29','level.28','boss.02','boss.03'].includes(target));
assert(!variant||variant==='music-only');assert(!variant||target!=='menu');
const site=path.resolve(siteArg),out=path.resolve('evidence/browser',tag),sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const approvedBundles={
 'index-CcNev4b6.js':'bb9d2a3ecde853afeef37c5c11336e1654d8160c845f8225580e13b6b56abf3a',
 'index-B9w5MWry.js':'eb3e1f551bca303e5fed1bd44aa2bc0aa3c8184caec63b30e09a21833032c2f5',
 'index-CUEg92ts.js':'eac6963e5927899507205150aaa72258476e1a1b3c7f7f3a35db0af8a5963812',
 'index-xkOLjxtO.js':'77bb395ef603f03de315c3436860ac75bbd5bffcbdf38205ab7122896501cd1b',
 'index-CoIzNO9y.js':'8f5b343f86651c5af61efce71257cec58eb20aa3e3c57fa2a2c6a67e718196d3',
};
assert(approvedBundles[bundle],'Unreviewed comparison bundle');
assert.equal(sha(await fs.readFile(path.join(site,'assets',bundle))),approvedBundles[bundle],'Frozen comparison bundle hash mismatch');
assert((await fs.readFile(path.join(site,'index.html'),'utf8')).includes(bundle));
await fs.mkdir(out);await fs.copyFile(new URL(import.meta.url),path.join(out,'executed.mjs'));
const report={startedAt:new Date().toISOString(),target,bundle,bundleSha256:sha(await fs.readFile(path.join(site,'assets',bundle))),site,
 scope:'Isolated actual browser audio output from the selected production build. Synthetic native-format scene save, not earned progression. Range input value/events configure exact comparison levels; menu selection and gameplay use normal UI/keys. Read-only CDP audio state. Private Pulse monitor only, no microphone or desktop mix. Original sample/output rate unrestricted.',
 variant:variant??'full-sample',settingsFixture:{masterVolume:1,musicVolume:1,effectsVolume:variant==='music-only'?0:1},phases:[],samples:[],actions:[],errors:[],httpFailures:[],requestFailures:[],cleanup:[]};
const pulse=async kind=>JSON.parse((await run('pactl',['-f','json','list',kind])).stdout),delay=ms=>new Promise(r=>setTimeout(r,ms));
let browser,context,page,server,cdp,audioId,moduleId,sinkName,audioProc,audioDone,log;
async function until(fn,ms=6000){const end=Date.now()+ms;do{const v=await fn();if(v)return v;await delay(40);}while(Date.now()<end);throw Error('Bounded capture guard expired');}
async function descendant(pid,parent){for(let i=0;i<30&&pid>1;i++){if(pid===parent)return true;const s=await fs.readFile(`/proc/${pid}/status`,'utf8').catch(()=>null);if(!s)return false;pid=Number(/^PPid:\s+(\d+)/m.exec(s)?.[1]);}return false;}
async function audioHandle(){
 const g=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'audio').get"}),name=/voices:\s*([A-Za-z_$][\w$]*)\.voices/.exec(g.result.description)?.[1];assert(name);
 const props=await cdp.send('Runtime.getProperties',{objectId:g.result.objectId});
 const scopes=await cdp.send('Runtime.getProperties',{objectId:props.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 for(const scope of scopes.result.filter(p=>p.value?.objectId)){const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId}),id=vars.result.find(v=>v.name===name)?.value?.objectId;if(id)return id;}throw Error('Built audio closure unavailable');
}
async function sample(){
 const value=await cdp.send('Runtime.callFunctionOn',{objectId:audioId,returnByValue:true,functionDeclaration:`function(){return {wallMs:Date.now(),performanceMs:performance.now(),mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,state:__kao.state,camera:__kao.camera,listener:__kao.audioListener,vehicle:__kao.vehicle,music:{...__kao.music,elementVolume:this.music.volume},settings:{masterVolume:this.settings.masterVolume,musicVolume:this.settings.musicVolume,effectsVolume:this.settings.effectsVolume},audio:__kao.audio,outputRate:this.context?.sampleRate,voices:[...(this.nativeRuntime?.physical.values()??[])].map(v=>({id:v.token,sample:v.descriptor.sample,url:v.descriptor.url,phase:v.playheadSeconds,slot:v.physicalSlot,loop:v.descriptor.loop,rawVolume:this.nativeRuntime.pool.voices[v.physicalSlot]?.volume,runtimeMixVolume:v.volume,pan:v.pan,rate:v.playbackRate,poolPitch:this.nativeRuntime.pool.voices[v.physicalSlot]?.pitch,paused:this.nativeRuntime.pool.voices[v.physicalSlot]?.paused,allocationDescriptor:{near:v.descriptor.near,far:v.descriptor.far,position:v.descriptor.position,bounds:v.descriptor.bounds},output:this.voices.has(v.token)})),logicalEmitters:(this.nativeRuntime?.pool.emitters??[]).filter(e=>e.active).map(e=>({slot:e.slot,id:e.id,sample:e.sample,flags:e.flags,physicalSlot:e.physical,position:e.position,bounds:e.bounds,near:e.near,far:e.far,fade:e.fade,userVolume:e.volume,pitch:e.pitch})),zoneOffsetCounter:this.nativeRuntime?.pool.offsetCounter,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};}`});
 if(value.exceptionDetails)throw Error(JSON.stringify(value.exceptionDetails));report.samples.push(value.result.value);return value.result.value;
}
function phaseGuard(value,previous){
 assert.equal(value.scene,target,'Capture left the requested scene');assert.equal(value.mode,target==='menu'?'menu':'playing','Capture left the requested mode');
 if(target!=='menu'){assert(value.state?.health>0&&!value.state.deathTicks&&!value.state.fallTicks,'Death/fall boundary invalidates bounded audio sample');assert.equal(value.state.lives,3,'Fixture life count changed');}
 if(previous)assert(value.tick>=previous.tick,'Automatic retry/reset invalidates audio phase');
}
async function phase(name,seconds){const start=await sample();phaseGuard(start);let previous=start;const end=Date.now()+seconds*1000;while(Date.now()<end){await delay(50);const current=await sample();phaseGuard(current,previous);previous=current;}const finish=await sample();phaseGuard(finish,previous);report.phases.push({name,start,end:finish,seconds:(finish.wallMs-start.wallMs)/1000});console.log(JSON.stringify({target,phase:name,tick:finish.tick,voices:finish.voices.length}));}
async function press(key,ms=90){report.actions.push({key,durationMs:ms,wallMs:Date.now(),before:await sample()});await page.keyboard.down(key);try{await delay(ms);}finally{await page.keyboard.up(key);}await delay(100);}
async function options(){
 if(await page.evaluate(()=>__kao.mode==='menu'))await page.locator('[data-menu=options]').click();else{await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='paused');await page.locator('#pause-settings').click();}
 await page.waitForFunction(()=>document.querySelector('#frontend-options').open&&!document.querySelector('#frontend-options').inert&&document.querySelector('#frontend-options').dataset.page==='options');
}
async function slider(action,value){const control=page.locator(`#frontend-options [data-frontend-action=${action}]`);await control.focus();
 await control.evaluate((e,v)=>{e.value=String(v);e.dispatchEvent(new Event('input',{bubbles:true}));e.dispatchEvent(new Event('change',{bubbles:true}));},value);
 report.actions.push({settingInputFixture:action,value,wallMs:Date.now()});await delay(200);assert.equal((await sample()).settings[action],value);
}
async function leaveOptions(){await page.keyboard.press('Escape');await page.waitForFunction(()=>!document.querySelector('#frontend-options').open);await delay(350);}
try{
 report.defaultSinkBefore=(await run('pactl',['get-default-sink'])).stdout.trim();sinkName='kao_parity_browser_'+crypto.randomBytes(6).toString('hex');
 moduleId=(await run('pactl',['load-module','module-null-sink',`sink_name=${sinkName}`,'rate=48000','channels=2','channel_map=front-left,front-right'])).stdout.trim();
 report.routing={sinkName,moduleId,monitorName:sinkName+'.monitor'};
 const mime={'.html':'text/html','.js':'text/javascript','.css':'text/css','.json':'application/json','.png':'image/png','.wav':'audio/wav','.mp4':'video/mp4'};
 server=http.createServer(async(req,res)=>{try{
  const rel=decodeURIComponent(new URL(req.url,'http://localhost').pathname),file=path.resolve(site,'.'+(rel==='/'?'/index.html':rel));assert(file.startsWith(site+path.sep));const stat=await fs.stat(file);assert(stat.isFile());
  const headers={'Content-Type':mime[path.extname(file)]??'application/octet-stream','Cache-Control':'no-store','Accept-Ranges':'bytes'},range=/^bytes=(\d+)-(\d*)$/.exec(req.headers.range??'');
  if(range){const start=Number(range[1]),end=range[2]?Math.min(Number(range[2]),stat.size-1):stat.size-1;assert(start<=end);res.writeHead(206,{...headers,'Content-Length':end-start+1,'Content-Range':`bytes ${start}-${end}/${stat.size}`});createReadStream(file,{start,end}).pipe(res);}else{res.writeHead(200,{...headers,'Content-Length':stat.size});createReadStream(file).pipe(res);}
 }catch{res.writeHead(404);res.end();}});
 await new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',resolve);});report.url=`http://127.0.0.1:${server.address().port}/`;
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,ignoreDefaultArgs:['--mute-audio'],args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader'],env:{...process.env,PULSE_SINK:sinkName}});
 const browserCdp=await browser.newBrowserCDPSession();report.browserProcesses=(await browserCdp.send('SystemInfo.getProcessInfo')).processInfo;const browserPid=report.browserProcesses.find(p=>p.type==='browser')?.id;assert(browserPid);report.browserVersion=browser.version();
 context=await browser.newContext({viewport:{width:640,height:480},deviceScaleFactor:1});
 if(target!=='menu'){
  const fixtures=JSON.parse(await fs.readFile('evidence/native/audio-parity-fixtures-20261025/manifest.json','utf8')),record=fixtures.records.find(r=>r.scene===target);assert(record);
  const bytes=await fs.readFile(path.resolve(root,record.path));assert.equal(sha(bytes),record.sha256);assert.equal(bytes.length,record.bytes);
  const decoded=parseNativeSave(bytes),progression=JSON.parse(await fs.readFile(path.join(site,'assets/progression.json')));assert.equal(decoded.currentLevel,record.index);assert.equal(progression.levels[record.index].scene,target);assert.equal(decoded.difficulty,2);assert.equal(decoded.cheated,false);assert.equal(decoded.lives,3);report.saveFixture={...record,envelopeFormat:'kao-save-v4'};
  await context.addInitScript(data=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:{format:'kao-save-v4',bytes:data}})),[...bytes]);
 }
 page=await context.newPage();page.on('pageerror',e=>report.errors.push(String(e.stack||e)));page.on('response',r=>{if(r.status()>=400)report.httpFailures.push({url:r.url(),status:r.status()});});page.on('requestfailed',r=>report.requestFailures.push({url:r.url(),error:r.failure()?.errorText}));
 await page.goto(report.url);assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 await page.locator('#begin').click();await page.waitForFunction(()=>__kao.mode==='intro'&&document.querySelector('#loading').hidden,null,{timeout:60000});await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='menu');await delay(700);
 if(variant==='music-only'){
  cdp=await context.newCDPSession(page);audioId=await audioHandle();
  await options();
  await slider('effectsVolume',0);await leaveOptions();
 }
 if(target!=='menu'){
  await page.locator('[data-menu=continue]').click();await page.waitForFunction(()=>__kao.mode==='worldmap');assert.equal(await page.evaluate(()=>__kao.map.sceneId),target);
  await page.getByRole('button',{name:`Start ${target.toUpperCase()}`,exact:true}).click();
  await page.waitForFunction(scene=>__kao.scene===scene&&__kao.mode==='playing'&&__kao.tick>=300&&!__kao.lifecycle.suspended&&__kao.transitionPresentation.mask.mode===0&&__kao.transitionPresentation.fade.mode===0&&document.querySelector('#loading').hidden,target,{timeout:20000});
 }
 cdp=await context.newCDPSession(page);audioId=await audioHandle();
 const sink=await until(async()=>(await pulse('sinks')).find(s=>s.name===sinkName&&String(s.owner_module)===moduleId));
 const streams=await until(async()=>{const x=(await pulse('sink-inputs')).filter(s=>s.sink===sink.index);return x.length?x:null;});report.routing.sink=sink;report.routing.streams=streams;
 for(const stream of streams){
  assert(await descendant(Number(stream.properties['application.process.id']),browserPid),'Unowned audio stream');
  await run('pactl',['set-sink-input-volume',String(stream.index),'100%']);
  await run('pactl',['set-sink-input-mute',String(stream.index),'0']);
 }
 await run('pactl',['set-sink-volume',sinkName,'100%']);
 report.routing.normalizedOwnedStreams=(await pulse('sink-inputs')).filter(s=>s.sink===sink.index);
 assert(report.routing.normalizedOwnedStreams.every(s=>!s.mute&&Object.values(s.volume).every(v=>v.value===65536)));
 const monitor=(await pulse('sources')).find(s=>s.name===sinkName+'.monitor'&&String(s.owner_module)===moduleId);assert(monitor?.monitor_source===sinkName);report.routing.monitor=monitor;
 assert.equal((await run('pactl',['get-default-sink'])).stdout.trim(),report.defaultSinkBefore);
 const args=['-hide_banner','-n','-thread_queue_size','512','-f','pulse','-sample_rate','48000','-channels','2','-i',sinkName+'.monitor','-t','150','-c:a','pcm_s16le',path.join(out,'audio.wav')];
 report.audio={command:['ffmpeg',...args],startWallMs:Date.now()};log=createWriteStream(path.join(out,'ffmpeg.log'),{flags:'wx'});audioProc=spawn('ffmpeg',args,{stdio:['pipe','ignore','pipe']});audioProc.stderr.pipe(log);audioDone=new Promise((resolve,reject)=>{audioProc.once('error',reject);audioProc.once('exit',(code,signal)=>{report.audio.exit={code,signal,wallMs:Date.now()};resolve(code);});});audioDone.catch(()=>{});
 await until(async()=>{const streams=(await pulse('source-outputs')).filter(s=>Number(s.properties?.['application.process.id'])===audioProc.pid);if(!streams.length)return false;assert(streams.every(s=>s.source===monitor.index));report.audio.streams=streams;report.audio.firstStreamObservedWallMs=Date.now();return true;});await delay(500);report.audio.captureReadyWallMs=Date.now();
 // Native Boss2's stationary sample reaches20health after~27s. Use two
 // eight-second observations here to leave room for capture setup latency.
 const stationarySeconds=target==='boss.02'?8:10;
 if(variant==='music-only'){
  await phase('stationary-music-only',10);
 }else{
 await phase('baseline-music1-effects1',stationarySeconds);
 if(target==='menu'){
  await options();await slider('effectsVolume',0);await slider('musicVolume',1);await leaveOptions();await phase('music-only-1',7);
  await options();await slider('musicVolume',.5);await leaveOptions();await phase('music-only-half',7);
  await options();await slider('musicVolume',0);await slider('effectsVolume',1);await phase('sound-preview-1',5);await leaveOptions();
  for(let i=0;i<4;i++){await press(i%2?'ArrowUp':'ArrowDown');await phase(`navigation-1-${i}`,1);}
  await options();await slider('effectsVolume',.5);await phase('sound-preview-half',5);await leaveOptions();
  for(let i=0;i<4;i++){await press(i%2?'ArrowUp':'ArrowDown');await phase(`navigation-half-${i}`,1);}
 }else{
  await options();await slider('musicVolume',0);await leaveOptions();await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='playing');
  await phase('effects-only-stationary',stationarySeconds);await press('Space',240);await phase('effects-only-after-jump',3);await press('ControlLeft',120);await phase('effects-only-after-punch',3);
 }
 }
 await page.screenshot({path:path.join(out,'final.png')});report.final=await sample();assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);assert.equal(sha(await fs.readFile(path.join(site,'assets',bundle))),report.bundleSha256);report.captureSucceeded=true;
}catch(error){report.captureSucceeded=false;report.failure=String(error.stack||error);process.exitCode=1;console.error(report.failure);if(page){await page.screenshot({path:path.join(out,'failure.png')}).catch(()=>{});report.failureUi=await page.evaluate(()=>({mode:__kao?.mode,scene:__kao?.scene,dialogs:[...document.querySelectorAll('dialog')].map(d=>({id:d.id,open:d.open,inert:d.inert,page:d.dataset.page})),activeElement:document.activeElement?.outerHTML})).catch(()=>null);}}
finally{
 if(audioProc&&audioProc.exitCode===null){audioProc.stdin.write('q\n');await Promise.race([audioDone,delay(2500)]);if(audioProc.exitCode===null){audioProc.kill('SIGTERM');await Promise.race([audioDone,delay(2000)]);}}log?.end();
 // Restore any changed application stream levels before closing, so Pulse's
 // application-level volume memory does not retain a comparison adjustment.
 if(report.routing?.streams){
  const live=await pulse('sink-inputs');
  for(const prior of report.routing.streams){
   const current=live.find(s=>s.index===prior.index&&s.sink===prior.sink&&s.properties?.['application.process.id']===prior.properties?.['application.process.id']);
   if(current){await run('pactl',['set-sink-input-volume',String(prior.index),...Object.values(prior.volume).map(v=>String(v.value))]);await run('pactl',['set-sink-input-mute',String(prior.index),prior.mute?'1':'0']);}
  }
  report.cleanup.push('Owned stream levels restored before close');
 }
 if(browser){await browser.close();report.cleanup.push('Owned browser closed');}if(server)await new Promise(resolve=>server.close(resolve));
 if(moduleId){
  // PipeWire pactl JSON omits module indices. Match the exact retained sink
  // owner plus module argument rather than silently skipping owned cleanup.
  const ownSink=(await pulse('sinks')).find(s=>s.name===sinkName);
  if(ownSink){assert.equal(String(ownSink.owner_module),moduleId);const own=(await pulse('modules')).find(m=>m.name==='module-null-sink'&&m.argument.split(/\s+/).includes(`sink_name=${sinkName}`));assert(own,'Owned null-sink module disappeared');await run('pactl',['unload-module',moduleId]);report.cleanup.push('Owned audio sink removed');}
  report.ownedSinkAbsentAfterCleanup=!(await pulse('sinks')).some(s=>s.name===sinkName);assert(report.ownedSinkAbsentAfterCleanup);
 }
 report.defaultSinkAfter=(await run('pactl',['get-default-sink'])).stdout.trim();if(report.defaultSinkAfter!==report.defaultSinkBefore){report.cleanup.push('Desktop default mismatch');process.exitCode=1;}
 if(audioProc&&report.audio?.exit?.code!==0){report.captureSucceeded=false;report.audio.captureExitFailure='Recorder did not finish with code0 after graceful q';process.exitCode=1;}
 if(report.defaultSinkAfter!==report.defaultSinkBefore)report.captureSucceeded=false;
 report.finishedAt=new Date().toISOString();report.toolSha256=sha(await fs.readFile(path.join(out,'executed.mjs')));await fs.writeFile(path.join(out,'report.json'),JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({out,target,bundle,captureSucceeded:report.captureSucceeded,phases:report.phases.map(p=>p.name),failure:report.failure,cleanup:report.cleanup}));
}
