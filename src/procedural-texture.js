import * as THREE from 'three';
import {NativeProceduralResources} from './game/procedural-resources.js';
const f=Math.fround;

// Exact integer sample mapping from native 0x4946d0. The native constants
// are 6.283 (double), 0.004999999888241291 (float), and 0.25 (float).
export function distortWaterRGBA(source, output, descriptor, ticks, {exactPhase=false}={}) {
  if (!Number.isFinite(ticks) || ticks < 0) throw new RangeError('Expected nonnegative native clock ticks');
  const { width, height, amplitude, frequency, speed, scroll } = descriptor;
  if (descriptor.mode !== 1 || ![16,32,64,128,256].includes(width) || ![16,32,64,128,256].includes(height)) throw new TypeError('Unsupported procedural water descriptor');
  if (source.length !== width * height * 4 || output.length !== source.length || source === output) throw new TypeError('Expected distinct complete RGBA buffers');
  // The session scheduler supplies an exact sampled phase. The legacy tick
  // helper remains useful for standalone consumers starting at phase zero.
  const phaseTick = (exactPhase ? Math.trunc(ticks) : Math.floor(ticks / 8) * 8) & 65535;
  //4946d0 uses signed IMUL, then rounds arithmetic at gameplay PC24. FSIN
  //retains extended precision until the following multiply; do not round it.
  const phase = f(Math.imul(speed,phaseTick) * 0.004999999888241291);
  const scrollX = f(f(scroll[0] * phase) * 0.25);
  const scrollY = f(f(scroll[1] * phase) * 0.25);
  const frequencyY=f(f(frequency[0]*6.283)/width),frequencyX=f(f(frequency[1]*6.283)/height);
  const shiftY = new Int32Array(width);
  for (let x=0; x<width; x++) shiftY[x] = Math.trunc(f(f(Math.sin(f(f(x+phase)*frequencyY))*amplitude[1])+scrollY));
  for (let y=0; y<height; y++) {
    const shiftX = Math.trunc(f(f(Math.sin(f(f(y+phase)*frequencyX))*amplitude[0])+scrollX));
    for (let x=0; x<width; x++) {
      const src = (((y+shiftY[x]) & (height-1))*width + ((x+shiftX) & (width-1))) * 4;
      const dst = (y*width+x)*4;
      output[dst]=source[src];output[dst+1]=source[src+1];output[dst+2]=source[src+2];output[dst+3]=source[src+3];
    }
  }
  return output;
}

// Uses the same per-texture material bindings and texture cache as .at tracks.
// dispose() owns only generated DataTextures; source PNGs belong to the scene.
export const nativeProceduralResourceName=descriptor=>String(descriptor.source||descriptor.baseUrl).replaceAll('\\','/').split('/').at(-1).replace(/\.pt(?:\.base\.png)?$/i,'').toLowerCase();
const descriptorIdentity=p=>JSON.stringify([p.mode,p.width,p.height,p.amplitude,p.frequency,p.speed,p.scroll]);
async function loadProceduralSource(p,loadTexture){
  const original=await loadTexture(p.baseUrl);
  const canvas=document.createElement('canvas');canvas.width=p.width;canvas.height=p.height;
  const ctx=canvas.getContext('2d',{willReadFrequently:true});ctx.drawImage(original.image,0,0);
  return {original,source:ctx.getImageData(0,0,p.width,p.height).data};
}
function generatedTexture(original,pixels,p){
  const texture=new THREE.DataTexture(pixels,p.width,p.height,THREE.RGBAFormat);
  texture.colorSpace=original.colorSpace;texture.flipY=true;
  texture.wrapS=original.wrapS;texture.wrapT=original.wrapT;
  texture.magFilter=original.magFilter;texture.minFilter=original.minFilter;
  texture.generateMipmaps=original.generateMipmaps;texture.anisotropy=original.anisotropy;
  texture.userData.nativeTextureBytes=original.userData.nativeTextureBytes===true;
  return texture;
}
/** One native resource lifetime, including every preloaded film shot. Scene
 * bindings do not own these textures; only collection teardown releases them. */
export class NativeProceduralTextureCollection {
  constructor({getPhase=()=>0,loadSource=loadProceduralSource}={}){this.getPhase=getPhase;this.loadSource=loadSource;this.state=new NativeProceduralResources();this.resources=new Map();this.disposed=false;}
  acquire(p,loadTexture){
    if(this.disposed)throw new Error('Procedural resource collection is disposed');
    const name=nativeProceduralResourceName(p),identity=descriptorIdentity(p),existing=this.resources.get(name);
    if(existing){if(existing.identity!==identity)throw new Error(`Conflicting original procedural resource ${name}`);return existing.promise;}
    const record={name,identity,p};this.resources.set(name,record);
    record.promise=(async()=>{
      const {original,source}=await this.loadSource(p,loadTexture);
      if(this.disposed)throw new Error('Procedural resource collection disposed during loading');
      const pixels=new Uint8Array(source.length),phase=this.getPhase()&65535;
      // Eight494050 mode1 warm calls are identical at the unchanged phase.
      distortWaterRGBA(source,pixels,p,phase,{exactPhase:true});
      const texture=generatedTexture(original,pixels,p);texture.needsUpdate=true;
      const state=this.state.acquire(name,phase);
      Object.assign(record,{source,pixels,state,texture});return record;
    })().catch(error=>{if(this.resources.get(name)===record)this.resources.delete(name);throw error;});
    return record.promise;
  }
  advance(clock){if(!this.disposed)this.state.advance(clock);}
  activate(name){if(!this.disposed)this.state.activate(name);}
  beforeRender(){
    if(this.disposed)return;
    for(const state of this.state.publish()){
      const resource=this.resources.get(state.name);
      distortWaterRGBA(resource.source,resource.pixels,resource.p,state.uploadedPhase,{exactPhase:true});resource.texture.needsUpdate=true;
    }
  }
  capture(){return this.state.capture();}
  dispose(){if(this.disposed)return;this.disposed=true;for(const resource of this.resources.values())resource.texture?.dispose();this.resources.clear();this.state.clear();}
}

export async function prepareProceduralTextures(descriptors, loadTexture, bindings,{collection}={}) {
  if(collection){
    const resources=await Promise.all(descriptors.map(async(descriptor,index)=>{
      const p=descriptor.procedural;if(!p?.supported||p.mode!==1)return null;
      const resource=await collection.acquire(p,loadTexture);for(const material of bindings[index]||[])material.map=resource.texture;return resource;
    }));
    let disposed=false;
    return {count:resources.filter(Boolean).length,activate(index){const resource=resources[index];if(!disposed&&resource)collection.activate(resource.name);},dispose(){disposed=true;}};
  }
  const tracks = await Promise.all(descriptors.map(async (descriptor, index) => {
    const p = descriptor.procedural;
    if (!p?.supported || p.mode !== 1) return null;
    const {original,source}=await loadProceduralSource(p,loadTexture);
    const pixels=new Uint8Array(source.length);
    const texture=generatedTexture(original,pixels,p);
    for (const material of bindings[index] || []) material.map=texture;
    return {p,source,pixels,texture,last:-1};
  }));
  function updateNativePhase(phase) {
      if(!Number.isFinite(phase)||phase<0)throw new RangeError('Expected nonnegative native procedural phase');
      phase=Math.trunc(phase)&65535;
      for (const t of tracks) {
        if (!t || t.last===phase) continue;
        distortWaterRGBA(t.source,t.pixels,t.p,phase,{exactPhase:true});t.texture.needsUpdate=true;t.last=phase;
      }
  }
  return {
    count:tracks.filter(Boolean).length,
    updateNativePhase,
    updateNativeTicks(ticks){updateNativePhase(Math.floor(ticks/8)*8);},
    dispose(){for(const t of tracks) t?.texture.dispose();},
  };
}
