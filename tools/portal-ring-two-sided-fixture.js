/** Isolated current-source WebGL readback. No gameplay, storage or other tabs. */
import * as THREE from 'three';
import {OriginalScene} from '../src/scene.js';
import {createTeleportVisuals} from '../src/teleport-visuals.js';
import {prepareNativeAdditiveMaterials} from '../src/native-additive.js';
import {prepareNativeFogMaterials} from '../src/native-fog.js';
import {renderNativeScenePasses} from '../src/render-passes.js';

const size=256,errors=[],rows=[],pixelsByName=new Map(),indexedDrawCalls=[];
const report={scope:'Isolated GPU check of current Vite source. OriginalScene.model loads the original particle/ring/ring.msh and its original texture; createTeleportVisuals, native model command views, fog/additive hooks and native render passes are used. Controlled one-ring descriptor and above/below camera fixtures are not native scene screenshots or earned gameplay. No game entry point, storage, input, simulation loop or production build is loaded.',rows,errors,failures:[]};
const publish=()=>{window.__portalRingFixtureResult=report;document.querySelector('#result').textContent=JSON.stringify(report,null,2);document.body.dataset.status=report.passed?'pass':'fail';document.querySelector('#status').textContent=report.passed?'PASS — both sides render; front view and original draw state are preserved.':'FAIL — inspect the recorded readbacks below.';};
const hash=values=>{let h=2166136261;for(const n of values)h=Math.imul(h^n,16777619)>>>0;return h.toString(16).padStart(8,'0');};
const assert=(condition,reason)=>{if(!condition)report.failures.push(reason);};
let renderer,original,visuals;
try{
 renderer=new THREE.WebGLRenderer({antialias:false,alpha:false,preserveDrawingBuffer:true});renderer.setPixelRatio(1);renderer.setSize(size,size,false);renderer.outputColorSpace=THREE.SRGBColorSpace;renderer.toneMapping=THREE.NoToneMapping;renderer.setClearColor(0,1);
 // Three includes the suppressed control mesh's zero-index draw in info.calls.
 // Observe actual indexed submissions so that zero geometry is not a ring pass.
 const context=renderer.getContext(),drawElements=context.drawElements.bind(context);context.drawElements=(mode,count,type,offset)=>{indexedDrawCalls.push({mode,count,type,offset});return drawElements(mode,count,type,offset);};
 renderer.debug.onShaderError=(gl,program,vertex,fragment)=>errors.push({kind:'shader',program:gl.getProgramInfoLog(program),vertex:gl.getShaderInfoLog(vertex),fragment:gl.getShaderInfoLog(fragment)});
 const response=await fetch('/assets/manifest.json');if(!response.ok)throw Error(`Manifest HTTP${response.status}`);
 original=new OriginalScene(renderer,await response.json());original.scene.background=new THREE.Color(0);original.camera=new THREE.OrthographicCamera(-225,225,225,-225,1,2000);
 visuals=await createTeleportVisuals(original);
 const particle={id:0,drawn:true,drawPosition:[0,0,0],scale:1,rotation:[0,0,0],rgba:0xff80ffff,drawFlags:5};
 const manager={coordinateZ:-1,groups:new Map([[0,{id:0,renderSlot:0,renderVisible:true,particles:[particle]}]])};
 const cases=[['front-before',1,1,255],['front-fixed',1,5,255],['back-before',-1,1,255],['back-fixed',-1,5,255],['back-half-alpha',-1,5,127],['back-zero-alpha',-1,5,0]];
 for(const [name,above,drawFlags,alpha]of cases){
  particle.drawFlags=drawFlags;particle.rgba=((alpha<<24)|0x80ffff)>>>0;
  original.camera.position.set(0,above*600,0);original.camera.up.set(0,0,-1);original.camera.lookAt(0,0,0);original.camera.updateMatrixWorld(true);
  visuals.update(manager);for(const draw of original.modelDraws.values())draw.update();prepareNativeFogMaterials(original.scene);prepareNativeAdditiveMaterials(original.scene);
  indexedDrawCalls.length=0;renderNativeScenePasses(renderer,original.scene,original.camera);
  const gl=renderer.getContext(),pixels=new Uint8Array(size*size*4);gl.readPixels(0,0,size,size,gl.RGBA,gl.UNSIGNED_BYTE,pixels);const glError=gl.getError();if(glError!==gl.NO_ERROR)errors.push({kind:'webgl',name,code:glError});
  let nonblack=0,bright=0,energy=0,maximum=0;for(let i=0;i<pixels.length;i+=4){const max=Math.max(pixels[i],pixels[i+1],pixels[i+2]);if(max>1)nonblack++;if(max>=128)bright++;maximum=Math.max(maximum,max);energy+=pixels[i]+pixels[i+1]+pixels[i+2];}pixelsByName.set(name,pixels);
  const mesh=visuals.entries.get('0:0'),draw=original.modelDraws.get(mesh),views=draw.views.map(({material,geometry})=>({side:material.side,forceSinglePass:material.forceSinglePass,transparent:material.transparent,blendSrc:material.blendSrc,blendDst:material.blendDst,blendEquation:material.blendEquation,depthWrite:material.depthWrite,depthTest:material.depthTest,alphaTest:material.alphaTest,opacity:material.opacity,indexCount:geometry.drawRange.count}));
  const submissions=indexedDrawCalls.map(call=>({...call})),nonemptySubmissions=submissions.filter(call=>call.count>0),expectedIndices=draw.data.mesh.indices.length;
  rows.push({name,camera:above>0?'above':'below',drawFlags,alpha,nonblack,bright,energy,maximum,pixelHash:hash(pixels),drawCalls:renderer.info.render.calls,indexedSubmissions:submissions,nonemptyDrawCalls:nonemptySubmissions.length,expectedIndices,triangles:renderer.info.render.triangles,views});
  const figure=document.createElement('figure'),caption=document.createElement('figcaption'),canvas=document.createElement('canvas');canvas.width=canvas.height=size;canvas.getContext('2d').drawImage(renderer.domElement,0,0);caption.textContent=`${name} · flag ${drawFlags} · α ${alpha} · visible ${nonblack}`;figure.append(caption,canvas);document.querySelector('#cards').appendChild(figure);
  report.asset={model:'particle/ring/ring.msh',texture:mesh.material.map.image.src,dimensions:[mesh.material.map.image.width,mesh.material.map.image.height],textureColorSpace:mesh.material.map.colorSpace,magFilter:mesh.material.map.magFilter,minFilter:mesh.material.map.minFilter};
  for(const state of views){assert(state.side===(drawFlags&4?THREE.DoubleSide:THREE.FrontSide),`${name}:wrong-sidedness`);assert(state.forceSinglePass===true&&state.transparent===true,`${name}:not-one-transparent-pass`);assert(state.blendSrc===THREE.OneFactor&&state.blendDst===THREE.OneFactor&&state.blendEquation===THREE.AddEquation,`${name}:blend-changed`);assert(state.depthWrite===false&&state.depthTest===true&&state.alphaTest===0,`${name}:depth-or-alpha-test-changed`);assert(state.opacity===alpha/255,`${name}:diffuse-alpha-changed`);}
  assert(nonemptySubmissions.length===1&&nonemptySubmissions[0].mode===gl.TRIANGLES&&nonemptySubmissions[0].count===expectedIndices,`${name}:expected-one-nonempty-ring-submission`);
  assert(renderer.info.render.triangles===expectedIndices/3,`${name}:ring-triangles-submitted-more-than-once`);
 }
 const byName=Object.fromEntries(rows.map(r=>[r.name,r])),frontOld=pixelsByName.get('front-before'),frontNew=pixelsByName.get('front-fixed');let frontDifferingBytes=0;for(let i=0;i<frontOld.length;i++)if(frontOld[i]!==frontNew[i])frontDifferingBytes++;
 report.frontDifferingBytes=frontDifferingBytes;assert(frontDifferingBytes===0,'front-view-changed');assert(byName['front-fixed'].nonblack>1000,'front-ring-not-visible');assert(byName['back-before'].nonblack===0,'old-backface-not-blank');assert(byName['back-fixed'].nonblack>1000,'fixed-backface-not-visible');assert(byName['back-half-alpha'].energy>0&&byName['back-half-alpha'].energy<byName['back-fixed'].energy,'half-alpha-not-attenuated');assert(byName['back-zero-alpha'].nonblack===0,'zero-alpha-not-transparent');
 const extension=glInfo(renderer.getContext());report.renderer=extension;report.passed=errors.length===0&&report.failures.length===0;
}catch(error){errors.push({kind:'fixture',message:error.message,stack:error.stack});report.passed=false;}
finally{
 visuals?.dispose();original?.dispose();renderer?.dispose();publish();
 try{
  const sheet=document.createElement('canvas');sheet.width=768;sheet.height=584;const context=sheet.getContext('2d');context.fillStyle='#17212a';context.fillRect(0,0,sheet.width,sheet.height);context.font='14px sans-serif';context.fillStyle='#f4f6f8';
  [...document.querySelectorAll('#cards figure')].forEach((figure,index)=>{const x=(index%3)*256,y=Math.floor(index/3)*292;context.fillText(figure.querySelector('figcaption').textContent.split(' · visible')[0],x+8,y+23);context.drawImage(figure.querySelector('canvas'),x,y+36);});
  const response=await fetch('/__portal-ring-evidence',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({report,png:sheet.toDataURL('image/png')})});const saved=await response.json();if(!response.ok)throw Error(saved.error||`Evidence export HTTP${response.status}`);report.evidence=saved;publish();
 }catch(error){report.evidence={error:error.message};document.querySelector('#result').textContent=JSON.stringify(report,null,2);document.querySelector('#status').textContent+=' Evidence export failed.';}
}

function glInfo(gl){const extension=gl.getExtension('WEBGL_debug_renderer_info');return{version:gl.getParameter(gl.VERSION),vendor:extension?gl.getParameter(extension.UNMASKED_VENDOR_WEBGL):null,renderer:extension?gl.getParameter(extension.UNMASKED_RENDERER_WEBGL):null};}
