// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040f010

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0040f010(undefined4 *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if ((*(char *)(param_1 + 0x18) == '\x06') || (*(char *)(param_1 + 0x18) == -1)) {
    return 0;
  }
  if ((param_1[0x50] & 1) == 0) {
    return 0;
  }
  if ((param_1[0x50] & 2) == 0) {
    return 0;
  }
  if (param_1[0x7a] == 0) {
    return 0;
  }
  uVar4 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
  thunk_FUN_0043c540(*param_1,&local_18,&local_c,param_1[0xc],(uint)param_1[0xd] % uVar4);
  fVar1 = (local_c + local_18) * _DAT_004c714c;
  *param_2 = fVar1;
  fVar2 = (local_8 + local_14) * _DAT_004c714c;
  param_2[1] = fVar2;
  fVar3 = (local_4 + local_10) * _DAT_004c714c;
  param_2[2] = fVar3;
  *param_2 = fVar1 + (float)param_1[2];
  param_2[1] = fVar2 + (float)param_1[3];
  param_2[2] = fVar3 + (float)param_1[4];
  param_2[1] = param_2[1] + (float)_DAT_004c7190;
  return 1;
}


