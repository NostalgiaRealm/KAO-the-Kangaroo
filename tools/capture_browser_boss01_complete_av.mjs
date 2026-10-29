/** One isolated, ordinary-control complete Boss1 AV case on immutable CRP2wjzP.
 * Imports only the exact earned Level6 save into an empty ephemeral context.
 * CDP reads scene state and captures PNG frames; Python supplies the unchanged
 * successful native radial strategy. No runtime game-state, clock or audio hooks.
 * A private Pulse output monitor excludes the desktop and microphone.
 */
import fs from 'node:fs/promises';
import {createReadStream, createWriteStream} from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import http from 'node:http';
import {spawn, execFile} from 'node:child_process';
import {promisify} from 'node:util';
import {createInterface} from 'node:readline';
import {chromium} from 'playwright';

const run=promisify(execFile), root=process.cwd();
const [label]=process.argv.slice(2);
if(!/^boss01-browser-full-CRP2wjzP-[a-zA-Z0-9_-]+$/.test(label??''))throw Error('Supply a unique boss01-browser-full-CRP2wjzP-* evidence label');
const site=path.join(root,'.local/reference/validated-CRP2wjzP-site');
const bundle='index-CRP2wjzP.js', bundleSha='0b0d989207488d53add17832ae2b15f142c66a4cd291a40d7f97131c5231f199';
const savePath='evidence/browser/earned-level06-completed-storage.json';
const saveSha='322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b';
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
const storageBytes=await fs.readFile(savePath), storage=JSON.parse(storageBytes);
if(hash(await fs.readFile(path.join(site,'assets',bundle)))!==bundleSha)throw Error('Archived CRP bundle changed');
for(const slot of[0,6])if(hash(Uint8Array.from(JSON.parse(storage[`kao-port-v1:campaign:${slot}`]).data.bytes))!==saveSha)throw Error(`Earned source slot${slot} changed`);
const out=path.join(root,'evidence/browser',label);
await fs.mkdir(out); // Exclusive directory: never replace evidence or a profile.
await fs.mkdir(path.join(out,'frames'));
const report={scope:'One independent browser complete-fight audiovisual attempt, imported unchanged earned Level6 storage, ordinary Continue/map and keyboard controls. Not a live earned campaign continuation or synchronized-input native pixel/audio parity.',
 started:new Date().toISOString(),bundle,bundleSha,sourceSave:{path:savePath,sha256:hash(storageBytes),nativeSha256:saveSha},
 actions:[],samples:[],frames:[],errors:[],networkErrors:[],cleanup:[],
 limits:['Software-rendered headless Chromium; no physical display validation.',
 'CDP lossless PNG frame timestamps and Pulse audio wall timestamps are retained separately; capture/output latency is not measured.',
 'State sampling and ordinary keyboard delivery differ from Wine/XTest; same strategy does not imply identical inputs or trajectories.',
 'No audio output rate override is supplied to the game. The explicitly selected capture sink uses48000Hz stereo.']};
const writeReport=()=>fs.writeFile(path.join(out,'capture.json'),JSON.stringify(report,null,2)+'\n');
const pulse=async kind=>JSON.parse((await run('pactl',['-f','json','list',kind])).stdout);
const delay=ms=>new Promise(r=>setTimeout(r,ms));
let server,browser,context,page,cdp,sceneId,moduleId,audioProc,audioDone,controller,controllerLines,streamLog,screencast=false;
const held=new Set(),pendingWrites=new Set(),keyMap={turnLeft:'ArrowLeft',turnRight:'ArrowRight',forward:'ArrowUp',backward:'ArrowDown',jump:'Space',punch:'ControlLeft'};
let last;
async function setKeys(keys,tick){
 const wanted=new Set(keys.map(k=>keyMap[k]??k));
 for(const key of Object.values(keyMap))if(held.has(key)!==wanted.has(key)){
  const type=wanted.has(key)?'down':'up';await page.keyboard[type](key);
  wanted.has(key)?held.add(key):held.delete(key);report.actions.push({wallMs:Date.now(),tick,key,type});
 }
}
async function sceneHandle(){
 const g=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(g.result?.description??'')?.[1];
 if(!name||!g.result.objectId)throw Error('Unrecognized read-only scene getter');
 const p=await cdp.send('Runtime.getProperties',{objectId:g.result.objectId});
 const scopes=p.internalProperties?.find(v=>v.name==='[[Scopes]]')?.value?.objectId;
 if(!scopes)throw Error('Missing getter scopes');
 const list=await cdp.send('Runtime.getProperties',{objectId:scopes});
 for(const s of list.result.filter(v=>v.value?.objectId)){
  const vars=await cdp.send('Runtime.getProperties',{objectId:s.value.objectId});
  const found=vars.result.find(v=>v.name===name&&v.value?.objectId);
  if(found)return found.value.objectId;
 }
 throw Error('Scene closure not found');
}
const observation=`function(){return {wallMs:Date.now(),performanceMs:performance.now(),tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,controls:__kao.playerControls,camera:__kao.camera,audio:__kao.audio,outputSampleRate:__kao.outputSampleRate,hits:this.bosses.hits,requiredHits:this.bosses.requiredHits,anvilHitLock:this.bosses.anvilHitLock,winLock:this.bosses.winLock,celebrated:this.bosses.celebrated,exited:this.bosses.exited,hud:document.querySelector('#inventory-hud').getAttribute('aria-label'),map:__kao.map,sounds:[...this.sounds.active.values()].map(s=>({id:s.id,sample:s.sample,url:s.url,tick:s.tick,loop:s.loop,position:s.position,volume:s.volume,fade:s.fade,pan:s.pan,playbackRate:s.playbackRate})),actors:this.enemies.actors.map(a=>({id:a.id,name:a.name,specialType:a.specialType,position:{...a.position},state:a.state,slot:a.animationSlot,frame:a.frame,attackPower:a.attackPower,cooldown:a.cooldown,alpha:a.alpha,origin:a.anvilOrigin?{...a.anvilOrigin}:null,wait:a.anvilWait,fade:a.anvilFade}))};}`;
async function observe(){
 const r=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,functionDeclaration:observation,returnByValue:true});
 if(r.exceptionDetails||!r.result?.value)throw Error('Read-only observation failed: '+JSON.stringify(r.exceptionDetails));
 return r.result.value;
}
async function ownedDescendant(pid,ancestor){
 const chain=[];
 for(let n=0;n<30&&pid>1;n++){
  chain.push(pid);if(pid===ancestor)return chain;
  const status=await fs.readFile(`/proc/${pid}/status`,'utf8').catch(()=>null);
  if(!status)return null;pid=Number(/^PPid:\s+(\d+)/m.exec(status)?.[1]);
 }
 return null;
}
async function until(fn,ms=5000){const end=Date.now()+ms;do{const value=await fn();if(value)return value;await delay(50);}while(Date.now()<end);throw Error('Bounded preflight wait expired');}
try{
 for(const file of ['tools/capture_browser_boss01_complete_av.mjs','tools/native/boss01_radial_controller.py']){
  const b=await fs.readFile(file);(report.toolSources??=[]).push({path:file,sha256:hash(b)});await fs.writeFile(path.join(out,path.basename(file)),b,{flag:'wx'});
 }
 report.defaultSinkBefore=(await run('pactl',['get-default-sink'])).stdout.trim();
 const sinkName='kao_browser_'+crypto.randomBytes(6).toString('hex');
 moduleId=(await run('pactl',['load-module','module-null-sink',`sink_name=${sinkName}`,'rate=48000','channels=2','channel_map=front-left,front-right'])).stdout.trim();
 report.routing={sinkName,monitorName:sinkName+'.monitor',moduleId};await writeReport();
 const mime={'.html':'text/html','.js':'text/javascript','.css':'text/css','.json':'application/json','.png':'image/png','.webp':'image/webp','.wav':'audio/wav','.mp3':'audio/mpeg','.mp4':'video/mp4','.webm':'video/webm'};
 server=http.createServer(async(req,res)=>{
  try{
   const relative=decodeURIComponent(new URL(req.url,'http://localhost').pathname);
   const file=path.resolve(site,'.'+(relative==='/'?'/index.html':relative));
   if(!file.startsWith(site+path.sep))throw Error('Outside immutable site');
   const stat=await fs.stat(file);if(!stat.isFile())throw Error('Not a file');
   const headers={'Content-Type':mime[path.extname(file)]??'application/octet-stream','Cache-Control':'no-store','Accept-Ranges':'bytes'};
   const range=/^bytes=(\d+)-(\d*)$/.exec(req.headers.range??'');
   if(range){const start=Number(range[1]),end=range[2]?Math.min(Number(range[2]),stat.size-1):stat.size-1;if(start>end){res.writeHead(416);res.end();return;}res.writeHead(206,{...headers,'Content-Length':end-start+1,'Content-Range':`bytes ${start}-${end}/${stat.size}`});createReadStream(file,{start,end}).pipe(res);}
   else{res.writeHead(200,{...headers,'Content-Length':stat.size});createReadStream(file).pipe(res);}
  }catch{res.writeHead(404);res.end();}
 });
 await new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',resolve);});
 const url=`http://127.0.0.1:${server.address().port}/`;report.url=url;
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,ignoreDefaultArgs:['--mute-audio'],args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader'],env:{...process.env,PULSE_SINK:sinkName}});
 const browserCdp=await browser.newBrowserCDPSession();
 report.browserProcesses=(await browserCdp.send('SystemInfo.getProcessInfo')).processInfo;
 const browserPid=report.browserProcesses.find(p=>p.type==='browser')?.id;if(!browserPid)throw Error('Owned browser PID unavailable');
 report.browserVersion=await browser.version();
 context=await browser.newContext({viewport:{width:640,height:480},deviceScaleFactor:1});page=await context.newPage();
 page.on('pageerror',e=>report.errors.push(String(e.stack??e)));
 page.on('response',r=>{if(r.status()>=400)report.networkErrors.push({url:r.url(),status:r.status()});});
 cdp=await context.newCDPSession(page);await cdp.send('Network.setCacheDisabled',{cacheDisabled:true});
 await page.goto(url);if(await page.evaluate(()=>localStorage.length))throw Error('Ephemeral context must be empty');
 await page.evaluate(s=>{for(const[k,v]of Object.entries(s))localStorage.setItem(k,v);},storage);await page.reload();
 report.loadedScripts=await page.evaluate(()=>[...document.scripts].map(s=>s.src));
 if(!report.loadedScripts.some(s=>s.endsWith('/'+bundle)))throw Error('Unexpected served bundle');
 await page.locator('#begin').click();
 for(const film of['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');
 report.initialMap=await page.evaluate(()=>__kao.map);
 if(report.initialMap.sceneId!=='boss.01'||report.initialMap.unlocked.filter(Boolean).length!==7||report.initialMap.inventory.coins!==246||report.initialMap.inventory.lives!==2||report.initialMap.difficulty!==2)throw Error('Earned map admission failed');
 await page.getByRole('button',{name:'Start BOSS.01',exact:true}).click();
 await page.waitForFunction(()=>__kao.scene==='boss.01'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
 await page.getByRole('button',{name:'Pause',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='paused');
 sceneId=await sceneHandle();last=report.before=await observe();
 if(last.mode!=='paused'||last.scene!=='boss.01'||last.state.health!==100||last.hits!==0||last.outputSampleRate!==48000)throw Error('Paused Boss1/audio admission failed');
 const sink=await until(async()=> (await pulse('sinks')).find(s=>s.name===sinkName&&String(s.owner_module)===moduleId));
 const streams=await until(async()=>{const a=(await pulse('sink-inputs')).filter(s=>s.sink===sink.index);return a.length?a:null;});
 report.routing.sink=sink;report.routing.streams=streams;
 for(const stream of streams){const chain=await ownedDescendant(Number(stream.properties['application.process.id']),browserPid);if(!chain||stream.mute)throw Error('Private sink has unowned or muted stream');(report.routing.ownership??=[]).push({stream:stream.index,chain});}
 const monitor=(await pulse('sources')).find(s=>s.name===report.routing.monitorName&&String(s.owner_module)===moduleId);
 if(!monitor||monitor.monitor_source!==sinkName)throw Error('Owned output monitor unavailable');report.routing.monitor=monitor;
 if((await run('pactl',['get-default-sink'])).stdout.trim()!==report.defaultSinkBefore)throw Error('Desktop default output changed');
 const python=`import sys,json\nfrom tools.native.boss01_radial_controller import ObservedBoss01Radial\nc=ObservedBoss01Radial(target_hits=3,max_ticks=6000,fresh_entry=True)\nfor line in sys.stdin:\n print(json.dumps(c.update(json.loads(line))),flush=True)\n`;
 report.controllerBridge=python;controller=spawn('python3',['-u','-c',python],{cwd:root,stdio:['pipe','pipe','pipe']});
 controller.stderr.on('data',b=>(report.controllerErrors??=[]).push(String(b)));
 controllerLines=createInterface({input:controller.stdout})[Symbol.asyncIterator]();
 const decide=async o=>{controller.stdin.write(JSON.stringify(o)+'\n');const row=await Promise.race([controllerLines.next(),delay(3000).then(()=>{throw Error('Radial controller timeout');})]);if(row.done)throw Error('Controller exited');return JSON.parse(row.value);};
 report.admission=await decide(last);if(report.admission.done)throw Error(report.admission.reason);
 const audioArgs=['-hide_banner','-n','-thread_queue_size','512','-f','pulse','-sample_rate','48000','-channels','2','-i',report.routing.monitorName,'-t','70','-c:a','pcm_s16le',path.join(out,'audio.wav')];
 streamLog=createWriteStream(path.join(out,'audio-ffmpeg.log'),{flags:'wx'});
 report.audioCapture={command:['ffmpeg',...audioArgs],spawnWallMs:Date.now()};
 audioProc=spawn('ffmpeg',audioArgs,{stdio:['pipe','ignore','pipe']});audioProc.stderr.pipe(streamLog);
 audioDone=new Promise((resolve,reject)=>{audioProc.once('error',reject);audioProc.once('exit',(code,signal)=>{report.audioCapture.exit={code,signal,wallMs:Date.now()};resolve(code);});});
 audioDone.catch(()=>{});report.audioCapture.pid=audioProc.pid;
 await until(async()=>{const inputs=(await pulse('source-outputs')).filter(s=>Number(s.properties?.['application.process.id'])===audioProc.pid);if(!inputs.length)return null;if(inputs.some(s=>s.source!==monitor.index))throw Error('Audio recorder input is not the owned monitor');return report.audioCapture.streams=inputs;});
 cdp.on('Page.screencastFrame',frame=>{
  const index=report.frames.length,file=`frames/${String(index).padStart(6,'0')}.png`;
  report.frames.push({index,file,receivedWallMs:Date.now(),metadata:frame.metadata});
  const write=fs.writeFile(path.join(out,file),Buffer.from(frame.data,'base64'),{flag:'wx'}).catch(e=>report.errors.push('Frame write: '+e));pendingWrites.add(write);write.finally(()=>pendingWrites.delete(write));
  cdp.send('Page.screencastFrameAck',{sessionId:frame.sessionId}).catch(e=>report.errors.push('Frame ACK: '+e));
 });
 await cdp.send('Page.startScreencast',{format:'png',maxWidth:640,maxHeight:480,everyNthFrame:1});screencast=true;
 await until(()=>report.frames.length>0);await delay(250);
 report.resumeWallMs=Date.now();await page.getByRole('button',{name:'Continue',exact:true}).click();
 await setKeys(report.admission.keys,last.tick);const startWall=Date.now();let priorTick=last.tick;
 while(Date.now()-startWall<50000){
  last=await observe();report.samples.push(last);const gap=last.tick-priorTick;priorTick=last.tick;
  if(last.scene!=='boss.01'||last.mode!=='playing'){report.reason='scene/mode transition';break;}
  if(last.state.health<100||last.state.fallTicks||last.state.deathTicks){report.reason='damage/fall/death guard';break;}
  if(gap<0||gap>32){report.reason='observation gap/rewind';break;}
  const decision=await decide(last);last.steering=decision;
  if(decision.done){report.reason=decision.reason;report.success=decision.success===true;break;}
  await setKeys(decision.keys,last.tick);await delay(16);
 }
 report.reason??='wall time budget';await setKeys([],last.tick);
 report.hitsCompleted=report.success===true;report.success=false;
 if(report.hitsCompleted){
  report.thirdHit=last;report.tail=[];
  const end=Date.now()+12000;
  while(Date.now()<end){
   last=await observe();report.tail.push(last);
   if(last.celebrated&&!report.celebration)report.celebration={tick:last.tick,wallMs:last.wallMs};
   if(last.mode==='worldmap'){
    if(!report.celebration||last.map.selected!==7||last.map.sceneId!=='level.08'||last.map.unlocked.filter(Boolean).length!==8||last.map.inventory.coins!==246||last.map.inventory.lives!==2||last.map.inventory.gloves!==0)throw Error('Completion map admission failed');
    report.mapAfter=last.map;report.success=true;report.reason='three hits, celebration and normal map observed';break;
   }
   if(last.mode!=='playing'||last.state?.health!==100||last.state.fallTicks||last.state.deathTicks)throw Error('Victory tail guard failed');
   await delay(16);
  }
  if(!report.success)throw Error('Victory tail deadline expired');
 }else if(last.mode==='playing')await page.getByRole('button',{name:'Pause',exact:true}).click();
 report.after=await observe();await page.screenshot({path:path.join(out,'after.png')});
 await delay(300);await cdp.send('Page.stopScreencast');screencast=false;await Promise.all(pendingWrites);
 report.storageAfter=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));
 if(report.success){
  const bytes=Uint8Array.from(JSON.parse(report.storageAfter['kao-port-v1:campaign:0']).data.bytes);
  const native=await fs.readFile('evidence/reference/boss01-full32-20261024-a-result-current.sav');
  if(!Buffer.from(bytes).equals(native))throw Error('Completed browser save differs from native full fight');
  report.resultSave={bytes:bytes.length,sha256:hash(bytes),equalsNativeFullFight:true};
  await fs.writeFile(path.join(out,'result-current.sav'),bytes,{flag:'wx'});
 }
 if(report.errors.length||report.networkErrors.length)throw Error('Browser errors were recorded');
 await writeReport();console.log(JSON.stringify({out,reason:report.reason,success:report.success,tick:report.after.tick,health:report.after.state?.health,hits:report.after.hits,frames:report.frames.length}));
 // Finish the already bounded70s audio capture; the normal world map remains visible.
 await audioDone;if(report.audioCapture.exit.code!==0)throw Error('Audio recorder failed');
}catch(error){report.success=false;report.failure=String(error.stack??error);process.exitCode=1;console.error(report.failure);}
finally{
 if(page)await setKeys([],last?.tick).catch(e=>report.cleanup.push('Key release: '+e));
 if(screencast)await cdp.send('Page.stopScreencast').catch(e=>report.cleanup.push('Stop screencast: '+e));
 await Promise.all(pendingWrites);
 if(audioProc&&audioProc.exitCode===null){audioProc.stdin.write('q\n');await Promise.race([audioDone,delay(2000)]).catch(()=>{});if(audioProc.exitCode===null){audioProc.kill('SIGTERM');await Promise.race([audioDone,delay(2000)]).catch(()=>{});}}
 if(controller){controller.stdin.end();await controllerLines?.return?.();if(controller.exitCode===null)controller.kill('SIGTERM');}
 if(browser)await browser.close().catch(e=>report.cleanup.push('Browser close: '+e));
 if(server)await new Promise(r=>server.close(r));
 streamLog?.end();
 if(moduleId){
  const rows=(await run('pactl',['list','short','modules'])).stdout.split('\n').map(line=>line.split('\t'));
  const owned=rows.find(row=>row[0]===moduleId);
  if(owned&&owned[1]==='module-null-sink'&&owned[2]?.split(/\s+/).includes(`sink_name=${report.routing.sinkName}`))await run('pactl',['unload-module',moduleId]).then(()=>report.cleanup.push('Owned temporary sink removed'),e=>{report.cleanup.push('Sink unload: '+e);process.exitCode=1;});
  else if(owned){report.cleanup.push('Audio module identity changed; not removed');process.exitCode=1;}
 }

 report.defaultSinkAfter=(await run('pactl',['get-default-sink']).catch(()=>({stdout:''}))).stdout.trim();
 if(report.defaultSinkBefore&&report.defaultSinkAfter!==report.defaultSinkBefore){report.cleanup.push('Desktop default output mismatch');process.exitCode=1;}
 report.completed=new Date().toISOString();await writeReport();
}
if(!report.success)process.exitCode=1;
