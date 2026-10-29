import {test,expect} from '@playwright/test';
import fs from 'node:fs';
const OUT=process.env.MENU_OUT;
test('portrait, landscape and 4:3 menu frames',async({browser})=>{
  test.setTimeout(300000);fs.mkdirSync(OUT,{recursive:true});
  const context=await browser.newContext({viewport:{width:411,height:834},deviceScaleFactor:1});const page=await context.newPage();
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:30000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();await page.waitForTimeout(1500);
  const shot=async name=>{const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
    g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
    for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
    fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));};
  await shot('baseline');
  for(const [w,h,n] of [[834,411,'landscape'],[640,480,'4x3']]){await page.setViewportSize({width:w,height:h});await page.waitForTimeout(800);await shot(n);}
  await context.close();
});
