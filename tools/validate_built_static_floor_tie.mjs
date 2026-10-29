/** PD024: ordinary menu startup and one artificial, read-only production floor query.
 * Usage: node tools/validate_built_static_floor_tie.mjs index-HASH.js unique-tag [port]
 * This tool consumes an existing dist; it never builds or replaces scene data.
 */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';

const [bundle,tag,portText='4191']=process.argv.slice(2),port=Number(portText);
const sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
assert(/^index-[\w-]+\.js$/.test(bundle??''),'Expected existing index-HASH.js bundle');
assert(/^[a-z0-9-]+$/.test(tag??''),'Expected unique lowercase evidence tag');
assert(Number.isInteger(port)&&port>=1024&&port<=65535,'Invalid local port');
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`;
for(const path of[output,screenshot])try{await fs.access(path);throw Error('Existing evidence: '+path);}catch(error){if(error.code!=='ENOENT')throw error;}
const indexBytes=await fs.readFile('dist/index.html');
assert(indexBytes.toString('utf8').includes(`/assets/${bundle}`));
const referencePath='evidence/native/static-floor-tie-dispatch-comparison-20261026.json';
const referenceBytes=await fs.readFile(referencePath),reference=JSON.parse(referenceBytes);
const originalPath='evidence/native/static-floor-tie-dispatch-original-20261026.json';
assert.equal(sha(await fs.readFile(originalPath)),reference.inputs[originalPath]);
const scenePath='dist/assets/scenes/menu.json',sceneBytes=await fs.readFile(scenePath);
assert.equal(sha(sceneBytes),reference.inputs['public/assets/scenes/menu.json']);
const bundlePath=`dist/assets/${bundle}`,bundleSha256=sha(await fs.readFile(bundlePath));
const report={
 schema:1,
 scope:'Fresh isolated Chromium profile starts the existing production build normally, skips startup movies through ordinary controls, and reaches the unchanged menu. A read-only debugger call asks the actual scene.collisionWorld.floorAt one artificial query at the retained original point. Normal owner categories, scripts and menu updates remain active. No world, asset response, scene, player or save is replaced or modified by the harness. This checks built integration and returned fields, not an observed authored caller, live visual symptom or campaign progression.',
 bundle,bundleSha256,indexSha256:sha(indexBytes),port,
 reference:{path:referencePath,sha256:sha(referenceBytes),originalPath,originalSha256:reference.inputs[originalPath],position:reference.position,options:reference.options,expected:reference.originalPrepared},
 scene:{path:scenePath,sha256:sha(sceneBytes)},
 errors:[],consoleErrors:[],httpFailures:[],requestFailures:[],responses:[],cleanup:{}
};
let server,browser,page,cdp;
try{
 server=await preview({configFile:false,build:{outDir:'dist'},preview:{host:'127.0.0.1',port,strictPort:true}});
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();
 page=await browser.newPage({viewport:{width:640,height:480}});
 page.on('pageerror',error=>report.errors.push(String(error.stack||error)));
 page.on('console',message=>{if(message.type()==='error')report.consoleErrors.push(message.text());});
 page.on('response',response=>{
  const row={url:response.url(),status:response.status(),resourceType:response.request().resourceType()};
  report.responses.push(row);if(row.status>=400)report.httpFailures.push(row);
 });
 page.on('requestfailed',request=>report.requestFailures.push({url:request.url(),resourceType:request.resourceType(),failure:request.failure()}));
 const bundleResponsePromise=page.waitForResponse(response=>new URL(response.url()).pathname===`/assets/${bundle}`);
 await page.goto(`http://127.0.0.1:${port}/`);
 assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 const bundleResponse=await bundleResponsePromise;
 assert.equal(bundleResponse.status(),200);report.servedBundleSha256=sha(await bundleResponse.body());
 assert.equal(report.servedBundleSha256,bundleSha256);
 await page.locator('#begin').click();
 await page.waitForFunction(()=>document.querySelector('#movie').src.endsWith('/x-ray.mp4'));
 for(const next of['tate.mp4','intro']){
  await page.keyboard.down('KeyE');
  try{await page.waitForFunction(next=>next==='intro'?['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden:document.querySelector('#movie').src.endsWith('/'+next),next,{timeout:45000});}
  finally{await page.keyboard.up('KeyE');}
 }
 if(await page.evaluate(()=>__kao.mode==='paused'))await page.locator('#resume').click();
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.waitForFunction(()=>__kao.mode==='menu'&&__kao.scene==='menu'&&__kao.tick>=200&&document.querySelector('#loading').hidden,null,{timeout:45000});
 // Two render frames after the settling threshold; no simulation state write.
 await page.evaluate(()=>new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve))));
 cdp=await page.context().newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 if(getter.exceptionDetails)throw Error(JSON.stringify(getter.exceptionDetails));
 const sceneName=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];assert(sceneName,'Scene getter closure name unavailable');
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopesId=properties.internalProperties.find(property=>property.name==='[[Scopes]]')?.value.objectId;assert(scopesId);
 const scopes=await cdp.send('Runtime.getProperties',{objectId:scopesId});
 let sceneId;
 for(const scope of scopes.result.filter(property=>property.value?.objectId)){
  const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
  sceneId=variables.result.find(variable=>variable.name===sceneName)?.value?.objectId;if(sceneId)break;
 }
 assert(sceneId,'Actual scene object unavailable');
 const result=await cdp.send('Runtime.callFunctionOn',{
  objectId:sceneId,
  functionDeclaration:`function(position,options){
   const storage=()=>Object.fromEntries(Object.keys(localStorage).sort().map(key=>[key,localStorage.getItem(key)]));
   const before={state:__kao.state,storage:storage()};
   const floor=this.collisionWorld.floorAt(position,options);
   const after={state:__kao.state,storage:storage()};
   return {scene:this.id,mode:__kao.mode,tick:__kao.tick,floor,before,after,
    loadedCategories:{static:this.data.collisions.filter(part=>part.kind==='static').length,moving:this.data.collisions.filter(part=>part.kind==='moving').length,pushable:this.data.collisions.filter(part=>part.kind==='pushable').length,proxies:this.data.proxies.length},
    dynamicCollisionBuckets:this.collisionWorld.dynamicParts.size,scriptNames:Object.keys(this.data.scripts||{}),
    missing:__kao.missingModels,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};
  }`,
  arguments:[{value:reference.position},{value:reference.options}],returnByValue:true
 });
 if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));
 report.observed=result.result.value;
 assert.equal(report.observed.scene,'menu');assert.equal(report.observed.mode,'menu');assert(report.observed.tick>=200);
 assert(report.observed.floor,'Production floor query returned no hit');
 report.actualPublicFields=Object.fromEntries(Object.keys(reference.originalPrepared).map(key=>[key,report.observed.floor[key]]));
 assert.deepEqual(report.actualPublicFields,reference.originalPrepared);
 assert.deepEqual(report.observed.before,report.observed.after,'Read-only floor query changed player or local storage');
 assert.deepEqual(report.observed.missing,[]);assert.deepEqual(report.observed.pending,[]);assert.deepEqual(report.observed.unsupported,[]);
 assert.equal(await page.evaluate(()=>__kao.mode),'menu');
 await page.screenshot({path:screenshot});report.screenshot={path:screenshot,sha256:sha(await fs.readFile(screenshot))};
 report.screenshotState=await page.evaluate(()=>({scene:__kao.scene,mode:__kao.mode,tick:__kao.tick}));
 assert.equal(report.screenshotState.scene,'menu');assert.equal(report.screenshotState.mode,'menu');assert(report.screenshotState.tick>=200);
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.consoleErrors,[]);assert.deepEqual(report.httpFailures,[]);
 // Ordinary movie skips replace HTMLMedia sources. main.playIntro/mainMenu
 // select music through Audio.playMusic, which pauses/replaces its HTMLAudio
 // source. The retained PD022 ordinary startup/inspection run recorded only
 // these two music paths as ERR_ABORTED (80 intro,100 menu). Keep the exact
 // paths and media/abort gates; no generic audio or network failure allowance.
 report.expectedMovieCancellations=report.requestFailures.filter(row=>row.resourceType==='media'&&row.failure?.errorText==='net::ERR_ABORTED'&&/\/(x-ray|tate)\.mp4(?:\?|$)/.test(row.url));
 const startupMusicPaths=new Set(['/assets/audio/waves.win/stracks/80.adp.wav','/assets/audio/waves.win/stracks/100.adp.wav']);
 report.expectedStartupMusicCancellations=report.requestFailures.filter(row=>{
  const url=new URL(row.url);
  return row.resourceType==='media'&&row.failure?.errorText==='net::ERR_ABORTED'&&url.origin===`http://127.0.0.1:${port}`&&startupMusicPaths.has(url.pathname);
 });
 report.cancellationPolicy='Raw failures are retained. Only media ERR_ABORTED for skipped x-ray/tate videos or the two exact local startup music paths80/100 are classified as expected. Audio.playMusic pauses/replaces HTMLAudio sources during ordinary scene changes; the prior PD022 normal startup/inspection run retained these cancellations. This run remains in menu and does not force a music change or cancel a request.';
 report.unexpectedRequestFailures=report.requestFailures.filter(row=>!report.expectedMovieCancellations.includes(row)&&!report.expectedStartupMusicCancellations.includes(row));
 assert.deepEqual(report.unexpectedRequestFailures,[]);
 assert.equal(sha(await fs.readFile(bundlePath)),bundleSha256);assert.equal(sha(await fs.readFile(scenePath)),report.scene.sha256);
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 const cleanupError=(kind,error)=>{report.cleanup[`${kind}Error`]=String(error.stack||error);report.passed=false;process.exitCode=1;};
 if(cdp)try{await cdp.detach();report.cleanup.debuggerDetached=true;}catch(error){cleanupError('debugger',error);}
 if(browser)try{await browser.close();report.cleanup.browserClosed=!browser.isConnected();}catch(error){cleanupError('browser',error);}
 if(server)try{await new Promise((resolve,reject)=>server.httpServer.close(error=>error?reject(error):resolve()));report.cleanup.serverClosed=!server.httpServer.listening;}catch(error){cleanupError('server',error);}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,actualPublicFields:report.actualPublicFields,failure:report.failure,cleanup:report.cleanup}));
}
