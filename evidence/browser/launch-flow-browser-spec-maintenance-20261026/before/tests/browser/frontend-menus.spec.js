import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';

test('original submenu controls, brightness, save previews and modern settings remain usable',async({page})=>{
  const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push(r.url());});
  await page.setViewportSize({width:640,height:480});await page.goto('/');await page.locator('#begin').click();
  await page.waitForFunction(()=>window.__kao.mode==='intro',null,{timeout:45000});await page.keyboard.press('Escape');
  await expect(page.locator('[data-menu=new]')).toBeFocused();
  await page.locator('[data-menu=options]').click();
  const options=page.locator('#frontend-options');
  await expect(options.locator('[data-frontend-action=customize]')).toBeFocused();
  await page.keyboard.press('ArrowUp');await expect(options.locator('[data-frontend-action=customize]')).toBeFocused();
  await page.screenshot({path:'evidence/browser/frontend-options.png'});
  await options.locator('[data-frontend-action=customize]').click();
  await expect(options).toHaveAttribute('aria-label','CONTROLS');
  await expect.poll(()=>options.evaluate(e=>e.inert)).toBe(false);
  await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  const jump=options.getByRole('button',{name:/Jump.*SPACE/i});
  await jump.click();await page.keyboard.press('KeyJ');
  await expect(options.getByRole('button',{name:/Jump.*: J$/i})).toBeFocused();
  await page.keyboard.press('Delete');await expect(options.getByRole('button',{name:/Jump.*undef/i})).toBeFocused();
  await options.getByRole('button',{name:/Jump.*undef/i}).click();await page.keyboard.press('Space');
  await page.screenshot({path:'evidence/browser/frontend-controls.png'});
  await page.setViewportSize({width:390,height:844});
  await expect(options).toHaveClass(/portrait-controls/);
  for(const button of await options.locator('button').all()){const b=await button.boundingBox();expect(b.height).toBeGreaterThanOrEqual(44);expect(b.x).toBeGreaterThanOrEqual(0);expect(b.x+b.width).toBeLessThanOrEqual(391);}
  await page.screenshot({path:'evidence/browser/frontend-controls-portrait.png'});await page.setViewportSize({width:640,height:480});
  await options.locator('[data-frontend-action=back]').click();await expect(options).toHaveAttribute('aria-label','OPTIONS');
  await expect.poll(()=>options.evaluate(e=>e.inert)).toBe(false);
  const brightness=options.locator('[data-frontend-action=brightness]');await brightness.focus();await page.keyboard.press('ArrowRight');
  await expect.poll(async()=>Number(await brightness.inputValue())).toBeCloseTo(.21,4);
  await page.keyboard.press('ArrowDown');await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  await page.keyboard.press('ArrowDown');await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  // Drain the preceding boundary-navigation key before programmatically focusing
  // another row: both presses can otherwise land in the same rendering frame.
  await page.evaluate(()=>new Promise(resolve=>requestAnimationFrame(()=>requestAnimationFrame(resolve))));
  await brightness.focus();await page.keyboard.down('ArrowRight');
  try{await expect.poll(async()=>Number(await brightness.inputValue())).toBeGreaterThan(.23);}finally{await page.keyboard.up('ArrowRight');}
  await brightness.fill('0.6');expect(await page.locator('#display-gamma feFuncR').getAttribute('exponent')).toBe('0.5');
  await brightness.fill('0.2');
  await page.setViewportSize({width:390,height:844});await page.screenshot({path:'evidence/browser/frontend-options-portrait.png'});
  for(const control of await options.locator('button,input').all()){const box=await control.boundingBox();expect(box.x).toBeGreaterThanOrEqual(0);expect(box.x+box.width).toBeLessThanOrEqual(391);}
  await options.locator('[data-frontend-action=back]').click();await expect(options).not.toBeVisible();
  await page.setViewportSize({width:640,height:480});await page.locator('[data-menu=new]').click();await expect(page.locator('[data-difficulty=normal]')).toBeFocused();
  await page.keyboard.press('ArrowUp');await expect(page.locator('[data-difficulty=easy]')).toBeFocused();await page.keyboard.press('Escape');await expect(page.locator('#difficulty')).not.toBeVisible();
  await page.locator('[data-menu=new]').click();await expect(page.locator('[data-difficulty=easy]')).toBeFocused();
  await page.locator('[data-difficulty=normal]').click();await page.waitForFunction(()=>window.__kao.mode==='playing'&&window.__kao.tick>=300&&document.querySelector('#loading').hidden);
  await page.locator('#pause-button').click();await expect(page.locator('#resume')).toBeFocused();await expect(page.locator('#inventory-hud')).toBeVisible();await expect(page.locator('footer')).not.toBeVisible();expect(await page.locator('#inventory-hud').evaluate(canvas=>{const p=canvas.getContext('2d').getImageData(0,0,canvas.width,canvas.height).data;let visible=0;for(let i=3;i<p.length;i+=4)if(p[i])visible++;return visible;})).toBeGreaterThan(100);await page.screenshot({path:'evidence/browser/frontend-pause.png'});await page.locator('#back-map').click();await page.waitForFunction(()=>window.__kao.mode==='worldmap');
  await page.locator('[data-map=menu]').click();await page.locator('#save-slot').click();
  await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();
  await expect(page.locator('#world-map .map-actions')).not.toBeVisible();
  const mapBox=await page.locator('#world-map .map-art').boundingBox();expect(mapBox.width).toBeCloseTo(640,1);expect(mapBox.height).toBeCloseTo(480,1);
  await page.screenshot({path:'evidence/browser/frontend-save.png'});
  await page.locator('#save-slots [data-menu-row="1"]').click();await page.waitForFunction(()=>window.__kao.mode==='worldmap');
  const saves=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage).filter(([key])=>key.includes('campaign:'))));
  await page.locator('[data-map=menu]').click();await page.locator('#back-menu').click();await page.locator('[data-menu=load]').click();
  await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();
  await expect(page.locator('#world-map')).toBeVisible();await page.screenshot({path:'evidence/browser/frontend-load-preview.png'});
  expect(await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage).filter(([key])=>key.includes('campaign:'))))).toEqual(saves);
  await page.locator('#save-slots [data-frontend-action=back]').click();await expect(page.locator('#save-slots')).not.toBeVisible();await expect(page.locator('#world-map')).not.toBeVisible();
  await page.locator('#browser-options').click();await expect(page.locator('#options')).toBeVisible();await expect(page.locator('#resolution')).toBeVisible();await page.locator('#close-options').click();
  await fs.writeFile('evidence/browser/frontend-menus-check.json',JSON.stringify({bundle:await page.locator('script[type=module]').getAttribute('src'),scope:'Fresh isolated profile; ordinary new game/back-to-map/save/menu/load-preview. No earned progression claim.',errors,missing},null,2));
  expect(errors).toEqual([]);expect(missing).toEqual([]);
});
