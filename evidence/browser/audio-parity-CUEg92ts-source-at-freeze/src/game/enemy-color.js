/**0040d160/0040e5f0: consume the separate enemy RNG after the clock draw.
 * Packed RGB is uploaded by43bdf0; the uncolored sentinel remains0xffffffff. */
const palette=[0xff8080,0x8080ff,0x80ff80,0xff80ff,0xffff80,0x80ffff];
export function nativeEnemyColor(enabled,random){return enabled?palette[random.range(6)]:0xffffffff;}
