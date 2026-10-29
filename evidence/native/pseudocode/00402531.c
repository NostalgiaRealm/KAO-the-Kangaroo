// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402531

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0048ecf0(float *param_1,float *param_2)

{
  float fVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  
  fVar1 = (float)_DAT_004c77c0;
  param_1[0x13] = 0.0;
  if (param_1[4] != fVar1) {
    fVar2 = (float10)thunk_FUN_004991f0();
    fVar3 = (float10)_DAT_004c7928;
    param_1[4] = -1.0;
    param_1[3] = (float)(fVar2 * fVar3);
  }
  fVar3 = (float10)fsin(((float10)(uint)param_2[0xd] * (float10)_DAT_004c7510) /
                        (float10)(int)param_2[0xf]);
  fVar2 = fVar3 * (float10)((int)param_2[0xe] - (int)param_2[0x10]) + (float10)(int)param_2[0x10];
  *param_1 = *param_2;
  fVar3 = (float10)_DAT_004c7a08;
  param_1[1] = param_2[1];
  fVar1 = param_2[2];
  param_1[0xf] = 70.0;
  param_1[0x11] = 2.3509886e-38;
  fVar4 = (float10)fsin((float10)param_1[3] * fVar3);
  param_1[2] = fVar1;
  fVar1 = (float)_DAT_004c76c0;
  fVar3 = (float10)fcos((float10)param_1[3] * fVar3);
  *param_1 = (float)(fVar2 * fVar4) + *param_1;
  param_1[1] = (float)(int)param_1[0x12] * fVar1 + param_1[1];
  param_1[2] = (float)(fVar2 * fVar3 + (float10)param_1[2]);
  if (param_1[0x15] == -NAN) {
    param_1[0x16] = 1.4013e-45;
    fVar1 = (float)thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
    param_1[0x15] = fVar1;
    *(undefined4 *)((int)fVar1 + 0x34) = 0;
    *(undefined1 *)((int)param_1[0x15] + 0x3e) = 1;
  }
  return;
}


