import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';

for(const [scene,index] of [['boss.01',6],['boss.02',12],['boss.03',18],['boss.04',23],['boss.05',29]])test(`${scene} controlled save fixture loads and simulates its original boss assets`,async({page})=>{
  const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
  const state=createNativeCampaign();state.currentLevel=index;state.levels[index].unlocked=1;
  const record={format:'kao-save-v4',bytes:[...writeNativeSave(state)]};
  await page.addInitScript(record=>localStorage.setItem('kao-port-v1:campaign:0',JSON.stringify({version:1,data:record})),record);
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'CONTINUE',exact:true}).click();
  await page.getByRole('button',{name:`Start ${scene.toUpperCase()}`,exact:true}).click();
  await page.waitForFunction(scene=>window.__kao.scene===scene&&window.__kao.state&&document.querySelector('#loading').hidden,scene);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  const start=await page.evaluate(()=>window.__kao.tick);await page.waitForFunction(start=>window.__kao.tick>=start+250,start);
  await page.screenshot({path:`evidence/browser/${scene}-fixture.png`});
  const evidence=await page.evaluate(()=>({scene:window.__kao.scene,state:window.__kao.state,actors:window.__kao.actors,pending:window.__kao.pendingSystems,resources:window.__kao.resources}));
  await fs.writeFile(`evidence/browser/${scene}-fixture.json`,JSON.stringify({scope:'Controlled browser save fixture; not normal campaign progression or victory verification',evidence,errors,missing},null,2));
  expect(evidence.actors.length).toBeGreaterThan(0);expect(errors).toEqual([]);expect(missing).toEqual([]);
});
