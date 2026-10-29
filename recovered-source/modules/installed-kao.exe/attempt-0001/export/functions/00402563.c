/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402563 thunk_FUN_00416240
 * Signature and identifiers may be inferred. Body: 00402563-00402567
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00416240(int param_1,undefined4 *param_2,undefined4 *param_3,int param_4,
                       float param_5)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  
  DAT_00647e38 = (int)ROUND(param_5 - _DAT_004ce1f4);
  if ((float)DAT_00647e38 == param_5) {
    iVar5 = (*(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_4 * 0x28) + DAT_00647e38) * 0x28;
    puVar6 = (undefined4 *)(*(int *)(param_1 + 0x88) + iVar5);
    *param_2 = *puVar6;
    param_2[1] = puVar6[1];
    param_2[2] = puVar6[2];
    puVar6 = (undefined4 *)(*(int *)(param_1 + 0x88) + 0xc + iVar5);
    *param_3 = *puVar6;
    param_3[1] = puVar6[1];
    param_3[2] = puVar6[2];
    return;
  }
  piVar1 = (int *)(*(int *)(param_1 + 0x38) + param_4 * 0x28);
  if (DAT_00647e38 == *piVar1 + -1) {
    iVar5 = 0;
  }
  else {
    iVar5 = DAT_00647e38 + 1;
  }
  iVar3 = piVar1[9];
  iVar4 = *(int *)(param_1 + 0x88);
  iVar7 = (iVar3 + DAT_00647e38) * 0x28;
  iVar5 = (iVar3 + iVar5) * 0x28;
  if (*(float *)(iVar5 + iVar4) <= *(float *)(iVar7 + iVar4)) {
    uVar2 = *(undefined4 *)(iVar5 + iVar4);
  }
  else {
    uVar2 = *(undefined4 *)(iVar7 + iVar4);
  }
  *param_2 = uVar2;
  if (*(float *)(iVar5 + 4 + iVar4) <= *(float *)(iVar7 + 4 + iVar4)) {
    uVar2 = *(undefined4 *)(iVar5 + 4 + iVar4);
  }
  else {
    uVar2 = *(undefined4 *)(iVar7 + 4 + iVar4);
  }
  param_2[1] = uVar2;
  if (*(float *)(iVar5 + 8 + iVar4) <= *(float *)(iVar7 + 8 + iVar4)) {
    uVar2 = *(undefined4 *)(iVar5 + 8 + iVar4);
  }
  else {
    uVar2 = *(undefined4 *)(iVar7 + 8 + iVar4);
  }
  param_2[2] = uVar2;
  iVar3 = *(int *)(param_1 + 0x88);
  if (*(float *)(iVar7 + 0xc + iVar3) <= *(float *)(iVar5 + 0xc + iVar3)) {
    uVar2 = *(undefined4 *)(iVar5 + 0xc + iVar3);
  }
  else {
    uVar2 = *(undefined4 *)(iVar7 + 0xc + iVar3);
  }
  *param_3 = uVar2;
  if (*(float *)(iVar7 + 0x10 + iVar3) <= *(float *)(iVar5 + 0x10 + iVar3)) {
    uVar2 = *(undefined4 *)(iVar5 + 0x10 + iVar3);
  }
  else {
    uVar2 = *(undefined4 *)(iVar7 + 0x10 + iVar3);
  }
  param_3[1] = uVar2;
  if (*(float *)(iVar5 + 0x14 + iVar3) < *(float *)(iVar7 + 0x14 + iVar3)) {
    param_3[2] = *(undefined4 *)(iVar7 + 0x14 + iVar3);
    return;
  }
  param_3[2] = *(undefined4 *)(iVar5 + 0x14 + iVar3);
  return;
}

