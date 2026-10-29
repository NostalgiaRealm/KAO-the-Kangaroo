import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';
import {TriangleWorld} from '../../src/game/collision.js';
import {NativeObjectStates} from '../../src/object-state.js';
import {PLAYER_ICE_FIXTURE as fixture,playerIceFixtureScene,iceRootOnlyEndpoint} from '../../tools/fixtures/player-ice.js';

test('Level11 authored ice adds native inertia beyond root motion and permits a keyboard return to ordinary floor',async({page})=>{
 await page.setViewportSize({width:640,height:480});
 const report={scope:'Synthetic Normal native current-save selects Level11; only scene.spawn position and yaw are changed. Geometry, programs, enemies, pickups and all gameplay systems are original production inputs. Trusted ArrowUp enters authored material1; no-key drift is measured beyond the original root integral, then trusted ArrowLeft returns to adjacent ordinary floor. Existing detached pose/frame/phase getters only; no engine writes. Bounded integration, not earned entry, full-level completion, physical-device validation or native pixels.',errors:[],missing:[]};
 page.on('pageerror',e=>report.errors.push(e.message));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});let source;
 await page.route('**/assets/scenes/level.11.json',async route=>{
  const response=await route.fetch(),text=await response.text();source=JSON.parse(text);const modified=playerIceFixtureScene(source);
  assert.deepEqual({...modified,spawn:source.spawn},source);assert.equal(modified.spawn.enabled,source.spawn.enabled);assert.deepEqual([modified.spawn.rotationRaw[0],modified.spawn.rotationRaw[2]],[source.spawn.rotationRaw[0],source.spawn.rotationRaw[2]]);
  report.sceneSourceSha256=createHash('sha256').update(text).digest('hex');report.originalSpawn=structuredClone(source.spawn);report.fixtureSpawn=structuredClone(modified.spawn);report.changedFields=['spawn.position','spawn.rotationRaw[1]'];await route.fulfill({response,json:modified});
 });
 const campaign=createNativeCampaign();campaign.currentLevel=fixture.levelIndex;campaign.levels[fixture.levelIndex].unlocked=1;const record={format:'kao-save-v4',bytes:[...writeNativeSave(campaign)]};
 await page.addInitScript(record=>{
  localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record}));window.__iceRows=[];let previous=-1;
  function observe(){const k=window.__kao;if(k?.scene==='level.11'&&k.state&&k.tick!==previous){previous=k.tick;window.__iceRows.push({tick:k.tick,state:k.state,phase:k.playerPhase,mode:k.mode});}requestAnimationFrame(observe);}requestAnimationFrame(observe);
 },record);
 const capture=()=>page.evaluate(()=>({tick:__kao.tick,state:__kao.state,phase:__kao.playerPhase,mode:__kao.mode}));
 try{
  await page.goto('/');await page.locator('#begin').click();for(const film of['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));await page.keyboard.press('Escape');}
  await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));if(await page.locator('#pause').isVisible())await page.locator('#resume').click();await page.keyboard.press('Escape');await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.getByRole('button',{name:'Start LEVEL.11',exact:true}).click();
  await page.waitForFunction(()=>__kao.scene==='level.11'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  const modelResponse=await page.request.get('/assets/models/charact/denis.win/output.bin.json'),modelText=await modelResponse.text(),model=JSON.parse(modelText);report.modelSourceSha256=createHash('sha256').update(modelText).digest('hex');report.start=await capture();
  await page.keyboard.down('ArrowUp');try{await page.waitForFunction(t=>__kao.state.animation==='ice'||__kao.state.health<100||__kao.tick>t+500,report.start.tick);}finally{await page.keyboard.up('ArrowUp');}
  report.entry=await capture();expect(report.entry.state.animation).toBe('ice');expect(report.entry.state.health).toBe(100);
  await page.waitForFunction(t=>__kao.tick>=t+60||__kao.state.health<100,report.entry.tick);report.driftStart=await capture();
  await page.waitForFunction(t=>__kao.tick>=t+80||__kao.state.health<100,report.driftStart.tick);report.driftEnd=await capture();
  for(const mark of[report.driftStart,report.driftEnd]){expect(mark.state.animation).toBe('ice');expect(mark.state.health).toBe(100);expect(mark.state.yawUnits).toBe(fixture.yaw);expect(mark.state.z).toBeCloseTo(fixture.position[2],2);}
  //An old implementation still glides on the ICE root table. Comparing with
  //that table prevents a false pass based only on animation and displacement.
  report.rootOnly=iceRootOnlyEndpoint(report.driftStart,report.driftEnd.tick,model.motions.find(m=>m.name==='ice'));report.residual=report.driftEnd.state.x-report.rootOnly.x;report.driftTicks=report.driftEnd.tick-report.driftStart.tick;report.residualPerTick=report.residual/report.driftTicks;
  expect(report.driftTicks).toBeGreaterThanOrEqual(80);expect(report.driftTicks).toBeLessThan(120);expect(report.residualPerTick).toBeGreaterThan(.098);expect(report.residualPerTick).toBeLessThan(.102);
  report.turnStart=await capture();await page.keyboard.down('ArrowLeft');try{await page.waitForFunction(t=>(__kao.state.yawUnits<=18000&&__kao.state.yawUnits>=15000)||__kao.state.health<100||__kao.tick>t+230,report.turnStart.tick);}finally{await page.keyboard.up('ArrowLeft');}
  report.turnRelease=await capture();expect(report.turnRelease.state.yawUnits).toBeGreaterThanOrEqual(15000);expect(report.turnRelease.state.yawUnits).toBeLessThanOrEqual(18000);
  await page.waitForFunction(t=>__kao.state.animation==='stop'||__kao.state.health<100||__kao.tick>t+600,report.turnRelease.tick);await page.locator('#pause-button').click();report.end=await capture();report.rows=await page.evaluate(()=>window.__iceRows);
  const world=new TriangleWorld(source.collisions,256,{objectStates:new NativeObjectStates(source)});report.floors=Object.fromEntries(['start','driftStart','driftEnd','end'].map(key=>{const h=world.floorAt(report[key].state,{above:50});return[key,h?{y:h.y,material:(h.surfaceFlags&60)>>>2,owner:h.object}:null];}));
  expect(report.floors.start.material).toBe(0);for(const key of['driftStart','driftEnd']){expect(report.floors[key].material).toBe(1);expect(report.floors[key].owner).toBe(fixture.iceOwner);}expect(report.floors.end.material).toBe(0);
  expect(report.end.state.animation).toBe('stop');expect(report.end.state.x).toBeGreaterThan(4850);expect(report.end.state.x).toBeLessThan(5100);expect(report.end.state.health).toBe(100);expect(Math.abs(report.end.state.y-report.floors.end.y)).toBeLessThan(1);
  expect(report.rows.filter(r=>r.tick>=report.start.tick).every(r=>r.state.health===100&&r.state.deathTicks===0)).toBe(true);
  report.pending=await page.evaluate(()=>__kao.pendingSystems);report.unsupported=await page.evaluate(()=>__kao.unsupportedEvents);expect(report.pending).toEqual([]);expect(report.unsupported).toEqual([]);expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  await page.screenshot({path:'evidence/browser/player-ice-fixture.png'});
 }catch(error){report.failure=String(error);throw error;}finally{
  await page.keyboard.up('ArrowUp').catch(()=>{});await page.keyboard.up('ArrowLeft').catch(()=>{});report.bundle=await page.evaluate(()=>document.querySelector('script[type="module"][src]')?.getAttribute('src')).catch(()=>null);report.rows??=await page.evaluate(()=>window.__iceRows).catch(()=>[]);report.last=await capture().catch(()=>null);await fs.writeFile('evidence/browser/player-ice-fixture.json',JSON.stringify(report,null,2)+'\n');
 }
});
