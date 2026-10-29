/** Particle26 at00484c10. Colour is encoded ARGB; charge is halved with
 * an unsigned integer shift before the sine ramps and size calculation. */
import{nativeMultiply as mul}from'./native-float.js';
export function nativeShieldAppearance(charge) {
  let phase=(Math.trunc(charge)>>>0)>>>1,red=0,blue=255,alpha;
  if(phase<360)alpha=Math.trunc(mul(Math.sin(mul(phase,.004361111111111112)),255));
  else if(phase<720){red=Math.trunc(mul(Math.sin(mul(phase%360,.004361111111111112)),255));blue=255-red;alpha=255;}
  else{phase=720;red=255;blue=0;alpha=255;}
  const scale=Math.fround(mul(phase,.00034722222222222224)+1);
  return {scale,rgba:[red,0,blue,alpha],light:{color:[Math.fround(red*4*scale),0,Math.fround(blue*4*scale)],radius:alpha===0?0:alpha+128}};
}
