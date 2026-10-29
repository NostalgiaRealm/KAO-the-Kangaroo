// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00483f00

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00483f00(float *param_1,int param_2)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  
  fVar2 = (float10)DAT_00578d1c._2_2_ * (float10)_DAT_004c7340 * (float10)_DAT_004c7098 *
          (float10)_DAT_004c7b30;
  fVar3 = (float10)fsin(fVar2);
  fVar2 = (float10)fcos(fVar2);
  fVar4 = (float10)thunk_FUN_004991f0();
  *param_1 = (float)((fVar4 * (float10)_DAT_004c72b0 - (float10)_DAT_004c71f0) +
                    (float10)(float)fVar3);
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[1] = (float)(fVar4 * (float10)_DAT_004c72b0 + (float10)_DAT_004c74b0);
  fVar4 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)((fVar4 * (float10)_DAT_004c72b0 - (float10)_DAT_004c71f0) +
                      (float10)(float)fVar2);
  fVar4 = (float10)thunk_FUN_004991f0();
  *param_1 = (float)(fVar4 * (float10)_DAT_004c72a0 * (float10)(float)fVar3);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[1] = (float)(fVar3 * (float10)_DAT_004c72b0 + (float10)_DAT_004c74f4);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(fVar3 * (float10)_DAT_004c72a0 * (float10)(float)fVar2);
  if (param_1[0x15] == -NAN) {
    fVar1 = (float)thunk_FUN_00496610(*(undefined4 *)(param_2 + 0x4c),DAT_005ab004);
    param_1[0x15] = fVar1;
    param_1[0x16] = 2.8026e-45;
    *(undefined1 *)((int)fVar1 + 0x6c) = 1;
    *(byte *)((int)param_1[0x15] + 0x6d) = *(byte *)((int)param_1[0x15] + 0x6d) | 1;
    *(undefined4 *)((int)param_1[0x15] + 0x18) = 0x80969f9f;
  }
  return;
}


