import {chromium} from 'playwright';
const browser=await chromium.connectOverCDP(process.env.CDP);const page=browser.contexts()[0].pages().find(p=>p.url().startsWith('http://127.0.0.1:4177'));
await page.evaluate(()=>{const d=window.__kaoDiag;let m=null;d.scene.scene.traverse(o=>{if(!m&&/^bonus-/.test(o.name)&&o.material?.map)m=o.material;});window.__m=m;
  const prev=m.onBeforeCompile,key=m.customProgramCacheKey;window.__calls=[];
  m.onBeforeCompile=function(s,r){prev.call(this,s,r);const f=s.fragmentShader;const i=f.indexOf('kaoNativeKeyedEnabled>0.5');window.__calls.push({len:f.length,i,tail:f.slice(i-20,i+60),after:f.slice(f.indexOf('discard;\n}')-10,f.indexOf('discard;\n}')+200)});};
  m.customProgramCacheKey=()=>key.call(m)+':probe-debug';m.needsUpdate=true;});
await page.waitForTimeout(1500);
console.log(JSON.stringify(await page.evaluate(()=>({calls:window.__calls,version:window.__m.version})),null,1));
await page.evaluate(()=>{});await browser.close().catch(()=>{});
