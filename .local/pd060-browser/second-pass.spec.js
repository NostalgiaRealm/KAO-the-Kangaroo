import {test,expect} from '@playwright/test';
import {createRequire} from 'node:module';const require=createRequire(import.meta.url);
import {checkpointRetryFixture} from '../../tests/fixtures/checkpoint-retry.js';

async function startNormal(page){
  await page.goto('/');await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();
  await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden);
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
}
function watch(page){const errors=[];page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});return errors;}

test('PD036: a scene track above 1000 opens its thousand stream (fixture)',async({page})=>{
  const errors=watch(page);
  await page.route('**/assets/scenes/level.01.json',async route=>{const response=await route.fetch(),json=await response.json();json.config.sound_track='1003';await route.fulfill({response,json});});
  await startNormal(page);
  await expect.poll(()=>page.evaluate(()=>window.__kao.music.track)).toMatch(/\/stracks\/1000\.adp\.wav$/);
  expect(errors).toEqual([]);
});

test('PD038: a retry restarts the level track from its start',async({page})=>{
  test.setTimeout(60000);const errors=watch(page);
  await page.route('**/assets/scenes/level.01.json',async route=>{const response=await route.fetch();await route.fulfill({response,json:checkpointRetryFixture(await response.json())});});
  await page.addInitScript(()=>{const o=window.__musicProbe={rows:[]};const sample=()=>{const k=window.__kao;if(k?.scene==='level.01'&&k.state)o.rows.push({tick:k.tick,deaths:k.state.deathTicks,time:k.music.time,lives:k.state.lives});requestAnimationFrame(sample);};requestAnimationFrame(sample);});
  await startNormal(page);
  await page.waitForFunction(()=>window.__musicProbe.rows.some(r=>r.lives===2),null,{timeout:45000});
  const rows=await page.evaluate(()=>window.__musicProbe.rows);
  const before=Math.max(...rows.filter(r=>r.lives===3).map(r=>r.time)),after=rows.find(r=>r.lives===2);
  expect(before).toBeGreaterThan(1);expect(after.time).toBeLessThan(before);expect(after.time).toBeLessThan(.5);
  expect(errors).toEqual([]);
});

test('PD055: NextLevel entered with held JUMP on the world map unlocks, saves and plays the cheat sound',async({page})=>{
  test.setTimeout(60000);const errors=watch(page),sounds=[];
  page.on('request',r=>{if(/engine\/cheat\.wav/.test(r.url()))sounds.push(r.url());});
  await startNormal(page);
  //44bfa6/44bfb3 reject the pause during the level-start fade; retry until the menu opens.
  await expect.poll(async()=>{await page.keyboard.press('Escape');await page.waitForTimeout(300);return page.locator('#pause').isVisible();},{timeout:20000}).toBe(true);
  await page.evaluate(()=>document.querySelector('#back-map').click());
  await page.waitForFunction(()=>window.__kao.mode==='worldmap'&&window.__kao.map);
  await page.waitForTimeout(500);
  expect(await page.evaluate(()=>window.__kao.map.unlocked.filter(Boolean).length)).toBe(1);
  await page.keyboard.down('Space');await page.waitForTimeout(100);
  for(const key of ['ArrowUp','ArrowUp','ArrowLeft','ArrowDown','Enter']){await page.keyboard.down(key);await page.waitForTimeout(80);await page.keyboard.up(key);await page.waitForTimeout(80);}
  await page.keyboard.up('Space');await page.waitForTimeout(300);
  const map=await page.evaluate(()=>window.__kao.map);
  expect(map.unlocked.filter(Boolean).length).toBe(2);expect(map.selected).toBe(0);
  expect(await page.evaluate(()=>window.__kao.mode)).toBe('worldmap');
  expect(sounds.length).toBeGreaterThan(0);
  expect(errors).toEqual([]);
});

test('PD059: P holds gameplay without a menu and shows PAUSE; P again resumes',async({page})=>{
  const errors=watch(page);
  await startNormal(page);await page.waitForTimeout(500);
  await page.keyboard.press('KeyP');await page.waitForTimeout(150);
  const t0=await page.evaluate(()=>window.__kao.tick);await page.waitForTimeout(600);
  expect(await page.evaluate(()=>window.__kao.tick)).toBe(t0);
  await expect(page.locator('#pause')).toBeHidden();
  await expect(page.locator('#inventory-hud')).toHaveAttribute('aria-label',/^Paused; /);
  await page.screenshot({path:`evidence/browser/PD059-pause-overlay-${process.env.PD_TAG||'20261028-d'}.png`});
  await page.keyboard.press('KeyP');await page.waitForTimeout(600);
  expect(await page.evaluate(()=>window.__kao.tick)).toBeGreaterThan(t0);
  await expect(page.locator('#inventory-hud')).not.toHaveAttribute('aria-label',/^Paused; /);
  expect(errors).toEqual([]);
});

test('PD055 regression: on the world map Enter enters the selected level and a Space tap does not',async({page})=>{
  test.setTimeout(60000);const errors=watch(page);
  await startNormal(page);
  await expect.poll(async()=>{await page.keyboard.press('Escape');await page.waitForTimeout(300);return page.locator('#pause').isVisible();},{timeout:20000}).toBe(true);
  await page.evaluate(()=>document.querySelector('#back-map').click());
  await page.waitForFunction(()=>window.__kao.mode==='worldmap'&&window.__kao.map);await page.waitForTimeout(500);
  await page.keyboard.press('Space');await page.waitForTimeout(1500);
  expect(await page.evaluate(()=>window.__kao.mode)).toBe('worldmap');
  await page.keyboard.press('Enter');
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:30000});
  expect(errors).toEqual([]);
});

test('PD053: sky.type 3 clears above the pitch row to color1 and below to color2 (fixture)',async({page})=>{
  const errors=watch(page);
  await page.route('**/assets/scenes/level.01.json',async route=>{const response=await route.fetch(),json=await response.json();
    Object.assign(json.config,{'sky.type':'3','sky.tex1name':'wyspy','sky.height':'128','background.color1':'233,253,253','background.color2':'28,125,228','fog.enable':'1','fog.farclip':'1','fog.min':'40','fog.max':'60','fog.color':'0,0,0'}); //short far clip exposes the clear
    await route.fulfill({response,json});});
  await startNormal(page);await page.waitForTimeout(3000);
  const pitch=await page.evaluate(()=>window.__kao.camera.angles[0]);
  const shot=await page.screenshot({path:`evidence/browser/PD053-background-split-${process.env.PD_TAG||'20261028-b'}.png`});
  console.log('camera pitch',pitch);
  //Decode the presented frame; the split row is ~15% down at this pitch, below it is color2.
  const samples=await page.evaluate(async png=>{const img=new Image();img.src='data:image/png;base64,'+png;await img.decode();
    const o=new OffscreenCanvas(img.width,img.height),x=o.getContext('2d');x.drawImage(img,0,0);
    const at=(px,py)=>[...x.getImageData(px,py,1,1).data.slice(0,3)];return {lowerLeft:at(5,img.height-20),lowerMiddle:at(Math.trunc(img.width/2),Math.trunc(img.height*.7))};},shot.toString('base64'));
  console.log('samples',JSON.stringify(samples));
  expect(samples.lowerLeft).toEqual([28,125,228]);expect(samples.lowerMiddle).toEqual([28,125,228]);
  expect(errors).toEqual([]);
});

test('PD075: in play, a stationary enemy cylinder stops Kao running into it (fixture)',async({page})=>{
  test.setTimeout(60000);const errors=watch(page);
  await page.route('**/assets/scenes/level.01.json',async route=>{const response=await route.fetch(),json=await response.json();
    const P=json.spawn.position,base=json.enemies.find(e=>e.id==='pchla'),at=[P[0]+1.6,P[1],P[2]-70];
    json.enemies.push({...base,enemyname:'PD075',position:at,path:[at,at],range:1,difficultyMask:15,flags:0});
    await route.fulfill({response,json});});
  await page.route('**/text/charact/pchla/enemy.def',async route=>{const response=await route.fetch(),text=await response.text();
    await route.fulfill({response,body:text.replace(/Enemy attack power\s*=\s*\d+/i,'Enemy attack power = 0')});});
  await page.addInitScript(()=>{const o=window.__push={rows:[]};const sample=()=>{const k=window.__kao;
    if(k?.scene==='level.01'&&k.state){const a=k.actors.find(a=>a.id==='pchla'&&Math.abs(a.position.z-(k.state.z))<400);if(a)o.rows.push({tick:k.tick,x:k.state.x,z:k.state.z,ax:a.position.x,az:a.position.z,ay:a.position.y,y:k.state.y,flags:a.flags});}
    requestAnimationFrame(sample);};requestAnimationFrame(sample);});
  await startNormal(page);await page.waitForTimeout(800);
  await page.keyboard.down('ArrowUp');await page.waitForTimeout(3000);await page.keyboard.up('ArrowUp');
  const rows=await page.evaluate(()=>window.__push.rows);
  const d=rows.map(r=>({tick:r.tick,dist:Math.hypot(r.x-r.ax,r.z-r.az),dy:r.y-r.ay,flags:r.flags}));
  const near=d.filter(r=>r.dist<40);
  console.log('PD075',JSON.stringify({samples:d.length,first:d[0],min:Math.min(...d.map(r=>r.dist)),near:near.slice(0,12),last:d.at(-1)}));
  require('node:fs').writeFileSync(`evidence/browser/PD075-push-in-play-${process.env.PD_TAG||'20261028-b'}.json`,JSON.stringify({scope:'Port only. level.01 fixture: one pchla placement 70 units ahead of the spawn, stationary path, attack power 0; Kao holds forward 3 s.',rows},null,1));
  const min=Math.min(...d.map(r=>r.dist));expect(min).toBeGreaterThan(15);expect(min).toBeLessThan(17); //Kao must reach and be held at radius 16
  expect(errors).toEqual([]);
});
