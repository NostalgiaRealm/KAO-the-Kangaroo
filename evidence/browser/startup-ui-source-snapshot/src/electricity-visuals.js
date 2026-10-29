import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import { applyNativeColorModulation } from './model-lighting.js';

export const ELECTRICITY_TEXTURE = '/assets/images/particle/cross/ring1.bmp.png';
const f = Math.fround;
const sub = (a,b) => a.map((v,i) => f(v-b[i]));
const cross = (a,b) => [f(a[1]*b[2]-a[2]*b[1]),f(a[2]*b[0]-a[0]*b[2]),f(a[0]*b[1]-a[1]*b[0])];
const normalize = a => { const length = Math.hypot(...a); return length > 0 ? a.map(v => f(v/length)) : a; };
const nativePoint = (p,z) => [p.x ?? p[0],p.y ?? p[1],(p.z ?? p[2])*z].map(f);

/** 0047d6f0: two world-space ribbons, the second perpendicular to the first.
 * Native repeated float32 additions, endpoint narrowing and degenerate
 * vertical beams are retained. Inputs/output use prepared map coordinates. */
export function nativeElectricityVertices(origin, target, segments, jitterY, jitterWidth, { coordinateZ = -1, output } = {}) {
  if (!Number.isInteger(segments) || segments < 1 || segments > 63) throw new RangeError('Electricity needs 1..63 source segments');
  if (jitterY.length < segments+1 || jitterWidth.length < segments+1) throw new RangeError('Electricity jitter buffers are too short');
  output ||= new Float32Array((segments+1)*12);
  if (output.length !== (segments+1)*12) throw new RangeError('Electricity vertex buffer has the wrong length');
  const z = coordinateZ === -1 ? -1 : 1, current = nativePoint(origin,z), end = nativePoint(target,z);
  const inverse = f(1/segments), delta = end.map((v,i) => f((v-current[i])*inverse));
  const next = current.map((v,i) => f(v+delta[i])), second = (segments+1)*6;
  const write = (offset,p) => { output[offset]=p[0]; output[offset+1]=p[1]; output[offset+2]=p[2]*z; };
  for (let i=0;i<=segments;i++) {
    const midpoint = current.map((v,k) => f((v+next[k])*.5)); midpoint[1]=f(midpoint[1]+1);
    const lateral = normalize(cross(sub(midpoint,current),sub(next,current)));
    const width = f(jitterWidth[i]+16), endpoint = i===0 || i===segments;
    // The first ribbon discards its computed Y normal even after normalization.
    const side = [f(lateral[0]*width),0,f(lateral[2]*width)];
    if(endpoint) { side[0]=f(side[0]*f(.3)); side[2]=f(side[2]*f(.3)); }
    const a = current.map((v,k) => f(v+side[k])), b = current.map((v,k) => f(v-side[k]));
    if(!endpoint) a[1]=b[1]=f(current[1]+jitterY[i]);
    write(i*6,a); write(i*6+3,b);
    const vertical = normalize(cross(sub(a,next),sub(b,next))).map(v => f(v*width));
    if(endpoint) for(let k=0;k<3;k++) vertical[k]=f(vertical[k]*f(.3));
    const c = current.map((v,k) => f(v+vertical[k])), d = current.map((v,k) => f(v-vertical[k]));
    if(!endpoint) { c[1]=f(c[1]+jitterY[i]); d[1]=f(d[1]+jitterY[i]); }
    write(second+i*6,c); write(second+i*6+3,d);
    for(let k=0;k<3;k++) { current[k]=f(current[k]+delta[k]); next[k]=f(next[k]+delta[k]); }
  }
  return output;
}

/** 0047d430/004968c0 store separate UV bytes for every triangle corner.
 * UV table 00522154 maps byte255 to255/256; each segment repeats the image. */
export function nativeElectricityTopology(segments) {
  const sourceIndices = [], uvs = [], uvMax = 255/256;
  for(let ribbon=0;ribbon<2;ribbon++) for(let i=0;i<segments;i++) {
    const base = ribbon*2*(segments+1)+i*2;
    // Reverse for prepared Z reflection. Native face flag1 is double sided.
    sourceIndices.push(base,base+1,base+2, base+2,base+1,base+3);
    uvs.push(0,1, 0,1-uvMax, uvMax,1, uvMax,1, 0,1-uvMax, uvMax,1-uvMax);
  }
  return { sourceIndices:new Uint16Array(sourceIndices),uvs:new Float32Array(uvs) };
}

export function nativeElectricityColor(color) {
  const rgb = (color >>> 0) === 0xffffff ? 0x646eff : color & 0xffffff;
  return [(rgb>>>16)/255,((rgb>>>8)&255)/255,(rgb&255)/255,100/255];
}

/** rdx6f state5=1 is ONE+ONE additive, not source-alpha additive.
 * 00496e50 disables Z writes; 00497900 preserves depth testing and draws
 * each flagged double-sided triangle once. The renderer owns no RNG. */
export async function createElectricityVisuals(scene, { signal } = {}) {
  const map = await scene.texture(ELECTRICITY_TEXTURE); signal?.throwIfAborted();
  const entries = new Map();
  function make(beam) {
    const topology=nativeElectricityTopology(beam.segments), raw=new Float32Array((beam.segments+1)*12);
    const geometry=scene.own(new THREE.BufferGeometry()), positions=new Float32Array(topology.sourceIndices.length*3);
    geometry.setAttribute('position',new THREE.BufferAttribute(positions,3).setUsage(THREE.DynamicDrawUsage));
    geometry.setAttribute('uv',new THREE.BufferAttribute(topology.uvs,2));
    const colors=new Float32Array(positions.length); geometry.setAttribute('color',new THREE.BufferAttribute(colors,3));
    const material=scene.own(new THREE.MeshBasicMaterial({map,vertexColors:true,transparent:true,opacity:100/255,
      depthTest:true,depthWrite:false,side:THREE.DoubleSide,blending:THREE.CustomBlending,
      blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:false,toneMapped:false}));
    material.forceSinglePass=true; applyNativeColorModulation(material);
    const mesh=new THREE.Mesh(geometry,material); mesh.name=`electricity-${beam.id}`; mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);
    return {mesh,geometry,material,topology,raw,positions,colors,segments:beam.segments,color:null};
  }
  function remove(id) { const e=entries.get(id); if(!e)return; e.mesh.removeFromParent(); e.geometry.dispose(); e.material.dispose(); scene.resources?.delete(e.geometry);scene.resources?.delete(e.material);entries.delete(id); }
  return {
    entries,
    update(beams,jitterY,jitterWidth) {
      const seen=new Set();
      for(const beam of beams) {
        seen.add(beam.id); let entry=entries.get(beam.id);
        if(entry && entry.segments!==beam.segments) {remove(beam.id);entry=null;}
        if(!entry) {entry=make(beam);entries.set(beam.id,entry);}
        if(beam.renderSlot!==undefined)setNativeParticleRenderOrder(entry.mesh,beam.renderSlot,'indexed');
        entry.mesh.visible=beam.active!==false&&beam.renderVisible!==false; if(!entry.mesh.visible)continue;
        nativeElectricityVertices(beam.renderOrigin||beam.origin,beam.renderTarget||beam.target,beam.segments,jitterY,jitterWidth,{output:entry.raw});
        for(let i=0;i<entry.topology.sourceIndices.length;i++) {
          const src=entry.topology.sourceIndices[i]*3; entry.positions.set(entry.raw.subarray(src,src+3),i*3);
        }
        entry.geometry.getAttribute('position').needsUpdate=true; entry.geometry.computeBoundingSphere();
        if(entry.color!==beam.color) {
          const color=nativeElectricityColor(beam.color);
          for(let i=0;i<entry.colors.length;i+=3)entry.colors.set(color.slice(0,3),i);
          entry.geometry.getAttribute('color').needsUpdate=true; entry.color=beam.color;
        }
      }
      for(const id of entries.keys())if(!seen.has(id))remove(id);
    },
    dispose(){for(const id of entries.keys())remove(id);},
  };
}
