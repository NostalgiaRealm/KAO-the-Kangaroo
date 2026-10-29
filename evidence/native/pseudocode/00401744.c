// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401744

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00454010(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (param_1 < 0) {
    param_1 = 0;
  }
  else if (100 < param_1) {
    param_1 = 100;
  }
  iVar2 = param_1;
  if (DAT_0055a8fc < param_1) goto LAB_0045407e;
  if (param_1 < DAT_0055a8fc) {
    if (DAT_0055a8c4 < 0) {
      DAT_0055a8c4 = DAT_00557d3c;
      iVar2 = DAT_0055a8fc;
      goto LAB_0045407e;
    }
    iVar2 = DAT_0055a8fc - (uint)(DAT_00557d3c - DAT_0055a8c4) / 0x14;
    DAT_0055a8fc = param_1;
    if (param_1 < iVar2) goto LAB_0045407e;
  }
  DAT_0055a8c4 = -1;
  iVar2 = DAT_0055a8fc;
LAB_0045407e:
  DAT_0055a8fc = iVar2;
  (*DAT_005ccda8)(1,0);
  (*DAT_005ccda8)(2,8);
  (*DAT_005ccda8)(5,0);
  thunk_FUN_004938b0(0x246,8,0x30,0x30,0xff646464,DAT_0055ae54,0,0,0x3f800000,0x3f800000);
  if ((DAT_0055a900 == 0) || (0x28 < param_1)) {
    uVar1 = __ftol(0xffffffff,DAT_0055ae54,0,
                   (float)_DAT_004c7070 - (float)DAT_0055a8fc * (float)_DAT_004c7180,0x3f800000,
                   0x3f800000);
    uVar1 = __ftol(0x30,uVar1);
    thunk_FUN_004938b0(0x246,uVar1);
  }
  (*DAT_005ccda8)(1,1);
  (*DAT_005ccda8)(2,7);
  return;
}


