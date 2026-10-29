import {createWeatherVisuals} from './weather-visuals.js';
/** Original48fd70/490c40 choose quake/smoke1 and shared ONE+ONE boards. */
export function createGloveSmokeVisuals(scene,options={}){
  return createWeatherVisuals(scene,{...options,textures:{49:'/assets/images/particle/quake.bmp.png',51:'/assets/images/particle/smoke1.bmp.png'}});
}
