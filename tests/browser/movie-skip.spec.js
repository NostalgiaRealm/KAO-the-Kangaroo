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
 test('a press anywhere skips the logo group and the intro at once; no button; the tap cannot activate the menu',async({page})=>{
  const observations=await startup(page),cdp=await page.context().newCDPSession(page);
  const tap=async(x,y,id=1)=>{await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[{x,y,id}]});await cdp.send('Input.dispatchTouchEvent',{type:'touchEnd',touchPoints:[]});};
  try{
   await expect(page.locator('#splash')).toBeVisible();await expect(page.locator('#movie-skip')).toBeHidden();
   const logoStart=await page.evaluate(()=>({mode:__kao.mode,wall:performance.now()}));expect(logoStart.mode).toBe('splash');
   await page.screenshot({path:`evidence/browser/${evidencePrefix}-portrait.png`});
   await tap(195,300);
   await page.waitForFunction(()=>__kao.mode==='intro'&&document.querySelector('#loading').hidden,null,{timeout:45000});
   const logoEnd=await page.evaluate(()=>performance.now());
   expect(observations.movieRequests).toEqual([]);await expect(page.locator('#movie-skip')).toBeHidden();await expect(page.locator('#movie')).toBeHidden();
   // The press that skipped the logos did not also skip the newly loaded intro.
   await page.waitForTimeout(800);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');
   const introScene=await page.evaluate(()=>__kao.scene);
   await page.screenshot({path:`evidence/browser/${evidencePrefix}-intro-portrait.png`});
   const before=await page.evaluate(()=>performance.now());
   // Tap where the main menu's NEW GAME will appear: the menu must open without the tap activating it.
   await tap(195,460);
   await expect(page.locator('#menu')).toBeVisible();const after=await page.evaluate(()=>performance.now());
   await page.waitForTimeout(800);
   expect(await page.evaluate(()=>__kao.mode)).toBe('menu');await expect(page.locator('#difficulty')).not.toHaveAttribute('open','');
   expect(observations.errors).toEqual([]);
   await fs.writeFile(`evidence/browser/${evidencePrefix}-touch.json`,JSON.stringify({scope:'Isolated portrait touch browser; one press during Titus skips all logos with zero X-Ray/Tate requests and no visible button; the same press does not skip the engine intro; one press skips the intro to the menu without activating a menu entry.',
     logoSkipMs:Math.round(logoEnd-logoStart.wall),introScene,introSkipMs:Math.round(after-before),movieRequests:observations.movieRequests,errors:observations.errors},null,1));
  }finally{await cdp.detach();}
 });
});
