import * as THREE from 'three';
import {createWeatherVisuals}from'./weather-visuals.js';
export const DENIS_SMOKE_TEXTURES={200:'/assets/images/particle/smoke1.bmp.png',201:'/assets/images/particle/snowbord.tga.png',202:'/assets/images/particle/smoke.bmp.alpha.png'};
/** Original4813d0 chooses texture/mixer from Param1. Modes0/1 are additive;
 * mode2 uses luminance alpha and ordinary source-alpha blending. */
export async function createDenisSmokeVisuals(scene,options={}){
 const renderer=await createWeatherVisuals(scene,{...options,textures:DENIS_SMOKE_TEXTURES});
 return {entries:renderer.entries,update(manager){const groups=new Map();for(const [id,g]of manager?.groups||[])groups.set(id,{...g,record:{...g.record,classId:200+g.record.param1}});renderer.update({groups,coordinateZ:manager?.coordinateZ??-1});
   for(const [id,e]of renderer.entries){if(manager.groups.get(id).record.param1===2&&!e.alphaSmoke){e.alphaSmoke=true;e.material.blendSrc=THREE.SrcAlphaFactor;e.material.blendDst=THREE.OneMinusSrcAlphaFactor;e.material.fog=true;e.material.needsUpdate=true;}}
  },dispose(){renderer.dispose();}};
}
