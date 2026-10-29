/** 004479d0, the original resize used for every full-screen 2D picture: the
 * Titus/X-Ray/scr images (004538e0), loading screens (00451ed0) and the world
 * map art (004ad790). Source positions are x*(srcW-1)/dstW at PC24, so even a
 * same-size copy is resampled. Weights are truncated to 1/1024 and each channel
 * is ((row1[i0]*w0+row1[i1]*w1)*wy1+(row0[i0]*w0+row0[i1]*w1)*wy0)>>20; the
 * packed-register masks in the listing only separate the three channels. */
const f=Math.fround;
function axis(source,target){
 const table=new Int32Array(target*4),scale=source-1;
 for(let i=0;i<target;i++){
  const position=f(f(i*scale)/target),low=Math.trunc(position),fraction=f(position-low);
  table[i*4]=low;table[i*4+1]=low+1>=source?source-1:low+1;
  table[i*4+2]=Math.trunc(f(f(1-fraction)*1024));table[i*4+3]=Math.trunc(f(fraction*1024));
 }
 return table;
}
/** RGBA in, RGBA out (alpha 255). */
export function nativeRescale(source,sourceWidth,sourceHeight,width,height){
 const out=new Uint8ClampedArray(width*height*4),xs=axis(sourceWidth,width),ys=axis(sourceHeight,height);
 for(let y=0;y<height;y++){
  const row0=ys[y*4]*sourceWidth*4,row1=ys[y*4+1]*sourceWidth*4,wy0=ys[y*4+2],wy1=ys[y*4+3];
  for(let x=0;x<width;x++){
   const a=xs[x*4]*4,b=xs[x*4+1]*4,w0=xs[x*4+2],w1=xs[x*4+3],o=(y*width+x)*4;
   for(let c=0;c<3;c++)out[o+c]=(((source[row1+a+c]*w0+source[row1+b+c]*w1)*wy1+(source[row0+a+c]*w0+source[row0+b+c]*w1)*wy0)>>>20)&255;
   out[o+3]=255;
  }
 }
 return out;
}
/** Decodes an image at its own size and resizes it with nativeRescale. */
export function nativeRescaleImage(image,width=640,height=480){
 const canvas=document.createElement('canvas');canvas.width=image.naturalWidth;canvas.height=image.naturalHeight;
 const c=canvas.getContext('2d',{willReadFrequently:true});c.drawImage(image,0,0);
 return new ImageData(nativeRescale(c.getImageData(0,0,canvas.width,canvas.height).data,canvas.width,canvas.height,width,height),width,height);
}
