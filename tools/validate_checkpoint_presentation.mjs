/** Isolated production model loader/animation/WebGL image proof, no campaign writes. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'checkpoint-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__checkpoint_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Original checkpoint models</title>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:'/usr/bin/chromium-browser',args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:1024,height:580}}),errors=[];page.on('pageerror',e=>errors.push(e.message));page.on('response',r=>{if(r.status()>=400)errors.push(`${r.status()} ${r.url()}`);});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__checkpoint_fixture`);
 const result=await page.evaluate(async()=>{
  const THREE=await import('/node_modules/three/build/three.module.js'),{OriginalScene}=await import('/src/scene.js'),{nativeBonusModelFrame}=await import('/src/game/pickup-popups.js');
  const manifest=await fetch('/assets/manifest.json').then(r=>r.json()),renderer=new THREE.WebGLRenderer({antialias:true,preserveDrawingBuffer:true});renderer.setSize(256,256);renderer.outputColorSpace=THREE.SRGBColorSpace;
  const sheet=document.createElement('canvas');sheet.width=1024;sheet.height=580;const ctx=sheet.getContext('2d');ctx.fillStyle='#17212a';ctx.fillRect(0,0,1024,580);ctx.font='18px sans-serif';ctx.fillStyle='#fff';const rows=[];
  const hash=values=>{let h=2166136261;for(const n of values)h=Math.imul(h^n,16777619)>>>0;return h.toString(16)};
  for(const [row,kind] of ['avail','active'].entries()){
   const scene=new OriginalScene(renderer,manifest),object=await scene.model(`bonus/3-${kind}/output.bin`);scene.scene.background=new THREE.Color('#243747');scene.scene.add(object.mesh);object.mesh.scale.setScalar(.5);
   const box=new THREE.Box3().setFromObject(object.mesh),center=box.getCenter(new THREE.Vector3()),size=box.getSize(new THREE.Vector3()).length();scene.camera.aspect=1;scene.camera.fov=40;scene.camera.position.copy(center).add(new THREE.Vector3(1,.35,1.5).normalize().multiplyScalar(size*1.5));scene.camera.lookAt(center);scene.camera.updateProjectionMatrix();
   const frames=[],selected=[0,7,15,23],copy=document.createElement('canvas');copy.width=copy.height=256;const c=copy.getContext('2d');
   for(let tick=0;tick<=object.data.motions[0].frameCount*4;tick++){
    const frame=nativeBonusModelFrame(tick,object.data.motions[0].frameCount);object.animation.apply(frame.sourceFrame);object.draw.update();renderer.render(scene.scene,scene.camera);c.drawImage(renderer.domElement,0,0);
    const pixels=c.getImageData(0,0,256,256).data;let blue=0,red=0;for(let i=0;i<pixels.length;i+=4){if(pixels[i+2]>pixels[i]*1.5&&pixels[i+2]>pixels[i+1]*1.1&&pixels[i+2]>90)blue++;if(pixels[i]>120&&pixels[i]>pixels[i+1]*2&&pixels[i]>pixels[i+2]*2)red++;}
    frames.push({tick,sourceFrame:frame.sourceFrame,geometryHash:hash(new Uint8Array(object.mesh.geometry.attributes.position.array.buffer)),pixelHash:hash(pixels),blue,red});
    if(tick%4===0&&selected.includes(frame.sourceFrame)&&tick<object.data.motions[0].frameCount*4){const col=selected.indexOf(frame.sourceFrame);ctx.drawImage(renderer.domElement,col*256,row*290+30);ctx.fillText(`${kind} · frame ${frame.sourceFrame}`,col*256+12,row*290+23);}
   }
   rows.push({kind,texture:object.mesh.material.map.image.src,dimensions:[object.mesh.material.map.image.width,object.mesh.material.map.image.height],frameCount:object.data.motions[0].frameCount,frames});scene.dispose();
  }
  renderer.dispose();return{rows,png:sheet.toDataURL('image/png')};
 });
 await fs.writeFile('evidence/browser/checkpoint-model-presentation.png',Buffer.from(result.png.split(',')[1],'base64'));delete result.png;
 const failures=[];for(const row of result.rows){if(!row.texture.endsWith('/bonus/3-avail/texture.bmp.png'))failures.push(`${row.kind}:wrong source texture`);if(new Set(row.frames.map(f=>f.geometryHash)).size<15)failures.push(`${row.kind}:motion not changing`);if(row.frames.some(f=>f.blue<50||f.red<50))failures.push(`${row.kind}:original colors absent`);for(const f of row.frames){if(f.tick%4&&f.pixelHash!==row.frames[f.tick-f.tick%4].pixelHash)failures.push(`${row.kind}:changed inside4tickstep`);}if(row.frames[0].pixelHash!==row.frames.at(-1).pixelHash)failures.push(`${row.kind}:loop did not wrap`);}
 result.scope='Isolated WebGL production OriginalScene.model, original images, native model command views and nativeBonusModelFrame. Unlit close views verify texture mapping and all stepped poses, not original scene lighting/camera or earned checkpoint placement.';Object.assign(result,{errors,failures});await fs.writeFile('evidence/browser/checkpoint-model-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({rows:result.rows.map(r=>({kind:r.kind,frameCount:r.frameCount,dimensions:r.dimensions})),errors,failures}));if(errors.length||failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
