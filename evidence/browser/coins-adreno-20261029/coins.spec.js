import {test,expect} from '@playwright/test';
import fs from 'node:fs';
// Coin edges at the level.01 start view under different render sizes (investigation).
const OUT=process.env.COIN_OUT;
const phone={viewport:{width:411,height:834},deviceScaleFactor:2.625};
const cases=[
 ['A-phone-touch-budget',{...phone,hasTouch:true,isMobile:true,userAgent:'Mozilla/5.0 (Linux; Android 14; Pixel 8) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/130.0 Mobile Safari/537.36'},{}],
 ['B-same-size-no-budget',{...phone},{}],
 ['C-phone-scale50',{...phone,hasTouch:true,isMobile:true,userAgent:'Mozilla/5.0 (Linux; Android 14; Pixel 8) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/130.0 Mobile Safari/537.36'},{renderScale:50}],
];
for(const [name,options,settings] of cases)test(name,async({browser})=>{
  test.setTimeout(180000);
  const context=await browser.newContext({...options,storageState:{cookies:[],origins:[{origin:'http://127.0.0.1:4178',localStorage:[{name:'kao-port-v1:settings',value:JSON.stringify({version:1,data:{controls:'tank',...settings}})}]}]}});
  const page=await context.newPage();
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:30000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.evaluate(()=>document.querySelector('[data-menu=new]').click());await page.waitForTimeout(300);
  await page.evaluate(()=>document.querySelector('[data-difficulty=normal]').click());
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:90000});
  for(let i=0;i<6;i++){if(await page.locator('#pause').isVisible())await page.locator('#resume').click();await page.waitForTimeout(500);}
  const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
    g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
    for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  fs.mkdirSync(OUT,{recursive:true});fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));
  fs.writeFileSync(`${OUT}/${name}.json`,JSON.stringify({dims:await page.evaluate(()=>window.__kao.dimensions),tick:await page.evaluate(()=>window.__kao.tick),camera:await page.evaluate(()=>window.__kao.camera)}));
  await context.close();
});
