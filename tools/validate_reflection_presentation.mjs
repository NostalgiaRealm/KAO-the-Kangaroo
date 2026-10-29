/** Isolated real-asset reflection drawing. This validates shader/culling,
 * ordering and resource lifetime, not earned progression or native RGB. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'reflection-presentation-fixture',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__reflection_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Isolated reflection presentation</title><style>body{margin:0}</style>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:640,height:480}}),errors=[];page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__reflection_fixture`);
 const result=await page.evaluate(async()=>{
  const T=await import('/node_modules/three/build/three.module.js'),{OriginalScene}=await import('/src/scene.js'),{createNativeReflectionVisuals}=await import('/src/reflection-visuals.js'),{prepareNativeWorldRendering}=await import('/src/world-rendering.js'),{renderNativeScenePasses}=await import('/src/render-passes.js'),{prepareNativeFogMaterials}=await import('/src/native-fog.js'),{prepareNativeAdditiveMaterials}=await import('/src/native-additive.js'),{NativeObjectExplosionVisuals,nativeProxyExplosionOrder}=await import('/src/object-explosion.js');
  const renderer=new T.WebGLRenderer({antialias:false,alpha:false,stencil:true,preserveDrawingBuffer:true});renderer.setSize(640,480,false);renderer.setClearColor(0,1);document.body.appendChild(renderer.domElement);
  const manifest=await(await fetch('/assets/manifest.json')).json(),scene=new OriginalScene(renderer,manifest);scene.camera.position.set(0,0,600);scene.camera.lookAt(0,0,0);
  const reflections=createNativeReflectionVisuals(scene),rows=[];scene.reflections=reflections;
  const cases=[['hero','charact/denis.win/output.bin',.7],['character','charact/swinia/output.bin',.7],['pickup','bonus/7-avail/output.bin',.5],['proxy','objects/lotnia/output.bin',.5]];
  const gl=renderer.getContext();
  for(const[kind,path,scale]of cases){
   const model=await scene.model(path);model.mesh.position.y=100;model.mesh.scale.setScalar(scale);scene.scene.add(model.mesh);scene.worldOwner(model.mesh,{kind,sourceIndex:0,subdraw:kind==='hero'?1:0});
   const light=kind==='proxy'?null:scene.lightModel(model),state={enabled:true,height:0};
   const entry=reflections.registerModel(model.mesh,model.data,{kind,index:0,subdraw:kind==='hero'?0:1,getState:()=>state});
   for(const alpha of[255,128]){
    model.mesh.material.opacity=alpha/255;state.alpha=alpha;scene.objectStates={get:()=>({alpha})};light?.update(scene.camera);
    for(const draw of scene.modelDraws.values())draw.update();prepareNativeWorldRendering(scene);reflections.update();prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);
    const pixels=new Uint8Array(640*480*4);gl.readPixels(0,0,640,480,gl.RGBA,gl.UNSIGNED_BYTE,pixels);let above=0,below=0;for(let y=0;y<480;y++)for(let x=0;x<640;x++){const p=(y*640+x)*4;if(pixels[p]||pixels[p+1]||pixels[p+2]){if(y<240)below++;else above++;}}
    rows.push({kind,alpha,above,below,visible:entry.mesh.visible,passes:entry.draw.views.filter(v=>v.mesh.visible).map(v=>({pass:v.mesh.userData.nativeWorldOrder.pass,side:v.material.side,alpha:v.material.opacity})),error:gl.getError()});
   }
   if(kind==='hero')rows.at(-1).image=renderer.domElement.toDataURL('image/png');
   reflections.remove(entry);
   if(kind==='proxy'){
    //Real expanded geometry and draw views exercise the corrected activated
    //mirror on the GPU; coordinator ownership/cache substitution is covered
    //separately in scene-reflections.test.js. This fixture is not earned play.
    const activation={id:900,kind:'proxy',activatedTick:100,nativeFlags:0,alpha:255,explosion:{speed:.3,spread:1,gravity:.2,rate:1}};
    scene.objectStates={get:()=>activation,isVisible:()=>true};scene.objectBounds=()=>({min:[-100,50,-100],max:[100,150,100]});model.mesh.material.opacity=1;
    const explosion=new NativeObjectExplosionVisuals(scene),part=explosion.register(model.mesh,{id:900},{triangleOrder:nativeProxyExplosionOrder(model.data)});
    explosion.beforeRender(104);const expanded=reflections.registerModel(part.clone,model.data,{kind:'proxy',index:0,lighting:'baked',getState:()=>({enabled:true,height:0,alpha:255,activated:true})});
    for(const draw of scene.modelDraws.values())draw.update();prepareNativeWorldRendering(scene);reflections.update();prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);
    const pixels=new Uint8Array(640*480*4);gl.readPixels(0,0,640,480,gl.RGBA,gl.UNSIGNED_BYTE,pixels);let above=0,below=0;for(let y=0;y<480;y++)for(let x=0;x<640;x++){const p=(y*640+x)*4;if(pixels[p]||pixels[p+1]||pixels[p+2]){if(y<240)below++;else above++;}}
    const passes=expanded.draw.views.filter(v=>v.mesh.visible).map(v=>({pass:v.mesh.userData.nativeWorldOrder.pass,side:v.material.side,alpha:v.material.opacity}));
    rows.push({kind:'proxy-exploded-corrected',alpha:255,above,below,visible:expanded.mesh.visible,passes,expanded:!expanded.geometry.index,image:renderer.domElement.toDataURL('image/png'),error:gl.getError()});
    reflections.remove(expanded);explosion.dispose();
   }
   model.mesh.visible=false;
  }
  const before={...renderer.info.memory};scene.dispose();renderer.render(new T.Scene(),scene.camera);const after={...renderer.info.memory};renderer.dispose();return{rows,before,after};
 });
 for(const row of result.rows.filter(r=>r.image)){await fs.writeFile(`evidence/browser/reflection-${row.kind==='hero'?'presentation':'exploded-proxy'}.png`,Buffer.from(row.image.split(',')[1],'base64'));delete row.image;}
 result.errors=errors;result.scope='Isolated real-asset WebGL reflection fixture: hero, character, pickup and cached proxy at full and partial alpha plus the intentional activated-proxy mirror correction; no native pixel match or earned scene progression.';
 result.failures=result.rows.filter(r=>r.error||!r.above||!r.below).map(r=>`${r.kind}/${r.alpha}: above=${r.above},below=${r.below},gl=${r.error}`);
 const expanded=result.rows.find(r=>r.kind==='proxy-exploded-corrected');if(!expanded.expanded||!expanded.passes.length||expanded.passes.some(p=>p.side!==2))result.failures.push('Expanded mirror must use visible DoubleSide draw views');
 if(result.after.geometries||result.after.textures)result.failures.push('GPU resources retained after disposal');if(errors.length)result.failures.push('Browser errors');
 await fs.writeFile('evidence/browser/reflection-presentation.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify({rows:result.rows.length,before:result.before,after:result.after,errors,failures:result.failures}));if(result.failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
