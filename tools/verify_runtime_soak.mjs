/** Bounded repeated-load/standalone check. Only fresh isolated browser state. */
import fs from 'node:fs/promises';
import path from 'node:path';
import os from 'node:os';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {spawn,spawnSync} from 'node:child_process';
import {chromium} from 'playwright';

const [bundle,tag]=process.argv.slice(2);
assert(/^index-[\w-]+\.js$/.test(bundle??''));
assert(/^[a-z0-9-]+$/.test(tag??''));
const output=`evidence/browser/${tag}.json`,work=path.resolve(`.local/reference/${tag}`);
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
await fs.mkdir(work); // unique owned directory, never replace a profile/report
await fs.mkdir(path.join(work,'www'));
const site=path.join(work,'www/port'),base='http://127.0.0.1:4182/port/';
const copy=spawnSync('cp',['-a','--reflink=auto',path.resolve('dist'),site]);
assert.equal(copy.status,0,copy.stderr.toString());
const index=await fs.readFile(path.join(site,'index.html'),'utf8');
assert(index.includes(`/assets/${bundle}`));
async function treeHashes(dir,relative=''){
 const result={};
 for(const entry of await fs.readdir(path.join(dir,relative),{withFileTypes:true})){
  const name=path.posix.join(relative,entry.name);
  assert(!entry.isSymbolicLink(),`Standalone snapshot cannot use a symlink: ${name}`);
  if(entry.isDirectory())Object.assign(result,await treeHashes(dir,name));
  else if(entry.isFile())result[name]=sha(await fs.readFile(path.join(dir,name)));
 }
 return result;
}
const sourceHashes=await treeHashes('dist'),copiedHashes=await treeHashes(site);
assert.deepEqual(copiedHashes,sourceHashes);
const copyReport=`evidence/browser/${tag}-copied-files.json`;
await fs.writeFile(copyReport,JSON.stringify({scope:'Standalone static copy, no symlinks; every copied file equals dist before browser start.',files:copiedHashes},null,2)+'\n',{flag:'wx'});
const report={startedAt:new Date().toISOString(),bundle,bundleSha256:copiedHashes[`assets/${bundle}`],
 scope:'Twelve ordinary fresh-Normal Level1 entries and Back to Map transitions in a unique isolated Chromium process. No campaign completion, state writes, seeded saves, direct scene mutation or reference executable. Exact copied production files are served beneath /port/ by a standalone static server; browser requests outside that prefix are blocked and recorded. Post-GC heap/DOM counters are diagnostic samples after disposal, distinct from naturally retained samples. Bounded repetition/performance evidence, not an hours-long leak proof or physical display/mobile benchmark.',
 criteria:{cycles:12,activeSampleMilliseconds:4000,afterDisposal:{geometries:0,textures:0,owners:0,emitters:0,voices:0,physical:0},audioSettlementMilliseconds:4000,warmupCycles:3,postGcHeapRangeBytes:'<= max(2 MiB, 10% warm median)',postGcHeapSlopeBytesPerCycle:65536,postGcDomNodeRange:20,postGcListenerRange:8},
 environment:{platform:os.platform(),release:os.release(),cpu:os.cpus()[0].model,logicalProcessors:os.cpus().length,totalMemory:os.totalmem(),browserMode:'Linux headless Chromium, SwiftShader software WebGL',viewport:{width:640,height:480}},
 url:base,productionSnapshot:site,copiedFileRecord:copyReport,copiedFileCount:Object.keys(copiedHashes).length,
 rows:[],requests:[],outsideRequests:[],errors:[],httpFailures:[],requestFailures:[],cleanup:{browserClosed:false,serverClosed:false}};
let server,browser,page,cdp;
const delay=ms=>new Promise(r=>setTimeout(r,ms));
async function sample(){
 return page.evaluate(()=>({mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,state:__kao.state,
  resources:{...__kao.resources},audio:__kao.audio,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents,
  music:__kao.music,heap:performance.memory?{used:performance.memory.usedJSHeapSize,total:performance.memory.totalJSHeapSize}:null}));
}
async function metrics(){
 const [{metrics},dom]=await Promise.all([cdp.send('Performance.getMetrics'),cdp.send('Memory.getDOMCounters')]);
 return {values:Object.fromEntries(metrics.map(m=>[m.name,m.value])),dom};
}
const quantile=(sorted,p)=>sorted[Math.min(sorted.length-1,Math.floor(sorted.length*p))];
try{
 server=spawn('python3',['-m','http.server','4182','--bind','127.0.0.1','--directory',path.join(work,'www')],{stdio:'ignore'});
 for(let i=0;i<100;i++){assert(server.exitCode===null,'Owned static server exited');try{if((await fetch(base)).ok)break;}catch{}await delay(50);}
 assert.equal(sha(Buffer.from(await(await fetch(base+`assets/${bundle}`)).arrayBuffer())),report.bundleSha256);
 browser=await chromium.launch({executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();
 const context=await browser.newContext({viewport:report.environment.viewport});page=await context.newPage();
 await page.route('**/*',route=>{
  const url=route.request().url();
  if(url.startsWith(base)||/^(?:data|blob):/.test(url))return route.continue();
  report.outsideRequests.push(url);return route.abort('blockedbyclient');
 });
 page.on('request',r=>report.requests.push(r.url()));
 page.on('pageerror',e=>report.errors.push(String(e.stack||e)));
 page.on('response',r=>{if(r.status()>=400)report.httpFailures.push({url:r.url(),status:r.status()});});
 page.on('requestfailed',r=>report.requestFailures.push({url:r.url(),error:r.failure()?.errorText}));
 await page.goto(base);assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 report.loadedBundle=await page.locator('script[type=module][src]').getAttribute('src');
 assert.equal(new URL(report.loadedBundle,base).href,base+`assets/${bundle}`);
 await page.locator('#begin').click();
 await page.waitForFunction(()=>__kao.mode==='intro',null,{timeout:45000});
 await page.keyboard.press('Escape');
 await page.locator('[data-menu=new]').click();await page.locator('[data-difficulty=normal]').click();
 cdp=await context.newCDPSession(page);await cdp.send('Performance.enable');
 report.output=await page.evaluate(()=>{const g=document.querySelector('#view').getContext('webgl2'),d=g.getExtension('WEBGL_debug_renderer_info');return {userAgent:navigator.userAgent,renderer:d?g.getParameter(d.UNMASKED_RENDERER_WEBGL):g.getParameter(g.RENDERER),colorBits:[g.RED_BITS,g.GREEN_BITS,g.BLUE_BITS].map(p=>g.getParameter(p)),sampleRate:__kao.outputSampleRate,dimensions:__kao.dimensions};});
 assert.deepEqual(report.output.colorBits,[8,8,8]);
 for(let cycle=0;cycle<report.criteria.cycles;cycle++){
  const started=Date.now();
  await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.tick>=300&&__kao.state.animation==='stop'&&!__kao.lifecycle.suspended&&document.querySelector('#loading').hidden,null,{timeout:30000});
  const row={cycle,readyWaitMilliseconds:Date.now()-started,entry:await sample()};report.rows.push(row);
  assert.equal(row.entry.scene,'level.01');assert.equal(row.entry.state.health,100);assert.equal(row.entry.audio.owners,1);
  row.performanceBefore=await metrics();
  const frames=await page.evaluate(milliseconds=>new Promise(resolve=>{const times=[],ticks=[],start=performance.now();let previous=start;function frame(now){times.push(now-previous);ticks.push(__kao.tick);previous=now;if(now-start>=milliseconds)resolve({elapsed:now-start,times,ticks});else requestAnimationFrame(frame);}requestAnimationFrame(frame);}),report.criteria.activeSampleMilliseconds);
  row.performanceAfter=await metrics();
  const sorted=frames.times.slice(1).sort((a,b)=>a-b);
  row.frames={count:frames.times.length,elapsedMilliseconds:frames.elapsed,averageFps:frames.times.length*1000/frames.elapsed,p50Milliseconds:quantile(sorted,.5),p95Milliseconds:quantile(sorted,.95),maxMilliseconds:Math.max(...sorted),firstTick:frames.ticks[0],lastTick:frames.ticks.at(-1),intervals:frames.times};
  row.activeEnd=await sample();assert.equal(row.activeEnd.state.health,100);assert.equal(row.activeEnd.state.fallTicks,0);assert.deepEqual(row.activeEnd.pending,[]);assert.deepEqual(row.activeEnd.unsupported,[]);
  await page.locator('#pause-button').click();await page.waitForFunction(()=>__kao.mode==='paused');
  await page.locator('#back-map').click();await page.waitForFunction(()=>__kao.mode==='worldmap');
  row.immediateDisposal=await sample();
  assert.deepEqual(row.immediateDisposal.resources,{geometries:0,textures:0});
  assert.equal(row.immediateDisposal.audio.owners,0);assert.equal(row.immediateDisposal.audio.emitters,0);
  await page.waitForFunction(()=>__kao.audio.state==='running'&&__kao.audio.voices===0&&__kao.audio.physical===0,null,{timeout:report.criteria.audioSettlementMilliseconds});
  row.settled=await sample();row.naturalMetrics=await metrics();
  await cdp.send('HeapProfiler.collectGarbage');
  row.postGcMetrics=await metrics();
  console.log(JSON.stringify({cycle,resources:row.settled.resources,audio:row.settled.audio,postGcHeap:row.postGcMetrics.values.JSHeapUsedSize,dom:row.postGcMetrics.dom,fps:row.frames.averageFps}));
  if(cycle<report.criteria.cycles-1)await page.getByRole('button',{name:'Start LEVEL.01',exact:true}).click();
 }
 const warm=report.rows.slice(report.criteria.warmupCycles),heaps=warm.map(r=>r.postGcMetrics.values.JSHeapUsedSize),median=quantile([...heaps].sort((a,b)=>a-b),.5);
 const range=Math.max(...heaps)-Math.min(...heaps),mean=heaps.reduce((a,b)=>a+b,0)/heaps.length,mid=(heaps.length-1)/2;
 const slope=heaps.reduce((a,v,i)=>a+(i-mid)*(v-mean),0)/heaps.reduce((a,v,i)=>a+(i-mid)**2,0);
 const span=key=>Math.max(...warm.map(r=>r.postGcMetrics.dom[key]))-Math.min(...warm.map(r=>r.postGcMetrics.dom[key]));
 report.assessment={warmHeapRange:range,warmHeapSlopePerCycle:slope,warmHeapMedian:median,domNodeRange:span('nodes'),listenerRange:span('jsEventListeners'),audioBufferCounts:report.rows.map(r=>r.settled.audio.buffers)};
 assert(range<=Math.max(2*1024*1024,median*.1),'Post-GC warm heap range exceeds declared bound');
 assert(slope<=report.criteria.postGcHeapSlopeBytesPerCycle,'Post-GC warm heap increases beyond declared slope');
 assert(span('nodes')<=report.criteria.postGcDomNodeRange,'DOM node count grows beyond declared bound');
 assert(span('jsEventListeners')<=report.criteria.postGcListenerRange,'DOM listener count grows beyond declared bound');
 assert.equal(new Set(report.assessment.audioBufferCounts).size,1,'Repeated identical scene grows decoded buffer cache');
 // The ordinary loop replaces Level1 track1 with map track101 and back.
 // Replaced HTMLMedia fetches are cancellations, not failed asset responses.
 // Retain each event and allow only the four tracks actually used by this flow.
 report.unexpectedRequestFailures=report.requestFailures.filter(r=>!(r.error==='net::ERR_ABORTED'&&/\/assets\/(?:audio\/waves\.win\/stracks\/(?:1|80|100|101)\.adp\.wav|.*(?:x-ray|tate).*\.mp4)$/.test(r.url)));
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);assert.deepEqual(report.outsideRequests,[]);assert.deepEqual(report.unexpectedRequestFailures,[]);
 await page.screenshot({path:`evidence/browser/${tag}-map.png`});
 assert.equal(sha(await fs.readFile(path.join(site,`assets/${bundle}`))),report.bundleSha256);
 report.passed=true;
}catch(e){report.passed=false;report.failure=String(e.stack||e);process.exitCode=1;if(page)report.failureState=await sample().catch(()=>null);}
finally{
 await cdp?.detach().catch(()=>{});
 if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}
 if(server&&server.exitCode===null){server.kill('SIGTERM');await Promise.race([new Promise(r=>server.once('exit',r)),delay(2000)]);}
 report.cleanup.serverClosed=server?.exitCode!==null||server?.signalCode!==null;
 report.finishedAt=new Date().toISOString();report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 report.uniqueRequests=[...new Set(report.requests)];delete report.requests;
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,cycles:report.rows.length,assessment:report.assessment,failure:report.failure,cleanup:report.cleanup}));
}
