// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0048fd70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048fd70(undefined4 *param_1,undefined4 *param_2)

{
  float10 fVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c7740;
  param_1[4] = 0;
  param_1[3] = (float)((float10)_DAT_004c7350 - fVar4 * fVar1);
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c7740;
  param_1[6] = 0;
  param_1[7] = 0xbe23d70a;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c7350 - fVar4 * fVar1);
  thunk_FUN_004991f0();
  uVar2 = __ftol();
  param_1[0x13] = uVar2;
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c7108;
  param_1[0x11] = 0xff2020;
  param_1[0xf] = (float)((fVar4 + fVar1) * (float10)_DAT_004c74b0);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar3 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc2c);
    param_1[0x15] = iVar3;
    *(undefined4 *)(iVar3 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


