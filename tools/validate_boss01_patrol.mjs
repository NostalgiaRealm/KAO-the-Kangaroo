/** Focused production patrol entry/first-hit check; ordinary controls only.
 * Reads scene state through CDP; never writes actor/player/timer fields. */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import {spawn} from 'node:child_process';
import {createInterface} from 'node:readline';
import {preview} from 'vite';
import {chromium} from 'playwright';

const label=process.argv[2];
if(!/^boss01-patrol-CRP2wjzP-[a-z0-9-]+$/.test(label??''))throw Error('Supply unique boss01-patrol-CRP2wjzP-* label');
const out=path.join('evidence/browser',label),bundle='index-CRP2wjzP.js';await fs.mkdir(out);
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
const sourcePath='evidence/browser/earned-level06-completed-storage.json',storageBytes=await fs.readFile(sourcePath),storage=JSON.parse(storageBytes);
const saveSha='322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b';
for(const slot of[0,6])if(hash(Uint8Array.from(JSON.parse(storage[`kao-port-v1:campaign:${slot}`]).data.bytes))!==saveSha)throw Error('Earned save changed');
if(!(await fs.readFile('dist/index.html','utf8')).includes(bundle))throw Error('Unexpected production build');
const report={scope:'One isolated production Boss1 idle-entry and first accepted hit after the patrol correction. Exact earned Level6 storage, ordinary Continue/map/keyboard, read-only CDP observations. No broad regression, audiovisual recording, native matched-input or live earned-campaign claim.',started:new Date().toISOString(),bundle,
  sourceSave:{path:sourcePath,sha256:hash(storageBytes),nativeSha256:saveSha},sources:{},samples:[],idle:[],actions:[],errors:[],networkErrors:[],cleanup:[]};
for(const file of ['tools/validate_boss01_patrol.mjs','tools/native/boss01_radial_controller.py','src/game/enemies.js','dist/index.html',`dist/assets/${bundle}`])report.sources[file]=hash(await fs.readFile(file));
await fs.copyFile('tools/validate_boss01_patrol.mjs',path.join(out,'tool.mjs'));
const delay=ms=>new Promise(r=>setTimeout(r,ms));
let server,browser,page,cdp,sceneId,controller,lines,last;
const held=new Set(),keys={turnLeft:'ArrowLeft',turnRight:'ArrowRight',forward:'ArrowUp',backward:'ArrowDown',jump:'Space',punch:'ControlLeft'};
async function setKeys(requested,tick){
  const wanted=new Set(requested.map(k=>keys[k]??k));
  for(const key of Object.values(keys))if(wanted.has(key)!==held.has(key)){
    const action=wanted.has(key)?'down':'up';await page.keyboard[action](key);
    wanted.has(key)?held.add(key):held.delete(key);report.actions.push({wallMs:Date.now(),tick,key,action});
  }
}
async function sceneHandle(){
  const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
  const name=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result?.description??'')?.[1];
  if(!name||!getter.result.objectId)throw Error('Unrecognized read-only scene getter');
  const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
  const scopes=properties.internalProperties?.find(v=>v.name==='[[Scopes]]')?.value?.objectId;
  if(!scopes)throw Error('Missing getter scopes');
  const list=await cdp.send('Runtime.getProperties',{objectId:scopes});
  for(const scope of list.result.filter(v=>v.value?.objectId)){
    const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
    const found=variables.result.find(v=>v.name===name&&v.value?.objectId);if(found)return found.value.objectId;
  }
  throw Error('Scene closure not found');
}
async function observe(){
  const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,returnByValue:true,functionDeclaration:`function(){return {wallMs:Date.now(),tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,phase:__kao.playerPhase,camera:__kao.camera,outputSampleRate:__kao.outputSampleRate,hits:this.bosses.hits,requiredHits:this.bosses.requiredHits,hud:document.querySelector('#inventory-hud').getAttribute('aria-label'),unsupported:__kao.unsupported,actors:this.enemies.actors.map(a=>({id:a.id,name:a.name,specialType:a.specialType,position:{...a.position},yawDegrees:a.yawDegrees,yawIndex:a.yawIndex,clock:a.clock,pathIndex:a.pathIndex,pathFraction:a.pathFraction,pathDirection:a.pathDirection,pathBlockedTicks:a.pathBlockedTicks,state:a.state,slot:a.animationSlot,frame:a.frame,attackPower:a.attackPower,cooldown:a.cooldown,alpha:a.alpha,origin:a.anvilOrigin?{...a.anvilOrigin}:null,wait:a.anvilWait,fade:a.anvilFade}))};}`});
  if(result.exceptionDetails||!result.result?.value)throw Error('Observation failed');return result.result.value;
}
try{
  server=await preview({preview:{host:'127.0.0.1',port:0}});
  report.url=`http://127.0.0.1:${server.httpServer.address().port}/`;
  browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
  report.browserVersion=await browser.version();const context=await browser.newContext({viewport:{width:640,height:480},deviceScaleFactor:1});page=await context.newPage();cdp=await context.newCDPSession(page);
  page.on('pageerror',e=>report.errors.push(String(e.stack??e)));page.on('response',r=>{if(r.status()>=400)report.networkErrors.push({url:r.url(),status:r.status()});});
  await page.goto(report.url);if(await page.evaluate(()=>localStorage.length))throw Error('Expected empty isolated storage');
  await page.evaluate(s=>{for(const[k,v]of Object.entries(s))localStorage.setItem(k,v);},storage);await page.reload();
  report.loadedScripts=await page.evaluate(()=>[...document.scripts].map(s=>s.src));if(!report.loadedScripts.some(s=>s.endsWith('/'+bundle)))throw Error('Unexpected served bundle');
  await page.locator('#begin').click();for(const film of['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}
  await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
  await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.initialMap=await page.evaluate(()=>__kao.map);
  if(report.initialMap.sceneId!=='boss.01'||report.initialMap.inventory.coins!==246||report.initialMap.difficulty!==2)throw Error('Earned map admission failed');
  await page.getByRole('button',{name:'Start BOSS.01',exact:true}).click();await page.waitForFunction(()=>__kao.scene==='boss.01'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
  sceneId=await sceneHandle();const idleDeadline=Date.now()+3000;
  do{last=await observe();report.idle.push(last);if(last.tick>=151)break;await delay(3);}while(Date.now()<idleDeadline);
  await page.getByRole('button',{name:'Pause',exact:true}).click();last=report.before=await observe();
  const boss=last.actors.find(a=>a.specialType===6);
  if(last.mode!=='paused'||last.state.health!==100||last.hits||boss.state!==1||boss.pathDirection!==1||boss.pathBlockedTicks!==0||!last.hud.includes('boss hits remaining 3'))throw Error('Corrected idle patrol admission failed');
  await page.screenshot({path:path.join(out,'entry.png')});
  const python=`import sys,json\nfrom tools.native.boss01_radial_controller import ObservedBoss01Radial\nc=ObservedBoss01Radial(target_hits=1,max_ticks=1500,fresh_entry=True)\nfor line in sys.stdin:\n print(json.dumps(c.update(json.loads(line))),flush=True)\n`;
  report.controllerBridge=python;controller=spawn('python3',['-u','-c',python],{stdio:['pipe','pipe','pipe']});controller.stderr.on('data',b=>(report.controllerErrors??=[]).push(String(b)));lines=createInterface({input:controller.stdout})[Symbol.asyncIterator]();
  const decide=async observation=>{controller.stdin.write(JSON.stringify(observation)+'\n');const row=await Promise.race([lines.next(),delay(3000).then(()=>{throw Error('Controller timed out');})]);if(row.done)throw Error('Controller exited');return JSON.parse(row.value);};
  report.admission=await decide(last);if(report.admission.done)throw Error(report.admission.reason);
  await page.getByRole('button',{name:'Continue',exact:true}).click();await setKeys(report.admission.keys,last.tick);
  const deadline=Date.now()+22000;let previous=last.tick;
  while(Date.now()<deadline){
    last=await observe();report.samples.push(last);const gap=last.tick-previous;previous=last.tick;
    if(last.scene!=='boss.01'||last.mode!=='playing'){report.reason='scene/mode transition';break;}
    if(last.state.health<100||last.state.fallTicks||last.state.deathTicks){report.reason='damage/fall/death guard';break;}
    if(gap<0||gap>32){report.reason='observation gap/rewind';break;}
    const decision=last.steering=await decide(last);if(decision.done){report.reason=decision.reason;report.success=decision.success===true;break;}
    await setKeys(decision.keys,last.tick);await delay(16);
  }
  report.reason??='wall time budget';await setKeys([],last.tick);if(last.mode==='playing')await page.getByRole('button',{name:'Pause',exact:true}).click();
  report.after=await observe();await page.screenshot({path:path.join(out,'after.png')});report.storageAfter=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));
  if(report.errors.length||report.networkErrors.length)throw Error('Browser errors recorded');
}catch(error){report.failure=String(error.stack??error);process.exitCode=1;}
finally{
  if(page)await setKeys([],last?.tick).catch(e=>report.cleanup.push(String(e)));
  if(controller){controller.stdin.end();await lines?.return?.();if(controller.exitCode===null)controller.kill('SIGTERM');}
  if(browser)await browser.close().then(()=>report.cleanup.push('Owned isolated browser closed'),e=>report.cleanup.push(String(e)));
  if(server)await new Promise(resolve=>server.httpServer.close(resolve));
  for(const[file,sha]of Object.entries(report.sources))if(hash(await fs.readFile(file))!==sha){report.cleanup.push('Source changed during check: '+file);process.exitCode=1;}
  report.completed=new Date().toISOString();await fs.writeFile(path.join(out,'result.json'),JSON.stringify(report,null,2)+'\n');
  console.log(JSON.stringify({out,success:report.success,reason:report.reason,failure:report.failure,tick:report.after?.tick,health:report.after?.state.health,hits:report.after?.hits,idleSamples:report.idle.length,samples:report.samples.length,errors:report.errors,networkErrors:report.networkErrors,cleanup:report.cleanup}));
}
if(!report.success)process.exitCode=1;
