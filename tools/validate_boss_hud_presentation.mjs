/** Focused Canvas2D/original-art check for the restored boss-head HUD only.
 * Controlled boss counters are fixtures, never an earned campaign claim. */
import fs from 'node:fs/promises';
import crypto from 'node:crypto';
import {createServer} from 'vite';
import {chromium} from 'playwright';
const output='evidence/browser/boss-hud-presentation';
await fs.mkdir(output);
const css=await fs.readFile('src/style.css','utf8');
const server=await createServer({appType:'spa',server:{host:'127.0.0.1',port:0},plugins:[{name:'boss-hud-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{
 if(req.url==='/__boss_hud'){res.setHeader('Content-Type','text/html');res.end(`<!doctype html><title>Boss HUD fixture</title><style>${css}</style><div id="game"><canvas id="inventory-hud"></canvas><div id="hud" class="boss-hud"><span id="level-name" hidden></span><button id="pause-button" aria-label="Pause">Ⅱ</button></div></div>`);}
 else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();
});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({executablePath:'/usr/bin/chromium-browser',headless:true,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:1280,height:840},deviceScaleFactor:1}),errors=[];
 page.on('pageerror',e=>errors.push(String(e.stack??e)));page.on('response',r=>{if(r.status()>=400)errors.push(`${r.status()} ${r.url()}`);});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__boss_hud`);
 const result=await page.evaluate(async()=>{
  const {InventoryHUD}=await import('/src/hud.js');
  const manifest=await fetch('/assets/manifest.json').then(r=>r.json());
  const canvas=document.querySelector('#inventory-hud'),hud=new InventoryHUD(canvas);await hud.load(manifest);
  const context=hud.context,originalDraw=context.drawImage.bind(context),names=new Map([...hud.images].map(([url,img])=>[img,url]));let draws=[];
  context.drawImage=(image,...args)=>{draws.push({url:names.get(image),args});return originalDraw(image,...args);};
  const player={lives:2,health:100,gloves:0,coins:246,checkpoints:1};hud.enter(player,125);
  const sheet=document.createElement('canvas');sheet.width=1280;sheet.height=960;const sc=sheet.getContext('2d');sc.fillStyle='#17202d';sc.fillRect(0,0,sheet.width,sheet.height);sc.fillStyle='white';sc.font='18px sans-serif';sc.fillText('Original boss-head artwork and fixed hit-count layout',12,25);
  const cases=[
   {label:'Boss1 Normal:3heads',type:6,total:3,hits:0,texture:1,x:[230,290,350]},
   {label:'Boss1 afterhit:2heads remain atsame X',type:6,total:3,hits:1,texture:1,x:[230,290]},
   {label:'Boss2 Easy:2heads',type:1,total:2,hits:0,texture:2,x:[260,320]},
   {label:'Boss3 Hard:4heads',type:3,total:4,hits:0,texture:3,x:[200,260,320,380]},
   {label:'Boss4 finalremaininghead',type:4,total:4,hits:3,texture:4,x:[200]},
   {label:'FinalBoss:noheadart inoriginal',type:7,total:3,hits:0,texture:null,x:[]},
   {label:'Boss1 allhitsaccepted:empty',type:6,total:3,hits:3,texture:1,x:[]},
   {label:'Ordinaryscene afterboss:no staleheads',type:0,total:3,hits:0,texture:null,x:[]},
  ],rows=[],failures=[];
  const check=(ok,message)=>{if(!ok)failures.push(message);};
  for(let i=0;i<cases.length;i++){
   const c=cases[i];hud.resize({left:0,top:0,width:640,height:480});draws=[];
   const bosses={requiredHits:c.total,hits:c.hits,enemies:{actors:[{specialType:c.type}]}};
   hud.draw(player,814,c.type?'boss.fixture':'level.fixture',null,bosses);
   const icons=draws.filter(d=>d.url.includes('/misc/bosses/'));
   check(JSON.stringify(icons.map(d=>d.args))===JSON.stringify(c.x.map(x=>[x,16,48,48])),c.label+' layout');
   check(icons.every(d=>d.url===`images/misc/bosses/${c.texture}.tga.png`),c.label+' texture');
   for(const icon of icons){const[x,y,w,h]=icon.args,data=context.getImageData(x,y,w,h).data;check(data.some((v,index)=>index%4===3&&v>0),c.label+' nonempty alpha');}
   const y=48+Math.floor(i/2)*220,x=i%2*640;sc.fillStyle='white';sc.font='15px sans-serif';sc.fillText(c.label,x+12,y+18);sc.drawImage(canvas,0,0,640,160,x,y+30,640,160);
   rows.push({...c,draws:icons,aria:canvas.getAttribute('aria-label')});
  }
  const layouts=[];
  for(const [width,height]of [[640,480],[1280,720],[360,550]]){
   hud.resize({left:0,top:0,width,height});draws=[];hud.draw(player,814,'boss.01',null,{requiredHits:4,hits:0,enemies:{actors:[{specialType:6}]}});
   const scale=Math.min(width/640,height/480),bottom=76*scale;
   document.querySelector('#hud').style.setProperty('--inventory-row-bottom',bottom+'px');
   const button=document.querySelector('#pause-button').getBoundingClientRect();
   const icons=draws.filter(d=>d.url.includes('/misc/bosses/'));
   check(button.top>=64*scale,'Pause button overlaps boss row at'+width);
   check(button.top>=74*scale,'Pause button overlaps life row at'+width);
   check(button.width>=44&&button.height>=44,'Boss pause touch target at'+width);
   layouts.push({width,height,declaredScale:scale,icons,pause:{x:button.x,y:button.y,width:button.width,height:button.height}});
  }
  context.drawImage=originalDraw;
  return {rows,layouts,failures,png:sheet.toDataURL('image/png'),art:[1,2,3,4].map(i=>{const im=hud.images.get(`images/misc/bosses/${i}.tga.png`);return {index:i,width:im.naturalWidth,height:im.naturalHeight,loaded:im.complete};})};
 });
 await fs.writeFile(output+'/panels.png',Buffer.from(result.png.split(',')[1],'base64'));delete result.png;
 // One ordinary source-app entry checks the actual asynchronous scene wiring.
 // No fight is repeated; the retained C4 first-hit run predates this HUD edit.
 await page.setViewportSize({width:640,height:480});await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/`);
 const storagePath='evidence/browser/earned-level06-completed-storage.json',storage=JSON.parse(await fs.readFile(storagePath));
 const expected='322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b';
 for(const slot of[0,6])if(crypto.createHash('sha256').update(Uint8Array.from(JSON.parse(storage[`kao-port-v1:campaign:${slot}`]).data.bytes)).digest('hex')!==expected)throw Error('Earned fixture changed');
 if(await page.evaluate(()=>localStorage.length))throw Error('Expected empty isolated storage');
 await page.evaluate(s=>{for(const[k,v]of Object.entries(s))localStorage.setItem(k,v);},storage);await page.reload();
 await page.locator('#begin').click();for(const film of['x-ray','tate']){await page.waitForFunction(f=>document.querySelector('#movie').src.includes(f),film);await page.keyboard.press('Escape');}
 await page.waitForFunction(()=>__kao.mode==='intro');await page.keyboard.press('Escape');
 await page.getByRole('button',{name:'CONTINUE',exact:true}).click();await page.waitForFunction(()=>__kao.mode==='worldmap'&&__kao.map.sceneId==='boss.01');
 await page.getByRole('button',{name:'Start BOSS.01',exact:true}).click();
 await page.waitForFunction(()=>__kao.scene==='boss.01'&&__kao.state?.animation==='stop'&&document.querySelector('#loading').hidden&&document.querySelector('#inventory-hud').getAttribute('aria-label')?.includes('boss hits remaining 3'));
 result.entry=await page.evaluate(()=>{
  const canvas=document.querySelector('#inventory-hud'),pause=document.querySelector('#pause-button').getBoundingClientRect(),ctx=canvas.getContext('2d');
  const icons=[230,290,350].map(x=>{const data=ctx.getImageData(x,16,48,48).data;let alpha=0;for(let i=3;i<data.length;i+=4)if(data[i])alpha++;return{x,alpha};});
  return {scene:__kao.scene,mode:__kao.mode,tick:__kao.tick,state:__kao.state,aria:canvas.getAttribute('aria-label'),bossClass:document.querySelector('#hud').classList.contains('boss-hud'),pause:{x:pause.x,y:pause.y,width:pause.width,height:pause.height},icons};
 });
 if(!result.entry.bossClass||result.entry.pause.y<74||result.entry.icons.some(i=>!i.alpha)||result.entry.state.health!==100)result.failures.push('Actual ordinary entry HUD/control layout');
 await page.screenshot({path:output+'/ordinary-entry.png'});await page.getByRole('button',{name:'Pause',exact:true}).click();
 result.entry.fixture={storagePath,nativeSha256:expected};
 result.errors=errors;result.scope='Only the new boss HUD:8controlled counter/type cases with real decoded original artwork,3layout sizes,and one ordinary source-app Boss1 entry from exact earned Level6 save in isolated storage. No fight rerun, native pixel parity, physical touch/high-DPI device or broad HUD regression.';
 result.sources=Object.fromEntries(await Promise.all(['tools/validate_boss_hud_presentation.mjs','src/hud.js','src/main.js','src/style.css'].map(async p=>[p,crypto.createHash('sha256').update(await fs.readFile(p)).digest('hex')])));
 await fs.writeFile(output+'/result.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({output,rows:result.rows.length,layouts:result.layouts.length,failures:result.failures,errors}));
 if(result.failures.length||errors.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
