/**461220 stores999999 on all native position axes when denis.enable=0.
 * The ordinary menu loop still updates enemies against those globals.
 * This is a query context, not a simulated or visible player. 443340 sets
 * health100 even when60600 immediately returns for the disabled character. */
export function createNativeDisabledPlayerContext({coordinateZ=-1}={}) {
  return {enabled:false,coordinateZ,position:{x:999999,y:999999,z:999999*coordinateZ},health:100};
}
