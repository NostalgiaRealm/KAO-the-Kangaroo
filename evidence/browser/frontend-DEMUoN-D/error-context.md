# Instructions

- Following Playwright test failed.
- Explain why, be concise, respect Playwright best practices.
- Provide a snippet of code with the fix, if possible.

# Test info

- Name: frontend-menus.spec.js >> original submenu controls, brightness, save previews and modern settings remain usable
- Location: tests/browser/frontend-menus.spec.js:4:1

# Error details

```
Error: expect(received).toBeCloseTo(expected)

Expected: 640
Received: 639.984375

Expected precision:    2
Expected difference: < 0.005
Received difference:   0.015625
```

# Page snapshot

```yaml
- main "KAO the Kangaroo" [ref=e2]:
  - generic "Game view" [ref=e4]
  - region "World map" [ref=e5]:
    - generic "Original world map" [ref=e7]
    - paragraph [ref=e8]: LEVEL.01. Coins 0 of 100.
  - dialog "SAVE GAME" [ref=e9]:
    - generic [ref=e10]:
      - 'button "Slot 1: EMPTY SLOT" [active] [ref=e11] [cursor=pointer]'
      - 'button "Slot 2: EMPTY SLOT" [ref=e12] [cursor=pointer]'
      - 'button "Slot 3: EMPTY SLOT" [ref=e13] [cursor=pointer]'
      - 'button "Slot 4: EMPTY SLOT" [ref=e14] [cursor=pointer]'
      - 'button "Slot 5: EMPTY SLOT" [ref=e15] [cursor=pointer]'
      - 'button "Slot 6: EMPTY SLOT" [ref=e16] [cursor=pointer]'
      - 'button "Slot 7: EMPTY SLOT" [ref=e17] [cursor=pointer]'
      - 'button "Slot 8: EMPTY SLOT" [ref=e18] [cursor=pointer]'
      - 'button "Slot 9: EMPTY SLOT" [ref=e19] [cursor=pointer]'
      - button "MENU" [ref=e20] [cursor=pointer]
```

# Test source

```ts
  1  | import {test,expect} from '@playwright/test';
  2  | import fs from 'node:fs/promises';
  3  | 
  4  | test('original submenu controls, brightness, save previews and modern settings remain usable',async({page})=>{
  5  |   const errors=[],missing=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)missing.push(r.url());});
  6  |   await page.setViewportSize({width:640,height:480});await page.goto('/');await page.locator('#begin').click();
  7  |   await page.waitForFunction(()=>window.__kao.mode==='intro',null,{timeout:45000});await page.keyboard.press('Escape');
  8  |   await expect(page.locator('[data-menu=new]')).toBeFocused();
  9  |   await page.locator('[data-menu=options]').click();
  10 |   const options=page.locator('#frontend-options');
  11 |   await expect(options.locator('[data-frontend-action=customize]')).toBeFocused();
  12 |   await page.keyboard.press('ArrowUp');await expect(options.locator('[data-frontend-action=customize]')).toBeFocused();
  13 |   await page.screenshot({path:'evidence/browser/frontend-options.png'});
  14 |   await options.locator('[data-frontend-action=customize]').click();
  15 |   await expect(options).toHaveAttribute('aria-label','CONTROLS');
  16 |   await expect.poll(()=>options.evaluate(e=>e.inert)).toBe(false);
  17 |   await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  18 |   const jump=options.getByRole('button',{name:/Jump.*SPACE/i});
  19 |   await jump.click();await page.keyboard.press('KeyJ');
  20 |   await expect(options.getByRole('button',{name:/Jump.*: J$/i})).toBeFocused();
  21 |   await page.keyboard.press('Delete');await expect(options.getByRole('button',{name:/Jump.*undef/i})).toBeFocused();
  22 |   await options.getByRole('button',{name:/Jump.*undef/i}).click();await page.keyboard.press('Space');
  23 |   await page.screenshot({path:'evidence/browser/frontend-controls.png'});
  24 |   await page.setViewportSize({width:390,height:844});
  25 |   await expect(options).toHaveClass(/portrait-controls/);
  26 |   for(const button of await options.locator('button').all()){const b=await button.boundingBox();expect(b.height).toBeGreaterThanOrEqual(44);expect(b.x).toBeGreaterThanOrEqual(0);expect(b.x+b.width).toBeLessThanOrEqual(391);}
  27 |   await page.screenshot({path:'evidence/browser/frontend-controls-portrait.png'});await page.setViewportSize({width:640,height:480});
  28 |   await options.locator('[data-frontend-action=back]').click();await expect(options).toHaveAttribute('aria-label','OPTIONS');
  29 |   await expect.poll(()=>options.evaluate(e=>e.inert)).toBe(false);
  30 |   const brightness=options.locator('[data-frontend-action=brightness]');await brightness.focus();await page.keyboard.press('ArrowRight');
  31 |   await expect.poll(async()=>Number(await brightness.inputValue())).toBeCloseTo(.21,4);
  32 |   await page.keyboard.press('ArrowDown');await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  33 |   await page.keyboard.press('ArrowDown');await expect(options.locator('[data-frontend-action=back]')).toBeFocused();
  34 |   await brightness.focus();await page.keyboard.down('ArrowRight');await page.waitForTimeout(180);await page.keyboard.up('ArrowRight');expect(Number(await brightness.inputValue())).toBeGreaterThan(.23);
  35 |   await brightness.fill('0.6');expect(await page.locator('#display-gamma feFuncR').getAttribute('exponent')).toBe('0.5');
  36 |   await brightness.fill('0.2');
  37 |   await page.setViewportSize({width:390,height:844});await page.screenshot({path:'evidence/browser/frontend-options-portrait.png'});
  38 |   for(const control of await options.locator('button,input').all()){const box=await control.boundingBox();expect(box.x).toBeGreaterThanOrEqual(0);expect(box.x+box.width).toBeLessThanOrEqual(391);}
  39 |   await options.locator('[data-frontend-action=back]').click();await expect(options).not.toBeVisible();
  40 |   await page.setViewportSize({width:640,height:480});await page.locator('[data-menu=new]').click();await expect(page.locator('[data-difficulty=normal]')).toBeFocused();
  41 |   await page.keyboard.press('ArrowUp');await expect(page.locator('[data-difficulty=easy]')).toBeFocused();await page.keyboard.press('Escape');await expect(page.locator('#difficulty')).not.toBeVisible();
  42 |   await page.locator('[data-menu=new]').click();await expect(page.locator('[data-difficulty=easy]')).toBeFocused();
  43 |   await page.locator('[data-difficulty=normal]').click();await page.waitForFunction(()=>window.__kao.mode==='playing'&&window.__kao.tick>=300&&document.querySelector('#loading').hidden);
  44 |   await page.locator('#pause-button').click();await expect(page.locator('#resume')).toBeFocused();await expect(page.locator('#inventory-hud')).toBeVisible();await page.screenshot({path:'evidence/browser/frontend-pause.png'});await page.locator('#back-map').click();await page.waitForFunction(()=>window.__kao.mode==='worldmap');
  45 |   await page.locator('[data-map=menu]').click();await page.locator('#save-slot').click();
  46 |   await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();
  47 |   await expect(page.locator('#world-map .map-actions')).not.toBeVisible();
> 48 |   const mapBox=await page.locator('#world-map .map-art').boundingBox();expect(mapBox.width).toBeCloseTo(640);expect(mapBox.height).toBeCloseTo(480);
     |                                                                                             ^ Error: expect(received).toBeCloseTo(expected)
  49 |   await page.screenshot({path:'evidence/browser/frontend-save.png'});
  50 |   await page.locator('#save-slots [data-menu-row="1"]').click();await page.waitForFunction(()=>window.__kao.mode==='worldmap');
  51 |   const saves=await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage).filter(([key])=>key.includes('campaign:'))));
  52 |   await page.locator('[data-map=menu]').click();await page.locator('#back-menu').click();await page.locator('[data-menu=load]').click();
  53 |   await expect(page.locator('#save-slots [data-menu-row="1"]')).toBeFocused();
  54 |   await expect(page.locator('#world-map')).toBeVisible();await page.screenshot({path:'evidence/browser/frontend-load-preview.png'});
  55 |   expect(await page.evaluate(()=>Object.fromEntries(Object.entries(localStorage).filter(([key])=>key.includes('campaign:'))))).toEqual(saves);
  56 |   await page.locator('#save-slots [data-frontend-action=back]').click();await expect(page.locator('#save-slots')).not.toBeVisible();await expect(page.locator('#world-map')).not.toBeVisible();
  57 |   await page.locator('#browser-options').click();await expect(page.locator('#options')).toBeVisible();await expect(page.locator('#resolution')).toBeVisible();await page.locator('#close-options').click();
  58 |   await fs.writeFile('evidence/browser/frontend-menus-check.json',JSON.stringify({bundle:await page.locator('script[type=module]').getAttribute('src'),scope:'Fresh isolated profile; ordinary new game/back-to-map/save/menu/load-preview. No earned progression claim.',errors,missing},null,2));
  59 |   expect(errors).toEqual([]);expect(missing).toEqual([]);
  60 | });
  61 | 
```