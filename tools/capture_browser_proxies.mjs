/** Inspect proxy poses through a temporary debugger pause; never mutates game state. */
import fs from 'node:fs/promises';
import {chromium} from 'playwright';
const url=process.argv[2]||'http://127.0.0.1:4179/',output=process.argv[3]||'evidence/browser/foliage-browser';
const browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
try{
 const context=await browser.newContext({viewport:{width:640,height:480}}),page=await context.newPage(),errors=[];
 page.on('pageerror',e=>errors.push(e.message));await page.goto(url);await page.locator('#begin').click();
 for(const film of ['x-ray','tate']){await page.waitForFunction(film=>document.querySelector('#movie').src.includes(film),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>__kao.state&&__kao.tick>200);
 const cdp=await context.newCDPSession(page);await cdp.send('Debugger.enable');
 const getter=await cdp.send('Runtime.evaluate',{expression:'Object.getOwnPropertyDescriptor(__kao,"vehicle").get'});
 const source=await page.evaluate(()=>Object.getOwnPropertyDescriptor(__kao,'vehicle').get.toString());
 const sceneName=source.match(/=([\w$]+)\?\.vehicles/)?.[1];if(!sceneName)throw new Error('Cannot identify the scene closure from its existing getter');
 await page.waitForFunction(()=>__kao.tick>=500);
 const bp=await cdp.send('Debugger.setBreakpointOnFunctionCall',{objectId:getter.result.objectId});
 const pause=new Promise(resolve=>cdp.once('Debugger.paused',resolve));const pending=cdp.send('Runtime.evaluate',{expression:'__kao.vehicle'});
 const event=await pause;
 const value=await cdp.send('Debugger.evaluateOnCallFrame',{callFrameId:event.callFrames[0].callFrameId,returnByValue:true,
   expression:`({tick:__kao.tick,player:__kao.state,camera:__kao.camera,cameraState:${sceneName}.followCamera.snapshot(),bundles:[...document.scripts].map(s=>s.src),proxies:[...${sceneName}.proxyActors].map(([name,a])=>({name,sourceOffset:a.sourceOffset,frame:a.frame,motion:a.animation.name,frameCount:a.animation.motion?.frameCount,playing:a.playing,reverse:a.reverse,visible:a.mesh.visible,position:a.mesh.position.toArray(),matrix:a.mesh.matrixWorld.toArray(),sourceIndices:a.data.mesh.sourceIndices,positions:Array.from(a.mesh.geometry.attributes.position.array)}))})`});
 const screenshot=await cdp.send('Page.captureScreenshot',{format:'png',captureBeyondViewport:false});
 await fs.writeFile(output+'.png',Buffer.from(screenshot.data,'base64'));await fs.writeFile(output+'.json',JSON.stringify({schema:1,scope:'Trusted New Game then read-only debugger inspection at an existing getter; no state writes.',...value.result.value,errors},null,2)+'\n');
 await cdp.send('Debugger.removeBreakpoint',{breakpointId:bp.breakpointId});await cdp.send('Debugger.resume');await pending;
 console.log(JSON.stringify({tick:value.result.value.tick,proxyCount:value.result.value.proxies.length,errors}));
}finally{await browser.close();}
