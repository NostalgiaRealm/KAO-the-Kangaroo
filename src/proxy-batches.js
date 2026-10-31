import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
import {NATIVE_PROXY_WORLD_DEFINE} from './proxy-display.js';

const stateKey=(m,pass,color)=>`${m.map?.id}|${m.side}|${m.alphaTest}|${m.fog}|${m.depthWrite}|${m.depthFunc}|${m.vertexColors}|${pass}|${color}`;

/** PD140: one state's proxies as one mesh. Vertices are those NativeProxyDisplay already
 * computed in world space, so the mesh has an identity matrix, as that draw's own
 * view-only projection does. Opaque draws with depth do not depend on their order. */
class ProxyBatch {
  constructor(scene,sample,order,mask){
    this.members=[];this.layout=new Map();this.capacity=0;this.indexCapacity=0;this.scene=scene;
    this.geometry=scene.own(new THREE.BufferGeometry());
    const material=scene.own(applyNativeColorModulation(sample.clone()));
    if(material.defines&&NATIVE_PROXY_WORLD_DEFINE in material.defines){material.defines={...material.defines};delete material.defines[NATIVE_PROXY_WORLD_DEFINE];}
    this.mesh=new THREE.Mesh(this.geometry,material);this.mesh.frustumCulled=false;this.mesh.matrixAutoUpdate=false;this.mesh.name='proxy-batch';
    this.mesh.layers.mask=mask;this.mesh.userData.nativeWorldOrder=order;this.mesh.renderOrder=sample.nativeRenderOrder??0;
    scene.scene.add(this.mesh);this.mesh.updateWorldMatrix(true,false);
  }
  reserve(vertices,indices,hasColor){
    if(vertices>this.capacity){
      this.capacity=Math.ceil(vertices*1.5);this.geometry.dispose();
      this.position=new THREE.BufferAttribute(new Float32Array(this.capacity*3),3).setUsage(THREE.DynamicDrawUsage);this.geometry.setAttribute('position',this.position);
      this.uv=new THREE.BufferAttribute(new Float32Array(this.capacity*2),2);this.geometry.setAttribute('uv',this.uv);
      if(hasColor){this.color=new THREE.BufferAttribute(new Float32Array(this.capacity*3),3);this.geometry.setAttribute('color',this.color);}
      this.forceCopy=true;
    }
    if(indices>this.indexCapacity){this.indexCapacity=Math.ceil(indices*1.5);this.index=new THREE.BufferAttribute(new Uint32Array(this.indexCapacity),1);this.geometry.setIndex(this.index);}
  }
  layOut(){
    const displays=new Map();let vertices=0,indices=0;
    for(const {display,entry} of this.members){if(!displays.has(display)){displays.set(display,{base:vertices,positionVersion:-1,colorVersion:-1,uvVersion:-1,colorAttribute:null,uvAttribute:null});vertices+=display.attribute.count;}indices+=entry.group.count;}
    const hasColor=this.mesh.material.vertexColors;
    this.reserve(vertices,indices,hasColor);this.layout=displays;
    let written=0;const output=this.index.array;
    for(const {display,entry} of this.members){
      const base=displays.get(display).base,source=entry.geometry.index.array,start=entry.group.start,count=entry.group.count;
      for(let i=0;i<count;i++)output[written++]=source[start+i]+base;
    }
    this.index.needsUpdate=true;this.geometry.setDrawRange(0,written);
  }
  /** The members' current vertices, uvs and colours; only what changed is copied. */
  copy(changedLayout){
    let position=false,uv=false,color=false;const hasColor=this.mesh.material.vertexColors,force=changedLayout||this.forceCopy;this.forceCopy=false;
    for(const [display,slot] of this.layout){
      const source=display.attribute;
      if(force||slot.positionVersion!==source.version){slot.positionVersion=source.version;this.position.array.set(source.array,slot.base*3);position=true;}
      const geometry=display.mesh.geometry,sourceUv=geometry.getAttribute('uv');
      if(sourceUv&&(force||slot.uvAttribute!==sourceUv||slot.uvVersion!==sourceUv.version)){slot.uvAttribute=sourceUv;slot.uvVersion=sourceUv.version;this.uv.array.set(sourceUv.array,slot.base*2);uv=true;}
      if(hasColor){const sourceColor=geometry.getAttribute('color');
       if(force||slot.colorAttribute!==sourceColor||slot.colorVersion!==sourceColor.version){slot.colorAttribute=sourceColor;slot.colorVersion=sourceColor.version;
        const step=sourceColor.itemSize,input=sourceColor.array,out=this.color.array;for(let i=0,n=sourceColor.count;i<n;i++){const o=(slot.base+i)*3,p=i*step;out[o]=input[p];out[o+1]=input[p+1];out[o+2]=input[p+2];}color=true;}}
    }
    if(position)this.position.needsUpdate=true;if(uv)this.uv.needsUpdate=true;if(color)this.color.needsUpdate=true;
  }
}

export class NativeProxyBatches {
  constructor(scene){this.scene=scene;this.batches=new Map();this.frame=0;}
  /** Call after display and world preparation. Batched views join `hidden` (mesh, mask pairs) for this frame's render. */
  update(displays,hidden){
    const frame=++this.frame,members=[];
    for(const batch of this.batches.values()){batch.previous=batch.members;batch.members=[];}
    for(const display of displays){
     const mesh=display.mesh;if(mesh.userData.nativeCulled||!display.active||!mesh.visible)continue;
     let separate=false; //PD142: a view group with nothing left to draw leaves the frame's walks.
     for(const entry of display.draw?.views||[]){
      const view=entry.mesh,material=entry.material;if(!view.visible)continue;
      if(entry.worldRepeats?.some(repeat=>repeat.visible)){separate=true;continue;}
      if(material.blending!==THREE.NoBlending||material.opacity!==1||!view.userData.nativeWorldOrder||(material.vertexColors&&!mesh.geometry.getAttribute('color'))){separate=true;continue;}
      if(material.side!==THREE.DoubleSide&&view.matrixWorld.determinant()<0){separate=true;continue;}
      const order=view.userData.nativeWorldOrder,key=stateKey(material,order.pass,view.layers.mask);let batch=this.batches.get(key);
      if(!batch){material.nativeRenderOrder=view.renderOrder;batch=new ProxyBatch(this.scene,material,order,view.layers.mask);batch.previous=[];this.batches.set(key,batch);}
      batch.members.push({display,entry});members.push(view);
     }
     if(separate){for(const view of members){hidden.push(view,view.layers.mask);view.layers.mask=0;}}else if(display.draw)display.draw.object.visible=false;
     members.length=0;
    }
    for(const batch of this.batches.values()){
      const same=batch.previous.length===batch.members.length&&batch.members.every((member,i)=>member.entry===batch.previous[i].entry);
      batch.mesh.visible=batch.members.length>0;if(!batch.mesh.visible)continue;
      if(!same)batch.layOut();
      batch.copy(!same);
    }
    return frame;
  }
}
