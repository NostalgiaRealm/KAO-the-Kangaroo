/** PD013 isolated diagnostic response: shipped bridge, production player. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';

const [bundle,tag]=process.argv.slice(2),sha=b=>crypto.createHash('sha256').update(b).digest('hex');
assert(/^index-[\w-]+\.js$/.test(bundle??''));assert(/^[a-z0-9-]+$/.test(tag??''));
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`;
for(const p of[output,screenshot])try{await fs.access(p);throw Error('Existing evidence: '+p);}catch(e){if(e.code!=='ENOENT')throw e;}
assert((await fs.readFile('dist/index.html','utf8')).includes(`/assets/${bundle}`));
const nativePath='evidence/native/proxy-support-carry-review-20261026.json',nativeBytes=await fs.readFile(nativePath),native=JSON.parse(nativeBytes),c=native.cases.find(c=>c.name==='kladka_1'&&c.newFrame===1);
const sourcePath='dist/assets/scenes/level.08.json',sourceBytes=await fs.readFile(sourcePath),source=JSON.parse(sourceBytes);
assert.equal(sha(sourceBytes),native.inputs['public/assets/scenes/level.08.json']);
const owner=source.proxies.find(p=>p.sourceOffset===c.placement.sourceOffset);assert(owner);
const fixture=structuredClone(source);fixture.id='level.01';fixture.proxies=[structuredClone(owner)];
for(const key of['meshes','collisions','motionObjects','zones','bonuses','billboards','soundObjects','ambientSamples','worldObjects','enemies'])fixture[key]=[];
fixture.objectStates=fixture.objectStates.filter(o=>o.id===owner.sourceOffset);
fixture.spawn={...fixture.spawn,position:c.start,rotationRaw:[0,c.startYaw,0]};
fixture.scripts=Object.fromEntries(Object.keys(fixture.scripts).map(k=>[k,'']));
fixture.scripts.prog_ini=`a_${owner.name}.vPlay(0,0)\na_${owner.name}.vPause(T)\na_${owner.name}.vPause(F):100\n`;
fixture.scripts.bonus='MaxBonuses = 0\n';fixture.config={...fixture.config,'sea.enable':'0'};
const response=JSON.stringify(fixture),report={scope:'Fresh isolated browser and temporary profile. Only the Level1 HTTP scene response is replaced with the unchanged shipped Level8 rotating bridge, its owner state and native floor-centroid spawn; a test script pauses its first key until tick400. Production scene/animation/collision/player code then carries an idle player. No campaign, current save, native live run or whole-level traversal claim.',bundle,bundleSha256:sha(await fs.readFile(`dist/assets/${bundle}`)),native:{path:nativePath,sha256:sha(nativeBytes)},fixture:{sourcePath,sourceSha256:sha(sourceBytes),responseSha256:sha(response),owner:owner.sourceOffset,model:owner.model,spawn:fixture.spawn,script:fixture.scripts.prog_ini},errors:[],httpFailures:[],requestFailures:[],cleanup:{}};
let server,browser,page,cdp;
try{
 server=await preview({configFile:false,build:{outDir:'dist'},preview:{host:'127.0.0.1',port:4191,strictPort:true}});
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();page=await browser.newPage({viewport:{width:640,height:480}});
 page.on('pageerror',e=>report.errors.push(String(e.stack||e)));page.on('response',r=>{if(r.status()>=400)report.httpFailures.push({url:r.url(),status:r.status()});});page.on('requestfailed',r=>report.requestFailures.push({url:r.url(),failure:r.failure()}));
 await page.route('**/assets/scenes/level.01.json',route=>route.fulfill({status:200,contentType:'application/json',body:response}));
 await page.goto('http://127.0.0.1:4191/');assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 await page.locator('#begin').click();await page.waitForFunction(()=>document.querySelector('#movie').src.endsWith('/x-ray.mp4'));
 for(const next of['tate.mp4','intro']){
  await page.keyboard.down('KeyE');await page.waitForFunction(next=>next==='intro'?['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden:document.querySelector('#movie').src.endsWith('/'+next),next,{timeout:45000});await page.keyboard.up('KeyE');
 }
 if(await page.evaluate(()=>__kao.mode==='paused'))await page.locator('#resume').click();
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.state?.animation==='stop'&&__kao.tick>=280&&document.querySelector('#loading').hidden,null,{timeout:30000});
 await page.getByRole('button',{name:'Pause',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='paused');
 cdp=await page.context().newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"}),sceneName=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];assert(sceneName);
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId}),scopes=await cdp.send('Runtime.getProperties',{objectId:properties.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 let sceneId;for(const scope of scopes.result.filter(p=>p.value?.objectId)){const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});sceneId=vars.result.find(v=>v.name===sceneName)?.value?.objectId;if(sceneId)break;}assert(sceneId);
 const observe=async()=>{const r=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,functionDeclaration:`function(){const p=this.events.player,a=this.proxyActors.get(${JSON.stringify(owner.name)});return {tick:__kao.tick,mode:__kao.mode,state:__kao.state,grounded:p.grounded,groundObject:p.groundObject,frame:a.frame,playing:a.playing,poseTick:this.events.poseTick,support:p.support.capture(),position:{...p.position},yaw:p.yawUnits,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};}`,returnByValue:true});if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));return r.result.value;};
 report.before=await observe();assert(report.before.tick<400,'Fixture did not pause before scripted motion');assert.equal(report.before.groundObject,owner.sourceOffset);assert.equal(report.before.support.owner,owner.sourceOffset);assert.equal(report.before.frame,0);
 await page.locator('#resume').click();report.samples=[];const deadline=Date.now()+10000;
 while(Date.now()<deadline){const row=await observe();report.samples.push(row);if(row.mode!=='playing'||row.state.health<=0||row.state.fallTicks)throw Error('Diagnostic support run interrupted');if(row.tick>=480)break;await page.waitForTimeout(16);}
 await page.getByRole('button',{name:'Pause',exact:true}).click();report.after=await observe();assert(report.after.tick>=480);
 const moving=report.samples.filter(r=>r.tick>=404&&r.tick<=480);assert(moving.length>=8);assert(moving.every(r=>r.grounded&&r.groundObject===owner.sourceOffset&&r.support.owner===owner.sourceOffset));
 const first=moving[0],last=moving.at(-1),moved=Math.hypot(last.position.x-first.position.x,last.position.z-first.position.z),yawDelta=((last.yaw-first.yaw+32768)&65535)-32768;
 assert(moved>5,'No lateral carry');assert(Math.abs(yawDelta)>300,'No heading carry');
 const span=first.support.local.map((_,i)=>Math.max(...moving.map(r=>r.support.local[i]))-Math.min(...moving.map(r=>r.support.local[i])));assert(span.every(v=>v<.05),'Cached support anchor drift');
 assert(moving.every(r=>r.state.health===100&&r.state.fallTicks===0&&!r.pending.length&&!r.unsupported.length));
 report.ordinarySupport={samples:moving.length,moved,yawDelta,anchorSpan:span,firstTick:first.tick,lastTick:last.tick};
 await page.screenshot({path:screenshot});report.screenshot=screenshot;
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);assert.equal(sha(await fs.readFile(`dist/assets/${bundle}`)),report.bundleSha256);
 report.passed=true;
}catch(e){report.passed=false;report.failure=String(e.stack||e);process.exitCode=1;}
finally{
 await cdp?.detach().catch(()=>{});if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}if(server){await new Promise(resolve=>server.httpServer.close(resolve));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,passed:report.passed,ordinarySupport:report.ordinarySupport,failure:report.failure,cleanup:report.cleanup}));
}
