/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017d5 thunk_FUN_004954a0
 * Signature and identifiers may be inferred. Body: 004017d5-004017d9
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004954a0(float *param_1,int param_2)

{
  float fVar1;
  
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (_DAT_004de82c <= param_1[2]) {
      fVar1 = 1.0 / param_1[2];
      param_1[3] = fVar1;
      param_1[4] = _DAT_005b45a0 * *param_1 * fVar1 + _DAT_005b45a8;
      param_1[5] = _DAT_005b45ac - _DAT_005b45a4 * param_1[1] * fVar1;
    }
    param_1[6] = 0.0;
    param_1 = param_1 + 8;
  }
  return;
}

