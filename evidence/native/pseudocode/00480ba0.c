// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00480ba0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00480ba0(undefined4 *param_1,undefined4 *param_2)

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
  param_1[3] = (float)((float10)_DAT_004c7740 - fVar3 * (float10)_DAT_004c7248);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)((float10)_DAT_004c7170 - fVar3 * (float10)_DAT_004c76c0);
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar3 = (float10)_DAT_004c7248;
  param_1[6] = 0;
  param_1[7] = 0xbdf5c28f;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c7740 - fVar4 * fVar3);
  if (param_2[0x10] == 1) {
    thunk_FUN_004991f0();
  }
  else {
    thunk_FUN_004991f0();
  }
  uVar1 = __ftol();
  param_1[0x13] = uVar1;
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 + (float10)_DAT_004c7108);
  if (param_2[0xe] == 2) {
    fVar3 = (float10)thunk_FUN_004991f0();
    param_1[0xf] = (float)(fVar3 + (float10)_DAT_004c7834);
    thunk_FUN_004991f0();
    uVar1 = __ftol();
    param_1[0x13] = uVar1;
  }
  param_1[0x11] = param_2[0x11];
  if (param_1[0x15] == -1) {
    iVar2 = param_2[0xe];
    if (iVar2 == 0) {
      param_1[0x16] = 1;
      uVar1 = DAT_0058cc38;
    }
    else if (iVar2 == 1) {
      param_1[0x16] = 1;
      uVar1 = DAT_0058cc4c;
    }
    else {
      if (iVar2 != 2) {
        return;
      }
      param_1[0x16] = 1;
      uVar1 = DAT_0058cc00;
    }
    iVar2 = thunk_FUN_00496250(param_2[0x13],uVar1);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


