/** Static placement of animated T83d proxies. Native4564b0 selects type6:
 * raw angle0 rotates Z, angle1 Y, angle2 X (42dc50). For prepared Z-reflected
 * geometry the column matrix is Rx(-raw2)*Ry(-raw1)*Rz(raw0). The native
 * sine/cosine table quantizes each unsigned16-bit angle to8 units. */
export function nativeProxyEuler(rotationRaw=[0,0,0]){
 const angle=i=>((rotationRaw[i]&65535)&~7)*Math.PI/32768;
 return {x:-angle(2),y:-angle(1),z:angle(0),order:'XYZ'};
}
export function applyNativeProxyRotation(object,rotationRaw){
 const a=nativeProxyEuler(rotationRaw);object.rotation.set(a.x,a.y,a.z,a.order);return object;
}
