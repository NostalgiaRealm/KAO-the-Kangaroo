import {chromium} from 'playwright';
import fs from 'node:fs';
const OUT=process.argv[2];fs.mkdirSync(OUT,{recursive:true});
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
const capture=async name=>{await page.waitForTimeout(400);const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
  g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
  for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));};
await page.evaluate(()=>{const d=window.__kaoDiag;window.__coins=[];d.scene.scene.traverse(o=>{if(/^bonus-/.test(o.name)&&o.material?.map)window.__coins.push(o);});
  window.__orig=window.__coins.map(o=>o.material);window.__THREE_Material=window.__coins[0].material.constructor;});
await capture('T0-baseline');
await page.evaluate(()=>{for(const o of window.__coins)o.visible=false;});await capture('T3-coins-hidden');
await page.evaluate(()=>{for(const o of window.__coins)o.visible=true;const m=window.__orig[0];window.__savedT=m.transparent;m.transparent=false;m.needsUpdate=true;});await capture('T4-opaque');
await page.evaluate(()=>{const m=window.__orig[0];m.transparent=window.__savedT;m.needsUpdate=true;
  const plain=new window.__THREE_Material({map:m.map,alphaTest:.5,side:m.side});window.__plain=plain;for(const o of window.__coins){o.userData.__m=o.material;o.material=plain;}
  // keep the animated frame in sync while testing
  window.__sync=setInterval(()=>{plain.map=window.__orig[0].map;},20);});
await capture('T5-plain-basic');
await page.evaluate(()=>{clearInterval(window.__sync);for(const o of window.__coins)o.material=o.userData.__m;});
const info=await page.evaluate(()=>{const m=window.__orig[0];return {alphaToCoverage:m.alphaToCoverage,premultipliedAlpha:m.premultipliedAlpha,blending:m.blending,transparent:m.transparent,colorWrite:m.colorWrite,depthTest:m.depthTest,
  onBeforeCompile:String(m.onBeforeCompile).slice(0,300),cacheKey:m.customProgramCacheKey?.()};});
console.log(JSON.stringify(info,null,1));
await browser.close().catch(()=>{});
