/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f81 thunk_FUN_00425fe0
 * Signature and identifiers may be inferred. Body: 00402f81-00402f85
 * Decompiler message: 
 */

void thunk_FUN_00425fe0(short *param_1,float *param_2)

{
  short sVar1;
  
  if (0.0 < param_2[2] * param_2[2] + param_2[1] * param_2[1] + *param_2 * *param_2) {
    fpatan((float10)*param_2,(float10)param_2[2]);
    sVar1 = __ftol();
    *param_1 = -0x8000 - sVar1;
  }
  return;
}

