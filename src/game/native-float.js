/** x87 PC24 basic operations round directly to24 significant bits. JS normally
 * rounds to53 first; a midpoint can therefore choose the wrong float32 ULP
 * when one operand is a native double constant (notably .9/.1/.02).
 * Compensated arithmetic recovers the lost direction only at those midpoints.
 * Finite game-coordinate ranges are supported; no overflowing products. */
const f=Math.fround,buffer=new ArrayBuffer(4),view=new DataView(buffer),SPLIT=134217729;
function directRound(value,error){
 const rounded=f(value);if(!Number.isFinite(value)||rounded===value)return rounded;
 view.setFloat32(0,rounded,true);const bits=view.getUint32(0,true),direction=value>rounded?1:-1;
 view.setUint32(0,bits+(rounded<0?-direction:direction),true);const adjacent=view.getFloat32(0,true);
 if(value-rounded!==(adjacent-rounded)*.5)return rounded;
 const residual=error();return residual>0?Math.max(rounded,adjacent):residual<0?Math.min(rounded,adjacent):rounded;
}
export function nativeMultiply(a,b){const product=a*b;return directRound(product,()=>{
 const ca=SPLIT*a,cb=SPLIT*b,ah=ca-(ca-a),bh=cb-(cb-b),al=a-ah,bl=b-bh;
 return ((ah*bh-product)+ah*bl+al*bh)+al*bl;
});}
export function nativeAdd(a,b){const sum=a+b;return directRound(sum,()=>{const bVirtual=sum-a;return (a-(sum-bVirtual))+(b-bVirtual);});}
/** x87 FDIV/FIDIV under PC24; the residual of a-q*b chooses a midpoint. */
export function nativeDivide(a,b){const quotient=a/b;return directRound(quotient,()=>{
 const cq=SPLIT*quotient,cb=SPLIT*b,qh=cq-(cq-quotient),bh=cb-(cb-b),ql=quotient-qh,bl=b-bh,product=quotient*b;
 const error=((qh*bh-product)+qh*bl+ql*bh)+ql*bl,residual=(a-product)-error;return b<0?-residual:residual;
});}
