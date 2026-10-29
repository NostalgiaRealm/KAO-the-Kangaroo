/** Persistent UI-only playthrough with explicit migration of an actually earned save.
 * Commands control Playwright keyboard input; they never write game state. */
import fs from 'node:fs/promises';import path from 'node:path';import crypto from 'node:crypto';import {chromium} from 'playwright';
import {ObservedSlideController} from './observed_slide_controller.mjs';
import {readEarnedBoundary,verifyBoundaryStorage} from './earned_boundary.mjs';
const root=process.cwd(),label=process.argv[3]||'earned-level02';if(!/^[a-zA-Z0-9_-]+$/.test(label))throw new Error('Invalid run label');
const dir=path.join(root,'.local/reference',label==='earned-level02'?'level02-playthrough':label),prefix=path.join(root,'evidence/browser',label);await fs.mkdir(dir,{recursive:true});
const stage=Number(process.env.KAO_EARNED_STAGE||2);if(!Number.isInteger(stage)||stage<1||stage>31)throw new Error('Unsupported earned stage');
const boundary=stage>=12?await readEarnedBoundary(process.env.KAO_EARNED_BOUNDARY,stage):null;
const sceneId=boundary?.summary.map.sceneId??(stage===7?'boss.01':`level.${String(stage).padStart(2,'0')}`),expectedCoins=boundary?.summary.map.inventory.coins??(stage===11?544:stage===10?444:stage===9?325:stage>=7?246:stage===6?204:stage===5?190:stage===4?121:stage===3?93:50);
const url=process.argv[2]||'http://127.0.0.1:4179/';const storagePath=boundary?.storagePath??path.join(root,stage===11?'evidence/browser/earned-level10-crp-completion-storage.json':stage===10?'evidence/browser/earned-level09-crp-completion-storage.json':stage===9?'evidence/browser/earned-level08-completed-storage.json':stage===8?'evidence/browser/earned-boss01-completed-storage.json':stage===7?'evidence/browser/earned-level06-completed-storage.json':stage===6?'evidence/browser/earned-level05-completed-storage.json':stage===5?'evidence/browser/earned-level04-completed-storage.json':stage===4?'evidence/browser/earned-level03-completed-storage.json':stage===3?'evidence/browser/earned-level02-completed-storage.json':'evidence/browser/fresh-level01-completed-storage.json'),storageBytes=boundary?.storageBytes??(stage===1?null:await fs.readFile(storagePath)),storage=storageBytes?JSON.parse(storageBytes):null;
const stage11SaveSha='27f6b518c097b6b88664cf3ca51ade0965449239c81108f860755a804159c357';
const stage10SaveSha='7344c8e2cca22a89bdb89261c000af364e0d861325dbd99529ed8b4aa01d33fc';
const stage9SaveSha='9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f';
if(stage>=9&&!process.env.KAO_EXPECT_BUNDLE)throw Error('Level09 continuation requires an exact expected bundle');
const stage8SaveSha='fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413';
const saveHash=value=>crypto.createHash('sha256').update(Uint8Array.from(JSON.parse(value).data.bytes)).digest('hex');
if(stage===11)for(const slot of[0,1]){if(!storage?.[`kao-port-v1:campaign:${slot}`]||saveHash(storage[`kao-port-v1:campaign:${slot}`])!==stage11SaveSha)throw Error(`Earned Level10 source slot${slot} differs from verified completion`);}
if(stage===10)for(const slot of[0,9]){if(!storage?.[`kao-port-v1:campaign:${slot}`]||saveHash(storage[`kao-port-v1:campaign:${slot}`])!==stage10SaveSha)throw Error(`Earned Level09 source slot${slot} differs from verified completion`);}
if(stage===9)for(const slot of[0,8]){if(!storage?.[`kao-port-v1:campaign:${slot}`]||saveHash(storage[`kao-port-v1:campaign:${slot}`])!==stage9SaveSha)throw Error(`Earned Level08 source slot${slot} differs from verified completion`);}
if(stage===8)for(const slot of[0,7]){if(!storage?.[`kao-port-v1:campaign:${slot}`]||saveHash(storage[`kao-port-v1:campaign:${slot}`])!==stage8SaveSha)throw Error(`Earned Boss1 source slot${slot} differs from verified completion`);}
const report={scope:`Continuation from exact genuinely earned ${stage===8?'Boss1':`Level ${stage-1}`} completion storage, migrated from prior isolated browser/build. No manufactured unlocks; gameplay uses trusted UI/keyboard only. Read-only state guides input.`,migration:{source:storagePath,sourceSha256:storageBytes?crypto.createHash('sha256').update(storageBytes).digest('hex'):null,oldBundle:stage===9?'index-0uLME36y.js':stage===8?'index-Bq65D7IE.js':stage>=6?'index-7Ff1pqH5.js':stage===5?'index-CY6SjLO1.js':stage===4?'index-Bf7Azv-y.js':stage===3?'index-Sz0-0Ekm.js':'index-DSwgMJJq.js',entries:Object.keys(storage||{})},started:new Date().toISOString(),actions:[],samples:[],commands:[],errors:[],requests:[]};
if(stage===9)report.migration.verifiedSaveHashes={current:stage9SaveSha,slot8:stage9SaveSha};
if(stage===8)report.migration.verifiedSaveHashes={current:stage8SaveSha,slot7:stage8SaveSha};
if(stage===1){report.scope='Fresh empty browser storage, New Game Normal through trusted UI/keyboard only. Read-only state guides input; no save, unlock or runtime-state writes.';delete report.migration;}
const reuseProfile=process.argv[4];if(reuseProfile&&!/^[a-zA-Z0-9_-]+$/.test(reuseProfile))throw new Error('Invalid reused profile');
if(stage>=10&&!reuseProfile)throw Error('This stage requires an existing actually earned profile; no storage migration');
const profilePath=reuseProfile?path.join(root,'.local/reference',reuseProfile,'profile'):path.join(dir,'profile');
const context=await chromium.launchPersistentContext(profilePath,{executablePath:'/usr/bin/chromium-browser',headless:true,viewport:{width:640,height:480},args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});const page=context.pages()[0]||await context.newPage(),held=new Set();let last,command=null,slideController=null,seen=0,stop=false,lastSave=0,lastSampleTick=null;
async function key(k,on){on=!!on;if(held.has(k)===on)return;on?held.add(k):held.delete(k);report.actions.push({wall:Date.now(),tick:last?.tick,key:k,pressed:on});await page.keyboard[on?'down':'up'](k);}
async function release(){for(const k of [...held])await key(k,false);}
async function save(){await fs.writeFile(prefix+'.json',JSON.stringify(report,null,2)+'\n');}
async function screenshot(tag){await page.screenshot({path:prefix+'-'+tag+'.png'});}
try{
 page.on('pageerror',e=>{report.errors.push(e.message);(report.errorStacks||=[]).push({wall:Date.now(),tick:last?.tick,stack:e.stack});});page.on('response',r=>{if(r.status()>=400)report.requests.push({url:r.url(),status:r.status()});});
 const network=await context.newCDPSession(page);await network.send('Network.setCacheDisabled',{cacheDisabled:true});report.cacheDisabled=true;
 await page.goto(url);const existing=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:0'));if(stage>=8&&!reuseProfile&&await page.evaluate(()=>Object.keys(localStorage).some(k=>k.startsWith('kao-port-v1:campaign:'))))throw Error(`New Level${stage} profile contains campaign slots; refuse to overwrite them.`);if(existing&&!reuseProfile)throw new Error('Persistent playthrough profile already contains progress; refuse to overwrite it.');
 if(boundary){verifyBoundaryStorage(await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage))),boundary.summary);report.earnedBoundary=boundary.summary;}
 if(reuseProfile){if(!existing)throw new Error('Reused profile has no current campaign');if(stage===5||stage===6||stage===7||stage===8||stage===9||stage===10||stage===11){const actual=crypto.createHash('sha256').update(Uint8Array.from(JSON.parse(existing).data.bytes)).digest('hex');const expectedSave=stage===11?stage11SaveSha:stage===10?stage10SaveSha:stage===9?stage9SaveSha:stage===8?stage8SaveSha:stage===7?'322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b':stage===6?'f251240be5936fccab2a56d0b4a4adfc7dfdf0d9064fb29eae0f3630856b0028':'30f4580989e7a85d52337693472389a2082372946785b402dc77837d57ecb69d';if(actual!==expectedSave)throw new Error('Profile differs from verified genuine prior-level completion');}if(stage===11){const named1=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:1'));if(!named1||saveHash(named1)!==stage11SaveSha)throw Error('Reused Slot1 differs from verified genuine Level10 completion');}if(stage===10){const named9=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:9'));if(!named9||saveHash(named9)!==stage10SaveSha)throw Error('Reused Slot9 differs from verified genuine Level09 completion');}if(stage===8){const named7=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:7'));if(!named7||saveHash(named7)!==stage8SaveSha)throw Error('Reused Slot7 differs from verified genuine Boss1 completion');}if(stage===9){const named8=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:8'));if(!named8||saveHash(named8)!==stage9SaveSha)throw Error('Reused Slot8 differs from verified genuine Level08 completion');}report.migration={method:'Reopen existing earned browser profile, ordinary Continue and level entry, no storage changes.',profile:profilePath,...(stage===11?{verifiedSaveHashes:{current:stage11SaveSha,slot1:stage11SaveSha},oldBundle:process.env.KAO_PREVIOUS_BUNDLE??null}:stage===10?{verifiedSaveHashes:{current:stage10SaveSha,slot9:stage10SaveSha},oldBundle:'index-CRP2wjzP.js'}:stage===9?{verifiedSaveHashes:{current:stage9SaveSha,slot8:stage9SaveSha},oldBundle:'index-0uLME36y.js'}:stage===8?{verifiedSaveHashes:{current:stage8SaveSha,slot7:stage8SaveSha},oldBundle:'index-Bq65D7IE.js'}:stage>=12?{oldBundle:process.env.KAO_PREVIOUS_BUNDLE??null}:{})};}
 else if(stage!==1){await page.evaluate(storage=>{for(const [key,value]of Object.entries(storage))localStorage.setItem(key,value);},storage);await page.reload();}report.bundles=await page.evaluate(()=>[...document.scripts].map(s=>s.src));if(process.env.KAO_EXPECT_BUNDLE&&!report.bundles.some(url=>url.endsWith('/'+process.env.KAO_EXPECT_BUNDLE)))throw new Error('Loaded bundle does not match expected '+process.env.KAO_EXPECT_BUNDLE);
 await page.locator('#begin').click();for(const film of ['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film,{timeout:15000});}await page.waitForFunction(()=>__kao.mode==='intro',null,{timeout:45000});await page.keyboard.press('Escape');if(stage===1){await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();}else{await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.initialMap=await page.evaluate(()=>__kao.map);await screenshot('earned-map');
 if(boundary&&JSON.stringify(report.initialMap)!==JSON.stringify(boundary.summary.map))throw Error('Actual Continue map differs from earned completion receipt');
 if(stage===11&&(report.initialMap.selected!==10||report.initialMap.difficulty!==2||report.initialMap.inventory.gloves!==0||report.initialMap.inventory.lives!==0))throw Error('Level11 actual earned inventory or selection differs');
 if(stage===10&&(report.initialMap.selected!==9||report.initialMap.difficulty!==2||report.initialMap.inventory.gloves!==0||report.initialMap.inventory.lives!==3))throw Error('Level10 actual earned inventory or selection differs');
 if(stage===9&&(report.initialMap.selected!==8||report.initialMap.difficulty!==2||report.initialMap.inventory.gloves!==0||report.initialMap.inventory.lives!==1))throw Error('Level09 actual earned inventory or selection differs');
 if(report.initialMap.unlocked.filter(Boolean).length!==stage||report.initialMap.sceneId!==sceneId||report.initialMap.inventory.coins!==expectedCoins)throw new Error('Migrated save is not the captured earned progression.');
 // Preserve the earned campaign with the game's ordinary named-save UI so
 // subsequent course attempts can use Load after a native-style game over.
 const named=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:1'));
 if(!named){await page.getByRole('button',{name:'Menu',exact:true}).click();await page.getByRole('button',{name:'Save game',exact:true}).click();await page.getByRole('button',{name:'Slot 1: EMPTY SLOT',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.savedEarnedSlot=await page.evaluate(()=>localStorage.getItem('kao-port-v1:campaign:1'));await screenshot('earned-named-save');}
 await page.getByRole('button',{name:`Start ${sceneId.toUpperCase()}`,exact:true}).click();}await page.waitForFunction(sceneId=>__kao.scene===sceneId&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden,sceneId);await screenshot('spawn');if(process.env.KAO_PAUSE_ON_SPAWN==='1'){await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.tick>=300);await page.getByRole('button',{name:'Pause',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='paused');report.pausedOnSpawn=true;}if(process.env.KAO_PREVIOUS_RUN)report.previousRun=process.env.KAO_PREVIOUS_RUN;console.log('Ready for trusted input commands at '+dir+'/command.json');
 while(!stop){
  last=await page.evaluate(()=>({tick:__kao.tick,mode:__kao.mode,scene:__kao.scene,state:__kao.state,playerPhase:__kao.playerPhase,lifecycle:__kao.lifecycle,actors:__kao.actors,vehicle:__kao.vehicle,map:__kao.map,pending:__kao.pendingSystems,unsupportedEvents:__kao.unsupportedEvents}));
  report.unsupportedEvents=last.unsupportedEvents;
  for(const event of last.unsupportedEvents||[])if(!(report.unsupportedEventHistory||=[]).some(e=>e.event===event))report.unsupportedEventHistory.push({event,scene:last.scene,tick:last.tick,wall:Date.now()});
  // Idle animation does not justify copying every actor hundreds of times per
  // minute. Dense command samples retain player/lifecycle state; complete actor
  // state remains available in status.json for read-only route guidance.
  if(last.tick!==lastSampleTick&&(command||last.state?.health<=0||lastSampleTick===null||Math.abs(last.tick-lastSampleTick)>=125)){
   const {tick,mode,scene,state,playerPhase,lifecycle,vehicle}=last;report.samples.push({wall:Date.now(),tick,mode,scene,state,playerPhase,lifecycle,vehicle,...(mode==='worldmap'?{map:last.map}:{})});lastSampleTick=last.tick;
  }
  const incoming=await fs.readFile(path.join(dir,'command.json'),'utf8').then(JSON.parse).catch(()=>null);
  if(incoming&&incoming.seq>seen){await release();slideController=null;seen=incoming.seq;command={...incoming,startTick:last.tick,startWall:Date.now()};report.commands.push(command);console.log(JSON.stringify({accepted:command,state:last.state}));}
  if(command){let done=false;const s=last.state,elapsed=last.tick-command.startTick;
   if(command.kind==='stop'){stop=true;done=true;}
   else if(command.kind==='screenshot'){await screenshot(command.tag||String(seen));done=true;}
   else if(command.kind==='ui'){try{await page.getByRole('button',{name:command.name,exact:true}).click({timeout:5000});if(/^Start (?:LEVEL|BOSS)\./i.test(command.name))await page.waitForFunction(()=>__kao.mode==='playing'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);}catch(error){command.error=String(error.message);await screenshot('ui-command-'+command.seq+'-failed');}done=true;}
   else if(command.kind==='keys'){done=elapsed>=(command.ticks??50)||Date.now()-command.startWall>2000;if(!done)for(const k of command.keys||[])await key(k,true);}
   else if(!s||s.health<=0||last.mode!=='playing'){command.interrupted=last.mode+': health '+s?.health;done=true;}
   else if(elapsed<0&&command.kind!=='wait'){command.interrupted='Simulation clock rewound during input';command.clockRewound=true;done=true;}
   else if(command.kind==='board'){done=!!last.vehicle?.active||elapsed>=(command.maxTicks??800);if(!done){await key('ArrowUp',true);await key('Space',true);}}
   else if(command.kind==='face'){
    const [x,z]=command.target,desired=Math.round(Math.atan2(-(x-s.x),z-s.z)*32768/Math.PI)&65535,delta=((desired-s.yawUnits)<<16)>>16;
    done=Math.abs(delta)<(command.tolerance??700)||elapsed>=(command.maxTicks??240);if(!done){await key('ArrowLeft',delta<0);await key('ArrowRight',delta>0);}
   }
   else if(command.kind==='walk'||command.kind==='fly'){
    const [x,z]=command.target,dist=Math.hypot(x-s.x,z-s.z),desired=Math.round(Math.atan2(-(x-s.x),z-s.z)*32768/Math.PI)&65535,delta=((desired-s.yawUnits)<<16)>>16;
    done=dist<(command.radius??35)||elapsed>=(command.maxTicks??1000)||Date.now()-command.startWall>(command.maxWallMs??20000);
    if(!done){await key('ArrowLeft',delta< -650);await key('ArrowRight',delta>650);await key('ArrowUp',command.kind==='fly'?!!command.accelerate:Math.abs(delta)<4096);await key('ArrowDown',command.kind==='fly'&&!!command.brake);await key('Space',!!command.jump||(command.jumpCycle&&elapsed%125<50));await key('ControlLeft',!!command.attack);}
   }
   else if(command.kind==='slide'){
    slideController??=new ObservedSlideController(command.path,command);
    const steering=slideController.update({...s,tick:last.tick});command.steering=steering;
    (report.slideObservations||=[]).push({tick:last.tick,position:[s.x,s.y,s.z],...steering});
    done=steering.done||elapsed>=(command.maxTicks??18000)||Date.now()-command.startWall>(command.maxWallMs??180000);
    if(done){command.endReason=steering.reason||'bounded duration reached';if(!['section boundary reached','inside requested finish volume','path endpoint reached'].includes(command.endReason)){command.interrupted=command.endReason;command.pauseAfter=true;}}
    else for(const k of ['ArrowLeft','ArrowRight','ArrowUp','ArrowDown','Space','ControlLeft'])await key(k,steering.keys.includes(k));
   }
   else if(command.kind==='checkpoint'){await key('Enter',true);done=s.checkpoints===0||elapsed>=100;}
   else if(command.kind==='wait'){done=elapsed>=(command.ticks??125)||elapsed<0;if(elapsed<0)command.clockRewound=true;}
   else{command.error='Unknown command';done=true;}
   if(done){await release();if(command.pauseAfter&&last.mode==='playing')await page.getByRole('button',{name:'Pause',exact:true}).click();command.result=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state,mode:__kao.mode}));console.log(JSON.stringify({completed:seen,result:command.result}));command=null;await save();}
  }
  await fs.writeFile(path.join(dir,'status.json'),JSON.stringify({command,last,held:[...held],errors:report.errors,requests:report.requests},null,2)+'\n');
  if(Date.now()-lastSave>2000){lastSave=Date.now();await save();}
  await page.waitForTimeout(40);
 }
 report.final=last;report.storage=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));await screenshot('final');
}catch(e){report.failure=String(e.stack||e);console.error(report.failure);process.exitCode=1;}
finally{await release().catch(()=>{});await save();await context.close();}
