import {test,expect} from '@playwright/test';
import fs from 'node:fs/promises';
import baseConfig from '../../playwright.config.js';

// Trace snapshots grant user activation; strict autoplay must be observed without them.
test.use({trace:'off',launchOptions:{...baseConfig.use.launchOptions,
  ignoreDefaultArgs:['--autoplay-policy=no-user-gesture-required'],
  args:[...baseConfig.use.launchOptions.args,'--autoplay-policy=document-user-activation-required']}});

const output=process.env.KAO_LAUNCH_EVIDENCE_PREFIX||'launch-flow-20261026';
const observe=page=>{
  const errors=[],httpErrors=[];
  page.on('pageerror',error=>errors.push(error.message));
  page.on('response',response=>{if(response.status()>=400)httpErrors.push({url:response.url(),status:response.status()});});
  return{errors,httpErrors};
};
async function skipHold(page){await page.keyboard.down('KeyE');await page.waitForTimeout(1650);await page.keyboard.up('KeyE');}
async function waitPlaying(page){await page.waitForFunction(()=>window.__kao.mode==='playing'&&window.__kao.state&&document.querySelector('#loading').hidden);}
async function backToMap(page){
  await page.waitForFunction(()=>window.__kao.transitionPresentation.mask.mode===0&&window.__kao.transitionPresentation.fade.mode===0);
  await page.locator('#pause-button').click();await page.locator('#back-map').click();
  await expect(page.locator('#world-map')).toBeVisible();
}

test('fresh startup plays both videos and the engine intro without input, then unlocks sound on interaction',async({page})=>{
  test.setTimeout(100000);const observations=observe(page);
  await page.addInitScript(()=>{
    window.__launchMovies=[];
    document.addEventListener('ended',event=>{if(event.target.id==='movie')window.__launchMovies.push({src:event.target.currentSrc,muted:event.target.muted,time:event.target.currentTime});},true);
  });
  // Playwright's normal evaluation requests grant user activation in Chromium.
  // Observe strict autoplay through CDP with that flag explicitly disabled.
  const cdp=await page.context().newCDPSession(page);
  const read=async expression=>{
    const reply=await cdp.send('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true,userGesture:false});
    if(reply.exceptionDetails)throw new Error(reply.exceptionDetails.text);
    return reply.result.value;
  };
  const wait=async(expression,timeout=60000)=>expect.poll(()=>read(expression),{timeout}).toBe(true);
  await page.goto('/');
  await wait("window.__kao?.mode==='video'&&document.querySelector('#movie').currentTime>.3");
  const automatic=await read(`({activation:navigator.userActivation.hasBeenActive,muted:document.querySelector('#movie').muted,paused:document.querySelector('#movie').paused,audio:window.__kao.audio.state,title:document.title,removedControls:document.querySelectorAll('#begin,#inspection-button,[data-map=start]').length,errorVisible:!document.querySelector('#gate').hidden,body:document.body.innerText})`);
  await fs.writeFile(`evidence/browser/${output}-initial-observation.json`,JSON.stringify(automatic,null,2));
  expect(automatic.title).toBe('KAO the Kangaroo');expect(automatic.removedControls).toBe(0);expect(automatic.errorVisible).toBe(false);
  expect(automatic.body).not.toMatch(/development build|reconstruction in progress|parity incomplete/i);
  expect(automatic.activation).toBe(false);expect(automatic.paused).toBe(false);expect(automatic.muted).toBe(true);
  await wait("window.__kao.mode==='intro'&&window.__kao.tick>20&&document.querySelector('#loading').hidden");
  const intro=await read('({activation:navigator.userActivation.hasBeenActive,tick:window.__kao.tick,audio:window.__kao.audio.state,movies:window.__launchMovies})');
  await fs.writeFile(`evidence/browser/${output}-intro-observation.json`,JSON.stringify(intro,null,2));
  expect(intro.activation).toBe(false);expect(intro.audio).toBe('suspended');
  expect(intro.movies.map(movie=>movie.src.split('/').at(-1))).toEqual(['x-ray.mp4','tate.mp4']);
  await page.keyboard.press('KeyA');
  await expect.poll(()=>page.evaluate(()=>window.__kao.audio.state)).toBe('running');
  await expect.poll(()=>page.evaluate(()=>window.__kao.music.paused)).toBe(false);
  await skipHold(page);await expect(page.locator('#menu')).toBeVisible();
  await page.waitForFunction(()=>window.__kao.mode==='menu'&&window.__kao.scene==='menu'&&window.__kao.transitionPresentation.mask.mode===0&&window.__kao.transitionPresentation.fade.mode===0&&document.querySelector('#loading').hidden);
  await page.screenshot({path:`evidence/browser/${output}-menu.png`});
  await fs.writeFile(`evidence/browser/${output}-automatic.json`,JSON.stringify({scope:'Fresh isolated browser with strict autoplay policy. No interaction until both logo movies end and engine intro advances. Playback state, not audible output, is checked.',automatic,intro,...observations},null,2));
  expect(observations.errors).toEqual([]);expect(observations.httpErrors).toEqual([]);
});

test('map pointer and keyboard confirmation launch the chosen unlocked level without an extra action',async({page})=>{
  test.setTimeout(100000);const observations=observe(page);
  await page.goto('/');
  for(const name of ['x-ray','tate']){await expect(page.locator('#movie')).toHaveAttribute('src',new RegExp(`${name}\\.mp4`));await skipHold(page);}
  await page.waitForFunction(()=>window.__kao.mode==='intro'&&document.querySelector('#loading').hidden);await skipHold(page);
  await expect(page.locator('#menu')).toBeVisible();
  await page.locator('[data-menu=new]').click();await page.locator('[data-difficulty=normal]').click();await waitPlaying(page);
  await backToMap(page);
  await expect(page.locator('[data-map=start]')).toHaveCount(0);
  const level=page.locator('.map-regions button[aria-label="LEVEL.01"]');
  await expect(level).toBeFocused();await expect(level).toBeEnabled();
  await expect(page.locator('.map-regions button[aria-label="LEVEL.02"]')).toBeDisabled();
  await page.screenshot({path:`evidence/browser/${output}-map.png`});
  await level.click();await waitPlaying(page);expect(await page.evaluate(()=>window.__kao.scene)).toBe('level.01');
  await backToMap(page);await expect(level).toBeFocused();
  await page.keyboard.press('Enter');await waitPlaying(page);expect(await page.evaluate(()=>window.__kao.scene)).toBe('level.01');
  await fs.writeFile(`evidence/browser/${output}-map.json`,JSON.stringify({scope:'Isolated fresh profile; ordinary New Game then Back to map, one pointer entry and one focused Enter entry. No campaign traversal or user-profile access.',scene:await page.evaluate(()=>window.__kao.scene),...observations},null,2));
  expect(observations.errors).toEqual([]);expect(observations.httpErrors).toEqual([]);
});
