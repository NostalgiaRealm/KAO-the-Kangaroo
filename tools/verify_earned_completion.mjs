/** Reopen the genuine profile; inspect ordinary Continue and named Load. */
import fs from 'node:fs/promises';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import path from 'node:path';
import {chromium} from 'playwright';
import {parseNativeSave} from '../src/game/native-save.js';
const [label,slotText,bundle,url='http://127.0.0.1:4179/',profileArgument='.local/reference/earned-level03/profile']=process.argv.slice(2),slot=Number(slotText);
if(!/^earned-[a-zA-Z0-9_-]+$/.test(label)||!Number.isInteger(slot)||slot<1||slot>9||!/^index-[\w-]+\.js$/.test(bundle))throw Error('Expected completion label,slot1..9,and exact bundle');
const expected=JSON.parse(await fs.readFile(`evidence/browser/${label}-completion-summary.json`,'utf8'));
const profile=path.resolve(profileArgument),prefix=path.resolve(`evidence/browser/${label}-reload`),navigation=new URL(url);navigation.searchParams.set('referenceBuild',bundle);
if(!profile.startsWith(path.resolve('.local/reference')+path.sep))throw Error('Use an owned workspace reference profile');
try{await fs.access(prefix+'.json');throw Error('Refusing to overwrite retained restart evidence');}catch(error){if(error.code!=='ENOENT')throw error;}
const report={scope:'Clean restart of the existing actually earned browser profile. Trusted Begin/skip/Continue, then ordinary named Load. All storage observations are read-only; no manufactured unlocks, pose, checkpoint or save writes.',profile,url:navigation.href,slot,bundle,errors:[],requests:[]};
const context=await chromium.launchPersistentContext(profile,{executablePath:'/usr/bin/chromium-browser',headless:true,viewport:{width:640,height:480},args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
try{
 const page=context.pages()[0]||await context.newPage();page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.requests.push({url:r.url(),status:r.status()});});
 const network=await context.newCDPSession(page);await network.send('Network.setCacheDisabled',{cacheDisabled:true});
 await page.goto(navigation.href);report.bundles=await page.evaluate(()=>[...document.scripts].map(s=>s.src));assert(report.bundles.some(s=>s.endsWith('/'+bundle)),'Wrong frozen bundle');
 report.storageBefore=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));
 const bytes=Uint8Array.from(JSON.parse(report.storageBefore['kao-port-v1:campaign:0']).data.bytes);report.nativeSaveSha256=crypto.createHash('sha256').update(bytes).digest('hex');report.nativeCampaign=parseNativeSave(bytes);
 assert.equal(report.nativeSaveSha256,expected.nativeSave.sha256);assert.equal(bytes.length,expected.nativeSave.bytes);
 assert.equal(report.nativeCampaign.currentLevel,expected.map.selected);assert.equal(report.nativeCampaign.coins,expected.map.inventory.coins);assert.equal(report.nativeCampaign.lives,expected.map.inventory.lives);
 assert.equal(report.nativeCampaign.levels.filter(l=>l.unlocked).length,expected.map.unlocked.filter(Boolean).length);
 await page.locator('#begin').click();for(const film of ['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');
 report.continueMap=await page.evaluate(()=>__kao.map);assert.deepEqual(report.continueMap,expected.map);await page.screenshot({path:prefix+'-continue.png'});
 await page.getByRole('button',{name:'Menu',exact:true}).click();await page.getByRole('button',{name:/^load game$/i,exact:true}).click();report.slotLabels=await page.locator('#save-slots button').allTextContents();
 await page.getByRole('button',{name:`Slot ${slot}: KAO${slot}.SAV`,exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.namedLoadMap=await page.evaluate(()=>__kao.map);assert.deepEqual(report.namedLoadMap,expected.map);await page.screenshot({path:prefix+`-named-slot${slot}.png`});
 report.storageAfter=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));assert.deepEqual(report.errors,[]);assert.deepEqual(report.requests,[]);report.passed=true;
 console.log(JSON.stringify({passed:true,scene:report.continueMap.sceneId,coins:report.continueMap.inventory.coins,lives:report.continueMap.inventory.lives,unlocked:report.continueMap.unlocked.filter(Boolean).length,sha256:report.nativeSaveSha256}));
}catch(error){report.failure=String(error.stack||error);throw error;}
finally{await fs.writeFile(prefix+'.json',JSON.stringify(report,null,2)+'\n');await context.close();}
