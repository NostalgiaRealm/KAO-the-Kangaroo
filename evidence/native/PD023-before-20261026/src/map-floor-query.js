const f=Math.fround;

/** Only the prepared static-map producer retains the original polygon/plane.
 * A generic triangle, dynamic owner or incomplete record keeps its evaluator. */
export function hasNativeStaticMapFloor(part,triangleIndex){
  if(part.kind!=='static'||part.motionId!==undefined||!Number.isInteger(part.sourceOffset)||part.sourceOffset<0)return false;
  const face=part.faceIndices?.[triangleIndex],type=part.types?.[triangleIndex],plane=part.planes?.[triangleIndex];
  if(!Number.isInteger(face)||face<0||!Number.isInteger(type)||!Array.isArray(plane)||plane.length!==4||!plane.every(Number.isFinite))return false;
  const polygon=part.polygons?.[face],count=type&0x40?4:3;
  if(!Array.isArray(polygon)||polygon.length!==count)return false;
  if(!polygon.every(index=>Number.isInteger(index)&&index>=0&&index*3+2<part.positions.length&&[0,1,2].every(axis=>Number.isFinite(part.positions[index*3+axis]))))return false;
  const triangle=part.indices.slice(triangleIndex*3,triangleIndex*3+3);
  return triangle.length===3&&triangle.every(index=>polygon.includes(index));
}

/** Original00444990/00444b50 source edges and PC24 height. Prepared map
 * polygons reverse native order; this differs from ordinary proxy triangles.
 * Caller retains slope/type eligibility, query setup and competing-face rank. */
export function nativeMapFloorHeight(polygon,normal,distance,position,maximumY){
  const corners=normal.y<0?polygon:[...polygon].reverse();
  for(let i=0;i<corners.length;i++){
    const a=corners[i],b=corners[(i+1)%corners.length];
    const left=f(f(position.x-a.x)*f(-a.z-(-b.z)));
    const right=f(f(-position.z-(-a.z))*f(a.x-b.x));
    if(!(left<=right))return null;
  }
  const horizontal=f(f(normal.x*position.x)+f((-normal.z)*(-position.z)));
  const height=-f(f(horizontal+distance)/normal.y);
  return (polygon.length===4?height<maximumY:height<=maximumY)?height:null;
}
