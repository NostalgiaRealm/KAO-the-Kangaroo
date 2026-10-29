import * as T from 'three';
import {NativeProxyDisplay} from '../src/proxy-display.js';
import {ModelAnimation} from '../src/animation.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {createNativeModelDrawViews,cloneNativeModelDrawViews} from '../src/model-draw.js';
import {prepareNativeWorldRendering} from '../src/world-rendering.js';
import {applyNativeWorldDrawState} from '../src/world-render-order.js';
import {applyNativeColorModulation} from '../src/model-lighting.js';
import {configureNativeTexture} from '../src/native-texture.js';
import {prepareNativeFogMaterials} from '../src/native-fog.js';
import {prepareNativeAdditiveMaterials} from '../src/native-additive.js';
import {applyNativeProjection,adaptedProjection} from '../src/projection.js';

const ATTRIBUTE='kaoProxyWorldPosition',DEFINE='KAO_NATIVE_PROXY_WORLD',background=[10,15,20];
const demand=(ok,message)=>{if(!ok)throw new Error(message);};
const same=(a,b)=>a.length===b.length&&a.every((v,i)=>Object.is(v,b[i]));
const sha=async bytes=>[...new Uint8Array(await crypto.subtle.digest('SHA-256',bytes))].map(n=>n.toString(16).padStart(2,'0')).join('');
const fetchJSON=async url=>{const response=await fetch(url);demand(response.ok,`${url}: ${response.status}`);return response.json();};
const getWorld=c=>c.nativeWorldVertices.flatMap(v=>[v[0],v[1],-v[2]]);

/** Controlled component fixture using real production draw/material adapters.
 * Reference position bytes come from retained original world captures, not a
 * second invocation of the new helper. Reference images use the same browser
 * projection/shading: they are not original-driver pixels or live scenes. */
export async function runProxyDisplayGpuFixture(){
 const retained=await fetchJSON('/evidence/native/proxy-pose-arithmetic-original-20261026.json');
 const samples=retained.cases.slice(0,4),models=new Map();
 for(const c of samples)if(!models.has(c.modelPath))models.set(c.modelPath,await fetchJSON('/'+c.modelPath.replace(/^public\//,'')));
 const renderer=new T.WebGLRenderer({antialias:false,alpha:false,preserveDrawingBuffer:true});
 renderer.outputColorSpace=T.SRGBColorSpace;renderer.setPixelRatio(1);
 const gl=renderer.getContext(),debug=gl.getExtension('WEBGL_debug_renderer_info');
 const cards=document.createElement('div');cards.className='cards';document.body.append(cards);
 const records=[],resources=new Set(),own=x=>(resources.add(x),x);
 const keyed=own(configureNativeTexture(new T.DataTexture(new Uint8Array([0,0,0,0,200,100,40,255]),2,1),{keyed:true}));
 keyed.wrapS=keyed.wrapT=T.ClampToEdgeWrapping;keyed.needsUpdate=true;
 const unkeyed=own(configureNativeTexture(new T.DataTexture(new Uint8Array([0,0,0,255,200,100,40,255]),2,1)));
 unkeyed.wrapS=unkeyed.wrapT=T.ClampToEdgeWrapping;unkeyed.needsUpdate=true;
 const contexts=[];
 function context(c,{reference=false,local=false,texture=keyed,uv=.75,alpha=255}={}){
  const data=models.get(c.modelPath),scene=new T.Scene(),geometry=own(new T.BufferGeometry());
  geometry.setAttribute('position',new T.Float32BufferAttribute(data.mesh.positions,3));
  geometry.setAttribute('uv',new T.Float32BufferAttribute(data.mesh.sourceIndices.flatMap(()=>[uv,.5]),2));
  geometry.setAttribute('color',new T.Float32BufferAttribute(data.mesh.sourceIndices.flatMap(()=>[1,1,1]),3));
  geometry.setIndex(data.mesh.indices);
  const material=own(applyNativeColorModulation(new T.MeshBasicMaterial({map:texture,alphaTest:.5,vertexColors:true,transparent:true,opacity:alpha/255,fog:false})));
  const mesh=new T.Mesh(geometry,material);mesh.frustumCulled=false;mesh.name=`${reference?'reference':'actual'}:${c.name}`;
  mesh.position.fromArray(c.placement.position);mesh.scale.setScalar(c.placement.scale);applyNativeProxyRotation(mesh,c.placement.rotationRaw);
  mesh.userData.nativeWorldOwner={kind:'proxy',sourceIndex:c.placement.sourceOffset,sourceOffset:c.placement.sourceOffset};
  const animation=new ModelAnimation(data,mesh);animation.motion=data.motions[c.selected.sourceMotion];
  animation.poseFrames(c.selected.sourceFrame,c.selected.targetFrame,c.selected.weight);
  const actor={data,mesh,animation,flags:c.placement.flags|0x100000,frame:c.frame,playing:!c.paused,reverse:c.reverse,sourceOffset:c.placement.sourceOffset};
  // Owner traversal stays opaque for these controlled material-composition
  // probes. Synthetic diffuse alpha is applied after native pass selection.
  const state={activatedTick:-1,nativeFlags:actor.flags,alpha:255};
  const localBefore=Array.from(geometry.getAttribute('position').array),animationBefore=Array.from(animation.vertices);
  if(reference&&!local){
   const world=getWorld(c),position=geometry.getAttribute('position');
   data.mesh.sourceIndices.forEach((index,i)=>position.setXYZ(i,...world.slice(index*3,index*3+3)));
   position.needsUpdate=true;mesh.position.set(0,0,0);mesh.quaternion.identity();mesh.scale.setScalar(1);
  }
  const draw=createNativeModelDrawViews(mesh,data);draw.attach();scene.add(mesh);
  // Match the actual parented draw stage, preserving strict signed-zero checks.
  // The first identity-parent multiplication can normalize matrix -0 values.
  mesh.updateWorldMatrix(true,false);const matrixBefore=mesh.matrixWorld.toArray();
  const wrapper={scene,modelDraws:new Map([[mesh,draw]]),objectStates:{get:()=>state},own};
  const display=reference?null:new NativeProxyDisplay(actor,c.placement,draw,{getState:()=>state});
  const result={c,data,scene,mesh,actor,state,draw,display,wrapper,localBefore,animationBefore,matrixBefore,extra:[],drawLog:[],shaderLog:[]};
  contexts.push(result);return result;
 }
 function cameraFor(c,width,height){
  const box=new T.Box3().setFromArray(getWorld(c)),center=box.getCenter(new T.Vector3()),radius=Math.max(1,box.getSize(new T.Vector3()).length()/2);
  const camera=new T.PerspectiveCamera(50,width/height,.1,20000),distance=radius*3.5;
  camera.position.copy(center).add(new T.Vector3(.25,.65,1).normalize().multiplyScalar(distance));camera.lookAt(center);camera.updateMatrixWorld(true);
  const projection=applyNativeProjection(camera,0,width/height),expected=adaptedProjection(0,width/height);
  demand(projection.scaleX===expected.scaleX&&projection.scaleY===expected.scaleY,'Adapted projection changed');
  return{camera,distance,projection,width,height};
 }
 function addRepeat(ctx,{borrowMaterial=false}={}){
  const entry=ctx.draw.views[0],material=borrowMaterial?entry.material:own(applyNativeColorModulation(entry.material.clone()));
  const mesh=new T.Mesh(entry.geometry,material);mesh.frustumCulled=false;mesh.name='synthetic-registered-repeat';
  ctx.draw.object.add(mesh);(entry.worldRepeats??=[]).push(mesh);ctx.repeat=mesh;return mesh;
 }
 function styleMaterials(ctx,spec){
  ctx.scene.traverse(mesh=>{
   if(!mesh.isMesh)return;
   const m=mesh.material;m.opacity=(spec.alpha??255)/255;
   applyNativeWorldDrawState(m,{blendMode:spec.additive?1:0,depthWrite:true,depthFunc:T.LessEqualDepth,fog:!!spec.fog});
  });
 }
 function prepare(ctx,spec,view){
  ctx.draw.update();
  // A deliberately unmarked control is outside the world-owner dispatcher.
  if(ctx.mesh.userData.nativeWorldOwner.kind!=='generic')prepareNativeWorldRendering(ctx.wrapper);
  if(ctx.repeat){
   const entry=ctx.draw.views[0];if(ctx.repeat.material!==entry.material)ctx.repeat.material.copy(entry.material);
   ctx.repeat.visible=true;if(spec.repeatOnly)ctx.draw.views.forEach(entry=>entry.mesh.visible=false);
  }
  styleMaterials(ctx,spec);
  ctx.scene.fog=spec.fog?new T.Fog(0x14283c,0,view.distance/(spec.additive?.9:.5)):null;
  ctx.display?.prepare(ctx.c.quarter);
  prepareNativeFogMaterials(ctx.scene);prepareNativeAdditiveMaterials(ctx.scene);
 }
 function observeDraws(ctx){
  ctx.scene.traverse(mesh=>{if(!mesh.isMesh)return;
   const previous=mesh.onAfterRender;
   mesh.onAfterRender=function(...args){
    previous.apply(this,args);
    // Three invokes this callback even when renderBufferDirect returns early
    // for the suppressed control root. Only nonempty submitted ranges count.
    const g=this.geometry,start=g.drawRange.start,end=Math.min(g.index?.count??g.getAttribute('position').count,start+g.drawRange.count);
    if(end>start)ctx.drawLog.push({name:this.name,enabled:Object.hasOwn(this.material.defines||{},DEFINE),submittedIndices:end-start});
   };
  });
 }
 function addBorrowed(ctx,{reference=false}={}){
  const entry=ctx.draw.views[0],geometry=own(ctx.mesh.geometry.clone());geometry.setDrawRange(entry.group.start,entry.group.count);
  // Restore the unchanged local source positions in the canonical reference.
  if(reference)geometry.setAttribute('position',new T.Float32BufferAttribute(ctx.localBefore,3));
  const material=reference?own(applyNativeColorModulation(entry.material.clone())):entry.material;
  const borrowed=new T.Mesh(geometry,material);borrowed.frustumCulled=false;borrowed.name='unregistered-borrowed-material';
  borrowed.position.fromArray(ctx.c.placement.position);borrowed.scale.setScalar(ctx.c.placement.scale);applyNativeProxyRotation(borrowed,ctx.c.placement.rotationRaw);
  // A controlled offset makes inherited canonical data visibly wrong. This is
  // a synthetic guard witness, not an authored transform or native draw.
  borrowed.position.x+=new T.Box3().setFromArray(getWorld(ctx.c)).getSize(new T.Vector3()).length()*.65;
  ctx.scene.add(borrowed);ctx.borrowed=borrowed;return borrowed;
 }
 function isolateClone(ctx){
  const source=ctx.mesh,clone=new T.Mesh(own(source.geometry.clone()),source.material);
  clone.name='unregistered-explosion-style-clone';clone.frustumCulled=false;
  clone.position.copy(source.position);clone.quaternion.copy(source.quaternion);clone.scale.copy(source.scale);
  clone.position.x+=30;clone.userData.nativeWorldOwner={...source.userData.nativeWorldOwner,exploded:true};
  const draw=cloneNativeModelDrawViews(source,clone);ctx.extra.push(draw);ctx.scene.add(clone);source.visible=false;
  return clone;
 }
 function inspectSourcePreserved(ctx){
  ctx.mesh.updateMatrixWorld(true);
  return{localPositionUnchanged:same(ctx.localBefore,Array.from(ctx.mesh.geometry.getAttribute('position').array)),animationVerticesUnchanged:same(ctx.animationBefore,Array.from(ctx.actor.animation.vertices)),ownerMatrixUnchanged:same(ctx.matrixBefore,ctx.mesh.matrixWorld.toArray()),sourceIndicesUnchanged:ctx.data.mesh.sourceIndices.length===ctx.mesh.geometry.getAttribute('position').count};
 }
 function raster(ctx,view){
  renderer.setSize(view.width,view.height,false);renderer.setClearColor(new T.Color().setRGB(...background.map(n=>n/255),T.SRGBColorSpace),1);
  renderer.render(ctx.scene,view.camera);
  const pixels=new Uint8Array(view.width*view.height*4);gl.readPixels(0,0,view.width,view.height,gl.RGBA,gl.UNSIGNED_BYTE,pixels);
  const canvas=document.createElement('canvas');canvas.width=view.width;canvas.height=view.height;canvas.getContext('2d').drawImage(renderer.domElement,0,0);
  const foreground=[];for(let i=0;i<pixels.length;i+=4)if(background.some((v,c)=>Math.abs(pixels[i+c]-v)>1))foreground.push(i);
  return{pixels,canvas,foreground};
 }
 function difference(a,b){let count=0,max=0;for(let i=0;i<a.length;i++){const d=Math.abs(a[i]-b[i]);if(d){count++;max=Math.max(max,d);}}return{differentChannels:count,maxChannelDifference:max};}
 async function check(spec){
  const c=samples[spec.sample??0],texture=spec.unkeyed?unkeyed:keyed,options={texture,uv:spec.uv??.75,alpha:spec.alpha??255};
  const actual=context(c,options),reference=context(c,{...options,reference:true,local:!!spec.fallback});
  const view=cameraFor(c,...(spec.size??[160,120]));
  if(spec.localDepthSentinel){
   // Deliberately distinguish the local and canonical projection inputs to
   // detect late mvPosition replacement after fog/additive depth consumption.
   // This is a shader-composition witness, not a native source pose.
   const p=actual.mesh.geometry.getAttribute('position');for(let i=0;i<p.count;i++)p.setZ(i,p.getZ(i)+500);p.needsUpdate=true;
   actual.localBefore=Array.from(p.array);
  }
  if(spec.repeatOnly){addRepeat(actual);addRepeat(reference);}
  if(spec.fallback){
   const mutate=ctx=>{
    if(spec.fallback==='explosion')ctx.state.activatedTick=0;
    if(spec.fallback==='deform')ctx.actor.flags|=0x10;
    if(spec.fallback==='vehicle')ctx.actor.flags|=0x2000;
    if(spec.fallback==='generic')ctx.mesh.userData.nativeWorldOwner.kind='generic';
    if(spec.fallback==='unsupported-shadow')ctx.mesh.receiveShadow=true;
   };
   // Prime the actual adapter first: every negative case starts with a valid
   // attribute and hooked material, so stale enabling cannot pass vacuously.
   prepare(actual,spec,view);demand(actual.display.active,'Fallback precondition must be eligible');
   mutate(actual);mutate(reference);
   // Use a distinctive local buffer only in these artificial fallback controls.
   for(const ctx of[actual,reference]){const p=ctx.mesh.geometry.getAttribute('position');for(let i=0;i<p.count;i++)p.setX(i,p.getX(i)+25);p.needsUpdate=true;}
  }
  prepare(actual,spec,view);prepare(reference,spec,view);
  if(spec.borrowed){
   addRepeat(actual,{borrowMaterial:true});addRepeat(reference,{borrowMaterial:false});
   addBorrowed(actual);addBorrowed(reference,{reference:true});
   // Deliberately exercise the same material in enabled/disabled/enabled draws.
   // The reference shares neither display callbacks nor canonical attributes.
   prepare(actual,spec,view);prepare(reference,spec,view);
   for(const ctx of[actual,reference]){
    ctx.draw.views[0].mesh.renderOrder=spec.borrowed==='first'?1:0;
    ctx.borrowed.renderOrder=spec.borrowed==='first'?0:1;ctx.repeat.renderOrder=2;
    ctx.scene.traverse(mesh=>{if(mesh.isMesh)delete mesh.userData.nativeWorldOrder;});
   }
  }
  if(spec.clone){isolateClone(actual);isolateClone(reference);prepareNativeFogMaterials(actual.scene);prepareNativeFogMaterials(reference.scene);prepareNativeAdditiveMaterials(actual.scene);prepareNativeAdditiveMaterials(reference.scene);}
  observeDraws(actual);observeDraws(reference);
  const expectedAttribute=getWorld(c),attribute=actual.display.attribute?.array;
  if(!spec.fallback){demand(actual.display.active,`${spec.name}: adapter inactive`);for(let i=0;i<actual.data.mesh.sourceIndices.length;i++)for(let j=0;j<3;j++)demand(attribute[i*3+j]===expectedAttribute[actual.data.mesh.sourceIndices[i]*3+j],`${spec.name}: attribute differs from native capture`);}
  const a=raster(actual,view),b=raster(reference,view),diff=difference(a.pixels,b.pixels);
  const preserved=inspectSourcePreserved(actual),draws=actual.drawLog;
  let gate=true;
  if(spec.borrowed){const relevant=draws.filter(row=>row.name==='unregistered-borrowed-material'||row.name==='synthetic-registered-repeat'||row.name.startsWith('native-model-commands-'));gate=relevant.length===3&&relevant.every(row=>row.enabled===(row.name!=='unregistered-borrowed-material'));}
  else if(spec.fallback||spec.clone)gate=draws.length>0&&draws.every(row=>!row.enabled);
  else gate=draws.length>0&&draws.every(row=>row.enabled);
  const record={name:spec.name,kind:spec.fallback?'artificial eligibility fallback':spec.borrowed?'artificial same-material draw alternation':spec.clone?'artificial cloned substitute':spec.repeatOnly?'artificial repeated command view':'retained original world-position reference',sample:{scene:c.scene,name:c.name,frame:c.frame,quarter:c.quarter},size:[view.width,view.height],projection:view.projection,adapterActive:actual.display.active,draws,referenceDraws:[...reference.drawLog],gatePassed:gate,preserved,actualSha256:await sha(a.pixels),referenceSha256:await sha(b.pixels),...diff,foregroundPixels:a.foreground.length};
  record.passed=diff.differentChannels===0&&gate&&(spec.fallback||Object.values(preserved).every(Boolean))&&(spec.expectBlank?a.foreground.length===0:a.foreground.length>=32);
  if(spec.localDepthSentinel)record.localDepthSentinel='Actual local position Z+500 only; canonical attribute and retained reference unchanged. Detects depth consumers reading the discarded local/model-view input.';
  if(spec.expectedRGB){record.expectedRGB=spec.expectedRGB;record.rgbMaxDifference=Math.max(0,...a.foreground.flatMap(i=>spec.expectedRGB.map((v,c)=>Math.abs(a.pixels[i+c]-v))));record.passed&&=record.rgbMaxDifference<=1;}
  if(spec.borrowed){
   const borrowerDetails=ctx=>({visible:ctx.borrowed.visible,materialVisible:ctx.borrowed.material.visible,range:{...ctx.borrowed.geometry.drawRange},side:ctx.borrowed.material.side,matrix:ctx.borrowed.matrixWorld.toArray(),localPositionMatches:same(ctx.localBefore,Array.from(ctx.borrowed.geometry.getAttribute('position').array))});
   record.borrowerInputs={actual:borrowerDetails(actual),reference:borrowerDetails(reference)};
   record.passed&&=record.borrowerInputs.actual.localPositionMatches&&record.borrowerInputs.reference.localPositionMatches;
   reference.borrowed.visible=false;const absent=raster(reference,view);reference.borrowed.visible=true;
   record.borrowedVisibleWitness=difference(b.pixels,absent.pixels);record.passed&&=record.borrowedVisibleWitness.differentChannels>=32;
  }
  if(spec.doubleTransform){
   const wrong=context(c,{...options,reference:true});wrong.mesh.position.fromArray(c.placement.position);wrong.mesh.scale.setScalar(c.placement.scale);applyNativeProxyRotation(wrong.mesh,c.placement.rotationRaw);prepare(wrong,spec,view);
   const w=raster(wrong,view);record.doubleTransformWitness=difference(a.pixels,w.pixels);record.passed&&=record.doubleTransformWitness.differentChannels>=32;
  }
  const card=document.createElement('section'),title=document.createElement('h2');title.textContent=`${record.passed?'PASS':'FAIL'} — ${spec.name}`;
  const pair=document.createElement('div');pair.className='pair';pair.append(a.canvas,b.canvas);const caption=document.createElement('p');caption.textContent=`Actual / world-reference · ${record.foregroundPixels} foreground pixels · ${diff.differentChannels} changed channels`;
  card.append(title,pair,caption);cards.append(card);records.push(record);
 }
 try{
  await check({name:'Conveyor q0 · primary canonical world and no double transform',sample:0,expectedRGB:[200,100,40],doubleTransform:true});
  await check({name:'Conveyor q1 · keyed98% edge, raw RGB and native fog',sample:1,uv:.74,fog:true});
  await check({name:'Bridge q0 · additive diffuse and depth visibility',sample:2,additive:true,alpha:128,fog:true});
  await check({name:'Fog consumes canonical mvPosition before its depth hook',sample:0,fog:true,localDepthSentinel:true});
  await check({name:'Additive consumes canonical mvPosition before its depth hook',sample:0,additive:true,alpha:128,fog:true,localDepthSentinel:true});
  await check({name:'Bridge q1 · adapted wide projection',sample:3,size:[192,108]});
  await check({name:'Bridge q1 · adapted portrait projection',sample:3,size:[96,128]});
  await check({name:'Keyed zero coverage remains discarded',sample:0,uv:.25,expectBlank:true});
  await check({name:'Native key75% edge must discard despite alphaTest0.5',sample:0,uv:.625,expectBlank:true});
  await check({name:'Native key98% edge retains encoded-component RGB',sample:0,uv:.74,expectedRGB:[196,98,39.2]});
  await check({name:'Encoded-component RGB midpoint survives adapter',sample:0,unkeyed:true,uv:.5,expectedRGB:[100,50,20]});
  await check({name:'Synthetic repeated command material copy',sample:1,repeatOnly:true,fog:true});
  await check({name:'Eligible → borrowed → eligible with one material',sample:0,borrowed:'middle'});
  await check({name:'Borrowed → eligible on cached program',sample:0,borrowed:'first'});
  for(const fallback of['explosion','deform','vehicle','generic','unsupported-shadow'])await check({name:`Previously active adapter falls back: ${fallback}`,sample:0,fallback});
  // Canonical attribute is copied by clone; positive draw ownership must still
  // keep the substitute on its local/model-view path. Reference is local too.
  await check({name:'Cloned substitute does not inherit canonical eligibility',sample:0,clone:true,fallback:'clone'});
  return{scope:'Isolated production NativeProxyDisplay/command/material WebGL integration. Original world position bytes are retained controlled captures. Pixel references use this browser projection and shading, not original rasterization, a production game scene or live camera. Synthetic repeat, material borrowing, transform and fallback witnesses are explicitly labeled.',records,passed:records.every(record=>record.passed),renderer:debug?gl.getParameter(debug.UNMASKED_RENDERER_WEBGL):null,projectionUnchanged:true,originalSamples:4,originalVertices:samples.reduce((n,c)=>n+c.nativeWorldVertices.length,0)};
 }catch(error){
  return{passed:false,records,failure:String(error.stack||error),scope:'Partial isolated component fixture; no original pixel or live-scene claim.'};
 }finally{
  for(const ctx of contexts){ctx.display?.dispose();for(const draw of ctx.extra)draw.dispose();ctx.draw.dispose();ctx.scene.clear();}
  for(const resource of resources)resource.dispose();renderer.dispose();
 }
}
