/**004a56a0 builds this float32 table with its shipped float coefficient,
 * overwrites the four cardinals, then copies the first quarter for cosine.
 * The coefficient/table were verified against the live10240-float dump.
 * Native callers quantize a16-bit angle by shifting right three bits. */
const sine=new Float32Array(8192);
for(let q=0;q<sine.length;q++)sine[q]=Math.sin(q*.0007669904152862728);
sine[0]=0;sine[2048]=1;sine[4096]=0;sine[6144]=-1;
export const nativeSin=units=>sine[(units&65535)>>>3];
export const nativeCos=units=>nativeSin(units+16384);
