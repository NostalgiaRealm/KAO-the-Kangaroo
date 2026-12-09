/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401870 thunk_FUN_004b0880
 * Signature and identifiers may be inferred. Body: 00401870-00401874
 * Decompiler message: 
 */

void thunk_FUN_004b0880(int *param_1,int param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  int *piVar5;
  undefined4 *puVar6;
  uint uVar7;
  undefined4 *puVar8;
  int *piStack_4;
  
  thunk_FUN_0042ebd0(s_WorldMap_TempSaveBonuses____extr_004e05a0,param_1,param_3);
  if (DAT_006473c0 == 0) {
    return;
  }
  if (DAT_006473b0 < 0) {
    if (param_1 != (int *)0x0) goto LAB_004b08dc;
LAB_004b08d1:
    puVar6 = &DAT_0064522c;
  }
  else {
    if (param_1 == (int *)0x0) {
      uVar7 = (&DAT_00647350)[DAT_006473b0];
      if ((uint)(&DAT_00647350)[DAT_006473b0] < DAT_00578de4) {
        uVar7 = DAT_00578de4;
      }
      (&DAT_00647350)[DAT_006473b0] = uVar7;
      goto LAB_004b08d1;
    }
LAB_004b08dc:
    puVar6 = &DAT_00647368;
    puVar3 = &DAT_006473dc;
    if (param_1 != (int *)0x0) goto LAB_004b08ef;
  }
  puVar3 = &DAT_006473e0;
LAB_004b08ef:
  if (param_1 == (int *)0x0) {
    param_1 = &DAT_006473e8;
    piVar5 = &DAT_006473f0;
    piStack_4 = &DAT_006473f8;
  }
  else {
    param_1 = &DAT_006473e4;
    piVar5 = &DAT_006473ec;
    piStack_4 = &DAT_006473f4;
  }
  if ((param_3 == 0) || (*puVar3 != param_3)) {
    *piVar5 = 0;
    puVar8 = puVar6;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar8 = 0;
      puVar8 = puVar8 + 1;
    }
    *puVar3 = param_3;
    *param_1 = 0;
    *piStack_4 = 0;
  }
  uVar7 = 0;
  if (param_3 != 0) {
    puVar3 = (uint *)(param_2 + 0x10);
    do {
      if (*(char *)((int)puVar3 + 0x19) != '\0') goto switchD_004b099a_caseD_1;
      uVar4 = 1 << ((byte)uVar7 & 0x1f);
      if ((uVar4 & puVar6[uVar7 >> 5]) != 0) goto switchD_004b099a_caseD_1;
      puVar6[uVar7 >> 5] = puVar6[uVar7 >> 5] | uVar4;
      uVar4 = *puVar3;
      if (uVar4 == 8) {
        uVar4 = (uint)(byte)puVar3[7];
      }
      switch(uVar4) {
      case 0:
        *piVar5 = *piVar5 + 1;
        break;
      case 2:
        piVar1 = piStack_4;
        goto LAB_004b09b4;
      case 5:
        piVar1 = param_1;
LAB_004b09b4:
        *piVar1 = *piVar1 + 1;
        break;
      case 6:
        *piVar5 = *piVar5 + 10;
      }
switchD_004b099a_caseD_1:
      uVar7 = uVar7 + 1;
      puVar3 = puVar3 + 0xc;
    } while (uVar7 < param_3);
  }
  thunk_FUN_0042ebd0(s_Items___i_conins___i_lifes___i_g_004e0570,*piVar5,*piStack_4,*param_1);
  DAT_00647404 = DAT_004daad8;
  DAT_006473fc = DAT_0056600c;
  DAT_00647400 = DAT_00566080;
  DAT_00647408 = DAT_00566b74;
  thunk_FUN_0042ebd0(s_Save__NumCheckpnts___i___s_004e054c,DAT_00566b74,&DAT_0055a888);
  return;
}

