// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047c800

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047c800(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  float10 fVar5;
  float10 fVar6;
  
  thunk_FUN_004991f0();
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar5 = (float10)thunk_FUN_004991f0();
  fVar6 = (float10)_DAT_004c74b0;
  param_1[4] = 0x40a00000;
  param_1[3] = (float)((float10)_DAT_004c74f8 - fVar5 * fVar6);
  fVar5 = (float10)thunk_FUN_004991f0();
  fVar6 = (float10)_DAT_004c74b0;
  param_1[6] = 0;
  param_1[7] = 0xbf99999a;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c74f8 - fVar5 * fVar6);
  fVar6 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar6 + (float10)_DAT_004c7108);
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
    iVar1 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc10);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


