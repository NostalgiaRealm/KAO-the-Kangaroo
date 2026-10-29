/** PD025: ordinary Level3 inspection and read-only production display wiring.
 * Usage: node tools/validate_built_proxy_display.mjs index-HASH.js unique-tag [port]
 * This tool consumes an existing dist; it never builds or replaces scene data.
 */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';
import {Object3D} from 'three';
import {selectNativeProxyPose} from '../src/proxy-animation.js';
import {poseNativeProxyWorld} from '../src/proxy-world-pose.js';
import {nativeSupportPlacement} from '../src/game/player-support.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {poseBlendedModel} from '../src/animation.js';
import {nativeModelCommandGroups} from '../src/model-draw.js';

const [bundle,tag,portText='4191']=process.argv.slice(2),port=Number(portText);
const sha=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
assert(/^index-[\w-]+\.js$/.test(bundle??''),'Expected existing index-HASH.js bundle');
assert(/^[a-z0-9-]+$/.test(tag??''),'Expected unique lowercase evidence tag');
assert(Number.isInteger(port)&&port>=1024&&port<=65535,'Invalid local port');
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`;
for(const path of[output,screenshot])try{await fs.access(path);throw Error('Existing evidence: '+path);}catch(error){if(error.code!=='ENOENT')throw error;}
const indexBytes=await fs.readFile('dist/index.html');
assert(indexBytes.toString('utf8').includes(`/assets/${bundle}`));
const referencePath='evidence/native/proxy-pose-arithmetic-original-20261026.json';
const referenceBytes=await fs.readFile(referencePath),reference=JSON.parse(referenceBytes);
const nativeCase=reference.cases.find(row=>row.scene==='level.03'&&row.name==='tasciag1');assert(nativeCase);
const scenePath='dist/assets/scenes/level.03.json',sceneBytes=await fs.readFile(scenePath),sceneData=JSON.parse(sceneBytes);
assert.equal(sha(sceneBytes),sha(await fs.readFile('public/assets/scenes/level.03.json')));
const modelPath=nativeCase.modelPath,modelBytes=await fs.readFile(modelPath),model=JSON.parse(modelBytes);
assert.equal(sha(modelBytes),reference.inputs[modelPath]);
assert.equal(sha(await fs.readFile(modelPath.replace(/^public\//,'dist/'))),sha(modelBytes));
const placement=sceneData.proxies.find(row=>row.sourceOffset===nativeCase.placement.sourceOffset);assert(placement);
for(const key of ['model','position','rotationRaw','scale','flags'])assert.deepEqual(placement[key],nativeCase.placement[key]);
const bundlePath=`dist/assets/${bundle}`,bundleSha256=sha(await fs.readFile(bundlePath));
const report={schema:1,
 scope:'Fresh isolated Chromium profile ordinarily starts the production build and opens unchanged Level3 using its asset-inspection interface. One read-only snapshot observes the tasciag1 display adapter, actual command-view attributes and compiled shader attributes after rendering settles. Expected current pose uses the source helper separately established by retained original component captures. This is production wiring evidence, not a new native pose, authored player route or pixel comparison. No asset response, world, actor, player or save is injected.',
 bundle,bundleSha256,indexSha256:sha(indexBytes),port,
 reference:{path:referencePath,sha256:sha(referenceBytes),nativeCase:{scene:nativeCase.scene,name:nativeCase.name,frame:nativeCase.frame,quarter:nativeCase.quarter},modelPath,modelSha256:sha(modelBytes)},
 scene:{path:scenePath,sha256:sha(sceneBytes)},errors:[],consoleErrors:[],httpFailures:[],requestFailures:[],responses:[],cleanup:{}
};
const sourcePaths=['src/proxy-display.js','src/scene.js','src/proxy-animation.js','src/proxy-world-pose.js','src/game/player-support.js','src/proxy-transform.js','src/animation.js','src/model-draw.js'];
report.sourceInputs=Object.fromEntries(await Promise.all(sourcePaths.map(async path=>[path,sha(await fs.readFile(path))])));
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
 await page.waitForFunction(()=>__kao.mode==='menu');
 await page.locator('#inspection-button').click();await page.locator('#scene-list').selectOption('level.03');await page.locator('#load-scene').click();
 await page.waitForFunction(()=>__kao.mode==='inspect'&&__kao.scene==='level.03'&&__kao.tick>=200&&document.querySelector('#loading').hidden,null,{timeout:45000});
 await page.locator('#inspection-button').click();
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
  functionDeclaration:`function(owner){
   const actor=this.proxyActors.get('tasciag1'),adapter=this.proxyDisplays.get(owner),draw=this.modelDraws.get(actor.mesh);
   const storage=()=>Object.fromEntries(Object.keys(localStorage).sort().map(key=>[key,localStorage.getItem(key)]));
   const before={state:__kao.state,storage:storage()};
   const views=draw.views.map(entry=>{const program=this.renderer.properties.get(entry.material).currentProgram;return {
    range:{...entry.geometry.drawRange},visible:entry.mesh.visible,materialVisible:entry.material.visible,
    canonicalShared:entry.geometry.getAttribute('kaoProxyWorldPosition')===adapter.attribute,
    localShared:entry.geometry.getAttribute('position')===actor.mesh.geometry.getAttribute('position'),
    variant:entry.material.defines?.KAO_NATIVE_PROXY_WORLD??null,
    programAttributes:program?Object.keys(program.getAttributes()):[],
   };});
   return {scene:this.id,mode:__kao.mode,tick:__kao.tick,active:adapter.active,
    poseState:{motionIndex:actor.data.motions.indexOf(actor.animation.motion),frame:actor.frame,playing:actor.playing,reverse:actor.reverse,flags:actor.flags,tick:this.events.poseTick},
    worldPositions:Array.from(adapter.attribute.array),localPositions:Array.from(actor.mesh.geometry.getAttribute('position').array),
    matrix:actor.mesh.matrixWorld.toArray(),placement:this.data.proxies.find(p=>p.sourceOffset===owner),views,
    before,after:{state:__kao.state,storage:storage()},missing:__kao.missingModels,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};
  }`,arguments:[{value:placement.sourceOffset}],returnByValue:true
 });
 if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));report.observed=result.result.value;
 const observed=report.observed;assert.equal(observed.scene,'level.03');assert.equal(observed.mode,'inspect');assert(observed.tick>=200);assert.equal(observed.active,true);
 assert.deepEqual(observed.placement,placement);assert.deepEqual(observed.before,observed.after);
 const state=observed.poseState,motion=model.motions[state.motionIndex];assert(motion);
 const selected=selectNativeProxyPose({...state,frameCount:motion.frameCount});
 const world=new Float32Array(model.mesh.sourcePositions.length);
 assert(poseNativeProxyWorld(model,motion,state.flags&0x100000?motion:model.motions[0],selected,nativeSupportPlacement(placement),world));
 const local=new Float32Array(world.length);poseBlendedModel(model,motion,selected.sourceFrame,motion,selected.targetFrame,selected.weight,local);
 const remap=values=>model.mesh.sourceIndices.flatMap(index=>Array.from(values.slice(index*3,index*3+3)));
 assert.deepEqual(observed.worldPositions,remap(world));assert.deepEqual(observed.localPositions,remap(local));
 const sourceObject=new Object3D();sourceObject.position.fromArray(placement.position);sourceObject.scale.setScalar(placement.scale);applyNativeProxyRotation(sourceObject,placement.rotationRaw);const identityParent=new Object3D();identityParent.add(sourceObject);identityParent.updateMatrixWorld(true);
 assert.deepEqual(observed.matrix,sourceObject.matrixWorld.toArray());
 const groups=nativeModelCommandGroups(model);assert.equal(observed.views.length,groups.length);
 let compiledWorldViews=0;
 for(let i=0;i<groups.length;i++){const view=observed.views[i];assert.equal(view.canonicalShared,true);assert.equal(view.localShared,true);assert.deepEqual(view.range,{start:groups[i].start,count:groups[i].count});if(view.visible&&view.materialVisible&&view.variant===1&&view.programAttributes.includes('kaoProxyWorldPosition'))compiledWorldViews++;}
 assert(compiledWorldViews>0,'No actual compiled command view consumes the canonical attribute');
 report.comparison={selected,matchedWorldComponents:observed.worldPositions.length,matchedLocalComponents:observed.localPositions.length,compiledWorldViews,drawViews:observed.views.length,sourceMatrixAndPlacementUnchanged:true};
 assert.deepEqual(observed.missing,[]);assert.deepEqual(observed.pending,[]);assert.deepEqual(observed.unsupported,[]);
 await page.screenshot({path:screenshot});report.screenshot={path:screenshot,sha256:sha(await fs.readFile(screenshot))};
 report.screenshotState=await page.evaluate(()=>({scene:__kao.scene,mode:__kao.mode,tick:__kao.tick}));assert.equal(report.screenshotState.scene,'level.03');assert.equal(report.screenshotState.mode,'inspect');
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
 report.cancellationPolicy='Raw failures are retained. Only media ERR_ABORTED for skipped x-ray/tate videos or the two exact local startup music paths80/100 are classified as expected. Audio.playMusic pauses/replaces HTMLAudio sources during ordinary scene changes; the prior PD022 normal startup/inspection run retained these cancellations. This run uses ordinary controls to enter Level3; it does not directly cancel requests or modify the music player.';
 report.unexpectedRequestFailures=report.requestFailures.filter(row=>!report.expectedMovieCancellations.includes(row)&&!report.expectedStartupMusicCancellations.includes(row));
 assert.deepEqual(report.unexpectedRequestFailures,[]);
 assert.equal(sha(await fs.readFile(bundlePath)),bundleSha256);assert.equal(sha(await fs.readFile(scenePath)),report.scene.sha256);
 for(const [path,expected]of Object.entries(report.sourceInputs))assert.equal(sha(await fs.readFile(path)),expected,path);
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 const cleanupError=(kind,error)=>{report.cleanup[`${kind}Error`]=String(error.stack||error);report.passed=false;process.exitCode=1;};
 if(cdp)try{await cdp.detach();report.cleanup.debuggerDetached=true;}catch(error){cleanupError('debugger',error);}
 if(browser)try{await browser.close();report.cleanup.browserClosed=!browser.isConnected();}catch(error){cleanupError('browser',error);}
 if(server)try{await new Promise((resolve,reject)=>server.httpServer.close(error=>error?reject(error):resolve()));report.cleanup.serverClosed=!server.httpServer.listening;}catch(error){cleanupError('server',error);}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,comparison:report.comparison,failure:report.failure,cleanup:report.cleanup}));
}
