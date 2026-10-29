import {createWeatherVisuals} from './weather-visuals.js';
/** Native492d00 mode0 BMPs; both sprite initializers use additive blend1. */
export const ENEMY_PARTICLE_TEXTURES=Object.freeze({4:'/assets/images/particle/dziwna.bmp.png',8:'/assets/images/particle/star.bmp.png'});
export function createEnemyParticleVisuals(scene,options={}){return createWeatherVisuals(scene,{...options,textures:ENEMY_PARTICLE_TEXTURES});}
