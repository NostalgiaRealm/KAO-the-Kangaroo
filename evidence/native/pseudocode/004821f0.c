// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004821f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004821f0(float *param_1,int param_2)

{
  float fVar1;
  float10 fVar2;
  
  param_1[0x12] = 0.0;
  fVar2 = (float10)thunk_FUN_004991f0();
  *param_1 = (float)(((float10)*(float *)(param_2 + 0xc) + (float10)_DAT_004c7274) -
                    fVar2 * (float10)_DAT_004c7460);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[1] = (float)(((float10)*(float *)(param_2 + 0x10) + (float10)_DAT_004c7a64) -
                      fVar2 * (float10)_DAT_004c74e0);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[2] = (float)(((float10)*(float *)(param_2 + 0x14) + (float10)_DAT_004c7274) -
                      fVar2 * (float10)_DAT_004c7460);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)((float10)_DAT_004c7170 - fVar2 * (float10)_DAT_004c76c0);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)((float10)_DAT_004c7170 - fVar2 * (float10)_DAT_004c76c0);
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[5] = (float)((float10)_DAT_004c7170 - fVar2 * (float10)_DAT_004c76c0);
  param_1[3] = param_1[3] + param_1[3];
  param_1[4] = param_1[4] + param_1[4];
  param_1[5] = param_1[5] + param_1[5];
  param_1[6] = 0.0;
  param_1[7] = -0.15;
  param_1[8] = 0.0;
  thunk_FUN_004991f0();
  fVar1 = (float)__ftol();
  param_1[0x13] = fVar1;
  fVar2 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar2 + (float10)_DAT_004c77e8);
  param_1[0x11] = *(float *)(param_2 + 0x44);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar1 = (float)thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc48);
    param_1[0x15] = fVar1;
    *(undefined4 *)((int)fVar1 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}


