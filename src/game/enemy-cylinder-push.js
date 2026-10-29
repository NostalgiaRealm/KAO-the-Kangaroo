/** 0046a490, called by46a7b0 at46ad06 after the vehicle obstacle pass and
 * under the same gates as the body sweep00423820 (no ride, animation flag2
 * clear, health above zero). Each live actor (+0x140 bit0) whose vertical
 * span [y, y+height(+0x2d8)] contains the player's Y and whose horizontal
 * radius (+0x2dc) contains the player pushes it outward by at most 10 units.
 * X/Z stay in x87 registers across actors under PC24, so every operation
 * rounds to float32 and later actors see earlier pushes; Y is unchanged.
 * Port positions differ from native only by the sign of Z, which leaves the
 * distances and the zero-distance (+X) direction unchanged. */
const f=Math.fround;
export function nativeEnemyCylinderPush(position,actors){
  let x=f(position.x),z=f(position.z);const y=f(position.y);
  for(const a of actors){
    if(!(a.flags&1))continue;
    const ay=f(a.position.y),radius=f(a.collisionRadius??16);
    if(y<ay||y>f(f(a.collisionHeight??80)+ay))continue;
    const dx=f(x-f(a.position.x)),dz=f(z-f(a.position.z));
    const distance=f(Math.sqrt(f(f(dz*dz)+f(dx*dx))));
    if(distance>radius)continue;
    let nx=1,nz=0;
    if(distance>0){const inverse=f(1/distance);nx=f(dx*inverse);nz=f(dz*inverse);}
    const push=f(distance+10)<=radius?10:f(radius-distance);
    x=f(x+f(nx*push));z=f(z+f(nz*push));
  }
  position.x=x;position.z=z;return position;
}
