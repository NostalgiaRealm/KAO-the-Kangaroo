// Coin-edge experiments in Android Chrome (emulator) on the diagnostic build.
import {chromium} from 'playwright';
import fs from 'node:fs';
const OUT=process.argv[2],PORT=process.env.PORT||4177;fs.mkdirSync(OUT,{recursive:true});
const browser=await chromium.connectOverCDP(process.env.CDP||'http://127.0.0.1:9222');const context=browser.contexts()[0];const page=context.pages().find(p=>p.url().startsWith('http://127.0.0.1:'))||context.pages()[0];
await page.goto(`http://127.0.0.1:${PORT}/`);await page.evaluate(()=>localStorage.clear());await page.goto(`http://127.0.0.1:${PORT}/`);await page.waitForTimeout(800);
await page.keyboard.press('KeyA');
await page.waitForFunction(()=>/x-ray\.mp4/.test(document.querySelector('#movie')?.src||''),null,{timeout:30000});await page.keyboard.press('Escape');
await page.waitForFunction(()=>/tate\.mp4/.test(document.querySelector('#movie')?.src||''),null,{timeout:30000});await page.keyboard.press('Escape');
await page.waitForFunction(()=>['intro','paused'].includes(window.__kao.mode),null,{timeout:60000});
if(await page.locator('#pause').isVisible())await page.evaluate(()=>document.querySelector('#resume').click());
await page.keyboard.press('Escape');await page.waitForSelector('#menu',{state:'visible'});
await page.evaluate(()=>document.querySelector('[data-menu=new]').click());await page.waitForTimeout(300);
await page.evaluate(()=>document.querySelector('[data-difficulty=normal]').click());
await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:120000});
for(let i=0;i<6;i++){if(await page.evaluate(()=>window.__kao.mode==='paused'))await page.evaluate(()=>document.querySelector('#resume').click());await page.waitForTimeout(500);}
await page.keyboard.press('KeyP');await page.waitForTimeout(800);
const capture=async name=>{const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
  g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
  for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));};
const info=await page.evaluate(()=>{const r=window.__kaoDiag.renderer,g=r.getContext();return {dims:window.__kao.dimensions,samples:g.getParameter(g.SAMPLES),precision:r.capabilities.precision,gpu:(()=>{const e=g.getExtension('WEBGL_debug_renderer_info');return e?g.getParameter(e.UNMASKED_RENDERER_WEBGL):null;})(),mode:window.__kao.mode,tick:window.__kao.tick};});
fs.writeFileSync(`${OUT}/info.json`,JSON.stringify(info,null,1));console.log(JSON.stringify(info));
await capture('E1-baseline');
await page.evaluate(()=>{window.__kaoDiag.scene.scene.getObjectByName('original-shadows').visible=false;});await page.waitForTimeout(300);await capture('E2-no-pickup-shadows');
await page.evaluate(()=>{window.__kaoDiag.scene.scene.getObjectByName('original-shadows').visible=true;
  for(const [url,p] of window.__kaoDiag.scene.textures)if(url.includes('/bonus/'))p.then(t=>{t.minFilter=t.magFilter=1003;t.needsUpdate=true;});});
await page.waitForTimeout(500);await capture('E3-coins-nearest');
await browser.close().catch(()=>{});
