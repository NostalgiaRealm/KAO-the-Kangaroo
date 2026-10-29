/** Focused shot4 sky verification from natural startup, read-only state only. */
import fs from 'node:fs/promises';
import path from 'node:path';
import crypto from 'node:crypto';
import {chromium} from 'playwright';
const[url,label,bundle]=process.argv.slice(2);
if(!/^http:\/\/127\.0\.0\.1:\d+\/$/.test(url??'')||url.includes(':4179/')||!/^intro-sky-[\w-]+$/.test(label??'')||!/^index-[\w-]+\.js$/.test(bundle??''))throw Error('Expected isolated URL, unique intro-sky-* label, expected bundle');
const out=path.resolve('evidence/browser',label);await fs.mkdir(out);await fs.mkdir(path.join(out,'frames'));
const report={scope:'Focused unskipped startup through intro shot4; read-only clock/frame sampling near native tick255, no saved state or game hooks.',url,bundle,rows:[],frames:[],errors:[],missing:[]};
let browser,cdp,active=false,last;const writes=[];
try{
 await fs.copyFile('tools/capture_intro_sky_frame.mjs',path.join(out,'capture-tool-used.mjs'));
 browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const context=await browser.newContext({viewport:{width:640,height:480},deviceScaleFactor:1}),page=await context.newPage();page.on('pageerror',e=>report.errors.push(String(e)));page.on('response',r=>{if(r.status()>=400)report.missing.push({url:r.url(),status:r.status()});});
 await page.goto(url);const src=await page.locator('script[type="module"][src]').getAttribute('src');if(!src.endsWith('/'+bundle))throw Error('Unexpected bundle');const bytes=await(await page.request.get(new URL(src,url).href)).body();report.bundleSha256=crypto.createHash('sha256').update(bytes).digest('hex');await fs.writeFile(path.join(out,bundle),bytes);
 if(await page.evaluate(()=>localStorage.length))throw Error('Expected fresh context');
 await page.exposeBinding('observeIntroSky',(_source,row)=>{last=row;report.rows.push(row);});
 cdp=await context.newCDPSession(page);cdp.on('Page.screencastFrame',f=>{if(last?.scene==='movies/intro/intro-4a'&&last.mode==='intro'&&last.tick>=180){const file=`frames/${String(report.frames.length).padStart(4,'0')}.png`;report.frames.push({file,metadata:f.metadata,receivedWallMs:Date.now(),stateAtReceipt:last});writes.push(fs.writeFile(path.join(out,file),Buffer.from(f.data,'base64')));}cdp.send('Page.screencastFrameAck',{sessionId:f.sessionId}).catch(()=>{});});
 await cdp.send('Page.startScreencast',{format:'png',maxWidth:640,maxHeight:480,everyNthFrame:1});active=true;
 const observe=page.evaluate(()=>new Promise((resolve,reject)=>{const start=performance.now();function sample(){const s=__kao,row={wallMs:Date.now(),performanceMs:performance.now(),scene:s.scene,mode:s.mode,tick:s.tick,music:s.music};window.observeIntroSky(row);if(row.scene==='movies/intro/intro-4a'&&row.mode==='intro'&&row.tick>=268){resolve(row);return;}if(performance.now()-start>100000){reject(Error('Shot4 capture timeout'));return;}requestAnimationFrame(sample);}sample();}));observe.catch(()=>{});
 await page.locator('#begin').click();report.end=await observe;await cdp.send('Page.stopScreencast');active=false;await Promise.all(writes);
 const rows=report.rows.filter(r=>r.scene==='movies/intro/intro-4a'&&r.mode==='intro');const candidates=report.frames.map(f=>{const row=rows.reduce((a,b)=>Math.abs(a.wallMs-f.metadata.timestamp*1000)<=Math.abs(b.wallMs-f.metadata.timestamp*1000)?a:b);return{...f,nearestState:row,tickDelta:row.tick-255};});candidates.sort((a,b)=>Math.abs(a.tickDelta)-Math.abs(b.tickDelta));report.match=candidates[0];if(!report.match||Math.abs(report.match.tickDelta)>8)throw Error('No near255 frame');await fs.copyFile(path.join(out,report.match.file),path.join(out,'shot4.png'));
 report.success=!report.errors.length&&!report.missing.length;if(!report.success)throw Error('Browser errors');
}catch(e){report.failure=String(e.stack??e);process.exitCode=1;}
finally{if(active)await cdp.send('Page.stopScreencast').catch(()=>{});await Promise.all(writes);await browser?.close();await fs.writeFile(path.join(out,'capture.json'),JSON.stringify(report,null,2)+'\n');}
console.log(JSON.stringify({out,success:report.success,tick:report.match?.nearestState.tick,delta:report.match?.tickDelta,failure:report.failure}));
