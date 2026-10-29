// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00482ad0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00482ad0(float *param_1,int param_2)

{
  float *pfVar1;
  float fVar2;
  undefined4 uVar3;
  float10 fVar4;
  
  pfVar1 = (float *)(param_2 + 0xc);
  param_1[0x12] = 0.0;
  *param_1 = *pfVar1;
  param_1[1] = *(float *)(param_2 + 0x10);
  param_1[2] = *(float *)(param_2 + 0x14);
  param_1[3] = *(float *)(param_2 + 0x18) - *pfVar1;
  param_1[4] = *(float *)(param_2 + 0x1c) - *(float *)(param_2 + 0x10);
  param_1[5] = *(float *)(param_2 + 0x20) - *(float *)(param_2 + 0x14);
  param_1[0xd] = param_1[4];
  fVar2 = SQRT(param_1[5] * param_1[5] + param_1[4] * param_1[4] + param_1[3] * param_1[3]);
  if (_DAT_004c7084 < fVar2) {
    fVar2 = _DAT_004c707c / fVar2;
    param_1[3] = fVar2 * param_1[3];
    param_1[4] = fVar2 * param_1[4];
    param_1[5] = fVar2 * param_1[5];
  }
  param_1[3] = param_1[3] * _DAT_004c7274;
  param_1[4] = param_1[4] * _DAT_004c7274;
  param_1[5] = param_1[5] * _DAT_004c7274;
  fVar2 = (float)__ftol();
  param_1[0x13] = fVar2;
  param_1[4] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[8] = 0.0;
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar4 * (float10)_DAT_004c71f0 + (float10)_DAT_004c7134);
  param_1[0x11] = *(float *)(param_2 + 0x44);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar2 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc4c);
    param_1[0x15] = fVar2;
    *(undefined4 *)((int)fVar2 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  *(undefined4 *)(param_2 + 0x3c) = 1;
  uVar3 = thunk_FUN_0049e5c0(s_engine_lavaspark_004de0f0,0,pfVar1,0x44000000,0x44800000,0,0);
  thunk_FUN_0049e620(uVar3);
  return;
}


