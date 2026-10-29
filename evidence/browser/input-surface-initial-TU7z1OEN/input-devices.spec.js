import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

async function menu(page){
  await page.goto('/');await page.locator('#begin').click();
  for(const film of ['x-ray','tate']){
    await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(film+'\\.mp4'));
    await page.keyboard.press('Escape');
  }
  await page.waitForFunction(()=>['intro','paused'].includes(__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
}
async function level(page){
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();
  await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
}
async function virtualPad(page){
  await page.addInitScript(()=>{
    window.__testPad={index:0,connected:true,mapping:'standard',axes:[0,0,0,0],
      buttons:Array.from({length:17},()=>({pressed:false,touched:false,value:0}))};
    Object.defineProperty(navigator,'getGamepads',{value:()=>[window.__testPad]});
  });
}
async function button(page,index,down){
  await page.evaluate(({index,down})=>Object.assign(window.__testPad.buttons[index],{pressed:down,touched:down,value:down?1:0}),{index,down});
  // Two real browser frames allow the ordinary gamepad poll to consume both
  // edges. This helper never invokes the game input or simulation methods.
  await page.evaluate(()=>new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve))));
}
async function tap(page,index){await button(page,index,true);await button(page,index,false);}
function observations(page){
  const report={scope:'Isolated Chromium context. Virtual standard Gamepad API data and controlled orientation event; trusted pointer/key and CDP touch actions. No physical controller/mobile claim and no campaign/player/clock writes.',errors:[],missing:[]};
  page.on('pageerror',e=>report.errors.push(e.message));
  page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
  return report;
}
async function save(page,name,report){
  report.bundle=await page.evaluate(()=>document.querySelector('script[type="module"][src]')?.getAttribute('src')).catch(()=>null);
  await fs.writeFile('evidence/browser/'+name+'.json',JSON.stringify(report,null,2)+'\n');
}

test('held controller Start toggles once until released across pause and resume',async({page})=>{
  const report=observations(page);await virtualPad(page);
  try{
    await menu(page);await level(page);
    await button(page,9,true);await expect(page.locator('#pause')).toBeVisible();
    report.paused=await page.evaluate(()=>({mode:__kao.mode,tick:__kao.tick,state:__kao.state}));
    await page.waitForTimeout(350);
    expect(await page.evaluate(()=>({mode:__kao.mode,tick:__kao.tick,state:__kao.state}))).toEqual(report.paused);
    await button(page,9,false);await button(page,9,true);
    await expect(page.locator('#pause')).toBeHidden();
    const start=await page.evaluate(()=>__kao.tick);await page.waitForTimeout(350);
    report.resumed=await page.evaluate(()=>({mode:__kao.mode,tick:__kao.tick,state:__kao.state}));
    expect(report.resumed.mode).toBe('playing');expect(report.resumed.tick).toBeGreaterThan(start);
    await button(page,9,false);
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  }finally{await save(page,'input-controller-pause',report);}
});

test('controller changes options and opens bindings; closing capture preserves original key',async({page})=>{
  const report=observations(page);await virtualPad(page);
  try{
    await menu(page);await page.getByRole('button',{name:'OPTIONS',exact:true}).click();
    await expect(page.locator('#resolution')).toBeFocused();
    await tap(page,15);await expect(page.locator('#resolution')).toHaveValue('640x480');
    await tap(page,13);await expect(page.locator('[name=renderScale]')).toBeFocused();
    await tap(page,15);await expect(page.locator('[name=renderScale]')).toHaveValue('105');
    await tap(page,13);await expect(page.locator('[name=masterVolume]')).toBeFocused();
    await tap(page,14);await expect(page.locator('[name=masterVolume]')).toHaveValue('0.99');
    for(let i=0;i<6;i++)await tap(page,13);
    await expect(page.locator('#options summary')).toBeFocused();
    await tap(page,0);await expect(page.locator('#options details')).toHaveAttribute('open','');
    await tap(page,0);await expect(page.locator('#options details')).not.toHaveAttribute('open','');
    await tap(page,13);await expect(page.getByRole('button',{name:'Save options',exact:true})).toBeFocused();
    await tap(page,0);await expect(page.locator('#options')).not.toBeVisible();
    await page.reload();await page.waitForFunction(()=>window.__kao);
    report.dimensions=await page.evaluate(()=>__kao.dimensions);
    expect([report.dimensions.width,report.dimensions.height]).toEqual([672,504]);
    await menu(page);await page.getByRole('button',{name:'OPTIONS',exact:true}).click();
    await expect(page.locator('[name=masterVolume]')).toHaveValue('0.99');
    await page.locator('#options summary').click();
    await page.locator('#bindings .binding button').first().click();
    await expect(page.locator('#bindings .binding button').first()).toHaveText('Press a key…');
    await page.locator('#close-options').click();await page.keyboard.press('KeyW');
    await page.getByRole('button',{name:'OPTIONS',exact:true}).click();
    report.forwardBinding=await page.locator('#bindings .binding button').first().textContent();
    expect(report.forwardBinding).toBe('ArrowUp');
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  }finally{await save(page,'input-controller-options',report);}
});

test('orientation cancellation clears simultaneous touch controls and their capture',async({page})=>{
  const report=observations(page);let cdp;
  try{
    await page.setViewportSize({width:390,height:844});await menu(page);
    await page.getByRole('button',{name:'OPTIONS',exact:true}).click();
    await page.locator('[name=touch]').selectOption('on');await page.getByRole('button',{name:'Save options',exact:true}).click();
    await level(page);const forward=page.locator('[data-action=forward]'),jump=page.locator('[data-action=jump]');
    const boxes=await Promise.all([forward.boundingBox(),jump.boundingBox()]);
    cdp=await page.context().newCDPSession(page);
    const points=boxes.map((b,i)=>({x:b.x+b.width/2,y:b.y+b.height/2,id:21+i}));
    await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[points[0]]});
    await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:points});
    await expect(forward).toHaveClass(/held/);await expect(jump).toHaveClass(/held/);
    await expect.poll(()=>page.evaluate(()=>__kao.state.animation)).toMatch(/^jmp/);
    report.before=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state}));
    await page.evaluate(()=>window.dispatchEvent(new Event('orientationchange')));
    await expect(page.locator('#pause')).toBeVisible();
    await expect(page.locator('#touch .held')).toHaveCount(0);
    report.after=await page.evaluate(()=>({tick:__kao.tick,state:__kao.state,heldButtons:document.querySelectorAll('#touch .held').length}));
    await page.waitForTimeout(200);expect(await page.evaluate(()=>__kao.tick)).toBe(report.after.tick);
    await cdp.send('Input.dispatchTouchEvent',{type:'touchCancel',touchPoints:[]});
    await page.locator('#resume').click();await expect(page.locator('#touch .held')).toHaveCount(0);
    expect(report.errors).toEqual([]);expect(report.missing).toEqual([]);
  }finally{await cdp?.detach();await save(page,'input-touch-orientation',report);}
});
