import { test, expect } from '@playwright/test';

async function reachMenu(page) {
  await page.goto('/'); await page.locator('#begin').click();
  await expect(page.locator('#movie')).toHaveAttribute('src', /x-ray\.mp4/); await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src', /tate\.mp4/); await page.keyboard.press('Escape');
  await page.waitForFunction(() => ['intro', 'paused'].includes(window.__kao.mode));
  if (await page.locator('#pause').isVisible()) await page.locator('#resume').click();
  await page.keyboard.press('Escape'); await expect(page.locator('#menu')).toBeVisible();
  await page.waitForFunction(() => window.__kao.scene === 'menu' && window.__kao.tick > 0);
}

test('original credits advance with Enter/pointer and Escape preserves animated menu and music', async ({ page }) => {
  const errors = []; page.on('pageerror', error => errors.push(error.message));
  // Observe the existing media object without adding a product debug interface.
  await page.addInitScript(() => {
    const OriginalAudio = window.Audio;
    window.__creditsTestAudio = [];
    window.Audio = function (...args) {
      const audio = new OriginalAudio(...args); window.__creditsTestAudio.push(audio); return audio;
    };
    window.Audio.prototype = OriginalAudio.prototype;
    Object.setPrototypeOf(window.Audio, OriginalAudio);
  });
  await reachMenu(page);
  await page.waitForFunction(() => window.__creditsTestAudio.some(audio => /100\.adp\.wav/.test(audio.src) && !audio.paused && audio.currentTime > 0));
  const before = await page.evaluate(() => ({ tick: window.__kao.tick, music: window.__creditsTestAudio.map(a => ({ src: a.src, currentTime: a.currentTime })) }));
  await page.getByRole('button', { name: 'CREDITS', exact: true }).click();
  await expect(page.locator('#credits')).toBeVisible();
  await page.waitForFunction(() => window.__kao.credits?.pageIndex === 0 && !window.__kao.credits.transitioning);
  await expect(page.locator('#credits')).toHaveAttribute('aria-label', /EXECUTIVE PRODUCERS.*Eric Caen.*Herve Caen/);
  expect(await page.evaluate(() => window.__kao.scene)).toBe('menu');
  await page.keyboard.press('Enter');
  await page.waitForFunction(() => window.__kao.credits?.pageIndex === 1 && !window.__kao.credits.transitioning);
  await expect(page.locator('#credits')).toHaveAttribute('aria-label', /Head of Studios.*Laurent Vidal/);
  await page.getByRole('button', { name: 'NEXT', exact: true }).click();
  await page.waitForFunction(() => window.__kao.credits?.pageIndex === 2 && !window.__kao.credits.transitioning);
  await expect(page.locator('#credits')).toHaveAttribute('aria-label', /PRODUCER.*Paul Leskowicz/);
  await page.screenshot({ path: 'evidence/browser/credits-integrated.png' });
  await page.keyboard.press('Escape');
  await page.waitForFunction(() => window.__kao.mode === 'menu');
  await expect(page.locator('#credits')).not.toBeVisible();
  await expect(page.getByRole('button', { name: 'CREDITS', exact: true })).toBeFocused();
  const after = await page.evaluate(() => ({ tick: window.__kao.tick, scene: window.__kao.scene, music: window.__creditsTestAudio.map(a => ({ src: a.src, currentTime: a.currentTime, paused: a.paused })) }));
  expect(after.scene).toBe('menu'); expect(after.tick).toBeGreaterThan(before.tick);
  expect(after.music).toHaveLength(before.music.length);
  expect(after.music[0].src).toBe(before.music[0].src);
  expect(after.music[0].currentTime).toBeGreaterThan(before.music[0].currentTime);
  expect(after.music[0].paused).toBe(false); expect(errors).toEqual([]);
});
