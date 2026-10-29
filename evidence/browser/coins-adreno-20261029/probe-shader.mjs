import {chromium} from 'playwright';
import fs from 'node:fs';
const OUT=process.argv[2];fs.mkdirSync(OUT,{recursive:true});
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
const capture=async name=>{await page.waitForTimeout(600);const png=await page.evaluate(()=>new Promise(done=>requestAnimationFrame(()=>{const c=document.querySelector('#view'),g=c.getContext('webgl2'),w=g.drawingBufferWidth,h=g.drawingBufferHeight,px=new Uint8Array(w*h*4);
  g.readPixels(0,0,w,h,g.RGBA,g.UNSIGNED_BYTE,px);const o=document.createElement('canvas');o.width=w;o.height=h;const x=o.getContext('2d'),img=x.createImageData(w,h);
  for(let y=0;y<h;y++)img.data.set(px.subarray((h-1-y)*w*4,(h-y)*w*4),y*w*4);x.putImageData(img,0,0);done(o.toDataURL('image/png').split(',')[1]);})));
  fs.writeFileSync(`${OUT}/${name}.png`,Buffer.from(png,'base64'));};
const variants={
 X1:`
float kaoKill=0.0;
if(kaoNativeKeyedEnabled>0.5){
 float kaoCoverage=1.0;
 #ifdef USE_MAP
 kaoCoverage=sampledDiffuseColor.a;
 #endif
 float kaoUploadedAlpha=opacity;
 float kaoTestAlpha=(1.0-kaoCoverage)*((kaoNativeKeyedMode==1.0||kaoNativeKeyedMode==2.0)?1.0:kaoUploadedAlpha);
 kaoKill=kaoTestAlpha>8.0/255.0?1.0:0.0;
 if(kaoNativeKeyedMode==2.0)diffuseColor.a=kaoUploadedAlpha;
}else{
 #ifdef USE_ALPHATEST
 kaoKill=diffuseColor.a<alphaTest?1.0:0.0;
 #endif
}
if(kaoKill>0.5)discard;
`,
 X2:`
if((1.0-sampledDiffuseColor.a)*opacity>8.0/255.0)discard;
`,
 X3:`
#ifdef USE_ALPHATEST
if(diffuseColor.a<alphaTest)discard;
#endif
`};
await page.evaluate(()=>{const d=window.__kaoDiag;window.__coinMat=null;d.scene.scene.traverse(o=>{if(!window.__coinMat&&/^bonus-/.test(o.name)&&o.material?.map)window.__coinMat=o.material;});
  const m=window.__coinMat;window.__origCompile=m.onBeforeCompile;window.__origKey=m.customProgramCacheKey;});
await capture('X0-baseline');
for(const [name,body] of Object.entries(variants)){
  const ok=await page.evaluate(([name,body])=>{const m=window.__coinMat,prev=window.__origCompile,key=window.__origKey;let replaced=false;
    m.onBeforeCompile=function(s,r){prev.call(this,s,r);const re=/if\(kaoNativeKeyedEnabled>0\.5\)\{[\s\S]*?#include <alphatest_fragment>\s*\}/;
      if(re.test(s.fragmentShader)){s.fragmentShader=s.fragmentShader.replace(re,body);replaced=true;}window.__replaced=replaced;window.__frag=s.fragmentShader;};
    m.customProgramCacheKey=()=>key.call(m)+':probe-'+name;m.needsUpdate=true;return true;},[name,body]);
  await capture(name);console.log(name,'replaced',await page.evaluate(()=>window.__replaced));
}
await page.evaluate(()=>{const m=window.__coinMat;m.onBeforeCompile=window.__origCompile;m.customProgramCacheKey=window.__origKey;m.needsUpdate=true;});
await browser.close().catch(()=>{});
