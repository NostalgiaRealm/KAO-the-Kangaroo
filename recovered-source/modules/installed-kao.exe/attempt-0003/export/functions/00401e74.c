/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e74 thunk_FUN_004afd70
 * Signature and identifiers may be inferred. Body: 00401e74-00401e78
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004afd70(void)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  undefined4 *puVar8;
  char *pcVar9;
  char acStack_40 [64];
  
  _DAT_006473d4 = 1;
  iVar6 = 0;
  puVar8 = &DAT_00644f78;
  for (iVar3 = 0xaa; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  do {
    if (iVar6 == 0) {
      uVar4 = 0xffffffff;
      pcVar7 = s_current_sav_004e01c8;
      do {
        pcVar9 = pcVar7;
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        pcVar9 = pcVar7 + 1;
        cVar1 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar1 != '\0');
      uVar4 = ~uVar4;
      pcVar7 = pcVar9 + -uVar4;
      pcVar9 = acStack_40;
      for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
        *pcVar9 = *pcVar7;
        pcVar7 = pcVar7 + 1;
        pcVar9 = pcVar9 + 1;
      }
    }
    else {
      FUN_004b364e(acStack_40,s_kao_i_sav_004e01bc,iVar6);
    }
    uVar4 = 0xffffffff;
    pcVar7 = acStack_40;
    do {
      pcVar9 = pcVar7;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar9 = pcVar7 + 1;
      cVar1 = *pcVar7;
      pcVar7 = pcVar9;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar7 = pcVar9 + -uVar4;
    pcVar9 = &DAT_00644f7c + iVar6 * 0x44;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      pcVar9 = pcVar9 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar9 = *pcVar7;
      pcVar7 = pcVar7 + 1;
      pcVar9 = pcVar9 + 1;
    }
    iVar3 = FUN_004b4199(acStack_40,&DAT_004d30f8);
    if (iVar3 != 0) {
      FUN_004b40cc(iVar3);
    }
    uVar4 = (uint)(iVar3 == 0);
    (&DAT_00644f78)[iVar6 * 0x11] = uVar4;
    if ((uVar4 == 0) && (iVar6 != 0)) {
      _DAT_006473d4 = 0;
    }
    iVar6 = iVar6 + 1;
    if (9 < iVar6) {
      DAT_00644f70 = 0xffffffff;
      if (DAT_00644f78 == 0) {
        thunk_FUN_00448530();
        uVar2 = FUN_004afee0(0);
        thunk_FUN_00448550();
        thunk_FUN_00448590(uVar2);
        return;
      }
      thunk_FUN_004af730();
      return;
    }
  } while( true );
}

