/**4644c0 material1 inertia, distinct from material5 snowboard motion.
 * The retained vector uses native XYZ even when prepared world Z is reflected. */
const f=Math.fround;
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
export function clearIceInertia(player){player.iceInertia?.fill(0);}

/**4644d3..464592: nonzero length is normalized, then multiplied by0.1.
 * This precedes either body or angel root motion and has no grounded gate. */
export function advanceIceInertia(player,position=player.position){
 if(!player.iceInertiaActive)return;
 const v=player.iceInertia??(player.iceInertia=[0,0,0]),[x,y,z]=v;
 const length=f(Math.sqrt(f(f(f(y*y)+f(z*z))+f(x*x))));
 if(length>0){const reciprocal=f(1/length);for(let i=0;i<3;i++)v[i]=f(v[i]*reciprocal);}
 for(let i=0;i<3;i++)v[i]=f(v[i]*f(.1));
 const coordinateZ=player.coordinateZ??1;
 //The preceding directional movement has already stored the native globals.
 position.x=f(f(position.x)+v[0]);position.y=f(f(position.y)+v[1]);position.z=f(f(position.z*coordinateZ)+v[2])*coordinateZ;
}

/**Full active body root portion. rawRoot is414910 output(-rawX,rawZ,-rawY),
 * not a position or bone. Inactive callers retain their existing movement path. */
export function applyIceBodyRoot(player,position,rawRoot,rootScale=player.rootScale){
 advanceIceInertia(player,position);
 const scale=f(f(rootScale??1)*.25),[x,y,z]=rawRoot.map(v=>f(v*scale));
 const q=(player.yawUnits&65535)>>>3,s=sine(q),c=sine(q+2048),coordinateZ=player.coordinateZ??1;
 const dx=f(f(s*z)+f(c*x)),dz=f(f(c*z)-f(s*x));
 if(player.iceInertiaActive){const v=player.iceInertia;v[0]=f(v[0]-dx);v[2]=f(v[2]-dz);}
 else clearIceInertia(player);
 position.x=f(position.x-dx);position.y=f(position.y+y);position.z=f(f(position.z*coordinateZ)-dz)*coordinateZ;
 return y;
}

/**45f4b0 early return and common tail. A no-gravity return clears the
 * vector but preserves565a6c; successful floor copies prior material1. */
export function finishIceFloor(player,{found,noGravity=player.noGravity?.has(player.animation)}={}){
 if(noGravity){clearIceInertia(player);return;}
 player.iceInertiaActive=!!found&&player.surfaceAnimationMaterial===1;
 if(!player.iceInertiaActive)clearIceInertia(player);
}
