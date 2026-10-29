/** Reopen the actual earned profile and verify Level6 completion through ordinary Continue/named Load. */
import fs from 'node:fs/promises';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import path from 'node:path';
import {chromium} from 'playwright';
import {parseNativeSave} from '../src/game/native-save.js';
const expected=JSON.parse(await fs.readFile('evidence/browser/earned-level06-completion-summary.json','utf8')).map;
const root=process.cwd(),url=process.argv[2]||'http://127.0.0.1:4179/';
const profile=path.join(root,'.local/reference/earned-level03/profile'),prefix=path.join(root,'evidence/browser/earned-level06-reload');
const report={scope:'Reopen the existing actually earned browser profile. Trusted Begin/skip/Continue, then ordinary Load Game Slot6. No storage writes, save fabrication or game-state injection.',profile,url,errors:[],requests:[]};
const context=await chromium.launchPersistentContext(profile,{executablePath:'/usr/bin/chromium-browser',headless:true,viewport:{width:640,height:480},args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
try{
 const page=context.pages()[0]||await context.newPage();page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.requests.push({url:r.url(),status:r.status()});});
 const network=await context.newCDPSession(page);await network.send('Network.setCacheDisabled',{cacheDisabled:true});report.cacheDisabled=true;
 await page.goto(url);report.bundles=await page.evaluate(()=>[...document.scripts].map(s=>s.src));assert(report.bundles.some(s=>s.endsWith('/index-7Ff1pqH5.js')),'Unexpected frozen build');report.storageBefore=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));
 const stored=JSON.parse(report.storageBefore['kao-port-v1:campaign:0']).data.bytes,bytes=Uint8Array.from(stored);report.nativeSaveSha256=crypto.createHash('sha256').update(bytes).digest('hex');report.nativeCampaign=parseNativeSave(bytes);
 assert.equal(report.nativeSaveSha256,'322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b');assert.equal(report.nativeCampaign.currentLevel,6);assert.equal(report.nativeCampaign.coins,expected.inventory.coins);assert.equal(report.nativeCampaign.lives,expected.inventory.lives);assert.equal(report.nativeCampaign.levels.filter(l=>l.unlocked).length,7);assert.ok(report.nativeCampaign.levels[5].mainCoins>0);
 await page.locator('#begin').click();for(const film of ['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.continueMap=await page.evaluate(()=>__kao.map);await page.screenshot({path:prefix+'-continue.png'});
 assert.equal(report.continueMap.sceneId,'boss.01');assert.equal(report.continueMap.unlocked.filter(Boolean).length,7);assert.equal(report.continueMap.inventory.coins,expected.inventory.coins);assert.equal(report.continueMap.inventory.lives,expected.inventory.lives);
 await page.getByRole('button',{name:'Menu',exact:true}).click();await page.getByRole('button',{name:'Load game',exact:true}).click();report.slotLabels=await page.locator('#slot-list button').allTextContents();await page.getByRole('button',{name:'Slot 6: KAO6.SAV',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap');report.namedLoadMap=await page.evaluate(()=>__kao.map);await page.screenshot({path:prefix+'-named-slot6.png'});
 assert.deepEqual(report.namedLoadMap,report.continueMap);report.storageAfter=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage)));assert.deepEqual(report.errors,[]);assert.deepEqual(report.requests,[]);report.passed=true;
 console.log(JSON.stringify({passed:true,scene:report.continueMap.sceneId,coins:report.continueMap.inventory.coins,unlocked:7,errors:report.errors}));
}catch(e){report.failure=String(e.stack||e);throw e;}
finally{await fs.writeFile(prefix+'.json',JSON.stringify(report,null,2)+'\n');await context.close();}
