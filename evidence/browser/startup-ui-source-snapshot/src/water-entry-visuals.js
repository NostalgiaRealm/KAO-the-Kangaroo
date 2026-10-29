import {createWeatherVisuals} from './weather-visuals.js';
/**4844c0 loads original particle/ripple in mode0;484600 supplies billboard
 * size/diffuse/angles. Native blend is the shared ONE+ONE particle pass. */
export function createWaterEntryVisuals(scene,options={}) {
  return createWeatherVisuals(scene,{...options,textures:{25:'/assets/images/particle/ripple.bmp.png'}});
}
