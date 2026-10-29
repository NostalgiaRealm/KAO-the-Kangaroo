/* Copy of4070ea..407122 and4b3040 conversion under original PC24; no device. */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
static int64_t gain(float slider) {
  double one=1, exponent=2.5, scale=-10000;
  uint16_t cw=0x007f, truncate=0x0c7f, old;int64_t result;float stored;
  __asm__ volatile("fnstcw %0" : "=m"(old));
  __asm__ volatile(
    "fldcw %[cw]; flds %[slider]; fsubrl %[one]; "
    "fldln2; fxch %%st(1); fyl2x; fmull %[exponent]; fldl2e; "
    "fmulp %%st, %%st(1); fld %%st(0); frndint; fxch %%st(1); "
    "fsub %%st(1), %%st; f2xm1; fld1; faddp %%st, %%st(1); "
    "fscale; fstp %%st(1); fmull %[scale]; fsts %[stored]; fldcw %[truncate]; "
    "fistpq %[result]; fldcw %[old]"
    : [result] "=m"(result),[stored] "=m"(stored)
    : [cw] "m"(cw),[slider] "m"(slider),[one] "m"(one),[exponent] "m"(exponent),[scale] "m"(scale),[truncate] "m"(truncate),[old] "m"(old)
    : "st", "memory");
  return result;
}
int main(void) {
 printf("{\"method\":\"Host x87 copy of original4070ea..407122 and4b3040 under007f; no Wine/DirectSound\",\"cases\":[");
 for(int i=0;i<=100;i++){float v=i/100.f;int64_t out=gain(v);printf("%s{\"slider\":%.2f,\"fistp64\":\"%" PRId64 "\",\"hundredthDb\":%" PRId32 "}",i?",":"",v,out,(int32_t)out);}
 puts("]}");
}
