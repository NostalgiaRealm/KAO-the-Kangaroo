// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00490c40

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00490c40(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  
  param_1[0x12] = 0;
  param_1[0x11] = 0x808080;
  param_1[3] = 0;
  param_1[4] = 0x3f800000;
  param_1[5] = 0;
  *param_2 = DAT_00578d24;
  param_2[1] = DAT_00578d28;
  param_2[2] = DAT_00578d2c;
  param_2[1] = (float)param_2[1] + _DAT_004c74f4;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = 0;
  param_1[4] = 0x40400000;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  thunk_FUN_004991f0();
  uVar1 = __ftol();
  param_1[0x13] = uVar1;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 * (float10)_DAT_004c7108 + (float10)_DAT_004c7070);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc3c);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


