const f=Math.fround;

/** Original004acaf5..004acbd9 ordinary proxy plane refresh at PC24.
 * Inputs are prepared A,B,C world corners. The source uses native A,C,B;
 * reflect Z around its operations, then return prepared normal and distance.
 * Vehicle planes and static map source planes have different owners. */
export function nativeProxyPlane(a,b,c){
  const ux=f(c.x-a.x),uy=f(c.y-a.y),uz=f(-c.z-(-a.z));
  const vx=f(b.x-a.x),vy=f(b.y-a.y),vz=f(-b.z-(-a.z));
  let nx=f(f(uy*vz)-f(uz*vy));
  let ny=f(f(uz*vx)-f(ux*vz));
  let nz=f(f(ux*vy)-f(uy*vx));
  const squared=f(f(f(ny*ny)+f(nx*nx))+f(nz*nz));
  const length=f(Math.sqrt(squared));
  if(length>0){
    const inverse=f(1/length);
    nx=f(nx*inverse);ny=f(ny*inverse);nz=f(nz*inverse);
  }
  const distance=f(-f(f(f(nz*(-a.z))+f(a.y*ny))+f(a.x*nx)));
  return [nx,ny,-nz,distance];
}
