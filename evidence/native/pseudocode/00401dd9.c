// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401dd9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0047b040(undefined4 *param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  thunk_FUN_004991f0();
  param_1[0x12] = 0;
  *param_1 = *(undefined4 *)(param_2 + 0xc);
  param_1[1] = *(undefined4 *)(param_2 + 0x10);
  param_1[2] = *(undefined4 *)(param_2 + 0x14);
  param_1[3] = 0;
  param_1[4] = 0x40b33333;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0x3d1374bc;
  param_1[8] = 0;
  param_1[0x13] = 0x4b;
  thunk_FUN_004991f0();
  iVar1 = __ftol();
  if (iVar1 == 0) {
    uVar4 = 0xffff6464;
  }
  else if (iVar1 == 1) {
    thunk_FUN_004991f0();
    iVar1 = __ftol();
    uVar4 = iVar1 << 8 | 0xff640064;
  }
  else if (iVar1 == 2) {
    thunk_FUN_004991f0();
    uVar4 = __ftol();
    uVar4 = uVar4 | 0xff646400;
  }
  else {
    thunk_FUN_004991f0();
    thunk_FUN_004991f0();
    thunk_FUN_004991f0();
    uVar2 = __ftol();
    uVar3 = __ftol();
    uVar4 = __ftol();
    uVar4 = ((uVar2 | 0xffffff00) << 8 | uVar3) << 8 | uVar4;
  }
  param_1[0x11] = uVar4;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar1 = thunk_FUN_00496250(*(undefined4 *)(param_2 + 0x4c),DAT_0058cc04);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


