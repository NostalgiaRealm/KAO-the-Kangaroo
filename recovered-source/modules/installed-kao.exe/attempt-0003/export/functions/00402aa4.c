/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402aa4 thunk_FUN_00438810
 * Signature and identifiers may be inferred. Body: 00402aa4-00402aa8
 * Decompiler message: 
 */

void thunk_FUN_00438810(undefined2 param_1,undefined2 param_2,undefined4 *param_3,undefined4 param_4
                       ,undefined4 param_5)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  char *pcVar7;
  undefined4 *puVar8;
  undefined4 auStack_54 [4];
  undefined4 uStack_44;
  char acStack_40 [64];
  
  if (DAT_005261f8 != 0) {
    if (param_3 != (undefined4 *)0x0) {
      auStack_54[3] = param_4;
      auStack_54[0] = *param_3;
      uStack_44 = param_5;
      auStack_54[1] = param_3[1];
      auStack_54[2] = param_3[2];
      pcVar2 = (char *)thunk_FUN_0049fee0(param_2);
      uVar4 = 0xffffffff;
      do {
        pcVar7 = pcVar2;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pcVar7 = pcVar2 + 1;
        cVar1 = *pcVar2;
        pcVar2 = pcVar7;
      } while (cVar1 != '\0');
      uVar4 = ~uVar4;
      pcVar2 = pcVar7 + -uVar4;
      pcVar7 = acStack_40;
      for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined4 *)pcVar7 = *(undefined4 *)pcVar2;
        pcVar2 = pcVar2 + 4;
        pcVar7 = pcVar7 + 4;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pcVar7 = *pcVar2;
        pcVar2 = pcVar2 + 1;
        pcVar7 = pcVar7 + 1;
      }
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x80;
      iVar3 = DAT_005261f4 + 1;
      uVar4 = DAT_005261f4 + 3;
      DAT_005261f4 = iVar3;
      if (0xffeff < uVar4) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined2 *)(DAT_005261ec + DAT_005261f4) = param_1;
      iVar3 = DAT_005261f4 + 2;
      uVar4 = DAT_005261f4 + 0x56;
      DAT_005261f4 = iVar3;
      if (0xffeff < uVar4) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      puVar6 = auStack_54;
      puVar8 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
      for (iVar3 = 0x15; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar8 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar8 = puVar8 + 1;
      }
      DAT_005261f4 = DAT_005261f4 + 0x54;
      return;
    }
    pcVar2 = (char *)thunk_FUN_0049fee0(param_2);
    uVar4 = 0xffffffff;
    do {
      pcVar7 = pcVar2;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar7 = pcVar2 + 1;
      cVar1 = *pcVar2;
      pcVar2 = pcVar7;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar2 = pcVar7 + -uVar4;
    pcVar7 = (char *)auStack_54;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar2;
      pcVar2 = pcVar2 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar7 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      pcVar7 = pcVar7 + 1;
    }
    DAT_00526204 = DAT_00526204 + 1;
    if (0xffeff < DAT_005261f4 + 1U) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x81;
    iVar3 = DAT_005261f4 + 1;
    uVar4 = DAT_005261f4 + 3;
    DAT_005261f4 = iVar3;
    if (0xffeff < uVar4) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    *(undefined2 *)(DAT_005261ec + DAT_005261f4) = param_1;
    iVar3 = DAT_005261f4 + 2;
    uVar4 = DAT_005261f4 + 0x42;
    DAT_005261f4 = iVar3;
    if (0xffeff < uVar4) {
      thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
    }
    puVar6 = auStack_54;
    puVar8 = (undefined4 *)(DAT_005261ec + DAT_005261f4);
    for (iVar3 = 0x10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    DAT_005261f4 = DAT_005261f4 + 0x40;
  }
  return;
}

