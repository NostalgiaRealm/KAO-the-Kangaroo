import { test, expect } from '@playwright/test';
import fs from 'node:fs/promises';
import { createNativeCampaign, writeNativeSave } from '../../src/game/native-save.js';

async function menu(page) {
  await page.goto('/'); await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toBeVisible();
  await expect(page.locator('#movie')).toHaveAttribute('src', /x-ray\.mp4/); await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src', /tate\.mp4/); await page.keyboard.press('Escape');
  await page.waitForFunction(() => ['intro','paused'].includes(window.__kao.mode));
  if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
  await page.keyboard.press('Escape'); await expect(page.locator('#menu')).toBeVisible();
}
test('original startup order, intro assets, fresh menu, settings persistence and scale', async ({ page }) => {
  const errors = []; page.on('pageerror', e => errors.push(e.message));
  await menu(page);
  const output=await page.evaluate(()=>{const gl=document.querySelector('#view').getContext('webgl2');return {colorBits:[gl.RED_BITS,gl.GREEN_BITS,gl.BLUE_BITS].map(p=>gl.getParameter(p)),stencilBits:gl.getParameter(gl.STENCIL_BITS),sampleRate:window.__kao.outputSampleRate};});
  expect(output.colorBits.every(bits=>bits>=8)).toBe(true);
  expect(output.stencilBits).toBeGreaterThan(0);
  expect(output.sampleRate).toBeGreaterThan(22050);
  await fs.writeFile('evidence/browser/output-formats.json',JSON.stringify({scope:'Actual tested Chromium device/output context; source asset rates are separately retained. No forced audio sample rate or16-bit display emulation.',...output},null,2));
  await expect(page.getByRole('button', { name: 'CONTINUE', exact: true })).toBeDisabled();
  await expect(page.getByRole('button', { name: 'LOAD GAME', exact: true })).toBeDisabled();
  expect(await page.evaluate(() => window.__kao.missingModels)).toEqual([]);
  await fs.mkdir('evidence/browser', { recursive: true }); await page.screenshot({ path: 'evidence/browser/menu-1280x960.png' });
  await page.locator('#browser-options').click();
  await page.locator('#resolution').selectOption('1280x720');
  for (const [scale, expected] of [[25,[320,180]], [100,[1280,720]], [200,[2560,1440]]]) {
    await page.locator('[name=renderScale]').fill(String(scale));
    expect(await page.evaluate(() => [window.__kao.dimensions.width,window.__kao.dimensions.height])).toEqual(expected);
  }
  await page.getByRole('button', { name: 'Save options', exact: true }).click();
  await page.reload();
  expect(await page.evaluate(() => [window.__kao.dimensions.width,window.__kao.dimensions.height])).toEqual([2560,1440]);
  expect(errors).toEqual([]);
});
test('new-game asset loading, movement, held jump and pause clear held inputs', async ({ page }) => {
  const errors = []; page.on('pageerror', e => errors.push(e.message));
  await menu(page); await page.getByRole('button', { name: 'NEW GAME', exact: true }).click();
  await page.getByRole('button', { name: 'NORMAL', exact: true }).click();
  await page.waitForFunction(() => window.__kao.state !== null && document.querySelector('#loading').hidden);
  if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
  const first = await page.evaluate(() => window.__kao.state);
  await page.keyboard.down('ArrowUp'); await expect.poll(async () => {
    const p = await page.evaluate(() => window.__kao.state); return Math.hypot(p.x-first.x,p.z-first.z);
  }).toBeGreaterThan(50);
  await page.keyboard.up('ArrowUp'); await page.keyboard.down('Space');
  await expect.poll(() => page.evaluate(() => window.__kao.state.animation)).toMatch(/^jmp/);
  await page.keyboard.up('Space'); await page.locator('#pause-button').click(); await expect(page.locator('#pause')).toBeVisible();
  const paused = await page.evaluate(() => window.__kao.state);
  await page.screenshot({ path: 'evidence/browser/level01-paused.png' });
  expect(await page.evaluate(() => window.__kao.state)).toEqual(paused);
  await page.locator('#back-menu').click(); await expect(page.locator('#menu')).toBeVisible();
  expect(errors).toEqual([]);
});
test('phone portrait reflows controls and keeps UI independent of render scale', async ({ page }) => {
  const errors = []; page.on('pageerror', e => errors.push(e.message));
  await page.setViewportSize({width:390,height:844}); await menu(page);
  await page.locator('#browser-options').click();
  await page.locator('[name=touch]').selectOption('on'); await page.getByRole('button',{name:'Save options',exact:true}).click();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click(); await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(() => window.__kao.state !== null && document.querySelector('#loading').hidden);
  if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
  await expect(page.locator('#touch')).toBeVisible();
  const boxes = [];
  for (const button of await page.locator('#touch button').all()) {
    const box = await button.boundingBox(); expect(box.x).toBeGreaterThanOrEqual(0); expect(box.x+box.width).toBeLessThanOrEqual(391); expect(box.y+box.height).toBeLessThanOrEqual(844);
    boxes.push(box);
  }
  for (let i=0;i<boxes.length;i++) for (let j=i+1;j<boxes.length;j++) {
    const a=boxes[i],b=boxes[j]; expect(a.x>=b.x+b.width || b.x>=a.x+a.width || a.y>=b.y+b.height || b.y>=a.y+a.height, `touch buttons ${i}/${j} overlap`).toBe(true);
  }
  // The touch rework moved movement to the stick; a cancelled touch releases both.
  const cancel = page.locator('[data-action=jump]'), stick = page.locator('#touch-move');
  const box = await cancel.boundingBox(), cdp = await page.context().newCDPSession(page);
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x:box.x+box.width/2,y:box.y+box.height/2,id:21 }] });
  await expect(cancel).toHaveClass(/held/);
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchCancel', touchPoints: [] });
  await expect(cancel).not.toHaveClass(/held/);
  const s = await stick.boundingBox();
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x:s.x+s.width/2,y:s.y+s.height*.1,id:22 }] });
  await expect(stick).toHaveAttribute('data-held', 'forward');
  await cdp.send('Input.dispatchTouchEvent', { type: 'touchCancel', touchPoints: [] });
  await expect(stick).toHaveAttribute('data-held', ''); await cdp.detach();
  await page.screenshot({ path: `evidence/browser/portrait-390x844${process.env.PD_TAG ? `-${process.env.PD_TAG}` : ''}.png` });
  expect(errors).toEqual([]);
});

test('focus loss during asynchronous hero loading keeps the completed scene and audio paused',async({page})=>{
  const errors=[];page.on('pageerror',error=>errors.push(error.message));await menu(page);
  let releaseAsset,notifyRequested;
  const assetGate=new Promise(resolve=>{releaseAsset=resolve;}),requested=new Promise(resolve=>{notifyRequested=resolve;});
  await page.route('**/assets/models/bonus/3-active/output.bin.json',async route=>{notifyRequested();await assetGate;await route.continue();});
  try{
    await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
    await requested;await page.waitForFunction(()=>window.__kao.mode==='playing'&&!document.querySelector('#loading').hidden);
    //Controlled DOM focus-loss event during a held asset request; no game
    //state or clock assignments. Physical window switching is not claimed.
    await page.evaluate(()=>window.dispatchEvent(new Event('blur')));
    await expect(page.locator('#pause')).toBeVisible();releaseAsset();
    await page.waitForFunction(()=>document.querySelector('#loading').hidden&&window.__kao.state!==null);
    await expect.poll(()=>page.evaluate(()=>window.__kao.audio.state)).toBe('suspended');
    const paused=await page.evaluate(()=>({tick:window.__kao.tick,phase:window.__kao.playerPhase,audio:window.__kao.audio.state,
      entry:window.__kao.entryDispatch,particleTick:window.__kao.particles.simulationTick,lifecycle:window.__kao.lifecycle,state:window.__kao.state}));
    expect(paused.tick).toBe(1);expect(paused.phase).toEqual({phase:1,drawPhase:0,quarterStep:false});expect(paused.particleTick).toBe(0);
    expect(paused.entry).toEqual({kind:'main',tick:0,nextTick:1,playerTick:1,phase:{phase:1,drawPhase:0,quarterStep:false},
      particleTick:0,nextCheckpointTick:125,healthDuringDispatch:100,healthAfterDispatch:100});
    expect(paused.lifecycle.checkpointTick).toBe(0);expect(paused.state.checkpoints).toBe(1);
    await page.waitForTimeout(250);
    expect(await page.evaluate(()=>({tick:window.__kao.tick,phase:window.__kao.playerPhase,particleTick:window.__kao.particles.simulationTick})))
      .toEqual({tick:paused.tick,phase:paused.phase,particleTick:paused.particleTick});
    expect(await page.evaluate(()=>window.__kao.mode)).toBe('paused');
    await page.locator('#resume').click();await page.waitForFunction(tick=>window.__kao.tick>tick+20,paused.tick);
    await expect.poll(()=>page.evaluate(()=>window.__kao.audio.state)).toBe('running');
    await fs.writeFile('evidence/browser/paused-hero-load.json',JSON.stringify({scope:'Controlled DOM blur during delayed gameplay hero asset loading; user pause persists across async initialization. Exactly one source tick0 initialization dispatch completes before the paused first-visible state at next-tick1, with automatic retry archive0 and no placed flag. No physical focus or native-window claim.',paused,after:await page.evaluate(()=>({bundle:document.querySelector('script[type="module"][src]')?.getAttribute('src'),tick:window.__kao.tick,mode:window.__kao.mode,audio:window.__kao.audio.state})),errors},null,2));
    expect(errors).toEqual([]);
  }finally{releaseAsset();}
});

test('world-map audio pauses across a long RAF gap and resumes without catching up paused time', async ({ page }) => {
  const errors = []; page.on('pageerror', error => errors.push(error.message));
  //An ordinary initial current-save fixture reaches the map through Continue.
  //No runtime controller, mixer, clock or frame callbacks are replaced.
  const record = { format: 'kao-save-v4', bytes: [...writeNativeSave(createNativeCampaign())] };
  await page.addInitScript(record => localStorage.setItem('kao-port-v1:campaign:0', JSON.stringify({version:1,data:record})), record);
  await menu(page);
  await page.getByRole('button', {name:'CONTINUE',exact:true}).click();
  await expect(page.locator('#world-map')).toBeVisible();
  await page.waitForFunction(() => window.__kao.mode === 'worldmap' && window.__kao.audio.state === 'running');
  const first = await page.evaluate(() => window.__kao.audio.timeMilliseconds);
  await page.waitForFunction(first => window.__kao.audio.timeMilliseconds >= first + 40, first);

  const stall = await page.evaluate(() => new Promise(resolve => requestAnimationFrame(() => {
    const before = {wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,mode:window.__kao.mode};
    //A real main-thread interruption crosses the existing500ms pause policy.
    //The next application RAF must reject the elapsed interval before mixing.
    while (performance.now() - before.wall < 650) { /* bounded intentional stall */ }
    requestAnimationFrame(() => resolve({before,after:{wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,mode:window.__kao.mode}}));
  })));
  expect(stall.after.wall - stall.before.wall).toBeGreaterThanOrEqual(650);
  expect(stall.before.mode).toBe('worldmap'); expect(stall.after.mode).toBe('paused');
  expect(stall.after.audio).toBe(stall.before.audio);
  await expect(page.locator('#pause')).toBeVisible();
  await expect(page.locator('#status')).toContainText('Paused after a rendering interruption');
  await page.waitForFunction(() => window.__kao.audio.state === 'suspended');
  const paused = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds}));
  await page.waitForTimeout(700);
  expect(await page.evaluate(() => window.__kao.audio.timeMilliseconds)).toBe(paused.audio);

  const resumeStart = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds}));
  await page.locator('#resume').click();
  await page.waitForFunction(start => window.__kao.mode === 'worldmap' && window.__kao.audio.timeMilliseconds >= start + 40, resumeStart.audio);
  const resumed = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,mode:window.__kao.mode}));
  expect(resumed.audio - resumeStart.audio).toBeLessThanOrEqual(resumed.wall - resumeStart.wall + 16);
  expect(resumed.mode).toBe('worldmap');
  await expect(page.locator('#status')).toHaveText('');

  //Exercise the resume path handled inside frame(), separately from its button.
  //Since the 2026-10-25 pause-audio work (native-pause-audio32.md) only
  //gameplay pause 44bdd0 stops buffers and music; the map-backed menu keeps
  //the context running and its idle audio clock follows wall time, no faster.
  await page.locator('[data-map="menu"]').click();
  await expect(page.locator('#pause')).toBeVisible();
  const manualPaused = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,state:window.__kao.audio.state,mode:window.__kao.mode}));
  expect(manualPaused.mode).toBe('paused'); expect(manualPaused.state).toBe('running');
  await page.waitForTimeout(700);
  const manualLater = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,state:window.__kao.audio.state}));
  expect(manualLater.state).toBe('running');
  expect(manualLater.audio - manualPaused.audio).toBeGreaterThanOrEqual(40);
  expect(manualLater.audio - manualPaused.audio).toBeLessThanOrEqual(manualLater.wall - manualPaused.wall + 16);
  const keyboardStart = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds}));
  await page.keyboard.press('Escape');
  await page.waitForFunction(start => window.__kao.mode === 'worldmap' && window.__kao.audio.timeMilliseconds >= start + 40, keyboardStart.audio);
  const keyboardResumed = await page.evaluate(() => ({wall:performance.now(),audio:window.__kao.audio.timeMilliseconds,mode:window.__kao.mode}));
  expect(keyboardResumed.audio - keyboardStart.audio).toBeLessThanOrEqual(keyboardResumed.wall - keyboardStart.wall + 16);
  expect(keyboardResumed.mode).toBe('worldmap'); expect(errors).toEqual([]);
  await fs.mkdir('evidence/browser', {recursive:true});
  await fs.writeFile('evidence/browser/world-map-audio-stall.json', JSON.stringify({
    scope:'Seeded ordinary current save; trusted startup/Continue/map/pause/resume UI; real650ms main-thread stall. Read-only native audio clock observation, no engine state mutation or earned progression claim.',
    bundle:await page.locator('script[type="module"][src]').getAttribute('src'),stall,paused,resumeStart,resumed,manualPaused,manualLater,keyboardStart,keyboardResumed,errors,
  }, null, 2));
});
