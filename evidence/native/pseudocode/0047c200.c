// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047c200

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047c200(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  float10 fVar3;
  float10 fVar4;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[3] = (float)((float10)_DAT_004c7420 - fVar3 * (float10)_DAT_004c7460);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[4] = (float)(fVar3 * (float10)_DAT_004c74b0 + (float10)_DAT_004c7420);
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar3 = (float10)_DAT_004c7460;
  param_1[6] = 0;
  param_1[7] = 0xbe6147ae;
  param_1[8] = 0;
  param_1[5] = (float)((float10)_DAT_004c7420 - fVar4 * fVar3);
  fVar3 = (float10)thunk_FUN_004991f0();
  param_1[0xf] = (float)(fVar3 * (float10)_DAT_004c7978 + (float10)_DAT_004c7108);
  thunk_FUN_004991f0();
  iVar1 = __ftol();
  if (iVar1 != 0) {
    if ((iVar1 != 1) && (iVar1 != 2)) {
      thunk_FUN_004991f0();
      thunk_FUN_004991f0();
    }
    thunk_FUN_004991f0();
  }
  param_1[0x11] = 0xffffffff;
  if (param_1[0x15] == -1) {
    thunk_FUN_004991f0();
    uVar2 = __ftol();
    switch(uVar2) {
    default:
      uVar2 = DAT_0057fdc8;
      break;
    case 1:
      uVar2 = DAT_0057fdd0;
      break;
    case 2:
      uVar2 = DAT_0057fde8;
      break;
    case 3:
      uVar2 = DAT_0057fdf0;
    }
    param_1[0x16] = 1;
    iVar1 = thunk_FUN_00496250(param_2[0x13],uVar2);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


