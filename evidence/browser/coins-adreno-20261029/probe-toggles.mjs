import {chromium} from 'playwright';
import fs from 'node:fs';
const OUT=process.argv[2];fs.mkdirSync(OUT,{recursive:true});
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
const capture=async name=>{const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
  g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
  for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));};
const state=await page.evaluate(()=>{const d=window.__kaoDiag;let m=null,mesh=null;d.scene.scene.traverse(o=>{if(!m&&/^bonus-/.test(o.name)&&o.material?.map){m=o.material;mesh=o;}});
  const p=d.renderer.properties.get(m),gl=d.renderer.getContext(),prog=p.currentProgram,frag=gl.getShaderSource(prog.fragmentShader),vert=gl.getShaderSource(prog.vertexShader);
  window.__coinMat=m;return {opacity:m.opacity,vertexColors:m.vertexColors,visible:m.visible,depthWrite:m.depthWrite,geomAttrs:Object.keys(mesh.geometry.attributes),
   defines:['USE_COLOR_ALPHA','USE_COLOR','USE_MAP','USE_ALPHATEST','ALPHA_TO_COVERAGE','USE_FOG'].filter(k=>frag.includes(`#define ${k}`)||vert.includes(`#define ${k}`)),
   precision:frag.match(/precision \w+ float/)?.[0],programKey:p.currentProgram.cacheKey?.slice(0,80)};});
console.log(JSON.stringify(state,null,1));
await capture('T0-baseline');
await page.evaluate(()=>{window.__saved={opacity:window.__coinMat.opacity};window.__coinMat.opacity=1;});await page.waitForTimeout(300);await capture('T1-opacity1');
await page.evaluate(()=>{window.__coinMat.opacity=window.__saved.opacity;for(const [url,p] of window.__kaoDiag.scene.textures)if(url.includes('/bonus/'))p.then(t=>{t.userData.nativeKeyedTexture=false;});});await page.waitForTimeout(300);await capture('T2-keyed-off');
await page.evaluate(()=>{for(const [url,p] of window.__kaoDiag.scene.textures)if(url.includes('/bonus/'))p.then(t=>{t.userData.nativeKeyedTexture=true;});});
await browser.close().catch(()=>{});
