/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401a5a thunk_FUN_0049ac00
 * Signature and identifiers may be inferred. Body: 00401a5a-00401a5e
 * Decompiler message: 
 */

int thunk_FUN_0049ac00(char *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  undefined *puVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  int iVar8;
  char *pcVar9;
  char acStack_400 [1024];
  
  if (DAT_005cce4c == 0) {
    if (DAT_00557d90 != 0) {
      iVar8 = FUN_004b4199(s_resource_def_004ded80,&DAT_004ded90);
      if (iVar8 == 0) {
        thunk_FUN_0042ec60(s_cannot_open_file__s__004ded64,s_resource_def_004ded80);
      }
      FUN_004b4122(iVar8,&DAT_004cdf80,param_1);
      FUN_004b40cc(iVar8);
    }
    if (*DAT_005ccf1c != '\0') {
      uVar5 = 0xffffffff;
      pcVar7 = DAT_005ccf1c;
      do {
        pcVar9 = pcVar7;
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        pcVar9 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar1 != '\0');
      uVar5 = ~uVar5;
      pcVar7 = pcVar9 + -uVar5;
      pcVar9 = acStack_400;
      for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
      uVar5 = 0xffffffff;
      pcVar7 = &DAT_004ded60;
      do {
        pcVar9 = pcVar7;
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        pcVar9 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar1 != '\0');
      uVar5 = ~uVar5;
      iVar8 = -1;
      pcVar7 = acStack_400;
      do {
        pcVar2 = pcVar7;
        if (iVar8 == 0) break;
        iVar8 = iVar8 + -1;
        pcVar2 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar2;
      } while (cVar1 != '\0');
      pcVar7 = pcVar9 + -uVar5;
      pcVar9 = pcVar2 + -1;
      for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
      uVar5 = 0xffffffff;
      do {
        pcVar7 = param_1;
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        pcVar7 = param_1 + 1;
        cVar1 = *param_1;
        param_1 = pcVar7;
      } while (cVar1 != '\0');
      uVar5 = ~uVar5;
      iVar8 = -1;
      pcVar9 = acStack_400;
      do {
        pcVar2 = pcVar9;
        if (iVar8 == 0) break;
        iVar8 = iVar8 + -1;
        pcVar2 = pcVar9 + 1;
        cVar1 = *pcVar9;
        pcVar9 = pcVar2;
      } while (cVar1 != '\0');
      pcVar7 = pcVar7 + -uVar5;
      pcVar9 = pcVar2 + -1;
      for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      param_1 = acStack_400;
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
    }
    puVar4 = &DAT_004d30f8;
    if (param_2 == 0) {
      puVar4 = &DAT_004d3658;
    }
    iVar8 = FUN_004b4199(param_1,puVar4);
    if (iVar8 == 0) {
      thunk_FUN_0042ec60(s__s__i___Cannot_open_file___s___004dedb4,param_4,param_3,param_1);
    }
    return iVar8;
  }
  uVar5 = 0xffffffff;
  pcVar7 = param_1;
  do {
    pcVar9 = pcVar7;
    if (uVar5 == 0) break;
    uVar5 = uVar5 - 1;
    pcVar9 = pcVar7 + 1;
    cVar1 = *pcVar7;
    pcVar7 = pcVar9;
  } while (cVar1 != '\0');
  uVar5 = ~uVar5;
  pcVar7 = pcVar9 + -uVar5;
  pcVar9 = acStack_400;
  for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
    *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar9 = pcVar9 + 4;
  }
  pcVar2 = acStack_400;
  for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
    *pcVar9 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar9 = pcVar9 + 1;
  }
  while (acStack_400[0] != '\0') {
    if (*pcVar2 == '/') {
      *pcVar2 = '\\';
    }
    pcVar7 = pcVar2 + 1;
    pcVar2 = pcVar2 + 1;
    acStack_400[0] = *pcVar7;
  }
  uVar5 = 0;
  if (DAT_005ccf30 != 0) {
    iVar8 = 0;
    do {
      iVar3 = __strcmpi(acStack_400,(char *)(iVar8 + DAT_005cce50));
      if (iVar3 == 0) {
        iVar8 = DAT_005cce50 + uVar5 * 100;
        if (iVar8 == 0) goto LAB_0049acb5;
        goto LAB_0049accc;
      }
      uVar5 = uVar5 + 1;
      iVar8 = iVar8 + 100;
    } while (uVar5 < DAT_005ccf30);
  }
  iVar8 = 0;
LAB_0049acb5:
  thunk_FUN_0042ec60(s__s__i___Cannot_open_file___s___004dedb4,param_4,param_3,param_1);
LAB_0049accc:
  puVar4 = &DAT_004d30f8;
  if (param_2 == 0) {
    puVar4 = &DAT_004d3658;
  }
  iVar3 = FUN_004b4199(**(undefined4 **)(iVar8 + 0x60),puVar4);
  if (iVar3 == 0) {
    thunk_FUN_0042ec60(s__s__i___reopen_pak_failed__004ded94,param_4,param_3);
  }
  FUN_004b443a(iVar3,((*(int *)(iVar8 + 0x58) + *(int *)(*(int *)(iVar8 + 0x60) + 8) * -0x58) -
                     *(int *)(*(int *)(iVar8 + 0x60) + 4)) + -0xc,2);
  *(int *)(iVar8 + 0x54) = iVar3;
  return iVar3;
}

