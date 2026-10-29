/** Independent natural startup/intro capture using read-only __kao getters.
 * No saved state, clock, pose, input simulation, or source hooks. Begin is the
 * sole ordinary interaction. Only this browser's private audio monitor is read.
 */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import {spawn,execFile} from 'node:child_process';
import {createWriteStream} from 'node:fs';
import {promisify} from 'node:util';
import {chromium} from 'playwright';
const run=promisify(execFile),delay=ms=>new Promise(r=>setTimeout(r,ms));
const [url,label,expectedBundle]=process.argv.slice(2);
if(!/^http:\/\/127\.0\.0\.1:\d+\/$/.test(url??'')||url.includes(':4179/')||!/^intro-comparison-[\w-]+$/.test(label??'')||!/^index-[\w-]+\.js$/.test(expectedBundle??''))throw Error('Usage: URL (not4179) unique intro-comparison-* label expected-bundle.js');
const nativeDir='evidence/reference/intro-complete32-20261025-b';
const native=JSON.parse(await fs.readFile(`${nativeDir}/analysis.json`,'utf8'));
const targets=native.shots.map(s=>({scene:`movies/intro/intro-${s.index+1}a`,tick:s.middle.nearestSampleTick,native:s.middle}));
const out=path.resolve('evidence/browser',label);await fs.mkdir(out);await fs.mkdir(path.join(out,'frames'));
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
const report={scope:'Unskipped browser startup and8-shot intro in fresh isolated profile; read-only state sampling and PNG capture near retained native authored ticks. No earned campaign mutation or precise physical AV latency claim.',url,expectedBundle,nativeDir,targets,rows:[],frames:[],routingSamples:[],errors:[],networkErrors:[],cleanup:[],limits:['Read-only state and rendered-frame timestamps are asynchronous. Matching captures report tick offsets rather than claim pixel-identical sampling.','Headless Chromium software rendering is not physical-device validation.','Native video includes dropped frames and startup-mode initialization, documented in its retained analysis.']};
const pulse=async kind=>JSON.parse((await run('pactl',['-f','json','list',kind])).stdout);
const write=()=>fs.writeFile(path.join(out,'capture.json'),JSON.stringify(report,null,2)+'\n');
let browser,page,cdp,moduleId,recorder,audioDone,streamLog,screencast=false,last,monitor,sink,browserPid;const pending=new Set();
async function descendant(pid){for(let n=0;n<30&&pid>1;n++){if(pid===browserPid)return true;const s=await fs.readFile(`/proc/${pid}/status`,'utf8').catch(()=>null);if(!s)return false;pid=Number(/^PPid:\s*(\d+)/m.exec(s)?.[1]);}return false;}
async function checkRouting(){const streams=(await pulse('sink-inputs')).filter(s=>s.sink===sink.index);for(const s of streams)if(!await descendant(Number(s.properties['application.process.id'])))throw Error('Unowned stream in private monitor');report.routingSamples.push({wallMs:Date.now(),streams:streams.map(s=>({index:s.index,pid:s.properties['application.process.id'],sampleSpecification:s.sample_specification,corked:s.corked}))});}
try{
 const tool=await fs.readFile('tools/capture_intro_comparison.mjs');await fs.writeFile(path.join(out,'capture-tool-used.mjs'),tool);report.toolSha256=hash(tool);
 report.defaultSinkBefore=(await run('pactl',['get-default-sink'])).stdout.trim();
 const sinkName='kao_intro_browser_'+crypto.randomBytes(6).toString('hex');moduleId=(await run('pactl',['load-module','module-null-sink',`sink_name=${sinkName}`,'rate=48000','channels=2','channel_map=front-left,front-right'])).stdout.trim();report.routing={sinkName,monitorName:sinkName+'.monitor',moduleId};
 sink=(await pulse('sinks')).find(s=>s.name===sinkName&&String(s.owner_module)===moduleId);monitor=(await pulse('sources')).find(s=>s.name===sinkName+'.monitor'&&String(s.owner_module)===moduleId);if(!sink||monitor?.monitor_source!==sinkName)throw Error('Owned sink/monitor unavailable');
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,ignoreDefaultArgs:['--mute-audio'],args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader'],env:{...process.env,PULSE_SINK:sinkName}});
 const bc=await browser.newBrowserCDPSession();browserPid=(await bc.send('SystemInfo.getProcessInfo')).processInfo.find(p=>p.type==='browser')?.id;if(!browserPid)throw Error('Browser PID missing');report.browserVersion=await browser.version();
 const context=await browser.newContext({viewport:{width:640,height:480},deviceScaleFactor:1});page=await context.newPage();
 page.on('pageerror',e=>report.errors.push(String(e.stack??e)));page.on('response',r=>{if(r.status()>=400)report.networkErrors.push({url:r.url(),status:r.status()});});
 await page.goto(url);report.bundle=await page.locator('script[type="module"][src]').getAttribute('src');if(!report.bundle.endsWith('/'+expectedBundle))throw Error('Unexpected bundle');
 report.bundleSha256=hash(await(await page.request.get(new URL(report.bundle,url).href)).body());if(await page.evaluate(()=>localStorage.length))throw Error('Profile is not empty');
 cdp=await context.newCDPSession(page);await page.exposeBinding('introObservation',(_source,row)=>{last=row;report.rows.push(row);});
 const observe=page.evaluate(()=>new Promise((resolve,reject)=>{const started=performance.now();let entered=false;function loop(){const s=__kao,row={wallMs:Date.now(),performanceMs:performance.now(),mode:s.mode,scene:s.scene,tick:s.tick,music:s.music,audio:s.audio,camera:s.camera,actors:s.actors,mask:s.transitionPresentation,loading:!document.querySelector('#loading').hidden};window.introObservation(row);entered ||=s.mode==='intro';if(entered&&s.mode==='menu'){resolve({wallMs:Date.now(),performanceMs:performance.now(),outputSampleRate:s.outputSampleRate,missingModels:s.missingModels,unsupportedEvents:s.unsupportedEvents});return;}if(performance.now()-started>155000){reject(Error('Natural intro timeout'));return;}requestAnimationFrame(loop);}loop();}));observe.catch(()=>{});
 cdp.on('Page.screencastFrame',frame=>{const target=targets.find(t=>t.scene===last?.scene);if(last?.mode==='intro'&&target&&Math.abs(last.tick-target.tick)<120){const file=`frames/${String(report.frames.length).padStart(5,'0')}.png`;report.frames.push({file,metadata:frame.metadata,receivedWallMs:Date.now(),observedAtReceipt:{scene:last.scene,tick:last.tick,wallMs:last.wallMs}});const p=fs.writeFile(path.join(out,file),Buffer.from(frame.data,'base64')).catch(e=>report.errors.push(String(e)));pending.add(p);p.finally(()=>pending.delete(p));}cdp.send('Page.screencastFrameAck',{sessionId:frame.sessionId}).catch(e=>report.errors.push(String(e)));});
 await cdp.send('Page.startScreencast',{format:'png',maxWidth:640,maxHeight:480,everyNthFrame:1});screencast=true;
 const args=['-hide_banner','-n','-thread_queue_size','512','-f','pulse','-sample_rate','48000','-channels','2','-i',report.routing.monitorName,'-t','155','-c:a','pcm_s16le',path.join(out,'audio.wav')];streamLog=createWriteStream(path.join(out,'audio-ffmpeg.log'),{flags:'wx'});report.audioCapture={command:['ffmpeg',...args],spawnWallMs:Date.now()};recorder=spawn('ffmpeg',args,{stdio:['pipe','ignore','pipe']});recorder.stderr.pipe(streamLog);audioDone=new Promise((resolve,reject)=>{recorder.once('error',reject);recorder.once('exit',(code,signal)=>{report.audioCapture.exit={code,signal,wallMs:Date.now()};resolve();});});audioDone.catch(()=>{});
 let admitted=false;for(let i=0;i<50;i++){const rows=(await pulse('source-outputs')).filter(s=>Number(s.properties?.['application.process.id'])===recorder.pid);if(rows.length){if(rows.some(s=>s.source!==monitor.index))throw Error('Recorder not attached to owned monitor');admitted=true;break;}await delay(50);}if(!admitted)throw Error('Audio capture did not start');
 report.beginWallMs=Date.now();await page.locator('#begin').click();
 let done=false,result;observe.then(x=>{done=true;result=x;},()=>{done=true;});while(!done){await checkRouting();await delay(1500);}report.after=await observe;
 await cdp.send('Page.stopScreencast');screencast=false;await Promise.all(pending);await page.screenshot({path:path.join(out,'menu.png')});
 report.matches=targets.map(t=>{const candidates=report.frames.filter(f=>f.observedAtReceipt.scene===t.scene).map(f=>{const stamp=f.metadata.timestamp*1000;const rows=report.rows.filter(s=>s.mode==='intro'&&s.scene===t.scene);const s=rows.reduce((a,b)=>Math.abs(a.wallMs-stamp)<=Math.abs(b.wallMs-stamp)?a:b);return{...f,sampledState:s,timestampSampleGapMs:s.wallMs-stamp,targetTickDelta:s.tick-t.tick};});if(!candidates.length)throw Error('No frames for '+t.scene);candidates.sort((a,b)=>Math.abs(a.targetTickDelta)-Math.abs(b.targetTickDelta));return{...t,browser:candidates[0]};});
 report.success=report.matches.length===8&&!report.errors.length&&!report.networkErrors.length;if(!report.success)throw Error('Capture error or incomplete shots');
}catch(e){report.failure=String(e.stack??e);process.exitCode=1;console.error(report.failure);}
finally{
 if(screencast)await cdp.send('Page.stopScreencast').catch(()=>{});await Promise.all(pending);
 if(recorder&&recorder.exitCode===null){recorder.stdin.write('q\n');await Promise.race([audioDone,delay(2000)]).catch(()=>{});if(recorder.exitCode===null){recorder.kill('SIGTERM');await Promise.race([audioDone,delay(2000)]).catch(()=>{});}}
 await browser?.close().catch(e=>report.cleanup.push(String(e)));streamLog?.end();
 if(moduleId){const rows=(await run('pactl',['list','short','modules'])).stdout.split('\n').map(l=>l.split('\t'));const owned=rows.find(r=>r[0]===moduleId);if(owned&&owned[1]==='module-null-sink'&&owned[2].split(/\s+/).includes(`sink_name=${report.routing.sinkName}`)){await run('pactl',['unload-module',moduleId]);report.cleanup.push('Private sink removed');}else if(owned){report.cleanup.push('Sink ownership mismatch');process.exitCode=1;}}
 report.defaultSinkAfter=(await run('pactl',['get-default-sink'])).stdout.trim();report.defaultSinkUnchanged=report.defaultSinkAfter===report.defaultSinkBefore;if(!report.defaultSinkUnchanged)process.exitCode=1;await write();
}
console.log(JSON.stringify({out,success:report.success,frames:report.frames.length,matches:report.matches?.map(m=>({scene:m.scene,tick:m.browser.sampledState.tick,delta:m.browser.targetTickDelta})),cleanup:report.cleanup}));
