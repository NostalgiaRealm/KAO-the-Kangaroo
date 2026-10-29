import {test,expect} from '@playwright/test';
import fs from 'node:fs';
import crypto from 'node:crypto';
import {nativeRescale} from '../../src/native-rescale.js';
import {readPng} from '../../tests/fixtures/png.js';

const ROOT=new URL('../../',import.meta.url);
const progression=JSON.parse(fs.readFileSync(new URL('public/assets/progression.json',ROOT)));
const art=rel=>{const p=readPng(new URL('public/assets/'+rel,ROOT));return nativeRescale(p.data,p.width,p.height,640,480);};
const TAG=process.env.PD_TAG||'20261028-a';
function watch(page){const errors=[];page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});return errors;}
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
async function backToMap(page){
  //44bfa6/44bfb3 reject the pause during the level-start fade; retry until the menu opens.
  await expect.poll(async()=>{await page.keyboard.press('Escape');await page.waitForTimeout(300);return page.locator('#pause').isVisible();},{timeout:20000}).toBe(true);
  await page.evaluate(()=>document.querySelector('#back-map').click());
  await page.waitForFunction(()=>window.__kao.mode==='worldmap'&&window.__kao.map);await page.waitForTimeout(500);
}
const canvasPixels=(page,selector)=>page.evaluate(sel=>{const c=document.querySelector(sel),d=c.getContext('2d').getImageData(0,0,c.width,c.height).data;let s='';for(let i=0;i<d.length;i+=32768)s+=String.fromCharCode(...d.subarray(i,i+32768));return btoa(s);},selector).then(b=>new Uint8Array(Buffer.from(b,'base64')));
function mismatches(actual,expected,skip=()=>false){let bad=0,first=null;for(let y=0;y<480;y++)for(let x=0;x<640;x++){if(skip(x,y))continue;const o=(y*640+x)*4;for(let c=0;c<3;c++)if(actual[o+c]!==expected[o+c]){bad++;first??={x,y,c,actual:actual[o+c],expected:expected[o+c]};break;}}return {bad,first};}

test('PD077: Restore Keys closes the map pause after Back To Map, and keeps the main-menu Options open',async({page})=>{
  test.setTimeout(90000);const errors=watch(page);
  await startNormal(page);await backToMap(page);
  await page.keyboard.press('Escape');await expect(page.locator('#pause')).toBeVisible();
  await page.locator('#pause-settings').click();await expect(page.locator('#frontend-options')).toHaveJSProperty('open',true);
  await page.waitForTimeout(900);await page.getByRole('button',{name:'RESTORE KEYS'}).click();
  await page.waitForFunction(()=>window.__kao.mode==='worldmap'&&!document.querySelector('#frontend-options').open,null,{timeout:5000});
  await expect(page.locator('#pause')).toBeHidden();
  //Main menu: the menu scene's menu.enable 1 keeps the page open (live Wine run, pass4-native32-20261028-d).
  await page.keyboard.press('Escape');await expect(page.locator('#pause')).toBeVisible();await page.locator('#back-menu').click();
  await expect(page.locator('#menu')).toBeVisible({timeout:30000});await page.waitForTimeout(500);
  await page.getByRole('button',{name:'OPTIONS',exact:true}).click();await page.waitForTimeout(900);
  await page.getByRole('button',{name:'RESTORE KEYS'}).click();await page.waitForTimeout(700);
  expect(await page.evaluate(()=>[window.__kao.mode,document.querySelector('#frontend-options').open])).toEqual(['menu',true]);
  expect(errors).toEqual([]);
});

test('PD083: splash, loading screen and map art equal the original 004479d0 resize pixel for pixel',async({page})=>{
  test.setTimeout(90000);const errors=watch(page);
  //Splash: read the displayed Titus image before any skip input.
  await page.goto('/');await page.waitForFunction(()=>document.querySelector('#splash img')?.src.startsWith('data:image/png')&&document.querySelector('#splash img').complete,null,{timeout:20000});
  const splash=await page.evaluate(()=>{const i=document.querySelector('#splash img'),c=new OffscreenCanvas(i.naturalWidth,i.naturalHeight),x=c.getContext('2d');x.drawImage(i,0,0);const d=x.getImageData(0,0,c.width,c.height).data;let s='';for(let k=0;k<d.length;k+=32768)s+=String.fromCharCode(...d.subarray(k,k+32768));return btoa(s);}).then(b=>new Uint8Array(Buffer.from(b,'base64')));
  const titus=mismatches(splash,art('images/misc/start.win/titus.bmp.png'));
  //Loading: hold level.01's scene JSON so the loading canvas stays up.
  let release;const held=new Promise(r=>release=r);
  await page.route('**/assets/scenes/level.01.json',async route=>{await held;await route.continue();});
  await page.keyboard.press('KeyA');
  await expect(page.locator('#movie')).toHaveAttribute('src',/x-ray\.mp4/);await page.keyboard.press('Escape');
  await expect(page.locator('#movie')).toHaveAttribute('src',/tate\.mp4/);await page.keyboard.press('Escape');
  await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode));
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  await page.keyboard.press('Escape');await expect(page.locator('#menu')).toBeVisible();
  await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
  await expect(page.locator('#loading')).toBeVisible();await page.waitForTimeout(1500);
  const loading=await canvasPixels(page,'#loading-art');release();
  const expectedLoading=art('images/world/level.01/loading.bmp.png');for(let y=0;y<480;y+=2)for(let x=0;x<640;x++)for(let c=0;c<3;c++)expectedLoading[(y*640+x)*4+c]>>=1;
  const load=mismatches(loading,expectedLoading,(x,y)=>y>=390&&y<445&&x>=380);
  await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:30000});
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  //Map: outside the text and the selected region, then the selected blend at some pulse alpha.
  await backToMap(page);
  const map=await canvasPixels(page,'#world-map canvas');
  const images={locked:art('images/misc/worldmap.win/01.opaque.png'),unlocked:art('images/misc/worldmap.win/02.opaque.png'),selected:art('images/misc/worldmap.win/03.opaque.png')};
  const expected=images.unlocked.slice(),state=await page.evaluate(()=>window.__kao.map);
  for(const level of progression.levels)if(!state.unlocked[level.index]){const [x,y,w,h]=level.map.logicalRect;for(let j=y;j<y+h;j++)for(let i=x;i<x+w;i++)for(let c=0;c<3;c++)expected[(j*640+i)*4+c]=images.locked[(j*640+i)*4+c];}
  const [sx,sy,sw,sh]=progression.levels[state.selected].map.logicalRect,inSelected=(x,y)=>x>=sx&&x<sx+sw&&y>=sy&&y<sy+sh;
  const base=mismatches(map,expected,(x,y)=>y>=400||x>=520||inSelected(x,y));
  let alpha=-1;
  for(let a=0;a<256&&alpha<0;a++){let ok=true;
    for(let j=sy;j<sy+sh&&ok;j++)for(let i=sx;i<sx+sw&&ok;i++)for(let c=0;c<3&&ok;c++){const o=(j*640+i)*4;if(map[o+c]!==Math.trunc((images.unlocked[o+c]*a+images.selected[o+c]*(255-a))/255))ok=false;}
    if(ok)alpha=a;}
  const report={scope:'Port canvases vs the port nativeRescale (bit-exact to the Unicorn 004479d0 run) and the 4addf0 integer blend.',
    splash:titus,loading:load,mapOutsideTextAndSelection:base,selectedRegionAlpha:alpha,mapSha256:crypto.createHash('sha256').update(map).digest('hex')};
  fs.writeFileSync(`evidence/browser/PD083-2d-pixels-${TAG}.json`,JSON.stringify(report,null,1));console.log('PD083',JSON.stringify(report));
  expect(titus.bad).toBe(0);expect(load.bad).toBe(0);expect(base.bad).toBe(0);expect(alpha).toBeGreaterThanOrEqual(0);
  expect(errors).toEqual([]);
});

test('PD085: walking into boss2 during its approach holds Kao on the radius-130 cylinder, as in the Wine trace',async({page})=>{
  test.setTimeout(180000);const errors=watch(page);
  await page.addInitScript(()=>{const o=window.__push={rows:[]};const sample=()=>{const k=window.__kao;
    if(k?.scene==='boss.02'&&k.state){const a=k.actors.find(a=>a.flags&1);if(a)o.rows.push({tick:k.tick,x:k.state.x,y:k.state.y,z:k.state.z,yaw:k.state.yawUnits,health:k.state.health,ax:a.position.x,ay:a.position.y,az:a.position.z,state:a.state});}
    requestAnimationFrame(sample);};requestAnimationFrame(sample);});
  await startNormal(page);await backToMap(page);
  //AllLevels (text/cheatspc.def) with held JUMP, then the native neighbour route to boss.02.
  await page.keyboard.down('Space');await page.waitForTimeout(100);
  for(const key of ['ArrowUp','ArrowDown','ArrowRight','ArrowLeft','ArrowUp','ShiftLeft']){await page.keyboard.down(key);await page.waitForTimeout(80);await page.keyboard.up(key);await page.waitForTimeout(80);}
  await page.keyboard.up('Space');await page.waitForTimeout(300);
  expect((await page.evaluate(()=>window.__kao.map)).unlocked.slice(0,30).every(Boolean)).toBe(true);
  const target=progression.levels.find(l=>l.scene==='boss.02').index,keys={left:'ArrowLeft',right:'ArrowRight',up:'ArrowUp',down:'ArrowDown'};
  for(let step=0;step<40;step++){
    const at=(await page.evaluate(()=>window.__kao.map)).selected;if(at===target)break;
    const first=new Map([[at,null]]),queue=[at];
    while(queue.length){const n=queue.shift();for(const [dir,next] of Object.entries(progression.levels[n].neighbors))if(!first.has(next)){first.set(next,first.get(n)??dir);queue.push(next);}}
    await page.keyboard.press(keys[first.get(target)]);await page.waitForTimeout(120);
  }
  await page.keyboard.press('Enter');
  await page.waitForFunction(()=>window.__kao.scene==='boss.02'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:60000});
  if(await page.locator('#pause').isVisible())await page.locator('#resume').click();
  //Stand still until the boss enters state 4 (enemies.js:163 radius 130), then steer into it like the native tool.
  await page.waitForFunction(()=>window.__kao.actors.some(a=>(a.flags&1)&&a.state===4),null,{timeout:60000});
  const held=new Set(),set=async want=>{for(const k of [...held])if(!want.has(k)){await page.keyboard.up(k);held.delete(k);}for(const k of want)if(!held.has(k)){await page.keyboard.down(k);held.add(k);}};
  const end=Date.now()+4000;
  while(Date.now()<end){
    const s=await page.evaluate(()=>{const k=window.__kao,a=k.actors.find(a=>a.flags&1);return k.state&&a?{x:k.state.x,z:k.state.z,yaw:k.state.yawUnits,ax:a.position.x,az:a.position.z,state:a.state}:null;});
    if(!s||s.state!==4)break;
    const desired=Math.round(Math.atan2(-(s.ax-s.x),s.az-s.z)*65536/(2*Math.PI))&65535,error=((desired-s.yaw+32768)%65536+65536)%65536-32768;
    const want=new Set();if(Math.abs(error)>512)want.add(error>0?'ArrowRight':'ArrowLeft');if(Math.abs(error)<4096)want.add('ArrowUp');
    await set(want);await page.waitForTimeout(16);
  }
  await set(new Set());await page.waitForTimeout(300);
  const rows=await page.evaluate(()=>window.__push.rows);
  const contact=rows.filter(r=>r.state===4).map(r=>({tick:r.tick,dist:Math.hypot(r.x-r.ax,r.z-r.az),health:r.health}));
  //The held span runs from the first to the last sample on the cylinder. An
  //approach or departure sample can land anywhere above 130 (e.g. 130.236 one
  //frame before contact), so a fixed threshold misclassifies it (2026-10-28).
  const on=contact.map(r=>Math.abs(r.dist-130)<0.01),first=on.indexOf(true),last=on.lastIndexOf(true);
  const near=first<0?[]:contact.slice(first,last+1);
  fs.writeFileSync(`evidence/browser/PD085-boss02-push-${TAG}.json`,JSON.stringify({scope:'Port. Same route as pass4-native32-20261028-d: AllLevels, boss.02, stand still until boss state 4, then steer into the boss.',rows},null,1));
  console.log('PD085',JSON.stringify({samples:contact.length,min:Math.min(...contact.map(r=>r.dist)),near:near.slice(0,8),held:near.length}));
  expect(near.length).toBeGreaterThan(10);
  for(const r of near)expect(Math.abs(r.dist-130)).toBeLessThan(0.01);
  expect(errors).toEqual([]);
});
