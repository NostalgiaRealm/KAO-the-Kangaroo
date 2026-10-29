/** Real assets in an isolated WebGL scene; this is presentation validation,
 * not an earned space-level entry or a native pixel comparison. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'player-presentation-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__player_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Player presentation fixture</title><style>body{margin:0}</style>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:640,height:480}}),errors=[];page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__player_fixture`);
 const result=await page.evaluate(async()=>{
  const T=await import('/node_modules/three/build/three.module.js'),{OriginalScene}=await import('/src/scene.js'),{createPlayerAccessoryVisuals}=await import('/src/player-accessories.js'),{createPlayerHurtVisuals}=await import('/src/player-hurt-visuals.js'),{applyPlayerBonePresentation}=await import('/src/game/player-bone-presentation.js'),{prepareNativeWorldRendering}=await import('/src/world-rendering.js'),{renderNativeScenePasses}=await import('/src/render-passes.js'),{prepareNativeFogMaterials}=await import('/src/native-fog.js'),{prepareNativeAdditiveMaterials}=await import('/src/native-additive.js');
  const renderer=new T.WebGLRenderer({antialias:false,alpha:false,stencil:true,preserveDrawingBuffer:true});renderer.setSize(640,480,false);renderer.setClearColor(0,1);document.body.appendChild(renderer.domElement);
  const manifest=await(await fetch('/assets/manifest.json')).json(),scene=new OriginalScene(renderer,manifest);scene.camera.position.set(40,95,360);scene.camera.lookAt(0,80,0);
  const hero=await scene.model('charact/denis.win/output.bin');scene.scene.add(hero.mesh);scene.worldOwner(hero.mesh,{kind:'hero',sourceIndex:1});scene.lightModel(hero);
  const player={health:100,tick:2,config:{Head:'glowa',BottleBone:'szyja',ReadyAni:'enter',SplashAni:'splash',Eye1:'czubek glowy oko prawe01',Eye2:'czubek glowy oko prawe',CloseEyes:'eye1'},visualState:{source:'stop',sourceFrame:0,target:'stop',targetFrame:1,blend:.5}};
  const accessories=scene.playerAccessoryVisuals=await createPlayerAccessoryVisuals(scene,player,hero,{enabled:true}),hurt=scene.playerHurtVisuals=createPlayerHurtVisuals(scene,player,hero),gl=renderer.getContext(),rows=[];
  function render(){for(const{light}of scene.lighting)light.update(scene.camera);for(const draw of scene.modelDraws.values())draw.update();prepareNativeWorldRendering(scene);prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);const p=new Uint8Array(640*480*4);gl.readPixels(0,0,640,480,gl.RGBA,gl.UNSIGNED_BYTE,p);return p;}
  for(const [alpha,health]of [[255,100],[178,100],[64,100],[0,100],[178,0]]){
   player.health=health;hero.mesh.material.opacity=alpha/255;hero.mesh.visible=alpha!==0;hero.animation.blend('stop',0,'stop',1,.5);accessories.update();hurt.update();const visible=hurt.mesh.visible;hurt.mesh.visible=false;const baseline=render();hurt.mesh.visible=visible;const pixels=render();let changed=0,drawn=0;for(let i=0;i<pixels.length;i+=4){if(pixels[i]||pixels[i+1]||pixels[i+2])drawn++;if(pixels[i]!==baseline[i]||pixels[i+1]!==baseline[i+1]||pixels[i+2]!==baseline[i+2])changed++;}
   rows.push({alpha,health,hurtVisible:visible,changed,drawn,accessories:[...accessories.objects].map(([name,o])=>({name,visible:o.mesh.visible,matrix:o.mesh.matrix.toArray(),passes:scene.modelDraws.get(o.mesh).views.filter(v=>v.mesh.visible).map(v=>v.mesh.userData.nativeWorldOrder)})),error:gl.getError()});
   if(alpha===178&&health>0)rows.at(-1).image=renderer.domElement.toDataURL('image/png');
  }
  const boneRows=[];hero.mesh.visible=true;hero.mesh.material.opacity=1;player.health=100;hurt.mesh.visible=false;
  for(const [eyeFrame,headOffset]of [[2,0],[null,27.5],[3,13.25]]){
   hero.animation.blend('stop',0,'stop',1,.5);accessories.update();const baseline=render();applyPlayerBonePresentation(hero,player,{eyeActive:eyeFrame!==null,eyeFrame,headActive:headOffset>0,headOffset});const pixels=render();let changed=0;for(let i=0;i<pixels.length;i+=4)if(pixels[i]!==baseline[i]||pixels[i+1]!==baseline[i+1]||pixels[i+2]!==baseline[i+2])changed++;
   boneRows.push({eyeFrame,headOffset,changed,error:gl.getError()});
  }
  const leaveRows=[];player.health=100;hero.mesh.visible=true;
  for(const scale of[1,.5,0])for(const alpha of[255,178]){
   hero.mesh.scale.setScalar(scale);hero.mesh.material.opacity=alpha/255;hero.animation.blend('stop',0,'stop',1,.5);accessories.update();hurt.update();
   const shellVisible=hurt.mesh.visible;hurt.mesh.visible=false;const body=render();hurt.mesh.visible=shellVisible;const pixels=render();let bodyPixels=0,changed=0;
   for(let i=0;i<pixels.length;i+=4){if(body[i]||body[i+1]||body[i+2])bodyPixels++;if(body[i]!==pixels[i]||body[i+1]!==pixels[i+1]||body[i+2]!==pixels[i+2])changed++;}
   const finite=hurt.mesh.matrixWorld.elements.every(Number.isFinite)&&[...hurt.mesh.geometry.attributes.position.array].every(Number.isFinite)&&[...accessories.objects.values()].every(o=>o.mesh.matrix.elements.every(Number.isFinite));
   leaveRows.push({scale,alpha,bodyPixels,shellVisible,shellPixelsChanged:changed,finite,error:gl.getError()});
  }
  const before={...renderer.info.memory};scene.dispose();renderer.render(new T.Scene(),scene.camera);const after={...renderer.info.memory};renderer.dispose();return{rows,boneRows,leaveRows,before,after};
 });
 const illustrated=result.rows.find(r=>r.image);await fs.writeFile('evidence/browser/player-presentation.png',Buffer.from(illustrated.image.split(',')[1],'base64'));delete illustrated.image;
 result.scope='Isolated real-asset WebGL space accessories, hurt shell, blink/head overrides and portal body scale through zero; alpha/health boundaries, draw order, changed pixels and disposal. No earned progression or native pixel match.';result.errors=errors;result.failures=[];
 for(const r of result.rows){const hurt=r.alpha>0&&r.alpha<255&&r.health>0;if(r.hurtVisible!==hurt||!!r.changed!==hurt||r.error)result.failures.push(`hurt boundary ${r.alpha}/${r.health}`);if((r.alpha>0)!==!!r.drawn)result.failures.push(`body visibility ${r.alpha}/${r.health}`);for(const a of r.accessories)if(a.visible!==(r.alpha>0)||!a.matrix.every(Number.isFinite)||a.passes.some(p=>p.pass!==0||p.family!=='hero'))result.failures.push(`accessory ${a.name}/${r.alpha}`);}
 for(const r of result.boneRows)if(!r.changed||r.error)result.failures.push(`bone override ${r.eyeFrame}/${r.headOffset}`);
 for(const r of result.leaveRows)if(!r.finite||r.error||!!r.bodyPixels!==(r.scale>0)||r.shellVisible!==(r.alpha<255)||!!r.shellPixelsChanged!==(r.alpha<255))result.failures.push(`portal scale ${r.scale}/${r.alpha}`);
 if(result.after.geometries||result.after.textures)result.failures.push('Retained graphics resources');if(errors.length)result.failures.push('Browser errors');await fs.writeFile('evidence/browser/player-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({rows:result.rows.length,boneRows:result.boneRows.length,leaveRows:result.leaveRows.length,before:result.before,after:result.after,errors,failures:result.failures}));if(result.failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
