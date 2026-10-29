import * as THREE from 'three';

// Exact integer sample mapping from native 0x4946d0. The native constants
// are 6.283 (double), 0.004999999888241291 (float), and 0.25 (float).
export function distortWaterRGBA(source, output, descriptor, ticks) {
  if (!Number.isFinite(ticks) || ticks < 0) throw new RangeError('Expected nonnegative native clock ticks');
  const { width, height, amplitude, frequency, speed, scroll } = descriptor;
  if (descriptor.mode !== 1 || ![16,32,64,128,256].includes(width) || ![16,32,64,128,256].includes(height)) throw new TypeError('Unsupported procedural water descriptor');
  if (source.length !== width * height * 4 || output.length !== source.length || source === output) throw new TypeError('Expected distinct complete RGBA buffers');
  // The native scheduler changes pixels only every eight simulation ticks.
  const phaseTick = (Math.floor(ticks / 8) * 8) & 65535;
  const phase = Math.fround(speed * phaseTick * 0.004999999888241291);
  const scrollX = Math.fround(scroll[0] * phase * 0.25);
  const scrollY = Math.fround(scroll[1] * phase * 0.25);
  const shiftY = new Int32Array(width);
  for (let x=0; x<width; x++) shiftY[x] = Math.trunc(Math.sin((x+phase) * (frequency[0]*6.283/width)) * amplitude[1] + scrollY);
  for (let y=0; y<height; y++) {
    const shiftX = Math.trunc(Math.sin((y+phase) * (frequency[1]*6.283/height)) * amplitude[0] + scrollX);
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
export async function prepareProceduralTextures(descriptors, loadTexture, bindings) {
  const tracks = await Promise.all(descriptors.map(async (descriptor, index) => {
    const p = descriptor.procedural;
    if (!p?.supported || p.mode !== 1) return null;
    const original = await loadTexture(p.baseUrl);
    const canvas = document.createElement('canvas');canvas.width=p.width;canvas.height=p.height;
    const ctx=canvas.getContext('2d',{willReadFrequently:true});ctx.drawImage(original.image,0,0);
    const source=ctx.getImageData(0,0,p.width,p.height).data;
    const pixels=new Uint8Array(source.length);
    const texture=new THREE.DataTexture(pixels,p.width,p.height,THREE.RGBAFormat);
    texture.colorSpace=original.colorSpace;texture.flipY=true;
    texture.wrapS=original.wrapS;texture.wrapT=original.wrapT;
    texture.magFilter=original.magFilter;texture.minFilter=original.minFilter;
    texture.generateMipmaps=original.generateMipmaps;texture.anisotropy=original.anisotropy;
    for (const material of bindings[index] || []) material.map=texture;
    return {p,source,pixels,texture,last:-1};
  }));
  return {
    count:tracks.filter(Boolean).length,
    updateNativeTicks(ticks) {
      const frame=Math.floor(ticks/8);
      for (const t of tracks) {
        if (!t || t.last===frame) continue;
        distortWaterRGBA(t.source,t.pixels,t.p,ticks);t.texture.needsUpdate=true;t.last=frame;
      }
    },
    dispose(){for(const t of tracks) t?.texture.dispose();},
  };
}
