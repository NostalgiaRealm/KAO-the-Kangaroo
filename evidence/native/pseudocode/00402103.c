// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402103

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0047bd20(undefined4 *param_1,undefined4 *param_2)

{
  float fVar1;
  int iVar2;
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[0xf] = (float)(uint)param_2[0xd];
  if (param_1[0x15] == -1) {
    fVar1 = (float)param_1[1] + _DAT_004c74f8;
    param_1[0x16] = 1;
    param_1[1] = fVar1;
    iVar2 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc0c);
    param_1[0x15] = iVar2;
    *(undefined4 *)(iVar2 + 0x34) = 0xfffffff;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  return;
}


