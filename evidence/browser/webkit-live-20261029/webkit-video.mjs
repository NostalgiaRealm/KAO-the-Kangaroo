// Do the startup logo movies decode and play in Playwright WebKit?
import { createRequire } from 'node:module';
const require = createRequire('/home/rick/Documents/Rebuilds/KAO the Kangaroo/package.json');
const { webkit } = require('playwright');
const browser = await webkit.launch({ headless: true });
const page = await browser.newPage({ viewport: { width: 1280, height: 800 } });
const errors = []; page.on('pageerror', e => errors.push(String(e))); page.on('console', m => m.type() === 'error' && errors.push(m.text()));
await page.goto('https://games.nostalgiarealm.com/kao/');
const seen = [];
for (let i = 0; i < 60; i++) {
  const s = await page.evaluate(() => { const v = document.querySelector('#movie'); return { mode: window.__kao?.mode, src: v?.src?.split('/').pop() || '', t: +(v?.currentTime || 0).toFixed(2), paused: v?.paused, ready: v?.readyState, w: v?.videoWidth, muted: v?.muted, err: v?.error?.code ?? null }; });
  seen.push(s);
  if (s.mode === 'intro') break;
  await page.waitForTimeout(500);
}
const bySrc = {};
for (const s of seen) if (s.src) { const b = bySrc[s.src] ||= { maxTime: 0, width: 0, errors: new Set(), muted: s.muted }; b.maxTime = Math.max(b.maxTime, s.t); b.width = Math.max(b.width, s.w || 0); if (s.err) b.errors.add(s.err); }
console.log(JSON.stringify({ modes: [...new Set(seen.map(s => s.mode))], reachedIntro: seen.at(-1).mode === 'intro', elapsedS: seen.length / 2, movies: Object.fromEntries(Object.entries(bySrc).map(([k, v]) => [k, { ...v, errors: [...v.errors] }])), errors }, null, 1));
await browser.close();
