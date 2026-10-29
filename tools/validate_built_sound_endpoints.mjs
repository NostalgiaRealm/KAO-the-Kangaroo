/** PD022: unchanged Level3 inspection and read-only production audio-cache observation. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';

const [bundle,tag]=process.argv.slice(2),sha=b=>crypto.createHash('sha256').update(b).digest('hex');
assert(/^index-[\w-]+\.js$/.test(bundle??''));assert(/^[a-z0-9-]+$/.test(tag??''));
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`;
for(const path of[output,screenshot])try{await fs.access(path);throw Error('Existing evidence: '+path);}catch(error){if(error.code!=='ENOENT')throw error;}
assert((await fs.readFile('dist/index.html','utf8')).includes(`/assets/${bundle}`));
const fixturePath='evidence/native/proxy-sound-endpoints-comparison-20261026.json',fixtureBytes=await fs.readFile(fixturePath);
const reference=JSON.parse(fixtureBytes).actual.find(row=>row.scene==='level.03'&&row.name==='tasciag1');assert(reference);
const scenePath='dist/assets/scenes/level.03.json',sceneBytes=await fs.readFile(scenePath),sceneData=JSON.parse(sceneBytes);
const report={scope:'Fresh isolated Chromium profile uses the normal asset-inspection interface to load unchanged Level3. Read-only debugger observation compares the production audio cache initial box with a retained original callback endpoint. No scene, script, player state or save is injected. This checks constructor/placement integration, not an initial audible cue, waveform or campaign progression.',bundle,bundleSha256:sha(await fs.readFile(`dist/assets/${bundle}`)),reference:{path:fixturePath,sha256:sha(fixtureBytes),source:reference.source,sourceCase:reference.sourceCase,expected:reference.expected,midpoint:reference.expectedRawMidpoint},scene:{path:scenePath,sha256:sha(sceneBytes)},errors:[],httpFailures:[],requestFailures:[],cleanup:{}};
let server,browser,page,cdp;
try{
 server=await preview({configFile:false,build:{outDir:'dist'},preview:{host:'127.0.0.1',port:4191,strictPort:true}});
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();page=await browser.newPage({viewport:{width:640,height:480}});
 page.on('pageerror',error=>report.errors.push(String(error.stack||error)));
 page.on('response',response=>{if(response.status()>=400)report.httpFailures.push({url:response.url(),status:response.status()});});
 page.on('requestfailed',request=>report.requestFailures.push({url:request.url(),failure:request.failure()}));
 await page.goto('http://127.0.0.1:4191/');assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 await page.locator('#begin').click();await page.waitForFunction(()=>document.querySelector('#movie').src.endsWith('/x-ray.mp4'));
 for(const next of['tate.mp4','intro']){
  await page.keyboard.down('KeyE');await page.waitForFunction(next=>next==='intro'?['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden:document.querySelector('#movie').src.endsWith('/'+next),next,{timeout:45000});await page.keyboard.up('KeyE');
 }
 if(await page.evaluate(()=>__kao.mode==='paused'))await page.locator('#resume').click();
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.waitForFunction(()=>__kao.mode==='menu');
 await page.locator('#inspection-button').click();await page.locator('#scene-list').selectOption('level.03');await page.locator('#load-scene').click();
 await page.waitForFunction(()=>__kao.mode==='inspect'&&__kao.scene==='level.03'&&document.querySelector('#loading').hidden,null,{timeout:45000});
 cdp=await page.context().newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const sceneName=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];assert(sceneName);
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopes=await cdp.send('Runtime.getProperties',{objectId:properties.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 let sceneId;for(const scope of scopes.result.filter(p=>p.value?.objectId)){const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});sceneId=vars.result.find(v=>v.name===sceneName)?.value?.objectId;if(sceneId)break;}assert(sceneId);
 const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,functionDeclaration:"function(){const name='tasciag1',bounds=this.events.proxySoundBounds.initial.get(name);return {scene:__kao.scene,mode:__kao.mode,tick:__kao.tick,initial:bounds,initialMidpoint:bounds.min.map((v,i)=>Math.fround(Math.fround(v+bounds.max[i])*.5)),current:this.events.proxySoundBounds.current.get(name),placement:this.data.proxies.find(p=>p.name.toLowerCase()===name),flags:this.proxyActors.get(name).flags,missing:__kao.missingModels,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};}",returnByValue:true});
 if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));report.observed=result.result.value;
 assert.deepEqual(report.observed.initial,reference.expected);assert.deepEqual(report.observed.initialMidpoint,reference.expectedRawMidpoint);
 assert.deepEqual(report.observed.placement,sceneData.proxies.find(p=>p.name.toLowerCase()==='tasciag1'));
 assert.deepEqual(report.observed.missing,[]);assert.deepEqual(report.observed.pending,[]);assert.deepEqual(report.observed.unsupported,[]);
 await page.locator('#inspection-button').click();await page.screenshot({path:screenshot});report.screenshot=screenshot;
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);assert.equal(sha(await fs.readFile(`dist/assets/${bundle}`)),report.bundleSha256);
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 await cdp?.detach().catch(()=>{});if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}if(server){await new Promise(resolve=>server.httpServer.close(resolve));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,initial:report.observed?.initial,failure:report.failure,cleanup:report.cleanup}));
}
