// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402577

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0047ef60(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)((float10)_DAT_004c7350 - fVar3);
  thunk_FUN_004991f0();
  uVar1 = __ftol();
  param_1[0x12] = uVar1;
  param_1[4] = 0x40800000;
  param_1[3] = 0;
  param_1[5] = 0;
  param_1[0xd] = *(undefined4 *)(param_2 + 0x1c);
  param_1[7] = 0x39d1b717;
  param_1[8] = 0;
  param_1[6] = 0;
  uVar1 = thunk_FUN_00409730();
  param_1[0x11] = uVar1;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 2;
    iVar2 = thunk_FUN_00496610(*(undefined4 *)(param_2 + 0x4c),DAT_005aafd0);
    param_1[0x15] = iVar2;
    *(byte *)(iVar2 + 0x6d) = *(byte *)(iVar2 + 0x6d) | 4;
    *(undefined1 *)(param_1[0x15] + 0x6c) = 1;
    *(byte *)(param_1[0x15] + 0x6d) = *(byte *)(param_1[0x15] + 0x6d) | 1;
  }
  return;
}


