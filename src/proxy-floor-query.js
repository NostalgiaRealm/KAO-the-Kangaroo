const f=Math.fround;

/** Original00444990 per-face floor arithmetic. Caller retains type/slope
 * admission and competing-face ranking. Only ordinary proxy triangles use
 * this helper; prepared Z is reflected into the original source coordinates. */
export function nativeProxyFloorHeight(triangle,normal,distance,position,maximumY){
  const corners=normal.y<0?[triangle.b,triangle.c,triangle.a]:[triangle.a,triangle.c,triangle.b];
  for(let i=0;i<3;i++){
    const a=corners[i],b=corners[(i+1)%3];
    const left=f(f(position.x-a.x)*f(-a.z-(-b.z)));
    const right=f(f(-position.z-(-a.z))*f(a.x-b.x));
    if(!(left<=right))return null;
  }
  const horizontal=f(f(normal.x*position.x)+f((-normal.z)*(-position.z)));
  const height=-f(f(horizontal+distance)/normal.y);
  return height<=maximumY?height:null;
}
