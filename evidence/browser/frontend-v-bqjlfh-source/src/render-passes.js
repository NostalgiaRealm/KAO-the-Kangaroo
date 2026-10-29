/**448d60 draws both world alpha passes, then sea, particle groups, hero/
 * character shadows and flares. World and particle tuples preserve source
 * submission order while all layers share one depth buffer and projection. */
export const NATIVE_RENDER_LAYERS={world:0,particles:1,sea:2,shadows:3};
export function renderNativeScenePasses(renderer,scene,camera){
 const background=scene.background,mask=camera.layers.mask,autoClear=renderer.autoClear,autoReset=renderer.info?.autoReset;
 try{
  if(autoReset){renderer.info.reset();renderer.info.autoReset=false;}
  renderer.setTransparentSort?.(compareNativeWorldRenderItems);
  camera.layers.set(NATIVE_RENDER_LAYERS.world);renderer.render(scene,camera);
  // A Color background makes Three clear even when autoClear is false.
  scene.background=null;renderer.autoClear=false;
  for(const layer of[NATIVE_RENDER_LAYERS.sea,NATIVE_RENDER_LAYERS.particles,NATIVE_RENDER_LAYERS.shadows]){
   renderer.setTransparentSort?.(layer===NATIVE_RENDER_LAYERS.particles?compareNativeParticleRenderItems:null);
   camera.layers.set(layer);renderer.render(scene,camera);
  }
 }finally{renderer.setTransparentSort?.(null);scene.background=background;camera.layers.mask=mask;renderer.autoClear=autoClear;if(renderer.info)renderer.info.autoReset=autoReset;}
}
import {compareNativeParticleRenderItems} from './particle-render-order.js';
import {compareNativeWorldRenderItems} from './world-render-order.js';
