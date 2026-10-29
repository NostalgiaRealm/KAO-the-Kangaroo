// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004844c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004844c0(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  float10 fVar2;
  float10 fVar3;
  float10 fVar4;
  float10 fVar5;
  
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  fVar2 = (float10)thunk_FUN_004991f0();
  fVar5 = (float10)_DAT_004c7098;
  fVar3 = (float10)thunk_FUN_004991f0();
  fVar4 = (float10)thunk_FUN_004991f0();
  fVar2 = (float10)(float)(fVar2 * fVar5) * (float10)_DAT_004c7a08;
  fVar5 = (float10)fsin(fVar2);
  param_1[3] = (float)((fVar5 + (float10)(float)(fVar3 + fVar3)) - (float10)_DAT_004c7070);
  fVar3 = (float10)thunk_FUN_004991f0();
  fVar5 = (float10)_DAT_004c7248;
  param_1[6] = 0;
  param_1[7] = 0xbf800000;
  param_1[8] = 0;
  param_1[4] = (float)(fVar3 * fVar5 + (float10)_DAT_004c7460);
  fVar5 = (float10)fcos((float10)(double)fVar2);
  param_1[5] = (float)((fVar5 + (float10)(float)(fVar4 + fVar4)) - (float10)_DAT_004c7070);
  fVar2 = (float10)thunk_FUN_004991f0();
  fVar5 = (float10)_DAT_004c7140;
  param_1[0x11] = 0x8080a0;
  param_1[0xf] = (float)(fVar2 * fVar5 + (float10)_DAT_004c7b50);
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar1 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc58);
    param_1[0x15] = iVar1;
    *(undefined4 *)(iVar1 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


