// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048f1f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048f1f0(undefined4 *param_1,int param_2)

{
  float fVar1;
  int iVar2;
  float10 fVar3;
  
  param_1[0x12] = 0;
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[3] = *(float *)(param_2 + 0x18) - *(float *)(param_2 + 0xc);
  param_1[4] = *(float *)(param_2 + 0x1c) - *(float *)(param_2 + 0x10);
  param_1[5] = *(float *)(param_2 + 0x20) - *(float *)(param_2 + 0x14);
  param_1[0xd] = param_1[4];
  fVar1 = SQRT((float)param_1[5] * (float)param_1[5] +
               (float)param_1[4] * (float)param_1[4] + (float)param_1[3] * (float)param_1[3]);
  if (_DAT_004c7084 < fVar1) {
    fVar1 = _DAT_004c707c / fVar1;
    param_1[3] = fVar1 * (float)param_1[3];
    param_1[4] = fVar1 * (float)param_1[4];
    param_1[5] = fVar1 * (float)param_1[5];
  }
  param_1[4] = 0;
  param_1[6] = (float)param_1[3] * _DAT_004c7d44;
  param_1[7] = (float)param_1[4] * _DAT_004c7d44;
  param_1[8] = (float)param_1[5] * _DAT_004c7d44;
  fVar3 = (float10)thunk_FUN_004991f0();
  fVar3 = fVar3 * (float10)_DAT_004c76c0 + (float10)_DAT_004c74f4;
  param_1[3] = (float)(fVar3 * (float10)(float)param_1[3]);
  param_1[4] = (float)(fVar3 * (float10)(float)param_1[4]);
  param_1[5] = (float)(fVar3 * (float10)(float)param_1[5]);
  param_1[7] = 0xbfa76c8b;
  param_1[0xf] = 0x42400000;
  param_1[0x11] = *(undefined4 *)(param_2 + 0x44);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar2 = thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058ccb0);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  *(undefined4 *)(param_2 + 0x3c) = 1;
  return;
}


