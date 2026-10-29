import * as T from 'three';
import {configureNativeTexture} from '../src/native-texture.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {prepareNativeAdditiveMaterials,nativeAdditiveDiffuse} from '../src/native-additive.js';
import {prepareNativeFogMaterials,nativeFogAmountByte} from '../src/native-fog.js';
import {OriginalScene} from '../src/scene.js';
import {createNativeSky} from '../src/sky.js';
import {createNativeMoons} from '../src/moon-sky.js';
import {createNativeSeaVisuals} from '../src/sea-visuals.js';

/** Controlled geometry/varyings exercise real production fragment hooks and
 * custom fragments. CPU expectations interpolate original component bytes;
 * this is a GPU sampling comparison, not original-driver screenshot parity. */
export async function runNativeTextureFixture(){
 const renderer=new T.WebGLRenderer({antialias:false,alpha:false,preserveDrawingBuffer:true});
 renderer.setSize(16,16,false);renderer.outputColorSpace=T.SRGBColorSpace;
 const gl=renderer.getContext(),debug=gl.getExtension('WEBGL_debug_renderer_info');
 const records=[],resources=[],own=x=>(resources.push(x),x);
 const data=new Uint8Array([0,0,0,255,255,0,128,255,0,255,128,255,255,255,255,255]);
 const texture=own(configureNativeTexture(new T.DataTexture(data,2,2)));texture.needsUpdate=true;
 const legacy=own(texture.clone());legacy.userData.nativeTextureBytes=false;legacy.colorSpace=T.SRGBColorSpace;
 legacy.generateMipmaps=true;legacy.minFilter=T.LinearMipmapLinearFilter;legacy.needsUpdate=true;
 const standard=(map,options={})=>own(applyNativeColorModulation(new T.MeshBasicMaterial({map,depthTest:false,depthWrite:false,fog:false,...options})));
 const byteSample=(bytes,width,height,u,v,flipY=false)=>{
  const x=u*width-.5,y=(flipY?1-v:v)*height-.5,x0=Math.floor(x),y0=Math.floor(y),fx=x-x0,fy=y-y0;
  const at=(x,y,c)=>bytes[(((y%height+height)%height)*width+(x%width+width)%width)*4+c];
  return [0,1,2,3].map(c=>(at(x0,y0,c)*(1-fx)+at(x0+1,y0,c)*fx)*(1-fy)+(at(x0,y0+1,c)*(1-fx)+at(x0+1,y0+1,c)*fx)*fy);
 };
 const cards=document.createElement('div');cards.className='cards';document.body.append(cards);
 function render(name,material,expected,{uv=[.5,.5],minified=false,vertexColor=null,fog=null,tolerance=1,scope='production standard material'}={}){
  const scene=new T.Scene(),camera=new T.OrthographicCamera(-1,1,1,-1,.1,1000);camera.position.z=200;scene.fog=fog;
  const geometry=new T.PlaneGeometry(2,2),uvs=geometry.getAttribute('uv');
  for(let i=0;i<uvs.count;i++)uvs.setXY(i,...(minified?[uv[0]+(uvs.getX(i)-8.5/16)*64,uv[1]+(uvs.getY(i)-8.5/16)*64]:uv));
  if(vertexColor)geometry.setAttribute('color',new T.Float32BufferAttribute(Array.from({length:4},()=>vertexColor).flat(),vertexColor.length));
  const mesh=new T.Mesh(geometry,material);scene.add(mesh);prepareNativeFogMaterials(scene);prepareNativeAdditiveMaterials(scene);
  renderer.setClearColor(0,1);renderer.render(scene,camera);
  const pixel=new Uint8Array(4);gl.readPixels(8,8,1,1,gl.RGBA,gl.UNSIGNED_BYTE,pixel);
  const actual=[...pixel].slice(0,3),error=expected?Math.max(...actual.map((v,i)=>Math.abs(v-expected[i]))):null;
  const canvas=document.createElement('canvas');canvas.width=16;canvas.height=16;canvas.getContext('2d').drawImage(renderer.domElement,0,0);
  const card=document.createElement('div');card.className='card';const title=document.createElement('div');title.textContent=name;card.append(title,canvas);
  const caption=document.createElement('div');caption.textContent=`RGB ${actual.join(', ')}${expected?` | target ${expected.map(v=>Math.round(v)).join(', ')}`:''}`;card.append(caption);cards.append(card);
  const record={name,scope,actual,expected,tolerance,maxChannelDifference:error,passed:expected?error<=tolerance:true};records.push(record);
  geometry.dispose();return record;
 }
 const mid=byteSample(data,2,2,.5,.5).slice(0,3),plain=standard(texture);
 render('Byte-linear midpoint',plain,mid);
 const oldMid=render('Previous sRGB midpoint',standard(legacy),null);
 render('Byte-linear vertex tint',standard(texture,{vertexColors:true}),mid.map((v,i)=>v*[.5,.25,1][i]),{vertexColor:[.5,.25,1]});
 const clone=own(applyNativeColorModulation(plain.clone()));render('Material clone',clone,mid);
 const point=own(texture.clone());point.magFilter=point.minFilter=T.NearestFilter;point.needsUpdate=true;
 render('Explicit point owner override',standard(point),[255,0,128],{uv:[.75,.25]});
 const tinted=standard(point,{color:0x808080}),oldPoint=own(legacy.clone());oldPoint.magFilter=oldPoint.minFilter=T.NearestFilter;oldPoint.needsUpdate=true;
 const oldTint=render('Previous uniform tint control',standard(oldPoint,{color:0x808080}),null,{uv:[.75,.25]});
 render('Preserved uniform tint',tinted,oldTint.actual,{uv:[.75,.25]});
 render('Single-level minification',plain,[0,0,0],{uv:[.25,.25],minified:true});
 const rawMip=own(texture.clone());rawMip.generateMipmaps=true;rawMip.minFilter=T.LinearMipmapLinearFilter;rawMip.needsUpdate=true;
 render('Raw-byte mip control',standard(rawMip),mid,{uv:[.25,.25],minified:true});
 const oldMin=render('Previous mip minification',standard(legacy),null,{uv:[.25,.25],minified:true});
 const additive=standard(texture,{transparent:true,opacity:128/255,blending:T.CustomBlending,blendSrc:T.OneFactor,blendDst:T.OneFactor,blendEquation:T.AddEquation});
 const diffuse=nativeAdditiveDiffuse(0x80ffffff)&255;
 render('Additive upload + byte sample',additive,mid.map(v=>v*diffuse/255));
 const fog=new T.Fog(0x14283c,0,400),amount=nativeFogAmountByte(200,0,400)/255;
 render('Byte sample + native fog',standard(texture,{fog:true}),mid.map((v,i)=>v*(1-amount)+[20,40,60][i]*amount),{fog});
 const alphaData=data.slice();for(let i=0;i<4;i++)alphaData[i*4+3]=i%2?255:0;
 const alpha=own(configureNativeTexture(new T.DataTexture(alphaData,2,2)));alpha.needsUpdate=true;
 render('Existing key cutoff rejects 25%',standard(alpha,{alphaTest:.5}),[0,0,0],{uv:[.375,.5]});
 render('Existing key cutoff accepts 75%',standard(alpha,{alphaTest:.5}),byteSample(alphaData,2,2,.625,.5).slice(0,3),{uv:[.625,.5]});

 const owner={textures:new Map(),own,disposed:false},url='/assets/images/particle/ring/texture.bmp.png';
 const original=await OriginalScene.prototype.texture.call(owner,url),cached=await OriginalScene.prototype.texture.call(owner,url);
 const imageCanvas=document.createElement('canvas');imageCanvas.width=original.image.width;imageCanvas.height=original.image.height;
 const ctx=imageCanvas.getContext('2d',{willReadFrequently:true});ctx.drawImage(original.image,0,0);const pixels=ctx.getImageData(0,0,imageCanvas.width,imageCanvas.height).data;
 let best={difference:-1};
 for(let y=0;y<imageCanvas.height;y++)for(let x=0;x<imageCanvas.width-1;x++){
  const a=(y*imageCanvas.width+x)*4,b=a+4,difference=[0,1,2].reduce((n,c)=>n+Math.abs(pixels[a+c]-pixels[b+c]),0);
  if(difference>best.difference)best={x,y,difference};
 }
 const originalUV=[(best.x+1)/imageCanvas.width,1-(best.y+.5)/imageCanvas.height];
 render('Original ring art, byte-linear',standard(original),byteSample(pixels,imageCanvas.width,imageCanvas.height,...originalUV,true).slice(0,3),{uv:originalUV});

 // Real production custom fragments, with only projection/vertex inputs
 // replaced by known constant varyings to isolate sampling and composition.
 const fixtureVertex=`varying vec2 vUv;varying float vAlpha;varying float vFogAmount;varying vec4 vColor;varying float vDepth;
 void main(){vUv=uv;vAlpha=1.0;vFogAmount=0.0;vColor=vec4(.5,.25,1.0,.5);vDepth=1.0;gl_Position=vec4(position,1.0);}`;
 const prepareCustom=material=>{material.vertexShader=fixtureVertex;material.depthTest=false;material.depthWrite=false;material.needsUpdate=true;return material;};
 const sky=await createNativeSky({'sky.type':'1','sky.tex1name':'fixture','sky.color':'128,64,255'}, {fixture:{url:'fixture'}},async()=>texture);
 render('Production sky fragment',prepareCustom(sky.object.children[0].material),mid.map((v,i)=>v*[128/255,64/255,1][i]),{scope:'production custom fragment; controlled vertex varyings'});
 const moons=await createNativeMoons({'moon.enable':'1','moon.texture':'fixture','moon.alpha':'128'},async()=>texture),moonMaterial=moons.object.children[0].material;
 render('Production moon fragment',prepareCustom(moonMaterial),mid.map(v=>v*moonMaterial.uniforms.uIntensity.value),{scope:'production custom fragment; controlled vertex varyings'});
 const waterCanvas=document.createElement('canvas');waterCanvas.width=waterCanvas.height=16;const waterCtx=waterCanvas.getContext('2d'),waterPixels=waterCtx.createImageData(16,16);
 for(let y=0;y<16;y++)for(let x=0;x<16;x++)waterPixels.data.set(data.slice(((y>=8?2:0)+(x>=8?1:0))*4,((y>=8?2:0)+(x>=8?1:0))*4+4),(y*16+x)*4);
 waterCtx.putImageData(waterPixels,0,0);const waterSource=own(configureNativeTexture(new T.CanvasTexture(waterCanvas)));
 const seaScene={props:{'sea.enable':'1','sea.point1':'0,0,0','sea.point2':'4096,0,0','sea.texname':'fixture'},sea:{enabled:true,active:true},scene:new T.Scene(),texture:async()=>waterSource,
  manifest:{seaTextures:{fixture:{procedural:{supported:true,mode:1,width:16,height:16,amplitude:[0,0],frequency:[0,0],speed:0,scroll:[0,0],baseUrl:'water'}}}}};
 const sea=await createNativeSeaVisuals(seaScene),water=sea.mesh.material.map;
 render('Production sea + generated map',prepareCustom(sea.mesh.material),mid.map((v,i)=>v*[.5,.25,1][i]*.5),{scope:'production custom fragment and procedural binding; controlled vertex varyings'});
 const sampler={colorSpace:original.colorSpace,minFilter:original.minFilter,magFilter:original.magFilter,generateMipmaps:original.generateMipmaps,cacheIdentity:original===cached,
  procedural:{colorSpace:water.colorSpace,minFilter:water.minFilter,magFilter:water.magFilter,generateMipmaps:water.generateMipmaps,nativeTextureBytes:water.userData.nativeTextureBytes}};
 const comparisons={midpointDifference:oldMid.actual.map((v,i)=>v-records[0].actual[i]),oldMinified:oldMin.actual,newMinified:records.find(r=>r.name==='Single-level minification').actual};
 const passed=records.every(r=>r.passed)&&sampler.cacheIdentity&&sampler.generateMipmaps===false&&sampler.procedural.generateMipmaps===false&&sampler.procedural.nativeTextureBytes===true&&Math.max(...comparisons.midpointDifference)>30&&Math.max(...oldMin.actual)>50;
 const result={scope:'Isolated WebGL sampling/component comparison, not original GPU screenshot parity or full campaign validation.',records,sampler,comparisons,originalArt:{url,size:[imageCanvas.width,imageCanvas.height],sampleUV:originalUV},renderer:debug?gl.getParameter(debug.UNMASKED_RENDERER_WEBGL):null,passed};
 sky.dispose();moons.dispose();sea.dispose();for(const resource of resources)resource.dispose();renderer.dispose();return result;
}
