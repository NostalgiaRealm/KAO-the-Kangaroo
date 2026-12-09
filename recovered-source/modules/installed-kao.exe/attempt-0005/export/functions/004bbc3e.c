/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bbc3e FUN_004bbc3e
 * Signature and identifiers may be inferred. Body: 004bbc3e-004bbc9c
 * Decompiler message: 
 */

float10 FUN_004bbc3e(undefined4 param_1,double param_2,double param_3,undefined4 param_4)

{
  float10 fVar1;
  
  if (DAT_004e33e8 == 0) {
    fVar1 = (float10)FUN_004bc2a4(1,param_1,param_2,param_3,param_2 + param_3,param_4);
    return fVar1;
  }
  DAT_00647bbc = 0x21;
  FUN_004bc57b();
  return (float10)(param_2 + param_3);
}

