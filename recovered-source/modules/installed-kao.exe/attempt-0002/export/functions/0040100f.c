/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040100f thunk_FUN_0049d6c0
 * Signature and identifiers may be inferred. Body: 0040100f-00401013
 * Decompiler message: 
 */

void thunk_FUN_0049d6c0(void)

{
  char cVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  
  iVar3 = -1;
  uVar5 = 0;
  iVar6 = 0;
  puVar2 = &DAT_005cd464;
  do {
    if (((puVar2[-0x11] != 0) && (uVar5 < *puVar2)) && (puVar2[2] != 0)) {
      iVar3 = iVar6;
      uVar5 = *puVar2;
    }
    puVar2 = puVar2 + 0x16;
    iVar6 = iVar6 + 1;
  } while (puVar2 < &DAT_005e3464);
  if (iVar3 != -1) {
    iVar6 = 0;
    puVar2 = &DAT_005cd464;
    uVar4 = (&DAT_005cd468)[iVar3 * 0x16];
    do {
      if (((puVar2[-0x11] != 0) && (*puVar2 == uVar5)) && ((uVar4 < puVar2[1] && (puVar2[2] != 0))))
      {
        iVar3 = iVar6;
        uVar4 = puVar2[1];
      }
      puVar2 = puVar2 + 0x16;
      iVar6 = iVar6 + 1;
    } while (puVar2 < &DAT_005e3464);
    if ((iVar3 != -1) && (DAT_005e3564 == 0)) {
      iVar6 = (**(code **)(*(int *)(&DAT_005cd418)[iVar3 * 0x16] + 8))
                        ((int *)(&DAT_005cd418)[iVar3 * 0x16]);
      if (iVar6 != 0) {
        thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
      }
      uVar5 = 0xffffffff;
      DAT_005e356c = DAT_005e356c - (&DAT_005cd468)[iVar3 * 0x16];
      pcVar7 = &DAT_005e7d08;
      do {
        pcVar8 = pcVar7;
        if (uVar5 == 0) break;
        uVar5 = uVar5 - 1;
        pcVar8 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar8;
      } while (cVar1 != '\0');
      uVar5 = ~uVar5;
      (&DAT_005cd420)[iVar3 * 0x16] = 0;
      pcVar7 = pcVar8 + -uVar5;
      pcVar8 = &DAT_005cd424 + iVar3 * 0x58;
      for (uVar4 = uVar5 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar8 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar8 = pcVar8 + 4;
      }
      for (uVar5 = uVar5 & 3; uVar5 != 0; uVar5 = uVar5 - 1) {
        *pcVar8 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar8 = pcVar8 + 1;
      }
    }
  }
  return;
}

