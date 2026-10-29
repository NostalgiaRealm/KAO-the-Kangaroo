/** Isolated browser Canvas2D validation with original decoded artwork and
 * production HUD/player/damage/pickup code. No campaign or native pixel claim. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'hud-presentation-fixture',configureServer(s){
 s.middlewares.use((req,res,next)=>{
  if(req.url==='/__hud_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Isolated original HUD artwork</title><style>body{margin:0;background:#18212c}canvas{display:block}</style><canvas id="hud"></canvas>');}
  else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();
 });
}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox']});
 const page=await browser.newPage({viewport:{width:960,height:828},deviceScaleFactor:1}),errors=[];
 page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__hud_fixture`);
 const result=await page.evaluate(async()=>{
  const {InventoryHUD}=await import('/src/hud.js'),{NativePlayer}=await import('/src/game/player.js'),{damagePlayer,NativePickups}=await import('/src/game/pickups.js');
  const [manifest,model,definition]=await Promise.all([
   fetch('/assets/manifest.json').then(r=>r.json()),fetch('/assets/models/charact/denis.win/output.bin.json').then(r=>r.json()),fetch('/assets/text/charact/denis.win/anim3.def').then(r=>r.text()),
  ]);
  const canvas=document.querySelector('#hud'),hud=new InventoryHUD(canvas),rows=[],failures=[],check=(ok,message)=>{if(!ok)failures.push(message);};
  await hud.load(manifest);hud.resize({left:0,top:0,width:640,height:480});
  const art=[...hud.images].map(([url,image])=>({url,width:image.naturalWidth,height:image.naturalHeight,loaded:image.complete&&image.naturalWidth>0}));
  check(art.length>20&&art.every(a=>a.loaded),'Original HUD images did not decode');
  const imageNames=new Map([...hud.images].map(([url,image])=>[image,url])),context=hud.context,nativeDraw=context.drawImage.bind(context);let draws=[];
  // Observe the real Canvas2D submissions while still drawing decoded Images.
  context.drawImage=(image,...args)=>{draws.push({url:imageNames.get(image),args});return nativeDraw(image,...args);};
  const heartURL='images/misc/heart.bmp.keyed.png',gloveURL='images/bonus/pictgrms/glove.bmp.keyed.png',checkpointURL='images/bonus/pictgrms/chkpnt.bmp.keyed.png';
  const sheet=document.createElement('canvas');sheet.width=960;sheet.height=828;const sheetContext=sheet.getContext('2d');sheetContext.fillStyle='#18212c';sheetContext.fillRect(0,0,960,828);
  sheetContext.fillStyle='#fff';sheetContext.font='16px sans-serif';sheetContext.fillText('Original HUD artwork — isolated browser canvas checks',12,24);
  const hash=bytes=>{let value=2166136261;for(const n of bytes)value=Math.imul(value^n,16777619)>>>0;return value.toString(16).padStart(8,'0');};
  const region=(x,y,w,h)=>{const pixels=context.getImageData(x,y,w,h).data;let count=0;for(let i=3;i<pixels.length;i+=4)if(pixels[i])count++;return{hash:hash(pixels),alphaPixels:count};};
  function createPlayer(){const player=new NativePlayer(model,definition);Object.assign(player,{lives:3,coins:12,gloves:1,checkpoints:1});player.onDamage=tick=>hud.damage(tick);return player;}
  function snapshot(label,player,tick,sceneId='level.01'){
   draws=[];hud.draw(player,tick,sceneId);
   const life=draws.find(d=>d.url?.includes('/zycie-')),heart=draws.filter(d=>d.url===heartURL),fill=heart.find(d=>d.args.length===8);
   const row={label,tick,sceneId,health:player.health,lives:player.lives,displayed:hud.health.state.displayed,damageTick:hud.health.state.damageTick,lifeStart:hud.lifeStart,
    lifeFrame:Number(life?.url.match(/zycie-(\d+)/)?.[1]),heart:{imageSize:[hud.images.get(heartURL).naturalWidth,hud.images.get(heartURL).naturalHeight],base:heart[0]?.args,fill:fill?.args??null,...region(582,8,48,48)},
    icon:region(0,10,48,64),glove:{drawn:draws.some(d=>d.url===gloveURL),...region(300,410,64,64)},checkpoint:{drawn:draws.some(d=>d.url===checkpointURL),...region(520,410,64,64)},fullHash:hash(context.getImageData(0,0,640,480).data),drawCalls:draws.length};
   const index=rows.length,x=index%3*320,y=36+Math.floor(index/3)*264;sheetContext.fillStyle='#fff';sheetContext.font='13px sans-serif';sheetContext.fillText(`${label} · HP ${player.health}/${row.displayed}`,x+8,y+17);sheetContext.drawImage(canvas,x,y+24,320,240);
   rows.push(row);return row;
  }
  let player=createPlayer();hud.resetLevel();hud.enter(player,0);const healthy=snapshot('Healthy entry',player,0);
  const fullFill=[0,0,...healthy.heart.imageSize,582,8,48,48];
  check(JSON.stringify(healthy.heart.fill)===JSON.stringify(fullFill)&&healthy.heart.alphaPixels>0,'Healthy heart did not draw its complete decoded artwork');
  for(let tick=1;tick<300;tick++)hud.update(player,tick);
  const accepted=damagePlayer(player,80,{tick:300});check(accepted&&player.health===20&&hud.lifeStart===300,'Production damage did not start the hurt animation');
  for(let tick=300;tick<=340;tick++)hud.update(player,tick);const hurt=snapshot('Accepted hurt / frame 1',player,340);
  check(hurt.lifeFrame===1&&hurt.icon.hash!==healthy.icon.hash,'Hurt frame did not change the loaded icon pixels');
  for(let tick=341;tick<=423;tick++)hud.update(player,tick);const depleted=snapshot('Settled health crop',player,423);
  check(depleted.displayed===20&&depleted.lifeFrame===0,'Health depletion or hurt expiry did not settle at its expected tick');
  check(JSON.stringify(depleted.heart.fill?.slice(4))===JSON.stringify([582,46,48,9])&&depleted.heart.hash!==healthy.heart.hash,'Depleted heart did not use the native bottom crop');
  check(depleted.heart.fill[1]>0&&depleted.heart.fill[3]<depleted.heart.imageSize[1],'Depleted draw submitted a full uncropped source image');
  player=createPlayer();hud.resetLevel();hud.enter(player,0);const healed=snapshot('Healed first frame / no tick',player,0,'level.02');
  check(JSON.stringify(healed.heart.fill)===JSON.stringify(fullFill)&&healed.heart.hash===healthy.heart.hash,'New player showed stale depleted health before its first simulation step');
  const pickups=new NativePickups(player,[{type:2,difficulty:7,position:[0,50,0]},{type:0,difficulty:7,position:[0,50,0]}]),beforeAward=hud.lifeStart;
  pickups.collect(pickups.items[0],400);player.coins=49;pickups.collect(pickups.items[1],404);const award=snapshot('Life + coin award / no hurt',player,444,'level.02');
  check(player.lives===5&&hud.lifeStart===beforeAward&&award.lifeFrame===0&&award.icon.hash===healed.icon.hash,'Life awards incorrectly changed the hurt icon');
  for(let tick=1;tick<600;tick++)hud.update(player,tick);damagePlayer(player,80,{tick:600});for(let tick=600;tick<=723;tick++)hud.update(player,tick);
  check(hud.health.state.displayed===20,'Respawn setup did not reach depleted health');
  hud.resetLevel();player.reset({x:0,y:0,z:0});player.tick=100;hud.enter(player,100);const respawn=snapshot('Same player respawn / no tick',player,100,'level.02');
  check(respawn.health===100&&respawn.displayed===100&&respawn.lifeFrame===0&&respawn.heart.hash===healthy.heart.hash,'Respawn first frame retained depleted health or a hurt icon');
  const boss=snapshot('Boss inventory gate',player,100,'boss.04'),bonus=snapshot('Bonus inventory visible',player,100,'bonus.01');
  check(!boss.glove.drawn&&!boss.checkpoint.drawn&&!boss.glove.alphaPixels&&!boss.checkpoint.alphaPixels,'Boss scene drew hidden glove/checkpoint inventory');
  check(bonus.glove.drawn&&bonus.checkpoint.drawn&&bonus.glove.alphaPixels>0&&bonus.checkpoint.alphaPixels>0&&bonus.fullHash!==boss.fullHash,'Bonus scene failed to draw loaded inventory artwork');
  const beforePause={health:{...hud.health.state},lifeStart:hud.lifeStart,tick:100},pauseStart=performance.now();
  for(let i=0;i<20;i++)hud.draw(player,100,'bonus.01');await new Promise(resolve=>setTimeout(resolve,80));
  const paused=snapshot('Paused clock / repeated draws',player,100,'bonus.01'),pauseMilliseconds=performance.now()-pauseStart;
  check(paused.fullHash===bonus.fullHash&&JSON.stringify(hud.health.state)===JSON.stringify(beforePause.health)&&hud.lifeStart===beforePause.lifeStart,'Frozen-tick/repeated drawing changed HUD pixels or state');
  // The sheet contains copies; no game save or scene was created.
  const png=sheet.toDataURL('image/png');context.drawImage=nativeDraw;
  return{art,rows,pauseMilliseconds,failures,png};
 });
 await fs.mkdir('evidence/browser',{recursive:true});await fs.writeFile('evidence/browser/hud-presentation.png',Buffer.from(result.png.split(',')[1],'base64'));delete result.png;
 result.scope='Isolated browser Canvas2D with InventoryHUD.load and prepared original artwork, real NativePlayer/damagePlayer/NativePickups. Nine labelled samples cover health crop/easing, healed entry/respawn before any simulation tick, hurt icon, life awards, boss/bonus gates and frozen-tick draws. No campaign progression, application pause lifecycle or native pixel comparison.';
 result.sourceFixtures=['evidence/native/hud-health-emulated.json','evidence/native/hud-life-emulated.json'];result.errors=errors;if(errors.length)result.failures.push('Browser errors');
 await fs.writeFile('evidence/browser/hud-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({art:result.art.length,rows:result.rows.length,pauseMilliseconds:result.pauseMilliseconds,errors,failures:result.failures}));if(result.failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
