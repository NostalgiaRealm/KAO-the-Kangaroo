// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00485960

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00485960(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  param_1[0x12] = 0.0;
  *param_1 = *(float *)(param_2 + 0x18) + *(float *)(param_2 + 0xc);
  param_1[1] = *(float *)(param_2 + 0x1c) + *(float *)(param_2 + 0x10);
  param_1[2] = *(float *)(param_2 + 0x20) + *(float *)(param_2 + 0x14);
  *param_1 = *param_1 * _DAT_004c714c;
  param_1[1] = param_1[1] * _DAT_004c714c;
  param_1[2] = param_1[2] * _DAT_004c714c;
  param_1[3] = 0.0;
  param_1[4] = 0.0;
  param_1[5] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  fVar3 = *(float *)(param_2 + 0x18) - *(float *)(param_2 + 0xc);
  fVar2 = *(float *)(param_2 + 0x1c) - *(float *)(param_2 + 0x10);
  fVar1 = *(float *)(param_2 + 0x20) - *(float *)(param_2 + 0x14);
  param_1[0x13] = 4.2039e-44;
  param_1[0x12] = 0.0;
  param_1[0x11] = -NAN;
  param_1[0xf] = SQRT(fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1) * (float)_DAT_004c72e0;
  if (param_1[0x15] == -NAN) {
    if (*(int *)(param_2 + 0x48) != 0) {
      param_1[0x16] = 1.4013e-45;
      fVar3 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_004dc87c);
      param_1[0x15] = fVar3;
      *(undefined4 *)((int)fVar3 + 0x34) = 0;
      *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
      if (*(int *)(param_2 + 0x48) != 0) {
        return;
      }
    }
    param_1[0x16] = 1.4013e-45;
    fVar3 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc6c);
    param_1[0x15] = fVar3;
    *(undefined4 *)((int)fVar3 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}


