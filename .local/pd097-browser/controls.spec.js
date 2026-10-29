import {test,expect} from '@playwright/test';
import fs from 'node:fs';
// PD097: camera-relative controls by default for keyboard, controller and touch; Tank option.
// The camera keeps turning toward Kao while he runs, so the target heading moves and the
// adapter's 10 %/tick steering trails it (about 1500-2000 units here); exact per-tick
// arithmetic is covered by tests/camera-relative-controls.test.js against the original.
const TAG=process.env.PD_TAG||'20261029-a',results=[];
const angle=(a,b)=>Math.abs((((a-b)&65535)<<16)>>16);
async function startNormal(page,{touch=false}={}){
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/,{timeout:30000});await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:90000});
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.waitForTimeout(2500);if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
}
const snap=page=>page.evaluate(()=>({x:window.__kao.state.x,z:window.__kao.state.z,yaw:window.__kao.state.yawUnits,cam:window.__kao.camera.angles[1],tick:window.__kao.tick}));
async function hold(page,act,ms){const before=await snap(page);await act.down();await page.waitForTimeout(ms);const after=await snap(page);await act.up();await page.waitForTimeout(300);
  return {before,after,moved:Math.hypot(after.x-before.x,after.z-before.z)};}
const key=(page,k)=>({down:()=>page.keyboard.down(k),up:()=>page.keyboard.up(k)});
test.afterAll(()=>fs.writeFileSync(`evidence/browser/PD097-controls-${TAG}.json`,JSON.stringify(results,null,1)));

test('default keyboard: Right runs toward camera-right; Up runs away from the camera',async({page})=>{
  test.setTimeout(180000);const errors=[];page.on('pageerror',e=>errors.push(e.message));
  await startNormal(page);
  expect(await page.evaluate(()=>JSON.parse(localStorage.getItem('kao-port-v1:settings')||'null')?.data?.controls??'camera')).toBe('camera');
  const right=await hold(page,key(page,'ArrowRight'),1600),wantRight=(0x8000+0x4000-right.before.cam)&65535;
  results.push({name:'keyboard right',...right,expectedYaw:wantRight});
  expect(right.moved).toBeGreaterThan(60);expect(angle(right.after.yaw,(0x8000+0x4000-right.after.cam)&65535)).toBeLessThan(4096);
  const up=await hold(page,key(page,'ArrowUp'),1600);results.push({name:'keyboard up',...up});
  expect(up.moved).toBeGreaterThan(60);expect(angle(up.after.yaw,(0x8000-up.after.cam)&65535)).toBeLessThan(4096);
  expect(errors).toEqual([]);
});

test('Options: Tank controls (original PC) restores turning in place, and persists',async({page})=>{
  test.setTimeout(180000);
  await startNormal(page);
  await page.keyboard.press('Escape');await expect(page.locator('#pause')).toBeVisible();
  await page.evaluate(()=>document.querySelector('#browser-options').click());await expect(page.locator('#options')).toBeVisible();
  const select=page.locator('select[name=controls]');await expect(select).toHaveValue('camera');
  expect(await select.locator('option').allTextContents()).toEqual(['Camera-relative (Dreamcast-style)','Tank controls (original PC)']);
  await select.selectOption('tank');await page.getByRole('button',{name:'Save options',exact:true}).click();
  expect(await page.evaluate(()=>JSON.parse(localStorage.getItem('kao-port-v1:settings')).data.controls)).toBe('tank');
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();await page.waitForTimeout(500);
  const right=await hold(page,key(page,'ArrowRight'),1200);results.push({name:'tank right',...right});
  expect(right.moved).toBeLessThan(5);expect(angle(right.after.yaw,right.before.yaw)).toBeGreaterThan(1000);
  const up=await hold(page,key(page,'ArrowUp'),800);results.push({name:'tank up',...up});
  expect(angle(up.after.yaw,up.before.yaw)).toBeLessThan(50);expect(up.moved).toBeGreaterThan(30);
});

test('controller left stick: pushing right runs toward camera-right',async({page})=>{
  test.setTimeout(180000);
  await page.addInitScript(()=>{window.__padAxes=[0,0];const pad=()=>({index:0,connected:true,id:'virtual',mapping:'standard',axes:window.__padAxes,buttons:Array.from({length:17},()=>({pressed:false,value:0}))});
    navigator.getGamepads=()=>[pad()];});
  await startNormal(page);
  const right=await hold(page,{down:()=>page.evaluate(()=>{window.__padAxes=[1,0];}),up:()=>page.evaluate(()=>{window.__padAxes=[0,0];})},1600);
  results.push({name:'pad right',...right});
  expect(right.moved).toBeGreaterThan(60);expect(angle(right.after.yaw,(0x8000+0x4000-right.after.cam)&65535)).toBeLessThan(4096);
  const diag=await hold(page,{down:()=>page.evaluate(()=>{window.__padAxes=[-.7,-.7];}),up:()=>page.evaluate(()=>{window.__padAxes=[0,0];})},1600);
  results.push({name:'pad up-left',...diag});
  expect(diag.moved).toBeGreaterThan(60);expect(angle(diag.after.yaw,(0x8000-0x2000-diag.after.cam)&65535)).toBeLessThan(4096);
});

test('touch stick: dragging right runs toward camera-right',async({browser})=>{
  test.setTimeout(180000);
  const context=await browser.newContext({viewport:{width:844,height:390},hasTouch:true,isMobile:true,deviceScaleFactor:2,userAgent:'Mozilla/5.0 (Linux; Android 14; Pixel 8) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/130.0 Mobile Safari/537.36'});
  const page=await context.newPage();await startNormal(page);
  const stick=await page.locator('#touch-move').boundingBox(),cx=stick.x+stick.width/2,cy=stick.y+stick.height/2,cdp=await context.newCDPSession(page);
  const right=await hold(page,{down:async()=>{await cdp.send('Input.dispatchTouchEvent',{type:'touchStart',touchPoints:[{x:cx,y:cy,id:1}]});await cdp.send('Input.dispatchTouchEvent',{type:'touchMove',touchPoints:[{x:cx+stick.width*.45,y:cy,id:1}]});},
    up:()=>cdp.send('Input.dispatchTouchEvent',{type:'touchEnd',touchPoints:[]})},1600);
  results.push({name:'touch right',...right});
  expect(right.moved).toBeGreaterThan(60);expect(angle(right.after.yaw,(0x8000+0x4000-right.after.cam)&65535)).toBeLessThan(4096);
  await context.close();
});
