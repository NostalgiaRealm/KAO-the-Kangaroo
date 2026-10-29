/** Read-only pose/viewport capture after trusted New Game input. */
import fs from 'node:fs/promises';
import {chromium} from 'playwright';
const url=process.argv[2]||'http://127.0.0.1:4179/';
const output=process.argv[3]||'evidence/browser/visual-level01-matched-browser';
const browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
try{
 const context=await browser.newContext({viewport:{width:640,height:480}}),page=await context.newPage(),errors=[];
 page.on('pageerror',e=>errors.push(e.message));
 await page.goto(url);await page.locator('#begin').click();
 await page.waitForFunction(()=>document.querySelector('#movie').src.includes('x-ray'));await page.keyboard.press('Escape');
 await page.waitForFunction(()=>document.querySelector('#movie').src.includes('tate'));await page.keyboard.press('Escape');
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'NEW GAME',exact:true}).click();await page.getByRole('button',{name:'NORMAL',exact:true}).click();
 await page.waitForFunction(()=>__kao.tick>=500&&__kao.state);
 const read=()=>page.evaluate(()=>({tick:__kao.tick,state:__kao.state,camera:__kao.camera,dimensions:__kao.dimensions,bundles:[...document.scripts].map(s=>s.src)}));
 const before=await read();await page.screenshot({path:output+'.png'});const after=await read();
 const report={schema:1,scope:'Fresh normal New Game, no movement or state writes. Screenshot was taken between the recorded native-clock observations; animated elements are not pixel-exact synchronized.',before,after,errors};
 await fs.writeFile(output+'.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
}finally{await browser.close();}
