import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
const evidencePrefix=process.env.KAO_STARTUP_EVIDENCE_PREFIX||'startup-hold-skip';

async function startup(page){
 const errors=[];page.on('pageerror',error=>errors.push(error.message));
 await page.goto('/');
 await page.evaluate(()=>{window.__skipMovieEnds=[];document.querySelector('#movie').addEventListener('ended',()=>window.__skipMovieEnds.push(document.querySelector('#movie').currentSrc));});
 await page.locator('#begin').click();await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);return errors;
}
test('E hold cancels on release and blur, skips each video and the complete engine intro',async({page})=>{
 const errors=await startup(page),movie=page.locator('#movie'),progress=page.locator('#movie-skip-progress');
 await expect(page.getByRole('button',{name:'Skip',exact:true})).toBeVisible();
 await page.keyboard.down('KeyE');await page.waitForTimeout(450);expect(await progress.evaluate(p=>p.value)).toBeGreaterThan(0);
 await page.keyboard.up('KeyE');expect(await progress.evaluate(p=>p.value)).toBe(0);await page.waitForTimeout(200);await expect(movie).toHaveAttribute('src',/x-ray\.mp4/);
 const firstStart=await page.evaluate(()=>performance.now());await page.keyboard.down('KeyE');
 await expect(movie).toHaveAttribute('src',/tate\.mp4/);const firstEnd=await page.evaluate(()=>performance.now());expect(firstEnd-firstStart).toBeGreaterThanOrEqual(1500);
 await page.keyboard.down('KeyE');await page.waitForTimeout(1650);await expect(movie).toHaveAttribute('src',/tate\.mp4/);expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.keyboard.up('KeyE');await page.keyboard.down('KeyE');await page.waitForTimeout(500);
 await page.evaluate(()=>window.dispatchEvent(new Event('blur')));expect(await progress.evaluate(p=>p.value)).toBe(0);expect(await movie.evaluate(v=>v.paused)).toBe(true);
 await page.waitForTimeout(1650);await page.keyboard.down('KeyE');await page.waitForTimeout(200);await expect(movie).toHaveAttribute('src',/tate\.mp4/);expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.keyboard.up('KeyE');await movie.click();await page.keyboard.down('KeyE');
 await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden,null,{timeout:45000});
 if(await page.locator('#pause').isVisible())await page.locator('#resume').click();await expect(page.locator('#movie-skip')).toBeVisible();
 await page.keyboard.down('KeyE');await page.waitForTimeout(1650);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.keyboard.up('KeyE');await page.keyboard.down('KeyE');await page.waitForTimeout(500);await page.evaluate(()=>window.dispatchEvent(new Event('blur')));
 await expect(page.locator('#pause')).toBeVisible();await expect(page.locator('#movie-skip')).toBeHidden();expect(await progress.evaluate(p=>p.value)).toBe(0);
 await page.locator('#resume').click();await expect(page.locator('#movie-skip')).toBeVisible();await page.keyboard.down('KeyE');await page.waitForTimeout(1650);expect(await page.evaluate(()=>__kao.mode)).toBe('intro');
 await page.keyboard.up('KeyE');await page.keyboard.down('KeyE');await expect(page.locator('#menu')).toBeVisible();await page.keyboard.up('KeyE');await expect(page.locator('#movie-skip')).toBeHidden();
 const ended=await page.evaluate(()=>window.__skipMovieEnds);expect(ended).toEqual([]);expect(errors).toEqual([]);
 await fs.writeFile(`evidence/browser/${evidencePrefix}-keyboard.json`,JSON.stringify({scope:'Isolated browser; ordinary E holds, short release, repeat quarantine across both videos and into intro, controlled focus loss, video resume, intro pause/resume with a fresh hold, and all three skips to menu. No campaign input.',firstHoldObservedMs:firstEnd-firstStart,ended,errors},null,2)+'\n');
});

test.describe('touch skip',()=>{
 test.use({hasTouch:true,viewport:{width:390,height:844}});
 test('bottom-right touch button cancels taps, dragging out and pointer cancellation',async({page})=>{
  const errors=await startup(page),movie=page.locator('#movie'),button=page.locator('#movie-skip-button'),progress=page.locator('#movie-skip-progress');
  const box=await button.boundingBox();expect(box.width).toBeGreaterThanOrEqual(44);expect(box.height).toBeGreaterThanOrEqual(44);expect(box.x+box.width).toBeLessThanOrEqual(390);expect(box.y+box.height).toBeLessThanOrEqual(844);expect(box.y).toBeGreaterThan(650);
  const cdp=await page.context().newCDPSession(page),point={x:box.x+box.width/2,y:box.y+box.height/2,id:1};
  const touch=(type,points=[])=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:points});
  try{
   await page.touchscreen.tap(point.x,point.y);await page.waitForTimeout(150);expect(await progress.evaluate(p=>p.value)).toBe(0);await expect(movie).toHaveAttribute('src',/x-ray\.mp4/);
   await touch('touchStart',[point]);await page.waitForTimeout(350);await touch('touchMove',[{...point,x:box.x-8}]);expect(await progress.evaluate(p=>p.value)).toBe(0);await touch('touchEnd');
   await touch('touchStart',[point]);await page.waitForTimeout(750);await page.screenshot({path:`evidence/browser/${evidencePrefix}-portrait.png`});await expect(movie).toHaveAttribute('src',/tate\.mp4/);
   await page.waitForTimeout(1650);await expect(movie).toHaveAttribute('src',/tate\.mp4/);expect(await progress.evaluate(p=>p.value)).toBe(0);await touch('touchEnd');
   await touch('touchStart',[point]);await page.waitForTimeout(450);await touch('touchCancel');expect(await progress.evaluate(p=>p.value)).toBe(0);await page.waitForTimeout(200);await expect(movie).toHaveAttribute('src',/tate\.mp4/);
   await touch('touchStart',[point]);await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode)&&document.querySelector('#loading').hidden,null,{timeout:45000});await touch('touchEnd');
   if(await page.locator('#pause').isVisible())await page.locator('#resume').click();await expect(page.locator('#movie-skip')).toBeVisible();
   const introScene=await page.evaluate(()=>__kao.scene),sceneData=await (await page.request.get(`/assets/scenes/${introScene}.json`)).json(),cutTick=(sceneData.camera.tracks[0].frameCount-1)*8;
   await page.waitForFunction(({id,tick})=>__kao.scene===id&&__kao.tick>=tick,{id:introScene,tick:cutTick-125},{timeout:40000});
   const introStart=await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,wall:performance.now()}));expect(introStart.tick).toBeLessThan(cutTick-25);
   await touch('touchStart',[point]);await page.waitForTimeout(350);await page.screenshot({path:`evidence/browser/${evidencePrefix}-intro-portrait.png`});
   await page.waitForFunction(id=>__kao.scene!==id,introScene);const cut=await page.evaluate(()=>({scene:__kao.scene,tick:__kao.tick,progress:document.querySelector('#movie-skip-progress').value,wall:performance.now()}));
   expect(cut.scene).toMatch(/^movies\/intro\//);expect(cut.progress).toBeGreaterThan(0);await expect(page.locator('#menu')).toBeVisible();await touch('touchEnd');await expect(page.locator('#movie-skip')).toBeHidden();
   expect(await page.evaluate(()=>window.__skipMovieEnds)).toEqual([]);expect(errors).toEqual([]);
   await fs.writeFile(`evidence/browser/${evidencePrefix}-touch.json`,JSON.stringify({scope:'Isolated portrait browser; trusted CDP touch input, short tap, captured pointer moved outside, pointer cancellation, per-video hold boundary, both video skips, and one uninterrupted intro hold across a natural shot cut to menu. No campaign input.',buttonBox:box,introStart,cut,ended:[],errors},null,2)+'\n');
  }finally{await touch('touchEnd').catch(()=>{});await cdp.detach();}
 });
});
