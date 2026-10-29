/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402167 thunk_FUN_004a09f0
 * Signature and identifiers may be inferred. Body: 00402167-0040216b
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004a09f0(float *param_1,int param_2)

{
  if (((DAT_0055ad34 != 0) && (DAT_005ef38c != 0)) && (*(float *)(param_2 + 4) < _DAT_0055b1a0)) {
    *param_1 = (float)(&DAT_00628c7c)[DAT_00557d3c * 0x19 & 0x1fff] * 10.0 + _DAT_0055b1a0;
    return 1;
  }
  *param_1 = 0.0;
  return 0;
}

