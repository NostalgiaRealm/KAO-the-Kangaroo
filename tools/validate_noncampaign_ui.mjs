/** Focused isolated UI/persistence checks against frozen ooNM, never earned profiles.
 * Only Gamepad API and Storage failure boundaries are fixtures. Game state,
 * campaign bytes, clocks, engine methods and input methods are never assigned. */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {spawn} from 'node:child_process';
import {chromium,expect} from '@playwright/test';

const root=process.cwd(),bundle='index-ooNM-ht5.js',port=4186,url=`http://127.0.0.1:${port}/`;
const id=crypto.randomUUID(),label=`noncampaign-ui-ooNM-ht5-${id}`;
const work=path.join(root,'.local/reference',label),profile=path.join(work,'profile');
const output=path.join(root,'evidence/browser',label);await fs.mkdir(work,{recursive:true});await fs.mkdir(output);
const sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
const audit=JSON.parse(await fs.readFile('evidence/browser/noncampaign-ui-source-audit-ooNM-ht5.json'));
assert.equal(sha(await fs.readFile(`dist/assets/${bundle}`)),audit.bundleSha256);
assert((await fs.readFile('dist/index.html','utf8')).includes(bundle));
const report={scope:'Fresh isolated persistent Chromium profile on4186. Trusted pointer/keyboard UI; virtual standard Gamepad API and selective Storage.setItem failure fixtures. Full owned-browser process close/reopen. No earned campaign, runtime-state/clock changes or physical-device claim.',
 bundle,bundleSha256:audit.bundleSha256,profile,startedAt:new Date().toISOString(),checks:[],errors:[],missing:[],contexts:[],fixtureCalls:[],screenshots:[]};
let context,page,server,serverLog='';
const save=()=>fs.writeFile(path.join(output,'report.json'),JSON.stringify(report,null,2)+'\n');
const check=async(name,action)=>{await action();report.checks.push(name);await save();console.log(name);};
const storage=()=>page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));
const settings=async()=>JSON.parse((await storage())['kao-port-v1:settings']).data;
const capture=async name=>{await page.screenshot({path:path.join(output,name+'.png')});report.screenshots.push(name+'.png');};
async function launch(){
 context=await chromium.launchPersistentContext(profile,{executablePath:'/usr/bin/chromium-browser',headless:true,viewport:{width:960,height:720},args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 await context.addInitScript(()=>{
  window.__uiFixture={pad:{index:0,connected:true,mapping:'standard',axes:[0,0,0,0],buttons:Array.from({length:17},()=>({pressed:false,touched:false,value:0}))},failKeys:[],failures:[]};
  Object.defineProperty(navigator,'getGamepads',{value:()=>window.__uiFixture.pad.connected?[window.__uiFixture.pad]:[]});
  const original=Storage.prototype.setItem;
  Storage.prototype.setItem=function(key,value){
   if(this===localStorage&&window.__uiFixture.failKeys.includes(key)){window.__uiFixture.failures.push({key,wall:performance.now()});throw new DOMException('Isolated requested storage failure','QuotaExceededError');}
   return original.call(this,key,value);
  };
 });
 page=context.pages()[0]??await context.newPage();
 page.on('pageerror',e=>report.errors.push(e.stack??e.message));
 page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
 await page.goto(url);await page.waitForFunction(()=>window.__kao);
 assert((await page.locator('script[type=module]').getAttribute('src')).endsWith('/'+bundle));
 report.contexts.push({openedAt:new Date().toISOString(),bundle:await page.locator('script[type=module]').getAttribute('src')});
}
async function naturalMenu(){
 await page.locator('#begin').click();
 await page.waitForFunction(()=>__kao.mode==='intro'&&document.querySelector('#loading').hidden,null,{timeout:60000});
 await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
 await page.waitForFunction(()=>__kao.mode==='menu'&&__kao.transitionPresentation.mask.mode===0);
}
async function ready(selector,kind){
 await expect(page.locator(selector)).toBeVisible();
 await page.waitForFunction(({selector,kind})=>{const e=document.querySelector(selector);return !e.inert&&(!kind||e.dataset.page===kind)&&getComputedStyle(e).visibility==='visible';},{selector,kind});
 // Native page transition disables input until its final phase; inert reflects
 // that gate. One extra two-frame boundary avoids submitting edges in its RAF.
 await frames();
}
const frames=()=>page.evaluate(()=>new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve))));
async function button(index,pressed){await page.evaluate(({index,pressed})=>Object.assign(window.__uiFixture.pad.buttons[index],{pressed,touched:pressed,value:pressed?1:0}),{index,pressed});await frames();}
async function tap(index){await button(index,true);await button(index,false);}
async function failKeys(keys){await page.evaluate(keys=>{window.__uiFixture.failKeys=keys;},keys);}
async function mapMenu(){await page.locator('[data-map=menu]').click();await ready('#pause','mapPause');}
async function slots(kind){await mapMenu();await page.locator(kind==='save'?'#save-slot':'#load-slot').click();await ready('#save-slots',kind);}
async function pauseReady(){await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.tick>=300&&__kao.transitionPresentation.mask.mode===0&&__kao.transitionPresentation.fade.mode===0&&document.querySelector('#loading').hidden);}
async function ownedProcesses(){
 const pids=[];for(const name of await fs.readdir('/proc'))if(/^\d+$/.test(name)){
  const cmd=await fs.readFile(`/proc/${name}/cmdline`,'utf8').catch(()=> '');if(cmd.includes(`--user-data-dir=${profile}\0`))pids.push(Number(name));
 }return pids;
}

try{
 // Never reuse an existing server or select an existing browser/profile.
 try{await fetch(url);throw Error('Port4186 already occupied');}catch(e){if(e.message==='Port4186 already occupied')throw e;}
 server=spawn('python3',['-m','http.server',String(port),'--bind','127.0.0.1','--directory',path.join(root,'dist')],{stdio:['ignore','pipe','pipe']});
 server.stdout.on('data',b=>{serverLog+=b;});server.stderr.on('data',b=>{serverLog+=b;});
 await expect.poll(async()=>{try{return(await fetch(url)).status;}catch{return 0;}},{timeout:10000}).toBe(200);
 await launch();assert.deepEqual(await storage(),{});await naturalMenu();
 await check('virtual pad navigates original Options/Controls and adjusts native sliders',async()=>{
  await page.locator('[data-menu=options]').click();await ready('#frontend-options','options');
  await expect(page.locator('#frontend-options [data-frontend-action=customize]')).toBeFocused();await tap(0);
  await ready('#frontend-options','controls');await expect(page.locator('#frontend-options [data-frontend-action=back]')).toBeFocused();
  await tap(12);await expect(page.locator('#frontend-options [data-menu-row="14"]')).toBeFocused();
  await tap(12);await expect(page.locator('#frontend-options [data-menu-row="13"]')).toBeFocused();
  await tap(0);await page.keyboard.press('KeyJ');await expect(page.locator('#frontend-options [data-menu-row="13"]')).toHaveAttribute('aria-label',/JUMP: J$/i);
  await tap(13);await tap(13);await expect(page.locator('#frontend-options [data-frontend-action=back]')).toBeFocused();await tap(0);
  await ready('#frontend-options','options');
  await tap(13);await tap(13);const music=page.locator('#frontend-options [data-frontend-action=musicVolume]');await expect(music).toBeFocused();await tap(14);await expect(music).toHaveValue('0.99');
  await tap(13);const effects=page.locator('#frontend-options [data-frontend-action=effectsVolume]');await expect(effects).toBeFocused();await tap(14);await expect(effects).toHaveValue('0.99');
  await tap(13);const brightness=page.locator('#frontend-options [data-frontend-action=brightness]');await expect(brightness).toBeFocused();await tap(15);await expect.poll(async()=>Number(await brightness.inputValue())).toBeCloseTo(.21,4);
  await brightness.fill('0.4');await capture('native-options');await button(9,true);await expect(page.locator('#frontend-options')).not.toBeVisible();
  await page.waitForTimeout(150);assert.equal(await page.evaluate(()=>__kao.mode),'menu');await button(9,false);
  assert.equal((await settings()).brightness,.4);assert.deepEqual((await settings()).bindings.jump,['KeyJ']);
 });
 await check('settings failure is visible, leaves persisted bytes unchanged, and ordinary retry saves',async()=>{
  await page.locator('#browser-options').click();await expect(page.locator('#options')).toBeVisible();
  await page.locator('#resolution').selectOption('640x480');await page.locator('[name=renderScale]').fill('150');await page.locator('[name=masterVolume]').fill('0.73');
  const before=(await storage())['kao-port-v1:settings'];await failKeys(['kao-port-v1:settings']);
  await page.getByRole('button',{name:'Save options',exact:true}).click();await expect(page.locator('#storage-error')).toContainText('could not be saved');await expect(page.locator('#options')).toBeVisible();
  assert.equal((await storage())['kao-port-v1:settings'],before);await capture('settings-failure');
  await failKeys([]);await page.getByRole('button',{name:'Save options',exact:true}).click();await expect(page.locator('#options')).not.toBeVisible();
  assert.equal((await settings()).masterVolume,.73);assert.deepEqual(await page.evaluate(()=>[__kao.dimensions.width,__kao.dimensions.height]),[960,720]);
 });
 await page.locator('[data-menu=new]').click();await ready('#difficulty');await page.locator('[data-difficulty=normal]').click();await pauseReady();
 await check('held virtual Start pauses once, releases cleanly and disconnect leaves no forward input',async()=>{
  await button(9,true);await expect(page.locator('#pause')).toBeVisible();const paused=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state}));await page.waitForTimeout(150);assert.deepEqual(await page.evaluate(()=>({tick:__kao.tick,state:__kao.state})),paused);await button(9,false);
  await tap(9);await page.waitForFunction(()=>__kao.mode==='playing');
  await button(12,true);await page.waitForFunction(()=>__kao.state.animation==='run');
  await page.evaluate(()=>{window.__uiFixture.pad.connected=false;const event=new Event('gamepaddisconnected');Object.defineProperty(event,'gamepad',{value:window.__uiFixture.pad});window.dispatchEvent(event);});
  await page.waitForFunction(()=>__kao.state.animation==='stop');await button(12,false);
  await page.evaluate(()=>{window.__uiFixture.pad.connected=true;});await page.locator('#pause-button').click();await ready('#pause','pause');
 });
 await page.locator('#back-map').click();await page.waitForFunction(()=>__kao.mode==='worldmap');
 await check('virtual pad navigates save slots and modal Back leaves campaign storage unchanged',async()=>{
  const before=await storage();await slots('save');await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();await tap(13);await expect(page.locator('#save-slots [data-menu-row="2"]')).toBeFocused();await tap(12);await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();
  await button(9,true);await expect(page.locator('#save-slots')).not.toBeVisible();await page.waitForTimeout(150);assert.equal(await page.evaluate(()=>__kao.mode),'paused');await button(9,false);assert.deepEqual(await storage(),before);await page.locator('#resume').click();await page.waitForFunction(()=>__kao.mode==='worldmap');
  await slots('save');await tap(0);await page.waitForFunction(()=>__kao.mode==='worldmap');
 });
 await check('named-save failure stays visible and preserves Current/existing slot before ordinary retry',async()=>{
  const before=await storage();assert.equal(before['kao-port-v1:campaign:0'],before['kao-port-v1:campaign:1']);
  await slots('save');await tap(13);await expect(page.locator('#save-slots [data-menu-row="2"]')).toBeFocused();await failKeys(['kao-port-v1:campaign:2']);await tap(0);
  await expect(page.locator('#status')).toContainText('could not be saved');await expect(page.locator('#save-slots')).toBeVisible();assert.deepEqual(await storage(),before);await capture('named-save-failure');
  await failKeys([]);await tap(0);await page.waitForFunction(()=>__kao.mode==='worldmap');const after=await storage();assert.equal(after['kao-port-v1:campaign:0'],after['kao-port-v1:campaign:2']);assert.equal(after['kao-port-v1:campaign:1'],before['kao-port-v1:campaign:1']);
 });
 const persisted=await storage();report.persistedKeys=Object.keys(persisted);report.persistedHashes=Object.fromEntries(Object.entries(persisted).map(([key,value])=>[key,sha(value)]));report.fixtureCalls.push(...await page.evaluate(()=>window.__uiFixture.failures));report.beforeClose={map:await page.evaluate(()=>__kao.map),settings:await settings(),processes:await ownedProcesses()};
 assert(report.beforeClose.processes.length>0,'Ownership scan must identify the open browser before it can prove closure');
 await context.close();context=null;await expect.poll(ownedProcesses).toEqual([]);report.contexts[0].closedAt=new Date().toISOString();report.firstProcessClosed=true;await save();
 await launch();
 await check('full browser process restart preserves settings, Current and named bytes exactly',async()=>{
  assert.deepEqual(await storage(),persisted);assert.deepEqual(await settings(),report.beforeClose.settings);assert.deepEqual(await page.evaluate(()=>[__kao.dimensions.width,__kao.dimensions.height]),[960,720]);
  await naturalMenu();await page.locator('[data-menu=options]').click();await ready('#frontend-options','options');await expect(page.locator('#frontend-options [data-frontend-action=brightness]')).toHaveValue('0.4');await tap(0);await ready('#frontend-options','controls');await expect(page.locator('#frontend-options [data-menu-row="13"]')).toHaveAttribute('aria-label',/JUMP: J$/i);await button(9,true);await expect(page.locator('#frontend-options')).not.toBeVisible();await button(9,false);
  await page.locator('[data-menu=continue]').click();await page.waitForFunction(()=>__kao.mode==='worldmap');assert.deepEqual(await page.evaluate(()=>__kao.map),report.beforeClose.map);
 });
 await check('virtual pad load-slot preview/cancel is read-only and named Load restores ordinary map',async()=>{
  const before=await storage();await slots('load');await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();await tap(13);await expect(page.locator('#save-slots [data-menu-row="2"]')).toBeFocused();await capture('load-preview');assert.deepEqual(await storage(),before);
  await tap(9);await expect(page.locator('#save-slots')).not.toBeVisible();assert.deepEqual(await storage(),before);await page.locator('#resume').click();await page.waitForFunction(()=>__kao.mode==='worldmap');
  await slots('load');await tap(13);await tap(0);await page.waitForFunction(()=>__kao.mode==='worldmap');assert.deepEqual(await storage(),before);assert.deepEqual(await page.evaluate(()=>__kao.map),report.beforeClose.map);
 });
 assert.equal(report.fixtureCalls.length,2);assert.deepEqual(report.errors,[]);assert.deepEqual(report.missing,[]);report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack??error);if(page)await capture('failure').catch(()=>{});process.exitCode=1;
}finally{
 if(context){await context.close().catch(e=>{report.cleanupError=String(e);});context=null;}
 report.remainingOwnedBrowserProcesses=await ownedProcesses();
 if(server){server.kill('SIGTERM');await new Promise(resolve=>{if(server.exitCode!==null)resolve();else server.once('exit',resolve);});report.serverClosed=true;}
 await fs.writeFile(path.join(output,'server.log'),serverLog);report.finishedAt=new Date().toISOString();report.harnessSha256=sha(await fs.readFile(new URL(import.meta.url)));await save();
 console.log(JSON.stringify({output,passed:report.passed,checks:report.checks,failure:report.failure,remainingOwnedBrowserProcesses:report.remainingOwnedBrowserProcesses,serverClosed:report.serverClosed},null,2));
}
