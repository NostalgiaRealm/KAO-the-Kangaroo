import {createWeatherVisuals} from './weather-visuals.js';
export const AMBIENT_PARTICLE_TEXTURES={3:'/assets/images/particle/smoke.bmp.png',5:'/assets/images/particle/banka.bmp.png',6:'/assets/images/particle/okr2.bmp.png'};
/** Source3/5/6 use the same native4973e0 billboard geometry and additive
 * blend as weather; their own kernels supply rotations, diffuse and size. */
export function createAmbientParticleVisuals(scene,options={}){return createWeatherVisuals(scene,{...options,textures:AMBIENT_PARTICLE_TEXTURES});}
