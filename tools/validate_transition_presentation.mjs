/** Isolated DOM/SVG integration with both original mask models and original
 * HUD artwork. This is neither a native pixel comparison nor campaign play. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'transition-presentation-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{
 if(req.url==='/__transition_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Original transition mask fixture</title><style>body{margin:0;background:#456}#fixture{position:absolute;left:13px;top:17px}canvas{position:absolute;inset:0}#inventory{z-index:3;pointer-events:none}#underlay-button{position:absolute;left:10px;top:10px;width:30px;height:30px;z-index:4;background:#ff00ff;border:0}</style><div id="fixture"><canvas id="background"></canvas><canvas id="inventory"></canvas><button id="underlay-button" aria-label="Underlay input"></button></div>');}
 else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();
 });}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox']});
 const page=await browser.newPage({viewport:{width:980,height:1000},deviceScaleFactor:1}),errors=[],missing=[],rows=[];
 page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});page.on('response',r=>{if(r.status()>=400)missing.push({url:r.url(),status:r.status()});});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__transition_fixture`);
 const loaded=await page.evaluate(async()=>{
  const {createNativeTransitionMaskOverlay}=await import('/src/transition-mask-overlay.js'),{NativeTransitionPresentation,nativeMaskProjectedVertices}=await import('/src/game/transition-presentation.js'),{InventoryHUD}=await import('/src/hud.js');
  const container=document.querySelector('#fixture'),background=document.querySelector('#background'),hud=new InventoryHUD(document.querySelector('#inventory'));
  await hud.load(await(await fetch('/assets/manifest.json')).json());
  const player={health:100,lives:3,coins:12,gloves:1,checkpoints:1};hud.enter(player,0);
  const overlay=await createNativeTransitionMaskOverlay({container});let canvasClicks=0,buttonClicks=0;
  background.addEventListener('click',()=>canvasClicks++);document.querySelector('#underlay-button').addEventListener('click',()=>buttonClicks++);
  const decode=async png=>{const image=new Image();image.src=png;await image.decode();const c=document.createElement('canvas');c.width=image.width;c.height=image.height;const context=c.getContext('2d',{willReadFrequently:true});context.drawImage(image,0,0);return{data:context.getImageData(0,0,c.width,c.height).data,width:c.width,height:c.height};};
  const pointState=(x,y,xy,indices,margin)=>{
   let near=false;
   for(let i=0;i<indices.length;i+=3){const a=indices[i]*2,b=indices[i+1]*2,c=indices[i+2]*2,points=[[xy[a],xy[a+1]],[xy[b],xy[b+1]],[xy[c],xy[c+1]]];
    const edge=points.map((p,j)=>{const q=points[(j+1)%3];return{cross:(q[0]-p[0])*(y-p[1])-(q[1]-p[1])*(x-p[0]),length:Math.hypot(q[0]-p[0],q[1]-p[1])};});
    if(edge.every(v=>v.cross>=0)||edge.every(v=>v.cross<=0)){if(edge.every(v=>Math.abs(v.cross)>margin*v.length))return 1;near=true;}
    else for(let j=0;j<3;j++){
      const a=points[j],b=points[(j+1)%3],dx=b[0]-a[0],dy=b[1]-a[1],lengthSquared=dx*dx+dy*dy;
      const t=lengthSquared?Math.max(0,Math.min(1,((x-a[0])*dx+(y-a[1])*dy)/lengthSquared)):0;
      if(Math.hypot(x-a[0]-t*dx,y-a[1]-t*dy)<=margin)near=true;
    }
   }
   return near?-1:0;
  };
  window.fixture={overlay,presentation:new NativeTransitionPresentation(),baseline:null,frame:null,viewport:null,
   resize(width,height){this.viewport={width,height};Object.assign(container.style,{width:`${width}px`,height:`${height}px`});background.width=width;background.height=height;background.style.width=`${width}px`;background.style.height=`${height}px`;const c=background.getContext('2d');c.fillStyle='#2468ac';c.fillRect(0,0,width,height);hud.resize({left:0,top:0,width,height});hud.draw(player,0,'level.01');overlay.resize(container.getBoundingClientRect());},
   begin(mode,model){this.presentation=new NativeTransitionPresentation();this.presentation[mode===1?'open':'close'](1000,{duration:model===0?125:500,model});},
   show(elapsed){this.frame=this.presentation.advance(1000+elapsed);overlay.update(this.frame);return{frame:structuredClone(this.frame),state:this.presentation.capture(),pathTriangles:(overlay.path.getAttribute('d')?.match(/M/g)||[]).length,display:getComputedStyle(overlay.element).display,bounds:overlay.element.getBoundingClientRect().toJSON()};},
   async baselineImage(png){this.baseline=await decode(png);},
   async inspect(png){const image=await decode(png),{width,height}=this.viewport,data=image.data,baseline=this.baseline.data,mask=this.frame?.mask;
    let black=0,unchanged=0,changed=0,inside=0,insideMismatch=0,aperture=0,apertureMismatch=0,edgeLeak=0;const examples=[];
    for(let i=0;i<data.length;i+=4){if(data[i]===0&&data[i+1]===0&&data[i+2]===0&&data[i+3]===255)black++;if(data[i]===baseline[i]&&data[i+1]===baseline[i+1]&&data[i+2]===baseline[i+2])unchanged++;else changed++;}
    if(mask){const model=overlay.models[mask.model],xy=nativeMaskProjectedVertices(model.mesh.positions,mask.scale),indices=model.mesh.indices,s=Math.min(width/640,height/480),offsetX=(width-640*s)/2,offsetY=(height-480*s)/2;
     let left=Infinity,right=-Infinity,top=Infinity,bottom=-Infinity;for(let i=0;i<xy.length;i+=2){left=Math.min(left,xy[i]);right=Math.max(right,xy[i]);top=Math.min(top,xy[i+1]);bottom=Math.max(bottom,xy[i+1]);}
     for(let py=5;py<height;py+=12)for(let px=5;px<width;px+=12){const x=(px+.5-offsetX)/s,y=(py+.5-offsetY)/s,ix=(py*width+px)*4,opaque=data[ix]===0&&data[ix+1]===0&&data[ix+2]===0&&data[ix+3]===255;
      // Additional outside bands are the declared responsive adaptation.
      const outside=x<left||x>right||y<top||y>bottom,state=outside?1:pointState(x,y,xy,indices,1.5/s);
      if(state===1){inside++;if(!opaque){insideMismatch++;if(examples.length<8)examples.push({px,py,expected:'opaque',actual:[...data.slice(ix,ix+4)]});}}
      if(state===0){aperture++;if(data[ix]!==baseline[ix]||data[ix+1]!==baseline[ix+1]||data[ix+2]!==baseline[ix+2])apertureMismatch++;}
     }
     if(mask.progress===0)for(const [px,py]of[[2,2],[width-3,2],[2,height-3],[width-3,height-3],[width>>1,2],[width>>1,height-3]]){const ix=(py*width+px)*4;if(data[ix]||data[ix+1]||data[ix+2]||data[ix+3]!==255)edgeLeak++;}
    }
    return{black,unchanged,changed,total:width*height,inside,insideMismatch,aperture,apertureMismatch,edgeLeak,examples};
   },input(){return{canvasClicks,buttonClicks,overlayPointerEvents:getComputedStyle(overlay.element).pointerEvents};},
   dispose(){overlay.dispose();overlay.dispose();return{remaining:container.querySelectorAll('[data-native-transition-mask]').length,models:overlay.models.length,path:overlay.path.getAttribute('d')};},
  };
  return{models:overlay.models.map(m=>({vertices:m.mesh.sourcePositions.length/3,triangles:m.mesh.indices.length/3})),hudImages:hud.images.size};
 });
 const capture=async()=>page.screenshot({clip:await page.locator('#fixture').boundingBox(),animations:'disabled'});
 for(const [width,height]of [[640,480],[960,540],[480,960]]){
  await page.evaluate(([w,h])=>{fixture.overlay.update({mask:null});fixture.resize(w,h);},[width,height]);
  let png=await capture();await page.evaluate(png=>fixture.baselineImage(png),`data:image/png;base64,${png.toString('base64')}`);
  for(const model of[0,1])for(const mode of[1,2]){
   await page.evaluate(({mode,model})=>fixture.begin(mode,model),{mode,model});const duration=model===0?125:500;
   for(const elapsed of[0,Math.floor(duration/2),duration,duration+1,duration+2]){
    const info=await page.evaluate(t=>fixture.show(t),elapsed);png=await capture();const pixels=await page.evaluate(png=>fixture.inspect(png),`data:image/png;base64,${png.toString('base64')}`);
    rows.push({width,height,mode,model,duration,elapsed,...info,...pixels});
    if(width===640&&mode===2&&elapsed===Math.floor(duration/2))await fs.writeFile(`evidence/browser/transition-mask-model${model}.png`,png);
   }
  }
 }
 // Resize a frozen closed frame without a subsequent update call; the
 // overlay must refresh its outside bands and must not intercept input.
 await page.evaluate(()=>{fixture.resize(640,480);fixture.begin(2,0);fixture.show(125);fixture.resize(480,960);});
 const frozen=await page.evaluate(()=>({bounds:fixture.overlay.element.getBoundingClientRect().toJSON(),pathTriangles:(fixture.overlay.path.getAttribute('d').match(/M/g)||[]).length,scale:fixture.presentation.frame.mask.scale}));
 await page.mouse.click(38,42);await page.mouse.click(450,900);
 const input=await page.evaluate(()=>fixture.input());const disposed=await page.evaluate(()=>fixture.dispose());
 const failures=[];
 for(const row of rows){
  const label=`${row.width}x${row.height}/mode${row.mode}/model${row.model}/t${row.elapsed}`;
  if(row.frame.mask&&(row.bounds.x!==13||row.bounds.y!==17||row.bounds.width!==row.width||row.bounds.height!==row.height))failures.push(`Resize ${label}`);
  if(row.insideMismatch)failures.push(`Nonopaque source/band interior ${label}`);
  if(row.apertureMismatch>Math.max(3,row.aperture*.02))failures.push(`Aperture underlay mismatch ${label}`);
  if(row.edgeLeak)failures.push(`Closed edge leak ${label}`);
  if(!row.frame.mask&&(row.display!=='none'||row.changed))failures.push(`Completed state retained pixels ${label}`);
 }
 for(const model of[0,1])for(const [width,height]of [[640,480],[960,540],[480,960]]){const opening=rows.filter(r=>r.model===model&&r.mode===1&&r.width===width&&r.height===height);if(opening[2].unchanged<=opening[0].unchanged)failures.push(`Aperture did not open ${model}/${width}`);}
 if(input.canvasClicks!==1||input.buttonClicks!==1||input.overlayPointerEvents!=='none')failures.push('Overlay intercepted underlay input');
 if(disposed.remaining||disposed.models||disposed.path!==null)failures.push('Overlay retained DOM/model references');
 if(errors.length||missing.length)failures.push('Browser/network errors');
 const result={scope:'Isolated real original mask/HUD assets through production SVG overlay and fixed-tick presentation controller. Screenshots check opaque triangle/band interiors, visible source apertures, opening/closing,4:3/wide/portrait,frozen resize,input pass-through and disposal. Antialiased edges are excluded from strict opacity probes. The source minimum-scale apertures are preserved; closed does not mean replacing the source silhouette with an invented solid screen. This is not a native raster/pixel match, earned route or full main-loop lifecycle test.',loaded,rows,frozen,input,disposed,errors,missing,failures};
 await fs.writeFile('evidence/browser/transition-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({rows:rows.length,loaded,frozen,input,disposed,errors,missing,failures}));if(failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
