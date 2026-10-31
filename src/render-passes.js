/**448d60 draws both world alpha passes, then sea, particle groups, hero/
 * character shadows and flares. World and particle tuples preserve source
 * submission order while all layers share one depth buffer and projection. */
export const NATIVE_RENDER_LAYERS={world:0,particles:1,sea:2,shadows:3};
/**004a3190: sky.type3/4 clears rows [0,row) to background.color1 and [row,H)
 * to background.color2 through renderer entry24 (rdx6f 10001e70, two Blt
 * colour fills). row=trunc(H*t/16384), t=(pitch+0x2000)&0xffff clamped: above
 * 0x8000 is 0, above0x4000 is0x4000. Other sky types use row=H (one colour).
 * Returns the top fraction, or null when the split does not apply. */
export function nativeBackgroundSplitFraction(skyType,pitch){
 if(skyType!==3&&skyType!==4||!Number.isFinite(pitch))return null;
 let t=(pitch+0x2000)&0xffff;if(t>0x8000)t=0;else if(t>0x4000)t=0x4000;
 return t/16384;
}
export function renderNativeScenePasses(renderer,scene,camera,{backgroundSplit=null,laterRoots=null}={}){
 const children=scene.children;
 const background=scene.background,mask=camera.layers.mask,autoClear=renderer.autoClear,autoReset=renderer.info?.autoReset,sceneMatrices=scene.matrixWorldAutoUpdate,cameraMatrices=camera.matrixWorldAutoUpdate;
 const split=backgroundSplit&&background?.isColor&&renderer.setScissor?backgroundSplit:null;
 const clearColor=split?renderer.getClearColor(new Color()):null,clearAlpha=split?renderer.getClearAlpha():1;
 try{
  if(autoReset){renderer.info.reset();renderer.info.autoReset=false;}
  if(split){
   const viewport=renderer.getViewport(new Vector4()),row=Math.trunc(viewport.w*split.fraction);
   renderer.setClearColor(background,1);renderer.clear(true,true,true);
   //Scissor y is from the bottom: the lower colour covers rows [row,H).
   if(row<viewport.w){renderer.setScissorTest(true);renderer.setScissor(viewport.x,viewport.y,viewport.z,viewport.w-row);renderer.setClearColor(split.lower,1);renderer.clear(true,false,false);renderer.setScissorTest(false);}
   scene.background=null;renderer.autoClear=false;
  }
  renderer.setTransparentSort?.(compareNativeWorldRenderItems);
  camera.layers.set(NATIVE_RENDER_LAYERS.world);renderer.render(scene,camera);
  // A Color background makes Three clear even when autoClear is false.
  scene.background=null;renderer.autoClear=false;
  //PD105: nothing moves between passes, so the first pass's matrix refresh holds.
  scene.matrixWorldAutoUpdate=false;camera.matrixWorldAutoUpdate=false;
  if(laterRoots)scene.children=laterRoots; //PD131
  for(const layer of[NATIVE_RENDER_LAYERS.sea,NATIVE_RENDER_LAYERS.particles,NATIVE_RENDER_LAYERS.shadows]){
   renderer.setTransparentSort?.(layer===NATIVE_RENDER_LAYERS.particles?compareNativeParticleRenderItems:null);
   camera.layers.set(layer);renderer.render(scene,camera);
  }
 }finally{if(split){renderer.setScissorTest(false);renderer.setClearColor(clearColor,clearAlpha);}renderer.setTransparentSort?.(null);scene.background=background;camera.layers.mask=mask;renderer.autoClear=autoClear;scene.children=children;scene.matrixWorldAutoUpdate=sceneMatrices;camera.matrixWorldAutoUpdate=cameraMatrices;if(renderer.info)renderer.info.autoReset=autoReset;}
}
import {Color,Vector4} from 'three';
import {compareNativeParticleRenderItems} from './particle-render-order.js';
import {compareNativeWorldRenderItems} from './world-render-order.js';
