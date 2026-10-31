import*as THREE from'three';
import{nativeCharacterShadowPositions,nativeCharacterShadowState,nativeCharacterShadowAlpha}from'./game/character-shadow.js';
import{nativeParticleBoundsVisible,nativeParticleViewFromPreparedMatrix,nativeParticlePlanes,adaptedParticlePlanes}from'./particle-visibility.js';
import{NATIVE_RENDER_LAYERS}from'./render-passes.js';

const f=Math.fround;
/** Native414840/4142f0 command order and loader40fb60 alpha override. */
export function characterShadowCommands(data){
 const commands=[];let first=0;
 for(const command of data.commands){const n=command.vertices.length,count=Math.max(0,n-2)*3;
  commands.push({first,count,alpha:data.modelFlags&2?command.alpha:255,doubleSided:Boolean((data.modelFlags&1)||command.doubleSided)});first+=count;
 }
 return commands;
}
function material({texture,side=THREE.DoubleSide,stencil=false}){
 const m=new THREE.MeshBasicMaterial({map:texture??null,color:0,side,transparent:true,depthTest:true,depthWrite:stencil,depthFunc:THREE.LessDepth,fog:true,toneMapped:false});
 m.forceSinglePass=true;
 if(stencil){m.stencilWrite=true;m.stencilRef=1;m.stencilFuncMask=1;m.stencilFunc=THREE.GreaterStencilFunc;m.stencilFail=THREE.KeepStencilOp;m.stencilZFail=THREE.KeepStencilOp;m.stencilZPass=THREE.ReplaceStencilOp;}
 return m;
}
function currentBounds(entry,state){
 const {data}=entry.object,v=state.visualState;
 const motion=v&&data.motions?.find(m=>m.name===(v.source??v.sourceAnimation));
 return motion?.frameBoundsRaw?.[Math.floor(v.sourceFrame)%motion.frameCount]||data.boundBoxRaw;
}

/**43c400 runs once per rendered frame, after particles/hero shadow. It has no
 * simulation clock, random draw, archive state or delayed floor retry. */
export async function createNativeCharacterShadows(scene,{signal,floorAt}={}){
 const texture=await scene.texture(scene.manifest.shadowTextures?.hero?.url||'/assets/images/misc/shadow/denis8b.tga.alpha.png');
 signal?.throwIfAborted();if(scene.disposed)throw new Error('Character shadow owner disposed while loading');
 const object=new THREE.Group(),entries=new Map(),view=new THREE.Matrix4();let disposed=false;
 const result={object,entries,
  register(id,source,{type=0,size=24,getState}={}){
   if(entries.has(id))throw new Error(`Duplicate character shadow ${id}`);
   if(![1,2,3,4].includes(type))return null;
   const model=type===2||type===3,geometry=new THREE.BufferGeometry(),materials=[],commands=model?characterShadowCommands(source.data):[{first:0,count:6,alpha:255,doubleSided:true}];
   const count=model?source.data.mesh.sourceIndices.length:4;
   geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(count*3),3));
   geometry.setIndex(model?source.data.mesh.indices:[0,1,2,0,2,3]);
   if(type===1)geometry.setAttribute('uv',new THREE.Float32BufferAttribute([0,1,0,0,1,0,1,1],2));
   const cache=new Map();
   for(const command of commands){const key=`${command.alpha}:${command.doubleSided}`;let index=cache.get(key);
    if(index===undefined){index=materials.length;cache.set(key,index);materials.push(material({texture:type===1?texture:null,side:command.doubleSided?THREE.DoubleSide:THREE.FrontSide,stencil:model}));}
    command.material=index;
    //PD139: consecutive commands with one material are one draw of the same triangles in the same order.
    const last=geometry.groups.at(-1);if(last&&last.materialIndex===index&&last.start+last.count===command.first)last.count+=command.count;else geometry.addGroup(command.first,command.count,index);
   }
   const mesh=new THREE.Mesh(geometry,materials);mesh.visible=false;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.shadows);mesh.renderOrder=100+entries.size;object.add(mesh);
   const entry={object:source,type,size,getState,mesh,commands,materials};entries.set(id,entry);return entry;
  },
  update(){
   if(disposed)return;
   //4175a0 type2/3 turns depth writes on without restoring them; subsequent
   //character square shadows inherit that state. Hero's preceding pass starts
   //with writes disabled. Keep registration order equal to character order.
   let depthWrite=false;
   scene.camera?.updateWorldMatrix(true,false);
   for(const entry of entries.values()){
    const source=entry.object.mesh,state=entry.getState?.()||{},alpha=state.alpha??Math.round((Array.isArray(source.material)?source.material[0]:source.material).opacity*255);
    source.updateWorldMatrix(true,false);
    const position=source.getWorldPosition(new THREE.Vector3()),nativePosition=[f(position.x),f(position.y),f(-position.z)];
    let rendered=state.rendered!==false;
    const bounds=currentBounds(entry,state);
    if(rendered&&scene.camera&&bounds){
     view.multiplyMatrices(scene.camera.matrixWorldInverse,source.matrixWorld);
     const planes=adaptedParticlePlanes(nativeParticlePlanes(Math.trunc((scene.referenceFov||0)*65536/360)),scene.camera.aspect);
     rendered=nativeParticleBoundsVisible({min:bounds.slice(0,3),max:bounds.slice(3,6)},nativeParticleViewFromPreparedMatrix(view),{planes,farClip:scene.camera.far});
    }
    const result=nativeCharacterShadowState({position,enabled:state.enabled??source.visible,removed:state.removed,alpha,rendered},floorAt??((p,options)=>scene.collisionWorld?.floorAt(p,options)));
    entry.mesh.visible=false;entry.state=result;
    if(!result.visible)continue;
    const p=result.hit.plane;if(!p)throw new Error('Character shadow floor query needs its original plane');
    const plane=[p[0],p[1],-p[2],p[3]],vertices=[];
    if(entry.type===2||entry.type===3){const posed=entry.object.animation?.vertices||entry.object.data.mesh.sourcePositions,e=source.matrixWorld.elements;
     for(let i=0;i<posed.length;i+=3){const x=posed[i],y=posed[i+1],z=posed[i+2];vertices.push([f(e[0]*x+e[4]*y+e[8]*z+e[12]),f(e[1]*x+e[5]*y+e[9]*z+e[13]),f(-(e[2]*x+e[6]*y+e[10]*z+e[14]))]);}
    }
    const projected=nativeCharacterShadowPositions({type:entry.type,position:nativePosition,plane,vertices,size:entry.size});
    if(!projected)continue;
    const model=entry.type===2||entry.type===3;if(model)depthWrite=true;
    const a=entry.mesh.geometry.getAttribute('position'),indices=model?entry.object.data.mesh.sourceIndices:[0,1,2,3];
    for(let i=0;i<indices.length;i++){const v=projected[indices[i]];a.setXYZ(i,v[0],v[1],-v[2]);}a.needsUpdate=true;
    const opacity=nativeCharacterShadowAlpha(entry.type,result.effectiveAlpha);
    for(const command of entry.commands){const m=entry.materials[command.material];m.opacity=Math.trunc(opacity*command.alpha/255)/255;m.depthWrite=depthWrite;}
    entry.mesh.visible=true;
   }
  },
  dispose(){if(disposed)return;disposed=true;object.removeFromParent();for(const entry of entries.values()){entry.mesh.geometry.dispose();for(const m of entry.materials)m.dispose();}entries.clear();}
 };
 try{
  for(const actor of scene.enemies?.actors||[]){const source=scene.enemyRenderers.get(actor.sourceIndex);if(!source)continue;
   result.register(`enemy:${actor.index}`,source,{type:actor.specialType===5?4:Number(actor.config.enemyshadow??0),size:actor.specialType===5?128:Math.trunc(Number(actor.config.shadowsize??24)),getState:()=>({visualState:actor.visualState})});
  }
  scene.scene.add(object);return result;
 }catch(error){result.dispose();throw error;}
}
