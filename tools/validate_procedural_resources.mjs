/** Focused PD012 production resource lifetime integration; no campaign. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';
const [bundle,tag]=process.argv.slice(2);
assert(/^index-[\w-]+\.js$/.test(bundle??''));assert(/^[a-z0-9-]+$/.test(tag??''));
const output=`evidence/browser/${tag}.json`,sha=b=>crypto.createHash('sha256').update(b).digest('hex');
try{await fs.access(output);throw Error('Existing evidence');}catch(e){if(e.code!=='ENOENT')throw e;}
assert((await fs.readFile('dist/index.html','utf8')).includes(bundle));
const report={scope:'Fresh isolated production browser. Ordinary startup E holds, shared procedural film resource across the natural first cut, hidden-resource retention, labeled synthetic blur pause/resume, menu resource replacement and settled screenshot. No campaign, original-device pixel identity or existing-save claim.',bundle,bundleSha256:sha(await fs.readFile(`dist/assets/${bundle}`)),startedAt:new Date().toISOString(),errors:[],httpFailures:[],cleanup:{}};
let server,browser,page;
const sample=()=>page.evaluate(()=>({mode:__kao.mode,scene:__kao.scene,tick:__kao.tick,clock:__kao.proceduralClock,resources:__kao.proceduralResources,status:document.querySelector('#status').textContent}));
try{
 server=await preview({configFile:false,build:{outDir:'dist'},preview:{host:'127.0.0.1',port:4190,strictPort:true}});
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();page=await browser.newPage({viewport:{width:640,height:480}});
 page.on('pageerror',e=>report.errors.push(String(e.stack||e)));page.on('response',r=>{if(r.status()>=400)report.httpFailures.push({url:r.url(),status:r.status()});});
 await page.goto('http://127.0.0.1:4190/');assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 await page.locator('#begin').click();await page.waitForFunction(()=>document.querySelector('#movie').src.endsWith('/x-ray.mp4'),null,{timeout:30000});
 for(const next of ['tate.mp4','intro']){
  await page.keyboard.down('KeyE');
  await page.waitForFunction(next=>next==='intro'?['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden:document.querySelector('#movie').src.endsWith('/'+next),next,{timeout:45000});
  await page.keyboard.up('KeyE');
 }
 if((await sample()).mode==='paused')await page.locator('#resume').click();
 await page.waitForFunction(()=>__kao.mode==='intro'&&__kao.tick>20);
 report.start=await sample();assert.equal(report.start.clock.phase,report.start.tick);
 assert.deepEqual(report.start.resources.map(r=>r.name),['pw-6']);
 report.frames=await page.evaluate(()=>new Promise((resolve,reject)=>{
  const start=__kao.scene,rows=[],deadline=performance.now()+40000;
  const frame=()=>{const row={scene:__kao.scene,tick:__kao.tick,mode:__kao.mode,...__kao.proceduralClock,resources:__kao.proceduralResources};rows.push(row);
   if(row.mode==='paused'||row.mode==='gate')return reject(Error('Interrupted film: '+document.querySelector('#status').textContent));
   if(row.scene!==start&&row.tick>30)return resolve(rows);
   if(performance.now()>deadline)return reject(Error('Natural film cut timed out'));requestAnimationFrame(frame);
  };frame();
 }));
 assert.equal(new Set(report.frames.map(r=>r.scene)).size,2);
 for(const frame of report.frames)assert.deepEqual(frame.resources.map(r=>r.name),['pw-6'],'Shared film resource was replaced or duplicated');
 report.hiddenStart=await sample();
 assert(report.hiddenStart.scene.endsWith('intro-2a'));
 assert.equal(report.hiddenStart.resources[0].active,false);
 assert.equal(report.hiddenStart.resources[0].dirty,false);
 await page.waitForFunction(tick=>__kao.tick>tick+24,report.hiddenStart.tick);
 report.hiddenEnd=await sample();
 assert.deepEqual(report.hiddenEnd.resources,report.hiddenStart.resources,'Hidden film resource continued refreshing');
 for(let i=1;i<report.frames.length;i++){
  const a=report.frames[i-1],b=report.frames[i];assert(b.cadence>=a.cadence,'Film cut reset procedural cadence');
  assert.equal((b.phase-a.phase+65536)&65535,(b.cadence-a.cadence)&65535);
  if(a.scene===b.scene)assert.equal(b.cadence-a.cadence,b.tick-a.tick);
  assert.equal(b.samplePhase,(Math.floor(b.cadence/8)*8)&65535);
 }
 await page.evaluate(()=>window.dispatchEvent(new Event('blur')));await page.waitForFunction(()=>__kao.mode==='paused');
 report.paused=await sample();await page.waitForTimeout(400);report.pausedEnd=await sample();assert.deepEqual(report.pausedEnd,report.paused);
 await page.locator('#resume').click();await page.waitForFunction(tick=>__kao.tick>tick+12,report.paused.tick);report.resumed=await sample();
 assert.equal(report.resumed.clock.cadence-report.paused.clock.cadence,report.resumed.tick-report.paused.tick);
 report.beforeMenu=await sample();await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='menu'&&document.querySelector('#loading').hidden);
 report.menu=await sample();assert(report.menu.clock.phase>0);assert(report.menu.clock.cadence<report.beforeMenu.clock.cadence);
 assert.equal(report.menu.clock.phase-report.menu.clock.cadence>=report.beforeMenu.clock.phase,true,'Resource load lost retained phase');
 assert.equal(report.menu.clock.phase-report.menu.clock.cadence<report.beforeMenu.clock.phase+32,true,'Unexpected dispatch gap during menu load');
 await page.waitForFunction(()=>__kao.mode==='menu'&&__kao.tick>200);
 report.menuEnd=await sample();assert.deepEqual(report.menuEnd.resources.map(r=>r.name),['1176']);
 assert(report.menuEnd.resources[0].uploadedPhase!==report.hiddenEnd.resources[0].uploadedPhase);
 assert.equal(report.menuEnd.clock.phase-report.menuEnd.clock.cadence,report.menu.clock.phase-report.menu.clock.cadence);
 await page.screenshot({path:`evidence/browser/${tag}.png`});
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);report.passed=true;
}catch(e){report.passed=false;report.failure=String(e.stack||e);process.exitCode=1;if(page)report.failureState=await sample().catch(()=>null);}
finally{
 if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}
 if(server){await new Promise(r=>server.httpServer.close(r));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.finishedAt=new Date().toISOString();report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,failure:report.failure,cleanup:report.cleanup}));
}
