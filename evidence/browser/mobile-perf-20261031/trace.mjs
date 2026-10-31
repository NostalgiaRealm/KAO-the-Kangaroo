// Records gameplay state per tick in level 1. Usage: node trace.mjs <url> <out.json> <pressTick>
import { chromium } from 'playwright';
import fs from 'node:fs';
const [url,out,pressTick='600',end='2600']=process.argv.slice(2);
const browser = await chromium.launch({ executablePath: process.env.CHROME_PATH, headless: true, args: ['--enable-unsafe-swiftshader','--autoplay-policy=no-user-gesture-required'] });
const context = await browser.newContext({ viewport:{width:1280,height:720} }), page = await context.newPage();
page.on('pageerror',e=>console.log('ERR',e.message));
await page.addInitScript(()=>{ try{localStorage.setItem('kao-port-v1:settings',JSON.stringify({version:1,data:{controls:'tank'}}));}catch{} });
await page.goto(url);
const mode=()=>page.evaluate(()=>window.__kao?.mode);
for(let i=0;i<40&&!['intro','paused','menu'].includes(await mode());i++){await page.keyboard.down('KeyE');await page.waitForTimeout(1800);await page.keyboard.up('KeyE');await page.waitForTimeout(300);}
for(let i=0;i<40&&!(await page.locator('#menu').isVisible());i++){await page.keyboard.press('Escape');await page.waitForTimeout(400);}
await page.waitForTimeout(500);
await page.evaluate(()=>document.querySelector('[data-menu=new]').click());await page.waitForTimeout(300);
await page.evaluate(()=>document.querySelector('[data-difficulty=normal]').click());
await page.waitForFunction(()=>window.__kao.scene==='level.01'&&window.__kao.state&&document.querySelector('#loading').hidden,null,{timeout:120000});
const r=await page.evaluate(({pressTick,end})=>new Promise(done=>{
 const rows=[];let pressed=null;
 const step=()=>{const k=window.__kao;
  if(k.mode==='paused')document.querySelector('#resume')?.click();
  const s=k.state;
  if(s&&k.mode==='playing'){rows.push({tick:k.tick,p:[s.x,s.y,s.z,s.yawUnits],h:s.health,c:s.coins,a:s.animation,f:s.frame,cam:k.camera?.position&&[k.camera.position.x,k.camera.position.y,k.camera.position.z],act:k.actors.map(a=>[a.index,a.position.x,a.position.y,a.position.z,a.state,a.frame])});
   if(pressed===null&&k.tick>=pressTick&&(k.tick&3)===3){pressed=k.tick;window.dispatchEvent(new KeyboardEvent('keydown',{code:'ArrowUp',key:'ArrowUp',bubbles:true}));}
   if(k.tick>=end){done({pressed,rows});return;}
  }
  requestAnimationFrame(step);};
 requestAnimationFrame(step);}),{pressTick:+pressTick,end:+end});
fs.writeFileSync(out,JSON.stringify(r));console.log('press',r.pressed,'rows',r.rows.length,'last',r.rows.at(-1).tick,r.rows.at(-1).p.map(Math.round));
await browser.close();
