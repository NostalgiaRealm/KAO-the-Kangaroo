/** 00456be0 overwrites these five disk-type bits from case-insensitive
 * name prefixes. Other bits survive; zone_kill2 matches both kill prefixes. */
const PREFIX_FLAGS=[['zone_nojump',0x20],['zone_kill',0x40],['zone_nochkpnt',0x80],['zone_hole',0x100],['zone_kill2',0x200]];
export function nativeZoneType(name,rawType=0){
 const lower=String(name).toLowerCase();let type=rawType&~0x3e0;
 for(const [prefix,flag] of PREFIX_FLAGS)if(lower.startsWith(prefix))type|=flag;
 return type>>>0;
}
export function nativeZoneRecord(zone){return {...zone,type:nativeZoneType(zone.name,zone.type)};}
/** 00467ce0/004681e0 call 004a61d0 at the player's base position. Unlike
 * the camera-hole XZ predicate this includes Y, and ignores zone.enabled.
 * Position and bounds must share the caller's native or reflected coordinates. */
export function nativeVehicleFireAllowed(position,zones){
 for(const zone of zones){if(!(zone.type&0x20))continue;
  if(position.x>=zone.min[0]&&position.x<=zone.max[0]&&position.y>=zone.min[1]&&position.y<=zone.max[1]&&position.z>=zone.min[2]&&position.z<=zone.max[2])return false;
 }
 return true;
}
