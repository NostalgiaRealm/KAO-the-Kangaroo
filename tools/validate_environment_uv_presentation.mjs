/** Isolated authored map owners/textures and production UV/material/explosion
 * adapters. This is not campaign progression or a native pixel comparison. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';

const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0},plugins:[{name:'environment-uv-fixture',configureServer(s){
 s.middlewares.use((req,res,next)=>{
  if(req.url==='/__environment_uv_fixture'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Authored camera-normal UV fixture</title><style>body{margin:0}</style>');}
  else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();
 });
}}]});
let browser;
try{
 await server.listen();
 browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});
 const page=await browser.newPage({viewport:{width:640,height:480}}),errors=[];
 page.on('pageerror',e=>errors.push(e.stack));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${server.httpServer.address().port}/__environment_uv_fixture`);
 const result=await page.evaluate(async()=>{
  const T=await import('/node_modules/three/build/three.module.js'),{OriginalScene}=await import('/src/scene.js'),{NativeObjectStates}=await import('/src/object-state.js'),{OriginalMotion}=await import('/src/object-motion.js'),{applyNativeColorModulation}=await import('/src/model-lighting.js'),{prepareNativeWorldRendering}=await import('/src/world-rendering.js'),{renderNativeScenePasses}=await import('/src/render-passes.js'),{prepareNativeFogMaterials}=await import('/src/native-fog.js'),{prepareNativeAdditiveMaterials}=await import('/src/native-additive.js');
  const renderer=new T.WebGLRenderer({antialias:false,alpha:false,stencil:true,preserveDrawingBuffer:true});renderer.setSize(640,480,false);renderer.setClearColor(0,1);document.body.appendChild(renderer.domElement);
  const manifest=await(await fetch('/assets/manifest.json')).json(),gl=renderer.getContext(),rows=[],failures=[];
  const changed=(a,b)=>a.reduce((sum,v,i)=>sum+(v!==b[i]),0);
  const pixelsChanged=(a,b)=>{let count=0;for(let i=0;i<a.length;i+=4)if(a[i]!==b[i]||a[i+1]!==b[i+1]||a[i+2]!==b[i+2])count++;return count;};
  const visible=p=>{let count=0;for(let i=0;i<p.length;i+=4)if(p[i]||p[i+1]||p[i+2])count++;return count;};
  const hash=a=>{let value=2166136261;for(const n of a)value=Math.imul(value^n,16777619)>>>0;return value.toString(16).padStart(8,'0');};
  const check=(condition,label)=>{if(!condition)failures.push(label);};
  for(const [sceneId,name]of [['level.06','e6'],['level.21','emiter_07']]){
   const data=await(await fetch(`/assets/scenes/${sceneId}.json`)).json(),descriptor=data.objectStates.find(o=>o.name===name),source=data.collisions.find(o=>o.sourceOffset===descriptor.id),parts=data.meshes.filter(o=>o.sourceOffset===descriptor.id);
   const scene=new OriginalScene(renderer,manifest),meshes=[];scene.scene.background=new T.Color(0);scene.difficulty=2;
   // Material/attribute construction mirrors OriginalScene.load. Only the
   // authored owner is isolated; its topology, colors, UVs and texture remain.
   for(const part of parts){
    const texture=data.textures[part.texture],geometry=scene.own(new T.BufferGeometry());
    geometry.setAttribute('position',new T.Float32BufferAttribute(part.positions,3));geometry.setAttribute('uv',new T.Float32BufferAttribute(part.uvs,2));geometry.setIndex(part.indices);geometry.computeBoundingSphere();
    const rgba=part.alphaBytes?.flatMap((alpha,i)=>[...part.colors.slice(i*3,i*3+3),alpha/255]);
    if(part.colors?.length)geometry.setAttribute('color',new T.Float32BufferAttribute(rgba||part.colors,rgba?4:3));
    const material=scene.own(applyNativeColorModulation(new T.MeshBasicMaterial({map:await scene.texture(texture.url),vertexColors:!!part.colors?.length,alphaTest:texture.transparent?.5:0,side:part.doubleSided?T.DoubleSide:T.FrontSide})));
    const mesh=new T.Mesh(geometry,material);mesh.name=part.name;mesh.userData.sourceOffset=part.sourceOffset;
    scene.worldOwner(mesh,{kind:part.kind,sourceIndex:part.sourceOffset,sourceOffset:part.sourceOffset,part:{displayPass:part.displayPass,displayOrder:part.displayOrder,blendMode:part.blendMode,doubleSided:part.doubleSided,rawDisplayInfo:part.rawDisplayInfo,texture:part.texture}});
    scene.scene.add(mesh);meshes.push(mesh);scene.environmentUVs.register(mesh,part,source);scene.objectExplosions.register(mesh,{id:descriptor.id});
   }
   scene.objectStates=new NativeObjectStates({objectStates:[descriptor]},{getMeshes:()=>meshes});const state=scene.objectStates.get(descriptor.id);
   const motionRecord=data.motionObjects.find(o=>o.id===descriptor.id),motion=motionRecord?new OriginalMotion(motionRecord.tracks):null;
   const pose=frame=>{if(!motion)return;motion.seek(frame);const p=motion.sample(0);for(const mesh of meshes){mesh.position.fromArray(p.position);mesh.quaternion.fromArray(p.quaternion);mesh.updateMatrixWorld(true);}};
   pose(0);const box=()=>new T.Box3().setFromObject(meshes[0]);
   scene.objectBounds=()=>{const b=box();return{min:b.min.toArray(),max:b.max.toArray()};};
   const initialBox=box(),center=initialBox.getCenter(new T.Vector3()),radius=initialBox.getSize(new T.Vector3()).length()*.5;
   const camera=angle=>{scene.camera.position.copy(center).addScaledVector(new T.Vector3(Math.sin(angle),.35,Math.cos(angle)).normalize(),radius*2.4);scene.camera.lookAt(center);scene.camera.updateMatrixWorld(true);};
   const uv=()=>meshes.flatMap(m=>Array.from(m.geometry.attributes.uv.array)),positions=()=>meshes.flatMap(m=>Array.from(m.geometry.attributes.position.array));
   const originalPositions=positions();
   const render=(tick=0,map=true)=>{
    if(map)scene.environmentUVs.update();scene.objectExplosions.beforeRender(tick);
    try{prepareNativeWorldRendering(scene);prepareNativeFogMaterials(scene.scene);prepareNativeAdditiveMaterials(scene.scene);renderNativeScenePasses(renderer,scene.scene,scene.camera);
     const p=new Uint8Array(640*480*4);gl.readPixels(0,0,640,480,gl.RGBA,gl.UNSIGNED_BYTE,p);const error=gl.getError();check(error===0,`${sceneId}/${name}: GL error ${error}`);return p;
    }finally{scene.objectExplosions.afterRender();}
   };
   camera(.2);const authored=render(0,false),authoredUV=uv(),initial=render(),initialUV=uv();
   const row={sceneId,name,sourceOffset:descriptor.id,kind:descriptor.kind,textures:parts.map(p=>data.textures[p.texture].url),parts:parts.length,vertices:parts.reduce((n,p)=>n+p.positions.length/3,0),authoredUVChanged:changed(authoredUV,initialUV),authoredPixelChanged:pixelsChanged(authored,initial),initialPixels:visible(initial)};
   check(row.initialPixels>0,`${name}: initial authored owner is not visible`);
   camera(1.05);const retained=render(0,false),rotated=render(),rotatedUV=uv();
   row.camera={uvChanged:changed(initialUV,rotatedUV),uvOnlyPixelsChanged:pixelsChanged(retained,rotated),visiblePixels:visible(rotated),pixelHash:hash(rotated)};
   check(row.camera.uvChanged>0&&row.camera.uvOnlyPixelsChanged>0,`${name}: camera-normal mapping did not change UVs and pixels at fixed camera`);
   const repeat=render();row.repeat={uvChanged:changed(rotatedUV,uv()),pixelChanged:pixelsChanged(rotated,repeat)};
   check(!row.repeat.uvChanged&&!row.repeat.pixelChanged,`${name}: repeated render changed derived UVs or pixels`);
   state.visible=false;scene.objectStates.apply();camera(.2);const hidden=render();row.hidden={uvChanged:changed(rotatedUV,uv()),visiblePixels:visible(hidden)};
   check(!row.hidden.uvChanged&&!row.hidden.visiblePixels,`${name}: hidden cache or drawing changed`);
   state.visible=true;scene.objectStates.apply();const revealed=render();row.revealed={uvChanged:changed(rotatedUV,uv()),visiblePixels:visible(revealed)};
   check(row.revealed.uvChanged>0&&row.revealed.visiblePixels>0,`${name}: revealed owner did not refresh mapping`);
   if(motion){const beforePosition=meshes[0].position.toArray();pose(10);const moved=render(40);row.motion={frame:10,beforePosition,position:meshes[0].position.toArray(),pixelChanged:pixelsChanged(revealed,moved),visiblePixels:visible(moved)};
    check(changed(beforePosition,row.motion.position)>0&&row.motion.pixelChanged>0&&row.motion.visiblePixels>0,`${name}: original translation track did not move the draw`);
   }else{
    check(scene.objectStates.activate(state,{flags:0x400,tick:100}),`${name}: authored explosion activation refused`);
    const frozen=uv();camera(1.05);const exploded=render(104),part=scene.objectExplosions.records.get(descriptor.id).parts[0],clone=part.clone,firstClone=Array.from(clone.geometry.attributes.uv.array);
    const cloneMatches=()=>{const src=part.mesh.geometry.attributes.uv,dst=clone.geometry.attributes.uv,index=part.mesh.geometry.index;for(let i=0;i<index.count;i++)if(dst.getX(i)!==src.getX(index.getX(i))||dst.getY(i)!==src.getY(index.getX(i)))return false;return true;};
    row.exploded={uvChanged:changed(frozen,uv()),visiblePixels:visible(exploded),cloneMatches:cloneMatches()};
    check(!row.exploded.uvChanged&&row.exploded.cloneMatches&&row.exploded.visiblePixels>0,`${name}: active explosion changed the source UV cache or failed to draw it`);
    state.activatedTick=-1;render(105);const resetUV=uv();check(changed(frozen,resetUV)>0,`${name}: reset owner failed to refresh camera UVs`);
    check(scene.objectStates.activate(state,{flags:0x400,tick:200}),`${name}: second explosion activation refused`);
    const reactivated=render(204);row.reactivated={reusedClone:part.clone===clone,cloneUVChanged:changed(firstClone,Array.from(clone.geometry.attributes.uv.array)),cloneMatches:cloneMatches(),visiblePixels:visible(reactivated)};
    check(row.reactivated.reusedClone&&row.reactivated.cloneUVChanged>0&&row.reactivated.cloneMatches&&row.reactivated.visiblePixels>0,`${name}: reactivation retained stale clone UVs`);
   }
   check(!changed(originalPositions,positions()),`${name}: source geometry was mutated`);
   row.image=renderer.domElement.toDataURL('image/png');row.before={...renderer.info.memory};scene.dispose();renderer.render(new T.Scene(),scene.camera);row.after={...renderer.info.memory};
   check(!row.after.geometries&&!row.after.textures,`${name}: graphics resources retained after disposal`);check(scene.environmentUVs.records.size===0,`${name}: CPU owner cache retained after disposal`);rows.push(row);
  }
  renderer.dispose();return{rows,failures};
 });
 await fs.mkdir('evidence/browser',{recursive:true});
 for(const row of result.rows){await fs.writeFile(`evidence/browser/environment-uv-${row.kind}.png`,Buffer.from(row.image.split(',')[1],'base64'));delete row.image;}
 result.scope='Isolated authored level06/e6 static and level21/emiter_07 moving geometry with original textures and production UV/material/explosion adapters. Camera changes compare frozen versus updated UVs at the same camera; hidden/exploded retention, track movement, reactivation and disposal. No earned progression or native pixel comparison.';
 result.sourceFixture={path:'evidence/native/environment-uv-emulated.json',cases:34,transformedXYZComponents:3888,unsignedUVComponents:2592,displayVertexWrites:1456};
 result.errors=errors;if(errors.length)result.failures.push('Browser errors');await fs.writeFile('evidence/browser/environment-uv-presentation.json',JSON.stringify(result,null,2)+'\n');
 console.log(JSON.stringify({rows:result.rows.length,resources:result.rows.map(r=>({owner:r.name,before:r.before,after:r.after})),errors,failures:result.failures}));if(result.failures.length)process.exitCode=1;
}finally{await browser?.close();await server.close();}
