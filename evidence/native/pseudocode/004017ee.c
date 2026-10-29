// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004017ee

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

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
           (fStack_4 - param_1[2]) * (fStack_4 - param_1[2])) < (float)_DAT_004c76c0) {
    return 1;
  }
  *param_1 = afStack_c[0];
  param_1[1] = param_1[1];
  param_1[2] = fStack_4;
  return 0;
}


