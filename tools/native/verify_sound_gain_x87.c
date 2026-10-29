/* Host x87 check of49dfc1..49e008, including the4b3040 FISTP boundary.
 * Unicorn differs at log(0). This copies the original arithmetic instructions;
 * it does not call Wine, DirectSound, or alter the original executable. */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
static int64_t gain(float global, float volume) {
  double one=1, exponent=2.5;
  float scale=-10000;
  uint16_t cw=0x007f, truncate=0x0c7f, old;
  int64_t result;
  __asm__ volatile("fnstcw %0" : "=m"(old));
  __asm__ volatile(
    "fldcw %[cw]; flds %[global]; fmuls %[volume]; fsubrl %[one]; "
    "fldln2; fxch %%st(1); fyl2x; fmull %[exponent]; fldl2e; "
    "fmulp %%st, %%st(1); fld %%st(0); frndint; fxch %%st(1); "
    "fsub %%st(1), %%st; f2xm1; fld1; faddp %%st, %%st(1); "
    "fscale; fstp %%st(1); fmuls %[scale]; fldcw %[truncate]; "
    "fistpq %[result]; fldcw %[old]"
    : [result] "=m"(result)
    : [cw] "m"(cw), [global] "m"(global), [volume] "m"(volume),
      [one] "m"(one), [exponent] "m"(exponent), [scale] "m"(scale),
      [truncate] "m"(truncate), [old] "m"(old)
    : "st", "memory");
  return result;
}
int main(void) {
  printf("{\"method\":\"Host x87 copy of original49dfc1..49e008 arithmetic and4b3040 conversion; runtime007f\",\"cases\":[");
  for(int i=0;i<3;i++) {
    float volume=i==0?0:i==1?.5f:1;
    int64_t result=gain(1,volume);
    printf("%s{\"volume\":%g,\"fistp64\":\"%" PRId64 "\",\"setVolumeInt32\":%" PRId32 "}",i?",":"",volume,result,(int32_t)result);
  }
  puts("]}");
}
