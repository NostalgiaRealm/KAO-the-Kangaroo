/** Capture a normal map entry using an unchanged, previously earned save.
 * This is a saved-progress comparison fixture, not new progression evidence.
 * After importing storage before startup, all control uses ordinary UI and
 * the debugger reads an existing getter without changing simulation state. */
import fs from 'node:fs/promises';
import path from 'node:path';
import {createHash} from 'node:crypto';
import {chromium} from 'playwright';

const [url,storageFile,sceneId,tickText,output]=process.argv.slice(2);
if(!output)throw new Error('Usage: node tools/capture_earned_reference_view.mjs URL earned-storage.json level.04 500 output-prefix');
const tick=Number(tickText);if(!Number.isInteger(tick)||tick<200)throw new Error('Expected a capture tick >=200');
const storageText=await fs.readFile(storageFile,'utf8'),storage=JSON.parse(storageText);
const current=JSON.parse(storage['kao-port-v1:campaign:0']);
if(current.data?.format!=='kao-save-v4')throw new Error('Expected an actual native-format campaign save');
const sha256=value=>createHash('sha256').update(value).digest('hex');
const provenance={storageFile:path.resolve(storageFile),storageSha256:sha256(storageText),nativeSaveSha256:sha256(Buffer.from(current.data.bytes))};
await fs.mkdir(path.dirname(output),{recursive:true});
const browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
const errors=[],httpErrors=[];
try{
 const context=await browser.newContext({viewport:{width:640,height:480}});
 await context.addInitScript(entries=>{for(const [key,value] of Object.entries(entries))localStorage.setItem(key,value);},storage);
 const page=await context.newPage();page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)httpErrors.push({url:r.url(),status:r.status()});});
 await page.goto(url);await page.locator('#begin').click();
 for(const film of ['x-ray','tate']){await page.waitForFunction(film=>document.querySelector('#movie').src.includes(film),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
 await page.locator('#world-map').waitFor({state:'visible'});
 const entry=await page.evaluate(()=>__kao.map);if(entry.sceneId!==sceneId)throw new Error(`Earned save selects ${entry.sceneId}, not ${sceneId}`);
 await page.getByRole('button',{name:`Start ${sceneId.toUpperCase()}`,exact:true}).click();
 await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.state&&__kao.tick>=150);
 const cdp=await context.newCDPSession(page);await cdp.send('Debugger.enable');
 const getter=await cdp.send('Runtime.evaluate',{expression:'Object.getOwnPropertyDescriptor(__kao,"vehicle").get'});
 const source=await page.evaluate(()=>Object.getOwnPropertyDescriptor(__kao,'vehicle').get.toString());
 const sceneName=source.match(/=([\w$]+)\?\.vehicles/)?.[1];if(!sceneName)throw new Error('Cannot identify scene closure from existing getter');
 await page.waitForFunction(tick=>__kao.tick>=tick,tick);
 const bp=await cdp.send('Debugger.setBreakpointOnFunctionCall',{objectId:getter.result.objectId});
 const pause=new Promise(resolve=>cdp.once('Debugger.paused',resolve)),pending=cdp.send('Runtime.evaluate',{expression:'__kao.vehicle'});
 const event=await pause;
 const value=await cdp.send('Debugger.evaluateOnCallFrame',{callFrameId:event.callFrames[0].callFrameId,returnByValue:true,
  expression:`({tick:__kao.tick,scene:__kao.scene,player:__kao.state,camera:__kao.camera,cameraState:${sceneName}.followCamera.snapshot(),dimensions:__kao.dimensions,rendering:__kao.rendering,bundles:[...document.scripts].map(s=>s.src),props:${sceneName}.props,fog:${sceneName}.scene.fog?{color:${sceneName}.scene.fog.color.getHex(),near:${sceneName}.scene.fog.near,far:${sceneName}.scene.fog.far}:null,skyType:${sceneName}.sky.type,projection:${sceneName}.camera.projectionMatrix.toArray()})`});
 if(value.exceptionDetails)throw new Error(JSON.stringify(value.exceptionDetails));
 const screenshot=await cdp.send('Page.captureScreenshot',{format:'png',captureBeyondViewport:false});
 await fs.writeFile(output+'.png',Buffer.from(screenshot.data,'base64'));
 await cdp.send('Debugger.removeBreakpoint',{breakpointId:bp.breakpointId});await cdp.send('Debugger.resume');await pending;
 const report={schema:1,scope:'Unchanged earned native-format save imported before startup, ordinary Continue and selected map entry, then read-only debugger capture. No movement or runtime state writes. Last displayed geometry can precede sampled simulation; not exact presented-frame synchronization or new progression evidence.',provenance,entry,requestedTick:tick,...value.result.value,errors,httpErrors};
 await fs.writeFile(output+'.json',JSON.stringify(report,null,2)+'\n');
 console.log(JSON.stringify({output,tick:report.tick,scene:report.scene,provenance,errors,httpErrors}));
 if(errors.length||httpErrors.length)process.exitCode=1;
}finally{await browser.close();}
