/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030ee thunk_FUN_00473ec0
 * Signature and identifiers may be inferred. Body: 004030ee-004030f2
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00473ec0(int *param_1,byte *param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  undefined4 uVar6;
  byte *pbVar7;
  undefined4 *puVar8;
  bool bVar9;
  int iStack_20;
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c5388;
  pvStack_c = ExceptionList;
  if (param_2 == (byte *)0x0) {
    param_2 = &DAT_00522c90;
  }
  ExceptionList = &pvStack_c;
  if (param_1[6] != 0) {
    pbVar4 = *(byte **)(param_1[6] + 0xc);
    pbVar7 = param_2;
    if (param_1[4] == 0) {
      do {
        bVar1 = *pbVar4;
        bVar9 = bVar1 < *pbVar7;
        if (bVar1 != *pbVar7) {
LAB_00473f39:
          iVar2 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
          ExceptionList = &pvStack_c;
          goto LAB_00473f44;
        }
        if (bVar1 == 0) break;
        bVar1 = pbVar4[1];
        bVar9 = bVar1 < pbVar7[1];
        if (bVar1 != pbVar7[1]) goto LAB_00473f39;
        pbVar4 = pbVar4 + 2;
        pbVar7 = pbVar7 + 2;
      } while (bVar1 != 0);
      iVar2 = 0;
      ExceptionList = &pvStack_c;
    }
    else {
      ExceptionList = &pvStack_c;
      iVar2 = __strcmpi((char *)pbVar4,(char *)param_2);
    }
LAB_00473f44:
    if (iVar2 == 0) {
      ExceptionList = pvStack_c;
      return;
    }
  }
  iVar2 = 0;
  iStack_20 = 0;
  if (0 < param_1[1]) {
    do {
      iVar5 = param_1[2];
      pbVar4 = *(byte **)(iVar5 + iVar2 + 0xc);
      pbVar7 = param_2;
      if (param_1[4] == 0) {
        do {
          bVar1 = *pbVar4;
          bVar9 = bVar1 < *pbVar7;
          if (bVar1 != *pbVar7) {
LAB_00473f96:
            iVar3 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
            goto LAB_00473f9f;
          }
          if (bVar1 == 0) break;
          bVar1 = pbVar4[1];
          bVar9 = bVar1 < pbVar7[1];
          if (bVar1 != pbVar7[1]) goto LAB_00473f96;
          pbVar4 = pbVar4 + 2;
          pbVar7 = pbVar7 + 2;
        } while (bVar1 != 0);
        iVar3 = 0;
      }
      else {
        iVar3 = __strcmpi((char *)pbVar4,(char *)param_2);
      }
LAB_00473f9f:
      if (iVar3 == 0) {
        param_1[6] = iVar5 + iVar2;
        ExceptionList = pvStack_c;
        return;
      }
      iStack_20 = iStack_20 + 1;
      iVar2 = iVar2 + 0x10;
    } while (iStack_20 < param_1[1]);
  }
  uStack_4 = 1;
  iVar2 = thunk_FUN_0049a270(param_2,0x53,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  uStack_4 = 2;
  if (*param_1 < param_1[1] + 1) {
    thunk_FUN_00474480(*param_1 + 1);
  }
  iVar5 = param_1[1] * 0x10;
  param_1[1] = param_1[1] + 1;
  puVar8 = (undefined4 *)(param_1[2] + iVar5);
  if (iVar2 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = thunk_FUN_0049a270(iVar2,0x5e,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  puVar8[3] = uVar6;
  if (puVar8[2] != 0) {
    thunk_FUN_0040f580(3);
  }
  *puVar8 = 0;
  puVar8[1] = 0;
  puVar8[2] = 0;
  param_1[6] = param_1[2] + iVar5;
  uStack_4 = 4;
  if (iVar2 != 0) {
    thunk_FUN_0049a740(iVar2,0x58,s_c__tate_tatuator_denis_ainc_pars_004cdcec);
  }
  ExceptionList = pvStack_c;
  return;
}

