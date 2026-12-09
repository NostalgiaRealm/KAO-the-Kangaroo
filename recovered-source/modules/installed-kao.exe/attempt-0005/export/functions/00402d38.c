/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402d38 reviewed_ilt_target_00464000
 * Signature and identifiers may be inferred. Body: 00402d38-00402d3c
 * Decompiler message: 
 */

char * reviewed_ilt_target_00464000(char *param_1,undefined4 *param_2)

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
    uVar2 = thunk_FUN_00413e20(&DAT_005660d0,param_2[7]);
    uVar3 = thunk_FUN_00413e20(&DAT_005660d0,param_2[9]);
    uVar4 = thunk_FUN_00413dd0(&DAT_005660d0,param_2[7]);
    uVar5 = thunk_FUN_00413dd0(&DAT_005660d0,param_2[9]);
    FUN_004b364e(param_1,s__i__i__i_ni__i___02i__10s___02i__004dc3cc,DAT_00557d3c & 3,param_2[10],
                 param_2[0xb],param_2[7],uVar2,param_2[6],uVar4,*param_2,param_2[9],uVar3,param_2[8]
                 ,uVar5);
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

