/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004017ee thunk_FUN_004a3d20
 * Signature and identifiers may be inferred. Body: 004017ee-004017f2
 * Decompiler message: 
 */

undefined4 thunk_FUN_004a3d20(float *param_1,int param_2)

{
  float fVar1;
  float afStack_c [2];
  float fStack_4;
  
  thunk_FUN_004a33c0(afStack_c,
                     &DAT_005f6410 +
                     ((DAT_0061a510 % *(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 + param_2) *
                     0x24,&DAT_005f6410 +
                          (((DAT_0061a510 + 1) % *(int *)(&DAT_0061a410 + param_2 * 4)) * 0x40 +
                          param_2) * 0x24,DAT_0061a514);
  fVar1 = param_1[1] - param_1[1];
  if (SQRT(fVar1 * fVar1 +
           (afStack_c[0] - *param_1) * (afStack_c[0] - *param_1) +
           (fStack_4 - param_1[2]) * (fStack_4 - param_1[2])) < 4.0) {
    return 1;
  }
  *param_1 = afStack_c[0];
  param_1[1] = param_1[1];
  param_1[2] = fStack_4;
  return 0;
}

