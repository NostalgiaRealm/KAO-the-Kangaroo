import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash,randomUUID} from 'node:crypto';
import {parentPickupReturnFixture,bonusPickupReturnFixture,PARENT_HEAL_INDEX,PARENT_HEAL_POSITION,PARENT_SETUP,BONUS_FIXTURE_SPAWN,PICKUP_RETURN_SCOPE} from '../fixtures/bonus-return-pickups.js';
const hash=text=>createHash('sha256').update(text).digest('hex');

async function startNormal(page){
 await page.goto('/');await page.locator('#begin').click();
 // Native AVI startup ignores skip keys. Wait for natural movie completion.
 await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:15000});
 await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/,{timeout:15000});
 await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode)&&document.querySelector('#loading').hidden,null,{timeout:45000});
 if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
 await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden);
 if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
}
// Existing checkpoint-texture inspection practice: retrieve a closure handle,
// then invoke only a read/copy function. This never evaluates setters or steps.
async function readPickup(page,cdp){
 const getter=await cdp.send('Runtime.evaluate',{expression:"Object.getOwnPropertyDescriptor(__kao,'scene').get"});
 const name=/return\s+([\w$]+)\s*\?\.\s*id/.exec(getter.result.description)?.[1];
 if(!name)throw Error('Read-only scene getter binding missing');
 const properties=await cdp.send('Runtime.getProperties',{objectId:getter.result.objectId});
 const scopeHandle=properties.internalProperties.find(p=>p.name==='[[Scopes]]')?.value.objectId;
 const scopes=await cdp.send('Runtime.getProperties',{objectId:scopeHandle});let objectId;
 for(const scope of scopes.result.filter(p=>p.value?.objectId)){
  const variables=await cdp.send('Runtime.getProperties',{objectId:scope.value.objectId});
  const scene=variables.result.find(p=>p.name===name&&p.value?.objectId);if(scene){objectId=scene.value.objectId;break;}
 }
 if(!objectId)throw Error('Read-only scene handle missing');
 const result=await cdp.send('Runtime.callFunctionOn',{objectId,returnByValue:true,arguments:[{value:PARENT_HEAL_INDEX}],functionDeclaration:`function(index){return {scene:this.id,tick:__kao.tick,mode:__kao.mode,state:__kao.state,item:structuredClone(this.pickups.items[index]),returnDispatch:__kao.returnDispatch,retryDispatch:__kao.retryDispatch,lifecycle:__kao.lifecycle,leave:__kao.playerLeave,pending:__kao.pendingSystems,unsupported:__kao.unsupportedEvents,status:document.querySelector('#status').textContent};}`});
 if(result.exceptionDetails)throw Error(JSON.stringify(result.exceptionDetails));return result.result.value;
}
const store=page=>page.evaluate(()=>Object.fromEntries(Object.keys(localStorage).sort().map(k=>[k,localStorage.getItem(k)])));

for(const retry of [false,true])test(`bonus return ${retry?'reapplies temporary pickups after a committed production retry':'preserves consumed parent healing without a bonus retry'}`,async({page},testInfo)=>{
 test.setTimeout(90000);await page.setViewportSize({width:640,height:480});
 const caseName=retry?'committed-retry':'death-free',errors=[],missing=[],responses=[],commands=[];
 let result=null,cdp;
 page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
 for(const scene of ['level.01','bonus.01'])await page.route(`**/assets/scenes/${scene}.json`,async route=>{
  const response=await route.fetch(),text=await response.text(),source=JSON.parse(text);
  const fixture=scene==='level.01'?parentPickupReturnFixture(source):bonusPickupReturnFixture(source,{retry});
  responses.push({scene,sourceSha256:hash(text),fixtureSha256:hash(JSON.stringify(fixture)),originalSpawn:source.spawn,fixtureSpawn:fixture.spawn,
   ...(scene==='level.01'?{originalPickup:source.bonuses[PARENT_HEAL_INDEX],fixturePickup:fixture.bonuses[PARENT_HEAL_INDEX],commands:PARENT_SETUP}:{damage:retry?200:50,damageTick:320})});
  await route.fulfill({response,json:fixture});
 });
 await page.addInitScript(()=>{
  const log=window.__pickupReturnTest={rows:[],firstRetry:null};let previous='';
  function sample(){const k=window.__kao;
   if(k?.state&&k.mode==='playing'&&document.querySelector('#loading')?.hidden){
    const key=`${k.scene}:${k.tick}:${k.state.health}:${!!k.retryDispatch}`;
    if(previous!==key&&log.rows.length<6000){previous=key;const row={scene:k.scene,tick:k.tick,state:k.state,retry:k.retryDispatch,returnDispatch:k.returnDispatch,leave:k.playerLeave,lifecycle:k.lifecycle};log.rows.push(row);if(row.scene==='bonus.01'&&row.retry&&!log.firstRetry)log.firstRetry=row;}
   }requestAnimationFrame(sample);
  }requestAnimationFrame(sample);
 });
 try{
  await startNormal(page);
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state.health===85&&window.__kao.tick>=320,null,{timeout:12000});
  await page.locator('#pause-button').click();
  cdp=await page.context().newCDPSession(page);
  const consumed=await readPickup(page,cdp),durable=await store(page);
  expect(consumed.mode).toBe('paused');expect(consumed.tick).toBeLessThan(640);
  expect(consumed.item.type).toBe(1);expect(consumed.item.position).toEqual([...PARENT_HEAL_POSITION]);
  expect(consumed.item.active).toBe(false);expect(consumed.item.collected).toBe(true);expect(consumed.item.hidden).toBe(false);
  expect(consumed.state.health).toBe(85);
  await page.locator('#resume').click();
  await page.waitForFunction(()=>window.__kao.scene==='bonus.01'&&window.__kao.mode==='playing'&&document.querySelector('#loading').hidden,null,{timeout:15000});
  const bonusStart=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state,archive:__kao.playerLeave.parentArchive}));
  expect(bonusStart.state.lives).toBe(consumed.state.lives);expect(bonusStart.archive.sceneId).toBe('level.01');
  if(retry){
   await page.waitForFunction(()=>!!window.__pickupReturnTest.firstRetry,null,{timeout:15000});
   const committed=await page.evaluate(()=>window.__pickupReturnTest.firstRetry);
   expect(committed.retry.bootstrap).toBe(true);expect(committed.retry.tick).toBe(0);
   expect(committed.state.health).toBe(100);expect(committed.state.lives).toBe(consumed.state.lives-1);
   expect(committed.leave.parentArchive.sceneId).toBe('level.01');
  }else{
   await page.waitForFunction(()=>window.__kao.scene==='bonus.01'&&window.__kao.tick>=320&&window.__kao.state.health===35,null,{timeout:10000});
   expect(await page.evaluate(()=>window.__pickupReturnTest.firstRetry)).toBeNull();
  }
  const beforeWalk=await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,state:__kao.state}));
  expect(beforeWalk.scene).toBe('bonus.01');expect(beforeWalk.state.health).toBeGreaterThan(0);
  // The retry fixture re-arms its scripted death at320 on reset. Leave through
  // the nearby original exit before then; do not suppress that script/clock.
  if(retry)expect(beforeWalk.tick).toBeLessThan(150);
  await page.keyboard.down('ArrowUp');
  try{await page.waitForFunction(()=>window.__kao.scene!=='bonus.01'||window.__kao.playerLeave.transition?.kind==='next'||window.__kao.state.health<=0,null,{timeout:5000});}
  finally{await page.keyboard.up('ArrowUp');}
  commands.push({kind:'trusted forward into original return zone',key:'ArrowUp',before:beforeWalk,after:await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,state:__kao.state,leave:__kao.playerLeave}))});
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.returnDispatch&&window.__kao.mode==='playing'&&document.querySelector('#loading').hidden,null,{timeout:15000});
  await page.waitForFunction(()=>window.__kao.transitionPresentation.mask.mode===0&&window.__kao.transitionPresentation.fade.mode===0,null,{timeout:5000});
  await page.locator('#pause-button').click();
  const returned=await readPickup(page,cdp),durableAfter=await store(page);
  expect(returned.mode).toBe('paused');expect(returned.scene).toBe('level.01');expect(returned.leave.parentArchive).toBeNull();
  expect(returned.item.type).toBe(1);expect(returned.item.hidden).toBe(false);expect(returned.item.active).toBe(retry);
  expect(returned.item.collected).toBe(true);expect(returned.item.position).toEqual(consumed.item.position);
  // The fixture item is outside the returned player's30-unit pickup width,
  // so an active respawn cannot be silently recollected before this read.
  expect(Math.abs(returned.state.x-returned.item.position[0])).toBeGreaterThan(30);
  expect(returned.state.health).toBe(retry?100:35);expect(returned.state.lives).toBe(consumed.state.lives-(retry?1:0));
  expect(returned.returnDispatch.returnedHealth).toBe(retry?100:35);expect(returned.pending).toEqual([]);expect(returned.unsupported).toEqual([]);expect(returned.status).toBe('');
  expect(durableAfter).toEqual(durable);
  const observed=await page.evaluate(()=>({...window.__pickupReturnTest,bundle:document.querySelector('script[type="module"][src]').getAttribute('src')}));
  const bonusRows=observed.rows.filter(r=>r.scene==='bonus.01');
  expect(bonusRows.some(r=>r.state.health===0)).toBe(retry);
  const bundleResponse=await page.request.get(observed.bundle);expect(bundleResponse.ok()).toBe(true);
  result={consumed,bonusStart,returned,durableUnchanged:true,...observed,bundleSha256:hash(await bundleResponse.body())};
  expect(errors).toEqual([]);expect(missing).toEqual([]);
  await page.screenshot({path:testInfo.outputPath(`${caseName}.png`)});
 }finally{
  await page.keyboard.up('ArrowUp').catch(()=>{});
  if(!result)result=await page.evaluate(()=>({log:window.__pickupReturnTest,last:window.__kao?{scene:__kao.scene,tick:__kao.tick,state:__kao.state,mode:__kao.mode,leave:__kao.playerLeave,status:document.querySelector('#status')?.textContent}:null})).catch(()=>null);
  await cdp?.detach().catch(()=>{});
  const report={scope:PICKUP_RETURN_SCOPE,caseName,retry,parentHealIndex:PARENT_HEAL_INDEX,parentHealPosition:PARENT_HEAL_POSITION,bonusFixtureSpawn:BONUS_FIXTURE_SPAWN,responses,commands,result,errors,missing};
  await fs.mkdir('evidence/browser',{recursive:true});const evidence=`evidence/browser/bonus-return-pickups-${caseName}-${randomUUID()}.json`;
  await fs.writeFile(evidence,JSON.stringify(report,null,2)+'\n',{flag:'wx'});await testInfo.attach('bonus-return-pickups',{path:evidence,contentType:'application/json'});
 }
});
