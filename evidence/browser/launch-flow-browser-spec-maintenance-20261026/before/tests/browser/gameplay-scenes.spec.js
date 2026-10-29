import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createNativeCampaign,writeNativeSave} from '../../src/game/native-save.js';
const manifest=JSON.parse(await fs.readFile('public/assets/manifest.json','utf8'));
const progression=JSON.parse(await fs.readFile('public/assets/progression.json','utf8'));
const entries=[...manifest.progression.map((scene,index)=>({scene,index,bonus:false})),...manifest.scenes.filter(s=>s.id.startsWith('bonus.')).map(s=>({scene:s.id,index:0,bonus:true}))];
for(const {index,scene,bonus}of entries)test(`${scene} active gameplay entry resolves scripts and simulates`,async({page})=>{
 await page.setViewportSize({width:640,height:480});const errors=[],missing=[];
 page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
 if(bonus){const fixture=structuredClone(progression);fixture.levels[0].scene=scene;await page.route('**/assets/progression.json',route=>route.fulfill({json:fixture}));}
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
 const start=await page.evaluate(()=>window.__kao.tick);await page.waitForFunction(start=>window.__kao.tick>=start+125,start);
 const evidence=await page.evaluate(()=>({bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),scene:window.__kao.scene,tick:window.__kao.tick,state:window.__kao.state,actors:window.__kao.actors,pending:window.__kao.pendingSystems,unsupportedEvents:window.__kao.unsupportedEvents,resources:window.__kao.resources,rendering:window.__kao.rendering,status:document.querySelector('#status').innerText}));
 await fs.writeFile(`evidence/browser/gameplay-entry-${scene}.json`,JSON.stringify({scope:`Seeded current-save entry with125 idle simulation ticks.${bonus?' Test-only progression response maps slot0 to this bonus scene, bypassing its entry trigger.':''} Full player/AI/effects/event adapters; not normal unlock progression, bonus entry/return, route completion, combat success or victory.`,evidence,errors,missing},null,2));
 expect(evidence.scene).toBe(scene);expect(evidence.unsupportedEvents).toEqual([]);expect(errors).toEqual([]);expect(missing).toEqual([]);expect(evidence.status).toBe('');
 expect(evidence.pending).toEqual([]);
 const presentation=await page.evaluate(()=>window.__kao.playerPresentation);
 expect(presentation.accessories.map(o=>o.name)).toEqual(['level.20','level.21','level.22','level.23','boss.04','bonus.20'].includes(scene)?['cosmos','bottle']:[]);
 for(const accessory of presentation.accessories){expect(accessory.visible).toBe(true);expect(accessory.heroTexture).toBe(true);expect(accessory.matrix.every(Number.isFinite)).toBe(true);}
 if(scene==='boss.04')await page.screenshot({path:'evidence/browser/boss04-helmet-entry.png'});
 expect(evidence.rendering.particleOrder.unassigned).toEqual([]);expect(evidence.rendering.particleOrder.opaque).toEqual([]);
 expect(evidence.rendering.worldOrder.unassigned).toEqual([]);expect(evidence.rendering.worldOrder.opaque).toEqual([]);
 if(evidence.rendering.sea.enabled){expect(evidence.rendering.sea.vertices).toBeGreaterThan(0);expect(evidence.rendering.sea.layer).toBe(4);await page.screenshot({path:`evidence/browser/sea-entry-${scene}.png`});}
 for(const n of [evidence.state.x,evidence.state.y,evidence.state.z])expect(Number.isFinite(n)).toBe(true);
});
