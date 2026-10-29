/** Fresh UI-only checkpoint/death capture. Read-only state guides trusted keys. */
import fs from 'node:fs/promises';
import {chromium} from 'playwright';
const url=process.argv[2]||'http://127.0.0.1:4179/',prefix=process.argv[3]||'evidence/browser/fresh-checkpoint-respawn';
const browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
const report={scope:'Fresh browser storage; New Game Normal, checkpoint placement and all movement through trusted UI/keyboard. Read-only observations guide steering. No save, unlock, player, enemy, health or clock writes.',started:new Date().toISOString(),actions:[],samples:[],errors:[],requests:[]},held=new Set();let page,last;
try {
 const context=await browser.newContext({viewport:{width:640,height:480}});page=await context.newPage();page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.requests.push({url:r.url(),status:r.status()});});
 async function sample(){last=await page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,lifecycle:__kao.lifecycle,particles:__kao.particles,actors:__kao.actors,deathPresentation:__kao.deathPresentation,transitionPresentation:__kao.transitionPresentation,phase:__kao.playerPhase,retry:__kao.retryDispatch,checkpointDispatch:__kao.checkpointDispatch,retryPresentation:__kao.retryPresentation}));report.samples.push({wall:Date.now(),...last});return last;}
 async function key(key,pressed){if(held.has(key)===pressed)return;pressed?held.add(key):held.delete(key);report.actions.push({wall:Date.now(),tick:last?.tick,key,pressed});await page.keyboard[pressed?'down':'up'](key);}
 async function release(){for(const k of [...held])await key(k,false);}
 await page.addInitScript(()=>{
  window.__retryFrames=[];let previous='';
  function sample(){const k=window.__kao;if(k?.retryDispatch&&k.state){const key=`${k.tick}:${k.playerPhase.phase}`;if(key!==previous&&window.__retryFrames.length<200){previous=key;window.__retryFrames.push({tick:k.tick,phase:k.playerPhase,retry:k.retryDispatch,draw:k.retryPresentation,death:k.deathPresentation,particles:k.particles});}}requestAnimationFrame(sample);}requestAnimationFrame(sample);
 });
 await page.goto(url);await page.locator('#begin').click();for(const film of ['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();await page.waitForFunction(()=>__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);report.bundles=await page.evaluate(()=>[...document.scripts].map(s=>s.src));await sample();await key('Enter',true);await page.waitForFunction(()=>__kao.state.checkpoints===0);await sample();await key('Enter',false);report.checkpoint=last;await page.screenshot({path:prefix+'-placed.png'});console.log(JSON.stringify({event:'placed',tick:last.tick,life:last.lifecycle}));
 const waypoints=JSON.parse(await fs.readFile('evidence/browser/checkpoint-route-waypoints.json','utf8')),deadline=Date.now()+110000;let waypoint=0,health=100,death=false,respawn=false,restoredTick=null,lastProgress=0;
 while(Date.now()<deadline){
  const r=await sample(),s=r.state;if(!s)break;
  if(await fs.readFile('.local/reference/stop-checkpoint-test','utf8').catch(()=>null)){report.stopped='Owned route-stop file';break;}
  if(r.tick-lastProgress>=500){lastProgress=r.tick;console.log(JSON.stringify({event:'progress',tick:r.tick,waypoint,state:s}));}
  if(s.health!==health){health=s.health;console.log(JSON.stringify({event:'health',tick:r.tick,state:s}));}
  if(r.deathPresentation?.active&&!report.angel){report.angel=r;await page.screenshot({path:prefix+'-angel.png'});console.log(JSON.stringify({event:'angel',tick:r.tick,presentation:r.deathPresentation}));}
  if(s.health<=0){if(!death){death=true;report.death=r;await page.screenshot({path:prefix+'-death.png'});}await release();}
  else if(death){respawn=true;restoredTick??=r.tick;if(!report.respawn){report.respawn=r;console.log(JSON.stringify({event:'respawn',tick:r.tick,state:s,lifecycle:r.lifecycle}));await page.screenshot({path:prefix+'-respawn.png'});}if(r.tick-restoredTick>=225)break;}
  else{
   let target=waypoints[Math.min(waypoint,waypoints.length-1)];if(waypoint<waypoints.length&&Math.hypot(target[0]-s.x,target[1]-s.z)<30){waypoint++;console.log(JSON.stringify({event:'waypoint',waypoint,tick:r.tick,state:s}));}
   if(waypoint>=waypoints.length){const fish=r.actors.filter(a=>a.id==='pchla').sort((a,b)=>Math.hypot(a.position.x-s.x,a.position.z-s.z)-Math.hypot(b.position.x-s.x,b.position.z-s.z))[0];if(fish)target=[fish.position.x,fish.position.z];}
   const desired=Math.round(Math.atan2(-(target[0]-s.x),target[1]-s.z)*32768/Math.PI)&65535,delta=((desired-s.yawUnits)<<16)>>16;
   await key('ArrowLeft',delta< -700);await key('ArrowRight',delta>700);await key('ArrowUp',true);
   await key('Space',!!target[2]);
  }
  await page.waitForTimeout(death&&!respawn&&s.deathTicks>480?4:32);
 }
 await release();report.final=await sample();report.deathObserved=death;report.respawnObserved=respawn;await page.screenshot({path:prefix+'-final.png'});
 report.retryFrames=await page.evaluate(()=>window.__retryFrames);
 console.log(JSON.stringify({event:'final',death,respawn,state:last.state,tick:last.tick,errors:report.errors,requests:report.requests}));
 if(!death||!respawn)throw new Error('No ordinary death and checkpoint respawn completed within the route bound.');
 if(report.respawn.state.animation!=='enter'||report.respawn.state.health!==100||report.respawn.state.lives!==report.death.state.lives-1||report.respawn.state.coins!==report.death.state.coins)throw new Error('Checkpoint restoration invariants failed.');
 if(!report.angel?.deathPresentation.angelVisible||report.angel.deathPresentation.heroAlpha<=0||report.angel.deathPresentation.shadowVisible!==false)throw new Error('Ordinary death angel/body fade was not visible.');
 if(report.final.deathPresentation.active||!report.final.deathPresentation.heroVisible)throw new Error('Checkpoint respawn did not reset death presentation after its retained first draw.');
 //Route polling and screenshots may observe the live player several updates
 //after restoration. Exact clock assertions use the independent RAF record
 //of the first retained draw, not that slower observation's wall-clock delay.
 const first=report.retryFrames.find(r=>r.draw),retry=first?.retry,cp=report.checkpoint.checkpointDispatch;
 if(!retry||retry.tick!==cp.tick||retry.nextTick!==cp.tick+1||retry.playerTick!==cp.tick+1||retry.bootstrap||!retry.retainedDraw||retry.phase.phase!==0)throw new Error('Nonzero checkpoint retry dispatched or misaligned its restored tick.');
 if(!first||first.tick!==retry.nextTick||first.phase.phase!==0)throw new Error('No retained first retry presentation was observed.');
 if(JSON.stringify(first.draw.meshPosition)!==JSON.stringify(['x','y','z'].map(k=>first.draw.retained.position[k])))throw new Error('First retry mesh did not use the retained native draw pose.');
 if(!report.retryFrames.some(r=>!r.draw&&r.phase.phase>0))throw new Error('Retained retry draw was not released by a real update.');
 if(report.death.transitionPresentation){
  const dying=report.samples.filter(r=>r.state?.health<=0&&r.transitionPresentation?.fade.mode===2),fadeRows=dying.filter(r=>r.transitionPresentation.frame.fade.alpha>0);
  if(!fadeRows.length||!dying.some(r=>r.state.deathTicks>=800))throw new Error('Ordinary retry did not retain the500-tick fade completion gate.');
  for(const row of fadeRows){const p=row.transitionPresentation,elapsed=(p.lastTick-p.fade.start)>>>0,expected=Math.min(255,Math.trunc(elapsed*255/500));if(p.fade.duration!==500||p.frame.fade.alpha!==expected)throw new Error('Observed death fade does not follow the original tick arithmetic.');}
  const returned=report.respawn.transitionPresentation;
  if(returned.mask.mode!==1||returned.mask.model!==0||returned.mask.duration!==125||returned.frame.fade.alpha!==0)throw new Error('Restored checkpoint did not start the original opening mask.');
  report.transitionCheck={scope:'Observed ordinary death beyondcounter800, exact sampled500-tick fade alpha and125-tick opening mask after trusted checkpoint retry. Complete native pixel equality remains separate.',fadeSamples:fadeRows.length,lastDyingCounter:Math.max(...dying.map(r=>r.state.deathTicks)),opening:returned.mask};
 }
 if(report.errors.length||report.requests.length)throw new Error('Browser or asset loading errors occurred.');
} catch(e){report.failure=String(e.stack||e);process.exitCode=1;console.error(report.failure);}
finally{
 //Keep the first-render evidence even when routing or an earlier invariant
 //fails. A closed/crashed page must not erase frames already retrieved.
 if(page)try{report.retryFrames=await page.evaluate(()=>window.__retryFrames??[]);}catch{}
 await fs.writeFile(prefix+'.json',JSON.stringify(report,null,2)+'\n');await browser.close();
}
