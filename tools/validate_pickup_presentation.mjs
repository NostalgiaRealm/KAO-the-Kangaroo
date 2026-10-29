/** Isolated rendering fixture. It exercises the real prepared models/shaders,
 * without loading or changing a campaign save or claiming earned collection. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'pickup-presentation-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__pickup_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Isolated pickup presentation fixture</title><style>body{margin:0}</style>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:640,height:480}}),errors=[];page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__pickup_fixture`);
 const result=await page.evaluate(async()=>{
  const T=await import('/node_modules/three/build/three.module.js'),{OriginalScene}=await import('/src/scene.js'),{NativePickupPopups}=await import('/src/game/pickup-popups.js'),{createPickupPopupVisuals}=await import('/src/pickup-popup-visuals.js'),{renderNativeScenePasses}=await import('/src/render-passes.js'),{prepareNativeFogMaterials}=await import('/src/native-fog.js'),{prepareNativeAdditiveMaterials}=await import('/src/native-additive.js');
  const renderer=new T.WebGLRenderer({antialias:false,alpha:false,stencil:true,preserveDrawingBuffer:true});renderer.setSize(640,480,false);renderer.setClearColor(0,1);document.body.appendChild(renderer.domElement);
  const manifest=await(await fetch('/assets/manifest.json')).json(),scene=new OriginalScene(renderer,manifest);scene.data={bonuses:[]};scene.camera.position.set(0,100,400);scene.camera.lookAt(0,100,0);
  const manager=new NativePickupPopups(),visuals=await createPickupPopupVisuals(scene,manager,{});scene.pickupPopupVisuals=visuals;
  const gl=renderer.getContext(),rows=[];
  for(const type of ['life',0,1,2,3,4,5,6,7,8,9,10])for(const age of[0,16,100,200,251]){
   manager.reset();if(type==='life')manager.awardLife(50,[0,0,0],0);else manager.revealRandom(type,[0,0,0],0);manager.update(age);visuals.update();
   for(const draw of scene.modelDraws.values())draw.update();visuals.prepareRender();prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);
   const pixels=new Uint8Array(640*480*4);gl.readPixels(0,0,640,480,gl.RGBA,gl.UNSIGNED_BYTE,pixels);let visiblePixels=0;for(let p=0;p<pixels.length;p+=4)if(pixels[p]||pixels[p+1]||pixels[p+2])visiblePixels++;
   const state=manager.stateAt(),active=visuals.entries.filter(e=>e.mesh.visible).map(e=>({kind:e.kind,type:e.type,pass:e.pass,alpha:e.state.drawAlpha,blend:e.state.blendMode,vertices:e.mesh.geometry.getAttribute('position').count}));
   rows.push({type,age,state,active,visiblePixels,calls:renderer.info.render.calls,error:gl.getError()});
  }
  manager.reset();manager.awardLife(50,[-40,0,0],0);manager.revealRandom(8,[40,0,0],0);manager.update(100);visuals.update();for(const draw of scene.modelDraws.values())draw.update();visuals.prepareRender();prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);
  const screenshot=renderer.domElement.toDataURL('image/png'),before={...renderer.info.memory};scene.dispose();renderer.render(new T.Scene(),scene.camera);const after={...renderer.info.memory};renderer.dispose();
  return{rows,before,after,screenshot};
 });
 await fs.mkdir('evidence/browser',{recursive:true});await fs.writeFile('evidence/browser/pickup-presentation.png',Buffer.from(result.screenshot.split(',')[1],'base64'));delete result.screenshot;result.errors=errors;
 result.scope='Isolated real-asset WebGL popup fixture, all11 random results and life at5 source ages; no campaign state/progression or native pixel comparison.';
 const failures=[];for(const row of result.rows){if(row.error)failures.push(`GL error ${row.type}/${row.age}`);if(row.age===100&&row.visiblePixels===0)failures.push(`No visible pixels ${row.type}/${row.age}`);if(row.age===251&&(row.active.length||row.visiblePixels))failures.push(`Expired draw ${row.type}`);}
 if(result.after.geometries||result.after.textures)failures.push('GPU resources retained after scene disposal');if(errors.length)failures.push('Browser errors');result.failures=failures;
 await fs.writeFile('evidence/browser/pickup-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({rows:result.rows.length,before:result.before,after:result.after,errors,failures}));if(failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
