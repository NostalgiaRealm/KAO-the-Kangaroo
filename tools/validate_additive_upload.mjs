/** Isolated WebGL shader/readback validation; never loads the game or changes
 * the production build. Requires the installed Playwright Chromium runtime. */
import fs from 'node:fs/promises';
import {createServer} from 'vite';
import {chromium} from '@playwright/test';
const server=await createServer({appType:'custom',server:{host:'127.0.0.1',port:0,strictPort:false},plugins:[{name:'additive-validation',configureServer(s){s.middlewares.use((req,res,next)=>{if(req.url==='/__additive_validation'){res.setHeader('Content-Type','text/html');res.end('<!doctype html><title>Additive shader validation</title>');}else if(req.url==='/favicon.ico'){res.statusCode=204;res.end();}else next();});}}]});
let browser;
try{
 await server.listen();const address=server.httpServer.address();browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH||'/usr/bin/chromium-browser',args:['--no-sandbox','--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']});const page=await browser.newPage(),errors=[];page.on('pageerror',e=>errors.push(e.message));page.on('console',m=>{if(m.type()==='error')errors.push(m.text());});
 await page.goto(`http://127.0.0.1:${address.port}/__additive_validation`);
 const result=await page.evaluate(async()=>{
  const T=await import('/node_modules/three/build/three.module.js'),{applyNativeColorModulation}=await import('/src/model-lighting.js'),{prepareNativeAdditiveMaterials}=await import('/src/native-additive.js'),{prepareNativeFogMaterials}=await import('/src/native-fog.js');
  const fixture=await(await fetch('/evidence/native/additive-upload-emulated.json')).json();
  const renderer=new T.WebGLRenderer({antialias:false,alpha:false,preserveDrawingBuffer:true});renderer.setSize(256,256,false);renderer.setClearColor(0,1);document.body.appendChild(renderer.domElement);
  const scene=new T.Scene(),camera=new T.OrthographicCamera(0,256,256,0,.1,1000);camera.position.z=300;
  const positions=[],colors=[],indices=[];
  for(let a=0;a<256;a++)for(let c=0;c<256;c++){const base=positions.length/3;positions.push(c,a,0,c+1,a,0,c+1,a+1,0,c,a+1,0);for(let k=0;k<4;k++)colors.push(c/255,c/255,c/255,a/255);indices.push(base,base+1,base+2,base,base+2,base+3);}
  const geometry=new T.BufferGeometry();geometry.setAttribute('position',new T.Float32BufferAttribute(positions,3));geometry.setAttribute('color',new T.Float32BufferAttribute(colors,4));geometry.setIndex(indices);
  const material=applyNativeColorModulation(new T.MeshBasicMaterial({vertexColors:true,transparent:true,blending:T.CustomBlending,blendSrc:T.OneFactor,blendDst:T.OneFactor,blendEquation:T.AddEquation,depthTest:false,depthWrite:false,fog:false}));scene.add(new T.Mesh(geometry,material));
  const records=[];
  for(const visibility of[255,64,63,32,1,0]){
   scene.fog=visibility===255?null:new T.Fog(0,0,255);camera.position.z=visibility===255?300:255-visibility-1;geometry.getAttribute('position').array.forEach((_,i,array)=>{if(i%3===2)array[i]=-1;});geometry.getAttribute('position').needsUpdate=true;
   prepareNativeFogMaterials(scene);prepareNativeAdditiveMaterials(scene);renderer.render(scene,camera);const data=new Uint8Array(256*256*4),gl=renderer.getContext();gl.readPixels(0,0,256,256,gl.RGBA,gl.UNSIGNED_BYTE,data);
   const round=n=>{const i=Math.floor(n),part=n-i;return part<.5?i:part>.5?i+1:i+(i&1);},f=Math.fround;let mismatches=0,maxDifference=0;const first=[];
   for(let a=0;a<256;a++)for(let c=0;c<256;c++){
    let expected;if(visibility>=64)expected=fixture.grid[a][c]&255;else{const factor=f(f(visibility/64)*f(a/255));expected=round(f(f(c*factor)-.5))&255;}
    const actual=data[(a*256+c)*4];if(actual!==expected){mismatches++;maxDifference=Math.max(maxDifference,Math.abs(actual-expected));if(first.length<8)first.push({alpha:a,channel:c,expected,actual});}
   }records.push({visibility,mismatches,maxDifference,first});
  }
  // Compile both fog-hook orders and the source no-vertex-color path too.
  material.vertexColors=false;material.fog=true;material.needsUpdate=true;prepareNativeAdditiveMaterials(scene);prepareNativeFogMaterials(scene);renderer.render(scene,camera);
  const debug=renderer.getContext().getExtension('WEBGL_debug_renderer_info'),vendor=debug?renderer.getContext().getParameter(debug.UNMASKED_RENDERER_WEBGL):null;renderer.dispose();return{records,renderer:vendor};
 });result.errors=errors;await fs.writeFile('evidence/native/additive-upload-webgl.json',JSON.stringify(result,null,2)+'\n');console.log(JSON.stringify(result,null,2));if(errors.length||result.records.some(r=>r.mismatches))process.exitCode=1;
}finally{await browser?.close();await server.close();}
