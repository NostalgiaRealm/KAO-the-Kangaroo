/** PD018: ordinary Level1 startup, unchanged scene and fresh temporary profile. */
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
const scenePath='dist/assets/scenes/level.01.json',sceneBytes=await fs.readFile(scenePath),sceneData=JSON.parse(sceneBytes);
const placement=sceneData.proxies.find(p=>p.name.toLowerCase()==='maxobj14');assert(placement);assert.equal(placement.flags&0x100000,0);
assert(sceneData.scripts.prog_ini.toLowerCase().includes('a_maxobj14.vplay'));
const report={scope:'Fresh isolated Chromium profile enters unchanged Level1 via ordinary New Game Normal. Read-only debugger snapshots inspect the raw-flag-clear original MAXOBJ14 actor and collision pose while its authored vPlay runs. No scene response, asset, script, player state or save is replaced. This verifies loader/consumer integration, not earned campaign progression or native pixel identity.',bundle,bundleSha256:sha(await fs.readFile(`dist/assets/${bundle}`)),scene:{path:scenePath,sha256:sha(sceneBytes)},owner:{name:placement.name,id:placement.sourceOffset,rawFlags:placement.flags,runtimeFlags:placement.flags|0x100000},errors:[],httpFailures:[],requestFailures:[],cleanup:{}};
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
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.tick>=20&&document.querySelector('#loading').hidden,null,{timeout:30000});
 cdp=await page.context().newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const sceneName=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];assert(sceneName);
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopes=await cdp.send('Runtime.getProperties',{objectId:properties.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 let sceneId;for(const scope of scopes.result.filter(p=>p.value?.objectId)){const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});sceneId=vars.result.find(v=>v.name===sceneName)?.value?.objectId;if(sceneId)break;}assert(sceneId);
 const observe=async()=>{
  const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,functionDeclaration:`function(){const a=this.proxyActors.get('maxobj14'),c=this.proxyColliders.get(${placement.sourceOffset}).collider;return {tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,flags:a.flags,rawFlags:c.placement.flags,frame:a.frame,frameCount:a.animation.motion.frameCount,playing:a.playing,reverse:a.reverse,poseTick:this.events.poseTick,pose:{sourceFrame:c.pose.sourceFrame,targetFrame:c.pose.targetFrame,weight:c.pose.weight,flags:c.pose.flags},positions:Array.from(c.part.positions),missing:__kao.missingModels,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};}`,returnByValue:true});
  if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));return result.result.value;
 };
 report.samples=[];const deadline=Date.now()+4000;
 while(Date.now()<deadline){const row=await observe();report.samples.push(row);assert.equal(row.mode,'playing');assert.equal(row.scene,'level.01');if(report.samples.length>=40)break;await page.waitForTimeout(8);}
 await page.getByRole('button',{name:'Pause',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='paused');
 report.after=await observe();assert(report.samples.length>=12);
 for(const row of report.samples){
  assert.equal(row.flags,report.owner.runtimeFlags);assert.equal(row.pose.flags,report.owner.runtimeFlags);assert.equal(row.rawFlags,placement.flags);
  assert.equal(row.playing,true);assert.equal(row.pose.weight,(row.poseTick&3)/4);assert.equal(row.pose.sourceFrame,row.frame);
  assert.equal(row.reverse,false);assert.equal(row.pose.targetFrame,Math.min(row.pose.sourceFrame+1,row.frameCount-1));assert.equal(row.positions.length>0,true);
  assert.deepEqual(row.missing,[]);assert.deepEqual(row.pending,[]);assert.deepEqual(row.unsupported,[]);
 }
 const weights=[...new Set(report.samples.map(row=>row.pose.weight))].sort();assert(weights.length>=3,'Insufficient fractional pose coverage');assert(weights.some(weight=>weight>0));
 const pair=report.samples.flatMap((a,i)=>report.samples.slice(i+1).filter(b=>a.frame===b.frame&&a.pose.weight!==b.pose.weight).map(b=>[a,b])).find(([a,b])=>a.positions.some((value,i)=>value!==b.positions[i]));
 assert(pair,'No within-key collision motion observed');report.integration={weights,withinKeyMotion:{frame:pair[0].frame,from:pair[0].pose.weight,to:pair[1].pose.weight,changedComponents:pair[0].positions.filter((value,i)=>value!==pair[1].positions[i]).length}};
 await page.screenshot({path:screenshot});report.screenshot=screenshot;
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);assert.equal(sha(await fs.readFile(`dist/assets/${bundle}`)),report.bundleSha256);
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 await cdp?.detach().catch(()=>{});if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}if(server){await new Promise(resolve=>server.httpServer.close(resolve));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,integration:report.integration,failure:report.failure,cleanup:report.cleanup}));
}
