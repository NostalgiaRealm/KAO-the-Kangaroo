/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401ece thunk_FUN_00463e90
 * Signature and identifiers may be inferred. Body: 00401ece-00401ed2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * thunk_FUN_00463e90(char *param_1)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  char *pcVar8;
  char *pcVar9;
  
  if (DAT_00578d44 != 0) {
    uVar2 = thunk_FUN_00413e20(&DAT_005660d0,DAT_005660a4);
    uVar3 = thunk_FUN_00413e20(&DAT_005660d0,DAT_005660ac);
    uVar4 = thunk_FUN_00413dd0(&DAT_005660d0,DAT_005660a4);
    uVar5 = thunk_FUN_00413dd0(&DAT_005660d0,DAT_005660ac);
    FUN_004b364e(param_1,s_IsFloor__i__nogndtime__i__PC__i___004dc338,DAT_00566c7c,DAT_00566898,
                 DAT_00565d44,(double)_DAT_00578da4,(double)_DAT_00578da8,(double)_DAT_00578dac,
                 DAT_00565aac != 0,DAT_00566898,DAT_00578d18,DAT_00566b70,DAT_005660a4,uVar2,
                 DAT_00578d08,uVar4,DAT_00566b40,DAT_005660ac,uVar3,DAT_00578d0c,uVar5);
    return param_1;
  }
  uVar6 = 0xffffffff;
  pcVar8 = &DAT_00522c90;
  do {
    pcVar9 = pcVar8;
    if (uVar6 == 0) break;
    uVar6 = uVar6 - 1;
    pcVar9 = pcVar8 + 1;
    cVar1 = *pcVar8;
    pcVar8 = pcVar9;
  } while (cVar1 != '\0');
  uVar6 = ~uVar6;
  pcVar8 = pcVar9 + -uVar6;
  pcVar9 = param_1;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar8;
    pcVar8 = pcVar8 + 4;
    pcVar9 = pcVar9 + 4;
  }
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *pcVar9 = *pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar9 = pcVar9 + 1;
  }
  return param_1;
}

