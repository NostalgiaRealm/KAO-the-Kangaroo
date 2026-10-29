// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004910d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004910d0(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  float10 fVar3;
  float10 fVar4;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)((float10)_DAT_004c74b0 - fVar3 * (float10)_DAT_004c71f0);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)((float10)_DAT_004c7170 - fVar3 * (float10)_DAT_004c76c0);
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar3 = (float10)_DAT_004c71f0;
  param_1[6] = 0;
  param_1[7] = 0x3f000000;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c74b0 - fVar4 * fVar3);
  thunk_FUN_004991f0();
  uVar1 = __ftol();
  param_1[0x13] = uVar1;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 * (float10)_DAT_004c7678 + (float10)_DAT_004c7120);
  if (param_1[0x15] == -1) {
    fVar4 = (float10)thunk_FUN_004991f0();
    fVar3 = (float10)_DAT_004c7030;
    param_1[0x16] = 1;
    if (fVar4 * fVar3 < (float10)_DAT_004c7d78) {
      iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc00);
      param_1[0x15] = iVar2;
      *(undefined4 *)(iVar2 + 0x34) = 0;
      *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
      param_1[0x11] = 0x909090;
      return;
    }
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_004dc86c);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 2;
    param_1[0x11] = 0x101010;
  }
  return;
}


