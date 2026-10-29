// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401b90

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004805b0(undefined4 *param_1,undefined4 *param_2)

{
  float10 fVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  
  if (param_2[0x12] != 0) {
    *param_2 = DAT_00578d24;
    param_2[1] = DAT_00578d28;
    param_2[2] = DAT_00578d2c;
    param_2[1] = (float)param_2[1] + _DAT_004c7118;
  }
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c74b0;
  param_1[4] = 0x40800000;
  param_1[3] = (float)((float10)_DAT_004c76c0 - fVar4 * fVar1);
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c74b0;
  param_1[6] = 0;
  param_1[7] = 0xbdcccccd;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c76c0 - fVar4 * fVar1);
  thunk_FUN_004991f0();
  uVar2 = __ftol();
  param_1[0x13] = uVar2;
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar1 = (float10)_DAT_004c7108;
  param_1[0x11] = 0x8080ff;
  param_1[0xf] = (float)(fVar4 + fVar1);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar3 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc34);
    param_1[0x15] = iVar3;
    *(undefined4 *)(iVar3 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


