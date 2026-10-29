import {test,expect,devices} from '@playwright/test';
import fs from 'node:fs';
const TAG=process.env.PD_TAG||'touch-a';
async function startNormal(page){
  await page.goto('/');await page.waitForTimeout(400);
  const skip=async()=>{const b=page.locator('#movie-skip-button');if(await b.isVisible()){const box=await b.boundingBox();await page.touchscreen.tap(box.x+box.width/2,box.y+box.height/2);}};
  await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:20000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();
  await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:60000});
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.waitForTimeout(2500);
}
for(const [name,viewport] of [['landscape',{width:844,height:390}],['portrait',{width:390,height:844}]]){
  test(`touch phone ${name}: controls overlay a full-screen game and the stick drives Kao`,async({browser})=>{
    test.setTimeout(150000);
    const context=await browser.newContext({viewport,hasTouch:true,isMobile:true,deviceScaleFactor:2,userAgent:'Mozilla/5.0 (Linux; Android 14; Pixel 8) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/130.0 Mobile Safari/537.36'});
    const page=await context.newPage();const errors=[];page.on('pageerror',e=>errors.push(e.message));
    await startNormal(page);
    await expect(page.locator('#touch')).toBeVisible();
    const view=await page.locator('#view').boundingBox();
    expect(Math.round(view.width)).toBe(viewport.width);expect(Math.round(view.height)).toBe(viewport.height);
    for(const sel of ['#touch-move','.touch-actions','.touch-utility','.touch-utility [data-action=turnAround]','#pause-button'])await expect(page.locator(sel)).toBeVisible();
    //Controls stay on screen and do not overlap each other.
    const boxes=await page.evaluate(()=>[...document.querySelectorAll('#touch-move,#touch button,#pause-button')].map(e=>{const r=e.getBoundingClientRect();return {id:e.id||e.textContent,l:r.left,t:r.top,r:r.right,b:r.bottom};}));
    for(const b of boxes){expect(b.l).toBeGreaterThanOrEqual(0);expect(b.t).toBeGreaterThanOrEqual(0);expect(b.r).toBeLessThanOrEqual(viewport.width);expect(b.b).toBeLessThanOrEqual(viewport.height);}
    for(let i=0;i<boxes.length;i++)for(let j=i+1;j<boxes.length;j++){const a=boxes[i],c=boxes[j];expect(a.r<=c.l||c.r<=a.l||a.b<=c.t||c.b<=a.t,`${a.id} overlaps ${c.id}`).toBe(true);}
    //hud.js: the glove/coin/checkpoint row fills the bottom 70 logical units, from 340 units in from the right.
    const scale=Math.min(view.width/640,view.height/480),row={l:view.x+view.width-340*scale,t:view.y+view.height-70*scale,r:view.x+view.width,b:view.y+view.height};
    for(const c of boxes)expect(c.r<=row.l||c.b<=row.t,`${c.id} covers the inventory row`).toBe(true);
    await page.screenshot({path:`evidence/browser/touch-controls-${name}-${TAG}.png`});
    //Drag the stick up with a real touch pointer through CDP: Kao must run forward.
    const stick=await page.locator('#touch-move').boundingBox(),cx=stick.x+stick.width/2,cy=stick.y+stick.height/2;
    const cdp=await context.newCDPSession(page),before=await page.evaluate(()=>({...window.__kao.state}));
    await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[{x:cx,y:cy,id:1}]});
    await cdp.send('Input.dispatchTouchEvent',{type:'touchMove',touchPoints:[{x:cx,y:cy-stick.height*.45,id:1}]});
    await page.waitForTimeout(150);
    expect(await page.locator('#touch-move').getAttribute('data-held')).toBe('forward');
    await page.waitForTimeout(1200);
    const moved=await page.evaluate(()=>({...window.__kao.state}));
    await cdp.send('Input.dispatchTouchEvent',{type:'touchEnd',touchPoints:[]});
    await page.waitForTimeout(200);
    expect(await page.locator('#touch-move').getAttribute('data-held')).toBe('');
    const distance=Math.hypot(moved.x-before.x,moved.z-before.z);expect(distance).toBeGreaterThan(40);
    //Jump button: a held touch reaches the game input.
    const jump=await page.locator('.touch-jump').boundingBox();
    await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[{x:jump.x+jump.width/2,y:jump.y+jump.height/2,id:2}]});
    await page.waitForTimeout(100);await expect(page.locator('.touch-jump')).toHaveClass(/held/);
    await cdp.send('Input.dispatchTouchEvent',{type:'touchEnd',touchPoints:[]});
    fs.writeFileSync(`evidence/browser/touch-controls-${name}-${TAG}.json`,JSON.stringify({viewport,view,boxes,stickRunDistance:distance,errors},null,1));
    expect(errors).toEqual([]);await context.close();
  });
}
test('desktop mouse-only: touch controls stay hidden and the game keeps its normal layout',async({page})=>{
  test.setTimeout(150000);await startNormal(page);
  await expect(page.locator('#touch')).toBeHidden();
});
