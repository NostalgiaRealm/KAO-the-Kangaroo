import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
const evidencePrefix=process.env.KAO_STARTUP_EVIDENCE_PREFIX||'startup-logo-group-hold-skip';

async function startup(page){
 const errors=[],movieRequests=[];
 page.on('pageerror',error=>errors.push(error.message));
 page.on('request',request=>{if(/\/video\/(?:x-ray|tate)\.mp4(?:\?|$)/.test(request.url()))movieRequests.push(request.url());});
 await page.addInitScript(()=>{
  window.__skipMovieEnds=[];
  document.addEventListener('ended',event=>{if(event.target.id==='movie')window.__skipMovieEnds.push(event.target.currentSrc);},true);
 });
 await page.goto('/');return{errors,movieRequests};
}
async function engineIntro(page){
 await page.waitForFunction(()=>__kao.mode==='intro'&&document.querySelector('#loading').hidden,null,{timeout:45000});
 await expect(page.locator('#movie-skip')).toBeVisible();
 await expect(page.locator('#movie')).toBeHidden();
}
test('E hold from X-Ray skips all remaining logos and requires a fresh hold for the engine intro',async({page})=>{
 const observations=await startup(page),movie=page.locator('#movie'),progress=page.locator('#movie-skip-progress');
 await expect(movie).toHaveAttribute('src',/x-ray\.mp4/);
 await expect(page.getByRole('button',{name:'Skip',exact:true})).toBeVisible();
 await page.keyboard.down('KeyE');await page.waitForTimeout(250);expect(await progress.evaluate(p=>p.value)).toBeGreaterThan(0);
 await page.keyboard.up('KeyE');expect(await progress.evaluate(p=>p.value)).toBe(0);await expect(movie).toHaveAttribute('src',/x-ray\.mp4/);
 await page.keyboard.down('KeyE');await page.waitForTimeout(300);
 await page.evaluate(()=>window.dispatchEvent(new Event('blur')));expect(await progress.evaluate(p=>p.value)).toBe(0);expect(await movie.evaluate(v=>v.paused)).toBe(true);
 await page.waitForTimeout(1650);await page.keyboard.down('KeyE');await page.waitForTimeout(100);await expect(movie).toHaveAttribute('src',/x-ray\.mp4/);expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.keyboard.up('KeyE');await movie.click();
 const firstStart=await page.evaluate(()=>performance.now());await page.keyboard.down('KeyE');
 await engineIntro(page);const firstEnd=await page.evaluate(()=>performance.now());expect(firstEnd-firstStart).toBeGreaterThanOrEqual(1500);
 expect(observations.movieRequests.some(url=>/\/x-ray\.mp4(?:\?|$)/.test(url))).toBe(true);
 expect(observations.movieRequests.some(url=>/\/tate\.mp4(?:\?|$)/.test(url))).toBe(false);
 // Keep the original physical key held through the entire logo/intro boundary.
 await page.keyboard.down('KeyE');await page.waitForTimeout(1650);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.keyboard.up('KeyE');await page.keyboard.down('KeyE');await page.waitForTimeout(400);await page.evaluate(()=>window.dispatchEvent(new Event('blur')));
 await expect(page.locator('#pause')).toBeVisible();await expect(page.locator('#movie-skip')).toBeHidden();expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.locator('#resume').click();await expect(page.locator('#movie-skip')).toBeVisible();await page.keyboard.down('KeyE');await page.waitForTimeout(1650);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');
 await page.keyboard.up('KeyE');await page.keyboard.down('KeyE');await expect(page.locator('#menu')).toBeVisible();await page.keyboard.up('KeyE');await expect(page.locator('#movie-skip')).toBeHidden();
 const ended=await page.evaluate(()=>window.__skipMovieEnds);expect(ended).toEqual([]);expect(observations.errors).toEqual([]);
 await fs.writeFile(`evidence/browser/${evidencePrefix}-keyboard.json`,JSON.stringify({scope:'Isolated browser; short E release and controlled focus loss in X-Ray, resumed playback, one hold skips the remaining logo group without requesting Tate, held-key quarantine into the separate engine intro, and intro pause/resume followed by a fresh hold to menu. No campaign input.',firstHoldToIntroObservedMs:firstEnd-firstStart,ended,...observations},null,2)+'\n');
});

test.describe('touch skip',()=>{
 test.use({hasTouch:true,viewport:{width:390,height:844}});
 test('holding the Titus button skips the whole logo group without loading either AVI',async({page})=>{
  const observations=await startup(page),button=page.locator('#movie-skip-button'),progress=page.locator('#movie-skip-progress');
  await expect(page.locator('#splash')).toBeVisible();await expect(button).toBeVisible();
  const box=await button.boundingBox();expect(box.width).toBeGreaterThanOrEqual(44);expect(box.height).toBeGreaterThanOrEqual(44);expect(box.x+box.width).toBeLessThanOrEqual(390);expect(box.y+box.height).toBeLessThanOrEqual(844);expect(box.y).toBeGreaterThan(650);
  const cdp=await page.context().newCDPSession(page),point={x:box.x+box.width/2,y:box.y+box.height/2,id:1};
  const touch=(type,points=[])=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:points});
  try{
   const logoStart=await page.evaluate(()=>({mode:__kao.mode,wall:performance.now()}));expect(logoStart.mode).toBe('splash');
   await touch('touchStart',[point]);await page.waitForTimeout(500);await page.screenshot({path:`evidence/browser/${evidencePrefix}-portrait.png`});
   await engineIntro(page);const logoEnd=await page.evaluate(()=>performance.now());expect(logoEnd-logoStart.wall).toBeGreaterThanOrEqual(1500);
   expect(observations.movieRequests).toEqual([]);
   // Continued contact is not a fresh gesture for the newly available intro.
   await touch('touchMove',[point]);await page.waitForTimeout(1650);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');expect(await progress.evaluate(p=>p.value)).toBe(0);await touch('touchEnd');
   await page.touchscreen.tap(point.x,point.y);await page.waitForTimeout(100);expect(await progress.evaluate(p=>p.value)).toBe(0);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');
   await touch('touchStart',[point]);await page.waitForTimeout(250);await touch('touchMove',[{...point,x:box.x-8}]);expect(await progress.evaluate(p=>p.value)).toBe(0);await touch('touchEnd');
   await touch('touchStart',[point]);await page.waitForTimeout(250);await touch('touchCancel');expect(await progress.evaluate(p=>p.value)).toBe(0);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');
   const introScene=await page.evaluate(()=>__kao.scene),sceneData=await (await page.request.get(`/assets/scenes/${introScene}.json`)).json(),cutTick=(sceneData.camera.tracks[0].frameCount-1)*8;
   await page.waitForFunction(({id,tick})=>__kao.scene===id&&__kao.tick>=tick,{id:introScene,tick:cutTick-125},{timeout:40000});
   const introStart=await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,wall:performance.now()}));expect(introStart.tick).toBeLessThan(cutTick-25);
   await touch('touchStart',[point]);await page.waitForTimeout(350);await page.screenshot({path:`evidence/browser/${evidencePrefix}-intro-portrait.png`});
   await page.waitForFunction(id=>__kao.scene!==id,introScene);const cut=await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,progress:document.querySelector('#movie-skip-progress').value,wall:performance.now()}));
   expect(cut.scene).toMatch(/^movies\/intro\//);expect(cut.progress).toBeGreaterThan(0);await expect(page.locator('#menu')).toBeVisible();await touch('touchEnd');await expect(page.locator('#movie-skip')).toBeHidden();
   expect(await page.evaluate(()=>window.__skipMovieEnds)).toEqual([]);expect(observations.movieRequests).toEqual([]);expect(observations.errors).toEqual([]);
   await fs.writeFile(`evidence/browser/${evidencePrefix}-touch.json`,JSON.stringify({scope:'Isolated portrait browser; one trusted touch-button hold during Titus skips all logos with zero X-Ray/Tate requests, continuous contact cannot skip the engine intro, and fresh intro gestures cover tap, drag-out, cancellation and a hold spanning a natural shot cut. No campaign input.',buttonBox:box,logoStart,logoHoldToIntroObservedMs:logoEnd-logoStart.wall,introStart,cut,ended:[],...observations},null,2)+'\n');
  }finally{await touch('touchEnd').catch(()=>{});await cdp.detach();}
 });
});
