/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402243 thunk_FUN_004afc40
 * Signature and identifiers may be inferred. Body: 00402243-00402247
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004afc40(void)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  undefined4 *puVar7;
  char *pcVar8;
  char acStack_40 [64];
  
  _DAT_006473d4 = 1;
  iVar5 = 0;
  puVar7 = &DAT_00644f78;
  for (iVar2 = 0xaa; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar7 = 0;
    puVar7 = puVar7 + 1;
  }
  do {
    if (iVar5 == 0) {
      uVar3 = 0xffffffff;
      pcVar6 = s_current_sav_004e01c8;
      do {
        pcVar8 = pcVar6;
        if (uVar3 == 0) break;
        uVar3 = uVar3 - 1;
        pcVar8 = pcVar6 + 1;
        cVar1 = *pcVar6;
        pcVar6 = pcVar8;
      } while (cVar1 != '\0');
      uVar3 = ~uVar3;
      pcVar6 = pcVar8 + -uVar3;
      pcVar8 = acStack_40;
      for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
        *(undefined4 *)pcVar8 = *(undefined4 *)pcVar6;
        pcVar6 = pcVar6 + 4;
        pcVar8 = pcVar8 + 4;
      }
      for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
        *pcVar8 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        pcVar8 = pcVar8 + 1;
      }
    }
    else {
      FUN_004b364e(acStack_40,s_kao_i_sav_004e01bc,iVar5);
    }
    uVar3 = 0xffffffff;
    pcVar6 = acStack_40;
    do {
      pcVar8 = pcVar6;
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      pcVar8 = pcVar6 + 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar8;
    } while (cVar1 != '\0');
    uVar3 = ~uVar3;
    pcVar6 = pcVar8 + -uVar3;
    pcVar8 = &DAT_00644f7c + iVar5 * 0x44;
    for (uVar4 = uVar3 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
      *(undefined4 *)pcVar8 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar8 = pcVar8 + 4;
    }
    for (uVar3 = uVar3 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
      *pcVar8 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar8 = pcVar8 + 1;
    }
    iVar2 = FUN_004b4199(acStack_40,&DAT_004d30f8);
    if (iVar2 != 0) {
      FUN_004b40cc(iVar2);
    }
    uVar3 = (uint)(iVar2 == 0);
    (&DAT_00644f78)[iVar5 * 0x11] = uVar3;
    if ((uVar3 == 0) && (iVar5 != 0)) {
      _DAT_006473d4 = 0;
    }
    iVar5 = iVar5 + 1;
    if (9 < iVar5) {
      return;
    }
  } while( true );
}

