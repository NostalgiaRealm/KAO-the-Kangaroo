/** Original ordinary-pause comparison on a unique isolated production browser. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {preview} from 'vite';
import {chromium} from 'playwright';
const [bundle,tag,expected='suspends']=process.argv.slice(2);
assert(/^index-[\w-]+\.js$/.test(bundle??''));assert(/^[a-z0-9-]+$/.test(tag??''));assert(['suspends','continues'].includes(expected));
const output=`evidence/browser/${tag}.json`,sha=b=>crypto.createHash('sha256').update(b).digest('hex');
try{await fs.access(output);throw Error('Existing evidence');}catch(e){if(e.code!=='ENOENT')throw e;}
const index=await fs.readFile('dist/index.html','utf8');assert(index.includes(`/assets/${bundle}`));
const report={startedAt:new Date().toISOString(),bundle,bundleSha256:sha(await fs.readFile(`dist/assets/${bundle}`)),expected,
 scope:'Fresh isolated ordinary New Game/Normal; trusted pause/resume/menu keys. Read-only music phase, native audio clock, player and audio state samples. Deliberate window blur is a labeled focus-loss fixture, not a real OS-tab suspension. No campaign or saved progression claim. Native comparison uses the separately captured original32 pause report; HTMLMedia time/state does not establish audible waveform identity.',
 criteria:{interiorPauseSeconds:4,musicSuspensionToleranceSeconds:.08,resumedMusicMinimumAdvanceSeconds:1,constantPausedWorldTick:true},samples:[],errors:[],httpFailures:[],cleanup:{browserClosed:false,serverClosed:false}};
let server,browser,page,cdp,audioId;
async function sample(label){const row={label,wall:new Date().toISOString(),...await page.evaluate(()=>({time:performance.now(),mode:__kao.mode,tick:__kao.tick,state:__kao.state,music:__kao.music,audio:__kao.audio,controls:__kao.playerControls,focused:document.activeElement?.getAttribute('aria-label'),pending:__kao.pendingSystems}))};
 if(audioId){const r=await cdp.send('Runtime.callFunctionOn',{objectId:audioId,functionDeclaration:`function(){return {gameplayPaused:this.gameplayPaused??false,musicPreview:this.pausedMusicPreview??false,physical:[...(this.nativeRuntime?.physical.values()??[])].map(v=>({id:v.token,sample:v.descriptor.sample,url:v.descriptor.url,phase:v.playheadSeconds,paused:this.nativeRuntime.pool.voices[v.physicalSlot]?.paused,output:this.voices.has(v.token)}))};}`,returnByValue:true});if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));row.buffers=r.result.value;}
 report.samples.push(row);return row;}
try{
 server=await preview({configFile:false,build:{outDir:'dist'},preview:{host:'127.0.0.1',port:4184,strictPort:true}});
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});report.browserVersion=browser.version();
 const context=await browser.newContext({viewport:{width:640,height:480}});page=await context.newPage();
 page.on('pageerror',e=>report.errors.push(String(e.stack||e)));page.on('response',r=>{if(r.status()>=400)report.httpFailures.push({url:r.url(),status:r.status()});});
 await page.goto('http://127.0.0.1:4184/');assert.deepEqual(await page.evaluate(()=>Object.keys(localStorage)),[]);
 assert.equal(await page.locator('script[type=module][src]').getAttribute('src'),`./assets/${bundle}`);
 await page.locator('#begin').click();await page.waitForFunction(()=>__kao.mode==='intro',null,{timeout:45000});await page.keyboard.press('Escape');
 await page.locator('[data-menu=new]').click();await page.locator('[data-difficulty=normal]').click();
 await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.tick>=300&&!__kao.lifecycle.suspended&&document.querySelector('#loading').hidden);
 cdp=await context.newCDPSession(page);
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'audio').get"});
 const name=/voices:\s*([A-Za-z_$][\w$]*)\.voices/.exec(getter.result.description)?.[1];assert(name,'Read-only built audio closure not found');
 const props=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId}),scopes=await cdp.send('Runtime.getProperties',{objectId:props.internalProperties.find(p=>p.name==='[[Scopes]]').value.objectId});
 for(const scope of scopes.result.filter(p=>p.value?.objectId)){const vars=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});audioId=vars.result.find(v=>v.name===name)?.value?.objectId;if(audioId)break;}assert(audioId);
 await page.waitForTimeout(2000);report.before=await sample('active-before');
 await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='paused');
 // Allow the browser's asynchronous audio suspend request to settle.
 await page.waitForTimeout(200);report.paused=await sample('paused-start');
 await page.waitForTimeout(4000);report.pausedEnd=await sample('paused-end');
 assert.equal(report.paused.tick,report.pausedEnd.tick);assert.deepEqual(report.paused.state,report.pausedEnd.state);
 report.musicAdvanceDuringPause=report.pausedEnd.music.time-report.paused.music.time;
 report.nativeAudioAdvanceDuringPause=report.pausedEnd.audio.timeMilliseconds-report.paused.audio.timeMilliseconds;
 if(expected==='suspends'){
  assert.equal(report.pausedEnd.music.paused,true);assert(Math.abs(report.musicAdvanceDuringPause)<=report.criteria.musicSuspensionToleranceSeconds);
  const frozen=report.paused.buffers.physical.filter(v=>v.paused);assert(frozen.length,'No existing gameplay voice exercised the freeze');
  for(const voice of frozen){const end=report.pausedEnd.buffers.physical.find(v=>v.id===voice.id);assert(end?.paused);assert.equal(end.phase,voice.phase);assert.equal(end.output,false);}
 }else{assert.equal(report.pausedEnd.music.paused,false);assert(report.musicAdvanceDuringPause>3);}
 await page.keyboard.press('ArrowDown');await page.waitForTimeout(250);await sample('pause-menu-down');
 await page.keyboard.press('ArrowUp');await page.waitForTimeout(250);await sample('pause-menu-up');
 if(expected==='suspends'){
  assert(report.samples.filter(s=>s.label.startsWith('pause-menu-')).every(s=>s.buffers.physical.some(v=>/mnu_move/.test(v.url)&&v.output&&!v.paused)),'New navigation sounds must remain operational');
  await page.locator('#pause-settings').click();await page.waitForFunction(()=>document.querySelector('#frontend-options').open&&!document.querySelector('#frontend-options').inert);
  await page.waitForTimeout(750);report.optionsQuiet=await sample('paused-options');assert.equal(report.optionsQuiet.music.paused,true);
  await page.keyboard.press('ArrowDown');await page.waitForTimeout(80);await page.keyboard.press('ArrowDown');
  await page.waitForFunction(()=>document.activeElement?.dataset.frontendAction==='musicVolume');
  const previewStart=await sample('music-preview-start');await page.waitForTimeout(1500);report.musicPreview=await sample('music-preview-end');
  assert.equal(report.musicPreview.music.paused,false);assert(report.musicPreview.music.time-previewStart.music.time>1);
  await page.keyboard.press('ArrowDown');await page.waitForTimeout(500);report.effectsPreview=await sample('effects-preview');
  assert.equal(report.effectsPreview.focused,'SOUND VOLUME');assert.equal(report.effectsPreview.music.paused,true);
  assert(report.effectsPreview.buffers.physical.some(v=>/sfx_test/.test(v.url)&&v.output&&!v.paused));
  await page.keyboard.press('ArrowDown');await page.waitForTimeout(750);report.previewStopped=await sample('preview-stopped');
  assert.equal(report.previewStopped.music.paused,true);assert(!report.previewStopped.buffers.physical.some(v=>/sfx_test/.test(v.url)));
  await page.keyboard.press('Escape');await page.waitForFunction(()=>!document.querySelector('#frontend-options').open);await page.waitForTimeout(250);
  assert.equal((await sample('returned-to-pause')).music.paused,true);
 }
 await page.screenshot({path:`evidence/browser/${tag}-pause.png`});
 await page.keyboard.press('Escape');await page.waitForFunction(()=>__kao.mode==='playing');
 report.resumed=await sample('resumed');await page.waitForTimeout(2000);report.resumedEnd=await sample('resumed-end');
 assert.equal(report.resumedEnd.music.track,report.before.music.track);assert.equal(report.resumedEnd.music.paused,false);
 assert(report.resumedEnd.music.time-report.resumed.music.time>report.criteria.resumedMusicMinimumAdvanceSeconds);
 assert(report.resumed.music.time>=report.paused.music.time-.08,'Music restarted instead of resuming');
 assert(report.resumedEnd.tick>report.pausedEnd.tick);
 await page.keyboard.down('ArrowRight');await page.waitForTimeout(80);
 await page.evaluate(()=>window.dispatchEvent(new Event('blur')));await page.keyboard.up('ArrowRight');
 await page.waitForFunction(()=>__kao.mode==='paused');await page.waitForTimeout(200);report.blurred=await sample('focus-loss-fixture');
 await page.waitForTimeout(500);report.blurredEnd=await sample('focus-loss-end');
 assert.equal(report.blurredEnd.music.paused,true);assert.equal(report.blurredEnd.audio.state,'suspended');assert.equal(report.blurred.tick,report.blurredEnd.tick);assert.deepEqual(report.blurred.state,report.blurredEnd.state);
 await page.locator('#resume').click();await page.waitForFunction(()=>__kao.mode==='playing');await page.waitForTimeout(500);await sample('focus-loss-resumed');
 assert.deepEqual(report.errors,[]);assert.deepEqual(report.httpFailures,[]);report.passed=true;
}catch(e){report.passed=false;report.failure=String(e.stack||e);process.exitCode=1;if(page)await sample('failure').catch(()=>{});}
finally{
 await cdp?.detach().catch(()=>{});
 if(browser){await browser.close();report.cleanup.browserClosed=!browser.isConnected();}
 if(server){await new Promise(r=>server.httpServer.close(r));report.cleanup.serverClosed=!server.httpServer.listening;}
 report.finishedAt=new Date().toISOString();report.toolSha256=sha(await fs.readFile(new URL(import.meta.url)));
 await fs.writeFile(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
 console.log(JSON.stringify({output,passed:report.passed,expected,musicAdvanceDuringPause:report.musicAdvanceDuringPause,nativeAudioAdvanceDuringPause:report.nativeAudioAdvanceDuringPause,failure:report.failure,cleanup:report.cleanup}));
}
