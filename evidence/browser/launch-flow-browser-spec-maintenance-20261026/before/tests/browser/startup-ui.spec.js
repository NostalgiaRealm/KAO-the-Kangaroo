import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('both startup movies complete naturally in order and resume after focus loss',async({page})=>{
  const errors=[];page.on('pageerror',e=>errors.push(e.message));
  await page.goto('/');
  await page.evaluate(()=>{
    window.__movieEvidence=[];
    const video=document.querySelector('#movie');
    for(const type of ['loadedmetadata','playing','pause','ended'])video.addEventListener(type,()=>{
      window.__movieEvidence.push({type,src:video.currentSrc,time:video.currentTime,duration:Number.isFinite(video.duration)?video.duration:null,width:video.videoWidth,height:video.videoHeight,wall:performance.now()});
    });
  });
  await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);
  await page.waitForFunction(()=>document.querySelector('#movie').currentTime>.5);
  await page.keyboard.press('Escape');await page.locator('#movie').click();
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);
  expect(await page.locator('#movie').evaluate(v=>v.ended)).toBe(false);
  await page.evaluate(()=>window.dispatchEvent(new Event('blur')));
  await expect.poll(()=>page.locator('#movie').evaluate(v=>v.paused)).toBe(true);
  const paused=await page.locator('#movie').evaluate(v=>v.currentTime);
  await page.waitForTimeout(200);
  expect(await page.locator('#movie').evaluate(v=>v.currentTime)).toBeCloseTo(paused,2);
  await page.locator('#movie').click();
  await page.waitForFunction(()=>window.__kao.mode==='intro',null,{timeout:45000});
  const events=await page.evaluate(()=>window.__movieEvidence);
  const ended=events.filter(e=>e.type==='ended');
  expect(ended.map(e=>e.src.split('/').at(-1))).toEqual(['x-ray.mp4','tate.mp4']);
  expect(ended[0].duration).toBeCloseTo(4.7,1);expect(ended[1].duration).toBeCloseTo(13.047,1);
  for(const event of ended){expect(event.width).toBe(320);expect(event.height).toBe(240);}
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await fs.writeFile(`evidence/browser/${process.env.KAO_STARTUP_EVIDENCE_PREFIX||'startup-ui'}-natural-videos.json`,JSON.stringify({scope:'Actual Chromium media playback to ended for both converted movies, with controlled DOM focus-loss and click resume in the first. No audible/native synchronization claim.',events,errors},null,2));
  expect(errors).toEqual([]);
});

test('original splash, menu, difficulty and loading presentation with a held asset request',async({page})=>{
  const errors=[],requests=[];page.on('pageerror',e=>errors.push(e.message));
  page.on('response',r=>{if(r.status()>=400)requests.push({url:r.url(),status:r.status()});});
  await page.setViewportSize({width:640,height:480});
  await page.goto('/');await page.locator('#begin').click();
  await expect(page.locator('#splash')).toBeVisible();
  await page.waitForFunction(()=>Number(document.querySelector('#splash img').style.opacity)===1);
  await page.screenshot({path:'evidence/browser/startup-ui-splash.png'});
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:10000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>window.__kao.mode==='intro'&&document.querySelector('#loading').hidden);
  await page.keyboard.press('Escape');
  await expect(page.locator('#menu')).toBeVisible();
  await expect(page.locator('[data-menu="new"]')).toBeFocused();
  await page.waitForFunction(()=>window.__kao.transitionPresentation.mask.mode===0);
  await page.screenshot({path:'evidence/browser/startup-ui-menu.png'});
  await page.locator('[data-menu="new"]').click();
  await expect(page.locator('[data-difficulty="normal"]')).toBeFocused();
  const menuTick=await page.evaluate(()=>window.__kao.tick);
  await expect.poll(()=>page.evaluate(()=>window.__kao.tick)).toBeGreaterThan(menuTick+20);
  await page.screenshot({path:'evidence/browser/startup-ui-difficulty.png'});
  let release,requested;
  const gate=new Promise(r=>release=r),request=new Promise(r=>requested=r);
  await page.route('**/assets/scenes/level.01.json',async route=>{requested();await gate;await route.continue();});
  try{
    await page.locator('[data-difficulty="normal"]').click();await request;
    await expect(page.locator('#loading')).toBeVisible();
    await expect(page.locator('#loading-text')).toHaveText('LOADING');
    expect(await page.evaluate(()=>window.__kao.state)).toBeNull();
    await page.screenshot({path:'evidence/browser/startup-ui-loading.png'});
    for(const viewport of [{width:1280,height:720},{width:390,height:844}]){
      await page.setViewportSize(viewport);
      const box=await page.locator('#loading-art').boundingBox();
      expect(box.width/box.height).toBeCloseTo(4/3,4);
      expect(box.x).toBeGreaterThanOrEqual(0);expect(box.y).toBeGreaterThanOrEqual(0);
      expect(box.x+box.width).toBeLessThanOrEqual(viewport.width+1);
      expect(box.y+box.height).toBeLessThanOrEqual(viewport.height+1);
      await page.screenshot({path:`evidence/browser/startup-ui-loading-${viewport.width}.png`});
    }
  }finally{release();}
  await page.waitForFunction(()=>window.__kao.state&&document.querySelector('#loading').hidden);
  await page.locator('#pause-button').click();
  await page.locator('#back-menu').click();await expect(page.locator('#menu')).toBeVisible();
  await expect(page.locator('[data-menu="continue"]')).toBeFocused();
  await page.locator('[data-menu="new"]').click();
  for(const button of await page.locator('[data-difficulty]').all()){
    const b=await button.boundingBox();expect(b.x).toBeGreaterThanOrEqual(0);expect(b.x+b.width).toBeLessThanOrEqual(391);
  }
  await page.keyboard.press('Escape');await expect(page.locator('#difficulty')).not.toBeVisible();
  await page.locator('[data-menu="options"]').click();await expect(page.locator('#frontend-options')).toBeVisible();
  await page.locator('#frontend-options [data-frontend-action=back]').click();
  await expect(page.locator('#frontend-options')).not.toBeVisible();
  await fs.writeFile('evidence/browser/startup-ui-check.json',JSON.stringify({scope:'Isolated fresh browser profile; natural startup movies after Titus, intro Escape, fresh New Game, delayed asset request, full-size loading and portrait/wide layout, return-menu current-save selection. Not earned progression.',bundle:await page.locator('script[type="module"]').getAttribute('src'),errors,requests},null,2));
  expect(errors).toEqual([]);expect(requests).toEqual([]);
});


test('focus loss while a future intro shot loads keeps film tick zero paused',async({page})=>{
  const errors=[];page.on('pageerror',e=>errors.push(e.message));
  let release,requested;const gate=new Promise(r=>release=r),request=new Promise(r=>requested=r);
  await page.route('**/assets/scenes/movies/intro/intro-8a.json',async route=>{requested();await gate;await route.continue();});
  await page.goto('/');await page.locator('#begin').click();await request;
  await page.evaluate(()=>window.dispatchEvent(new Event('blur')));release();
  await page.waitForFunction(()=>window.__kao.mode==='paused'&&document.querySelector('#loading').hidden);
  expect(await page.evaluate(()=>window.__kao.tick)).toBe(0);
  await page.waitForTimeout(250);
  expect(await page.evaluate(()=>window.__kao.tick)).toBe(0);
  expect(await page.evaluate(()=>window.__kao.music.paused)).toBe(true);
  await page.locator('#resume').click();await page.waitForFunction(()=>window.__kao.mode==='intro'&&window.__kao.tick>20);
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  expect(errors).toEqual([]);
});
