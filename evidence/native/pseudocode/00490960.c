// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00490960

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00490960(undefined4 *param_1,undefined4 *param_2)

{
  float *pfVar1;
  float *pfVar2;
  int iVar3;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  pfVar1 = (float *)(param_1 + 3);
  *pfVar1 = (float)param_2[9];
  param_1[4] = param_2[10];
  param_1[5] = param_2[0xb];
  pfVar2 = (float *)(param_1 + 6);
  *pfVar2 = (float)param_2[9];
  param_1[7] = param_2[10];
  param_1[8] = param_2[0xb];
  *pfVar2 = *pfVar2 * _DAT_004c7d74;
  param_1[7] = (float)param_1[7] * _DAT_004c7d74;
  param_1[8] = (float)param_1[8] * _DAT_004c7d74;
  param_1[7] = 0xbb449ba6;
  *pfVar1 = *pfVar1 * _DAT_004c7274;
  param_1[4] = (float)param_1[4] * _DAT_004c7274;
  param_1[5] = (float)param_1[5] * _DAT_004c7274;
  if (param_1[0x15] == -1) {
    iVar3 = thunk_FUN_00496610(param_2[0x13],DAT_004dc85c);
    param_1[0x15] = iVar3;
    param_1[0x16] = 2;
    *(undefined1 *)(iVar3 + 0x6c) = 0;
    *(byte *)(param_1[0x15] + 0x6d) = *(byte *)(param_1[0x15] + 0x6d) & 0xfe;
    *(undefined4 *)(param_1[0x15] + 0x18) = 0xffffffff;
  }
  return;
}


