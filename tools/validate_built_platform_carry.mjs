/** Isolated built-browser carry fixture; never attaches to the campaign browser. */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';

const bundle=process.argv[2],tag=process.argv[3];
if(!/^index-[\w-]+\.js$/.test(bundle??'')||!/^[a-z0-9-]+$/.test(tag??''))throw Error('Exact built bundle and unique evidence tag required');
const output=`evidence/browser/${tag}.json`,screenshot=`evidence/browser/${tag}.png`;
try{await fs.access(output);throw Error('Refusing existing evidence');}catch(e){if(e.code!=='ENOENT')throw e;}
const sha=b=>crypto.createHash('sha256').update(b).digest('hex');
const bundlePath=`dist/assets/${bundle}`,bundleBytes=await fs.readFile(bundlePath),index=await fs.readFile('dist/index.html','utf8');
assert(index.includes(`/assets/${bundle}`),'dist/index.html differs from requested bundle');
const sourcePath='dist/assets/scenes/level.12.json',sourceBytes=await fs.readFile(sourcePath),source=JSON.parse(sourceBytes);
const nativePath='evidence/native/level12-platform-carry-bounded.json',nativeBytes=await fs.readFile(nativePath),native=JSON.parse(nativeBytes);
for(const [file,digest]of Object.entries(native.sources))assert.equal(sha(await fs.readFile(file)),digest,`Native fixture source changed: ${file}`);
assert.equal(sha(sourceBytes),native.sources[Object.keys(native.sources).find(file=>file.endsWith('/scenes/level.12.json'))]);
const object=source.motionObjects.find(item=>item.name==='szalupa_end2'),part=source.collisions.find(item=>item.motionId===object.id);
const authored=native.cases.find(c=>c.object===object.name&&c.frame===44&&c.kind==='authored-quarter');
const fixture=structuredClone(source);
fixture.id='level.01';
fixture.meshes=fixture.meshes.filter(m=>m.motionId===object.id);
fixture.collisions=[structuredClone(part)];fixture.motionObjects=[structuredClone(object)];
fixture.objectStates=fixture.objectStates.filter(o=>o.id===object.id);
for(const key of ['proxies','zones','bonuses','billboards','soundObjects','ambientSamples','worldObjects','enemies'])fixture[key]=[];
fixture.spawn={...fixture.spawn,position:authored.nativeLocalAnchor.map((v,i)=>Math.fround(v+object.position[i]))};
fixture.scripts=Object.fromEntries(Object.keys(fixture.scripts).map(k=>[k,'']));
fixture.scripts.prog_ini='o_szalupa_end2.vPlay(0,0)\no_szalupa_end2.vPause(T)\no_szalupa_end2.vPause(F):100\n';
fixture.scripts.bonus='MaxBonuses = 0\n';
fixture.config={...fixture.config,'sea.enable':'0'};
const report={scope:'Controlled isolated browser fixture using the unchanged production bundle. A test-only Level1 response contains the original Level12 boat mesh/collision/track, empty unrelated scene components, spawn on its top, and original script commands to start movement at tick400. No earned Level12 entry/traversal, original support acquisition trace or full native player equivalence is claimed. Detached99/100/101 controls execute constructors from the loaded built bundle, not source imports. No campaign browser, profile or inspector is accessed.',
 bundle,bundleSha256:sha(bundleBytes),fixture:{source:sourcePath,sourceSha256:sha(sourceBytes),responseSha256:sha(JSON.stringify(fixture)),object:object.name,objectId:object.id,spawn:fixture.spawn,script:fixture.scripts.prog_ini,removed:['all other meshes/collisions/motions/objectStates','proxies','zones','bonuses','billboards','soundObjects','ambientSamples','worldObjects','enemies','other scripts','sea']},
 nativeReference:{path:nativePath,sha256:sha(nativeBytes),binarySha256:native.binarySha256,fpcw:native.fpcw,functions:native.functions},errors:[],failedResponses:[],failedRequests:[],samples:[],cleanup:{browserClosed:false,serverClosed:false}};
let server,browser,context,page,cdp;
try{
 server=await preview({configFile:false,root:process.cwd(),build:{outDir:'dist'},preview:{host:'127.0.0.1',port:4181,strictPort:true}});
 assert.equal(server.httpServer.address().port,4181);
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 report.browserVersion=browser.version();context=await browser.newContext({viewport:{width:640,height:480}});page=await context.newPage();
 page.on('pageerror',e=>report.errors.push(e.stack||e.message));
 page.on('console',m=>{if(m.type()==='error')report.errors.push(m.text());});
 page.on('response',r=>{if(r.status()>=400)report.failedResponses.push({url:r.url(),status:r.status()});});
 page.on('requestfailed',r=>report.failedRequests.push({url:r.url(),failure:r.failure()}));
 await page.route('**/assets/scenes/level.01.json',async route=>route.fulfill({status:200,contentType:'application/json',body:JSON.stringify(fixture)}));
 await page.goto('http://127.0.0.1:4181/');
 report.initialStorage=await page.evaluate(()=>Object.keys(localStorage));assert.deepEqual(report.initialStorage,[]);
 const loaded=await page.locator('script[type="module"][src]').getAttribute('src');assert.equal(new URL(loaded,page.url()).href,`http://127.0.0.1:4181/assets/${bundle}`);
 report.loadedBundle=loaded;
 await page.locator('#begin').click();
 for(const film of ['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film,{timeout:30000});await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro',null,{timeout:30000});await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.state?.animation==='stop'&&__kao.tick>=280&&!__kao.lifecycle?.suspended&&document.querySelector('#loading').hidden,null,{timeout:30000});
 await page.getByRole('button',{name:'Pause',exact:true}).click();
 await page.waitForFunction(()=>__kao.mode==='paused');
 cdp=await context.newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const sceneName=/return\s+([A-Za-z_$][\w$]*)\s*\?\.\s*id/.exec(getter.result.description)?.[1];assert(sceneName);
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopes=await cdp.send('Runtime.getProperties',{objectId:properties.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 let sceneId;
 for(const scope of scopes.result.filter(p=>p.value?.objectId)){
  const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});sceneId=vars.result.find(v=>v.name===sceneName)?.value?.objectId;if(sceneId)break;
 }
 assert(sceneId,'Built scene closure not found');
 const invoke=async(fn,arg)=>{
  const result=await cdp.send('Runtime.callFunctionOn',{objectId:sceneId,functionDeclaration:fn.toString(),arguments:arg===undefined?[]:[{value:arg}],returnByValue:true});
  if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));return result.result.value;
 };
 const observe=function(){const p=this.events.player,m=this.events.moving.get('szalupa_end2');return {tick:__kao.tick,mode:__kao.mode,state:__kao.state,grounded:p.grounded,groundMotion:p.groundMotion??null,groundObject:p.groundObject??null,floorQueryFound:p.floorQueryFound,frame:m.motion.frame,playing:m.motion.playing,matrix:m.matrix.toArray(),previousMatrix:m.previousMatrix.toArray(),local:p.position?this.scene.position.clone().set(p.position.x,p.position.y,p.position.z).applyMatrix4(m.matrix.clone().invert()).toArray():null,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents};};
 report.before=await invoke(observe);
 report.controls=await invoke(function(input){
  const World=this.collisionWorld.constructor,Matrix=this.events.moving.get('szalupa_end2').matrix.constructor,Vec=this.scene.position.constructor;
  const controls=input.cutoff.map(c=>{
   const id=7,delta=c.syntheticDisplacement,world=new World([{kind:'moving',motionId:id,sourceOffset:id,positions:[-300,0,-300,300,0,-300,300,0,300,-300,0,300],indices:[0,2,1,0,3,2]}]);
   world.setMotionTransforms(new Map([[id,{flags:2,matrix:new Matrix().makeTranslation(delta,0,0),previousMatrix:new Matrix()}]]));
   const player={grounded:true,groundMotion:id,config:{MovingObjMaxDelta:100}},start={x:0,y:0,z:0};
   const result=world.move(start,start,player,{noCollision:true});
   return {delta,expectedDelta:c.nativePosition[0]-c.start[0],position:result.position,floorProbePosition:result.floorProbePosition,groundMotion:player.groundMotion,grounded:result.grounded};
  });
  const c=input.authored,world=new World([input.part]);
  world.setMotionTransforms(new Map([[input.id,{flags:input.flags,matrix:new Matrix().makeTranslation(...c.translation),previousMatrix:new Matrix().makeTranslation(...c.previousTranslation)}]]));
  const start=new Vec(...c.start),result=world.move(start,start,{grounded:true,groundMotion:input.id,config:{MovingObjMaxDelta:100}},{noGravity:true,noCollision:true});
  return {constructorNames:{world:World.name,matrix:Matrix.name,vector:Vec.name},cutoff:controls,authored:{object:c.object,frame:c.frame,position:result.position,roundedPosition:[result.position.x,result.position.y,result.position.z].map(Math.fround),nativePosition:c.nativePosition}};
 },{cutoff:native.cases.filter(c=>c.kind==='synthetic-cutoff-control'),authored,part,id:object.id,flags:object.flags});
 for(const c of report.controls.cutoff){assert.equal(c.position.x,c.expectedDelta);assert.equal(c.floorProbePosition.x,c.expectedDelta);assert.equal(c.groundMotion,7);assert.equal(c.grounded,true);}
 assert.deepEqual(report.controls.authored.roundedPosition,report.controls.authored.nativePosition);
 await page.locator('#resume').click();
 const deadline=Date.now()+12000;
 while(Date.now()<deadline){
  const row=await invoke(observe);report.samples.push(row);
  if(row.mode!=='playing'||row.state.health<=0||row.state.fallTicks)throw Error('Controlled moving-support run interrupted');
  if(row.tick>=650)break;
  await page.waitForTimeout(24);
 }
 await page.getByRole('button',{name:'Pause',exact:true}).click();report.after=await invoke(observe);
 assert(report.after.tick>=650,'Bounded fixture did not reach its observation endpoint');
 const moving=report.samples.filter(r=>r.tick>=420&&r.tick<=650);
 assert(moving.length>=8,'Insufficient active moving-support observations');
 assert(moving.every(r=>r.grounded&&r.groundMotion===object.id&&r.groundObject===object.id&&r.floorQueryFound),'Ordinary player lost moving support');
 const anchors=moving.map(r=>r.local),span=anchors[0].map((_,axis)=>Math.max(...anchors.map(p=>p[axis]))-Math.min(...anchors.map(p=>p[axis])));
 const moved=Math.hypot(...moving.at(-1).matrix.slice(12,15).map((v,i)=>v-moving[0].matrix[12+i]));
 assert(moved>100,'Authored boat did not move enough to discriminate ordinary carry');
 assert(span.every(v=>v<.05),'Player did not retain its local support anchor');
 assert(moving.every(r=>r.state.health===100&&r.state.fallTicks===0&&!r.pending.length&&!r.unsupported.length));
 report.ordinarySupport={samples:moving.length,firstTick:moving[0].tick,lastTick:moving.at(-1).tick,boatDisplacement:moved,localAnchorSpan:span};
 await page.screenshot({path:screenshot});report.screenshot=screenshot;
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.failedResponses,[]);
 // Ordinary intro/menu replacement can cancel obsolete video/music fetches.
 // Keep every cancellation in the report; only these known prior-scene assets
 // are excluded from the missing/failed gameplay-asset check.
 report.unexpectedRequestFailures=report.failedRequests.filter(r=>!((/\/assets\/.*(?:x-ray|tate).*\.mp4/.test(r.url)||/\/assets\/audio\/waves\.win\/stracks\/(?:80|100)\.adp\.wav$/.test(r.url))&&r.failure?.errorText==='net::ERR_ABORTED'));
 assert.deepEqual(report.unexpectedRequestFailures,[]);
 assert.equal(sha(await fs.readFile(bundlePath)),report.bundleSha256,'Built bundle changed during check');
 report.passed=true;
}catch(error){report.passed=false;report.failure=String(error.stack||error);process.exitCode=1;}
finally{
 await cdp?.detach().catch(()=>{});
 if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}
 if(server){await new Promise(resolve=>server.httpServer.close(resolve));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,controls:report.controls,ordinarySupport:report.ordinarySupport,errors:report.errors,failedResponses:report.failedResponses,unexpectedRequestFailures:report.unexpectedRequestFailures,failure:report.failure,cleanup:report.cleanup},null,2));
}
