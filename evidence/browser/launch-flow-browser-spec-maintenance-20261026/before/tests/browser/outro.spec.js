import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import {createHash,randomUUID} from 'node:crypto';
import path from 'node:path';
import {bossOutroEntryFixture,outroCampaignFixture,OUTRO_FIXTURE_COMMAND,OUTRO_FIXTURE_SCOPE} from '../fixtures/outro-transition.js';
import {parseNativeSave} from '../../src/game/native-save.js';

const tag=process.env.OUTRO_TEST_TAG||`outro-transition-${randomUUID()}`;
if(!/^[A-Za-z0-9_-]+$/.test(tag))throw Error('Unsafe OUTRO_TEST_TAG');
const output=path.join('evidence/browser',tag);
const sha=text=>createHash('sha256').update(text).digest('hex');

test('boss05 exit fixture plays all four original outro shots with source masks before committing the map',async({page})=>{
  test.setTimeout(210000);await fs.mkdir(output);
  const expectedBundle=process.env.OUTRO_EXPECTED_BUNDLE;expect(expectedBundle,'Set frozen OUTRO_EXPECTED_BUNDLE').toBeTruthy();
  const bundleSha256=sha(await fs.readFile(path.join('dist/assets',expectedBundle)));
  await page.setViewportSize({width:640,height:480});
  const errors=[],missing=[],fixtureResponses=[],filmResponses=[],responseTasks=[];let result=null,passed=false;
  const metadata=JSON.parse(await fs.readFile('dist/assets/progression.json','utf8'));
  const manifest=JSON.parse(await fs.readFile('dist/assets/manifest.json','utf8'));
  const seed=outroCampaignFixture(metadata),seedEnvelope=JSON.stringify({version:1,data:seed});
  const expected=await Promise.all(manifest.outro.map(async item=>{
    const text=await fs.readFile(`dist/assets/scenes/${item.scene}.json`,'utf8'),data=JSON.parse(text);
    return {scene:item.scene,ticks:(data.camera.tracks[0].frameCount-1)*8,sourceSha256:sha(text)};
  }));
  page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
  page.on('response',response=>{
    if(response.status()>=400)missing.push({url:response.url(),status:response.status()});
    const path=new URL(response.url()).pathname;
    if(path.startsWith('/assets/scenes/movies/outro/')&&path.endsWith('.json'))responseTasks.push(response.text().then(text=>filmResponses.push({scene:path.slice('/assets/scenes/'.length,-5),sourceSha256:sha(text)})));
  });
  await page.route('**/assets/scenes/boss.05.json',async route=>{
    const response=await route.fetch(),text=await response.text(),source=JSON.parse(text);
    fixtureResponses.push({sourceSha256:sha(text),appendedInitialCommand:OUTRO_FIXTURE_COMMAND,originalVictoryRule:source.scripts.prog_run});
    await route.fulfill({response,json:bossOutroEntryFixture(source)});
  });
  await page.addInitScript(envelope=>{
    // Preserve passive response timing across startup resource volume.
    performance.setResourceTimingBufferSize(10000);
    // Seed only a fresh context's stored campaign, before the application
    // starts. The observer below copies diagnostics and never invokes or
    // assigns engine state, changes clocks, or advances a film manually.
    localStorage.setItem('kao-port-v1:campaign:0',envelope);
    const observed=window.__outroTest={clips:[],departures:[],loadingBetweenShots:[],preparedScenes:[],startedAt:null,finished:null};
    let previousBossTick=-1;
    const sample=()=>{
      const k=window.__kao,loading=!document.querySelector('#loading')?.hidden;
      if(k&&!loading&&k.scene==='boss.05'&&k.mode==='playing'&&k.tick!==previousBossTick){
        previousBossTick=k.tick;
        if(k.playerLeave?.transition)observed.departures.push({tick:k.tick,transition:k.playerLeave.transition});
      }
      if(observed.clips.length>0&&observed.clips.length<4&&loading)observed.loadingBetweenShots.push({scene:k?.scene,tick:k?.tick});
      if(k&&!loading&&k.mode==='intro'&&k.scene?.startsWith('movies/outro/')){
        if(observed.startedAt===null){observed.startedAt=performance.now();observed.preparedScenes=performance.getEntriesByType('resource').filter(e=>new URL(e.name).pathname.startsWith('/assets/scenes/movies/outro/')&&new URL(e.name).pathname.endsWith('.json')).map(e=>({path:new URL(e.name).pathname,responseEnd:e.responseEnd}));}
        let clip=observed.clips.at(-1);
        if(clip?.scene!==k.scene){clip={scene:k.scene,firstTick:k.tick,lastTick:k.tick,masks:[],savedBefore:localStorage.getItem('kao-port-v1:campaign:0'),extraBefore:k.map.unlocked[30]};observed.clips.push(clip);}
        clip.lastTick=k.tick;clip.saveUnchanged=localStorage.getItem('kao-port-v1:campaign:0')===envelope;
        const p=k.transitionPresentation;
        if(p.frame.mask&&clip.masks.at(-1)?.tick!==k.tick)clip.masks.push({tick:k.tick,presentation:p});
      }
      if(observed.clips.length&&k?.mode==='worldmap'){
        observed.finished={wallMilliseconds:performance.now()-observed.startedAt,map:k.map,saved:localStorage.getItem('kao-port-v1:campaign:0'),audio:k.audio,resources:k.resources};return;
      }
      requestAnimationFrame(sample);
    };requestAnimationFrame(sample);
  },seedEnvelope);
  try{
    await page.goto('/');expect(await page.locator('script[type=module]').getAttribute('src')).toBe('./assets/'+expectedBundle);await page.locator('#begin').click();
    await page.waitForFunction(()=>window.__kao.mode==='intro'&&document.querySelector('#loading').hidden,null,{timeout:60000});
    await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
    await page.waitForFunction(()=>window.__kao.mode==='menu'&&window.__kao.transitionPresentation.mask.mode===0);
    await page.locator('[data-menu=continue]').click();
    await expect(page.getByRole('button',{name:'BOSS.05',exact:true})).toHaveAttribute('aria-pressed','true');
    await page.getByRole('button',{name:'BOSS.05',exact:true}).click();
    await page.waitForFunction(()=>window.__outroTest.clips.length>0,null,{timeout:35000});
    await page.screenshot({path:path.join(output,'first-opening.png')});
    await page.evaluate(()=>new Promise((resolve,reject)=>{
      const start=performance.now();
      const sample=()=>{
        if(window.__outroTest.finished){resolve();return;}
        if(['paused','gate','menu'].includes(window.__kao.mode)){reject(new Error(`Outro stopped: ${window.__kao.mode} ${document.querySelector('#status').textContent}`));return;}
        if(performance.now()-start>150000){reject(new Error('Outro did not finish within150seconds after first shot'));return;}
        requestAnimationFrame(sample);
      };sample();
    }));
    await Promise.all(responseTasks);
    result=await page.evaluate(()=>({...window.__outroTest,bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),status:document.querySelector('#status').textContent}));
    expect(fixtureResponses).toHaveLength(1);expect(result.departures.length).toBeGreaterThan(0);
    for(const row of result.departures){expect(row.transition.kind).toBe('next');expect(row.transition.target).toBe('');expect(row.transition.due-row.transition.start).toBe(125);}
    expect(result.clips.map(c=>c.scene)).toEqual(expected.map(c=>c.scene));
    // Source identity is independent of response-observer callback order;
    // shot playback order is asserted above. Each exact source loads once.
    expect([...filmResponses].sort((a,b)=>a.scene.localeCompare(b.scene))).toEqual(expected.map(({scene,sourceSha256})=>({scene,sourceSha256})).sort((a,b)=>a.scene.localeCompare(b.scene)));
    expect(result.preparedScenes).toHaveLength(4);
    expect(result.preparedScenes.map(e=>e.path).sort()).toEqual(expected.map(e=>'/assets/scenes/'+e.scene+'.json').sort());
    for(const resource of result.preparedScenes)expect(resource.responseEnd).toBeLessThanOrEqual(result.startedAt);
    expect(result.loadingBetweenShots).toEqual([]);
    const opens=[],closes=[];
    for(const [index,clip] of result.clips.entries()){
      expect(clip.firstTick).toBeLessThanOrEqual(32);expect(clip.lastTick).toBeLessThanOrEqual(expected[index].ticks);expect(clip.lastTick).toBeGreaterThanOrEqual(expected[index].ticks-32);
      expect(clip.savedBefore).toBe(seedEnvelope);expect(clip.saveUnchanged).toBe(true);expect(clip.extraBefore).toBe(false);
      for(const {tick,presentation:p} of clip.masks){
        expect(p.frame.fade.alpha).toBe(0);expect(p.mask.model).toBe(0);
        expect(p.lastTick).toBe(Math.max(0,tick-1));
        const key={scene:clip.scene,start:p.mask.start,duration:p.mask.duration,model:p.mask.model};
        const list=p.mask.mode===1?opens:p.mask.mode===2?closes:null;
        if(list&&!list.some(x=>JSON.stringify(x)===JSON.stringify(key)))list.push(key);
      }
    }
    expect(opens).toEqual([{scene:expected[0].scene,start:0,duration:125,model:0}]);
    expect(closes).toEqual([{scene:expected[3].scene,start:3716,duration:124,model:0}]);
    expect(result.finished.map.selected).toBe(30);expect(result.finished.map.unlocked[30]).toBe(true);
    const saved=parseNativeSave(Uint8Array.from(JSON.parse(result.finished.saved).data.bytes));
    expect(saved.currentLevel).toBe(30);expect(saved.levels[30].unlocked).toBe(1);expect(result.finished.saved).not.toBe(seedEnvelope);
    expect(result.status).toBe('');expect(errors).toEqual([]);expect(missing).toEqual([]);
    await expect(page.locator('#world-map')).toBeVisible();await page.screenshot({path:path.join(output,'committed-map.png')});passed=true;
  }finally{
    if(!result)result=await page.evaluate(()=>({...window.__outroTest,last:{scene:window.__kao?.scene,mode:window.__kao?.mode,tick:window.__kao?.tick,status:document.querySelector('#status')?.textContent}})).catch(()=>null);
    await fs.mkdir('evidence/browser',{recursive:true});
    await fs.writeFile(path.join(output,'report.json'),JSON.stringify({passed,scope:OUTRO_FIXTURE_SCOPE,expectedBundle,bundleSha256,harnessSha256:sha(await fs.readFile(new URL(import.meta.url))),expected,fixtureResponses,filmResponses,result,errors,missing},null,2));
  }
});
