/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040264e thunk_FUN_004b0500
 * Signature and identifiers may be inferred. Body: 0040264e-00402652
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004b0500(void)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  char *pcVar7;
  undefined4 *puVar8;
  char *pcVar9;
  char acStack_40 [64];
  
  thunk_FUN_0042ebd0(s_Init__WorldMap_004e0470);
  DAT_00645228 = thunk_FUN_0049e5c0(s_engine_cheat_004e0460,0);
  thunk_FUN_004b0e70();
  thunk_FUN_004ad790();
  thunk_FUN_004af8c0();
  _DAT_006473d4 = 1;
  puVar8 = &DAT_00644f78;
  for (iVar4 = 0xaa; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar8 = 0;
    puVar8 = puVar8 + 1;
  }
  iVar4 = 0;
  do {
    if (iVar4 == 0) {
      uVar5 = 0xffffffff;
      pcVar7 = s_current_sav_004e01c8;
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
      pcVar9 = acStack_40;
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
    }
    else {
      FUN_004b364e(acStack_40,s_kao_i_sav_004e01bc,iVar4);
    }
    uVar5 = 0xffffffff;
    pcVar7 = acStack_40;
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
    pcVar9 = &DAT_00644f7c + iVar4 * 0x44;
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
    iVar2 = FUN_004b4199(acStack_40,&DAT_004d30f8);
    if (iVar2 != 0) {
      FUN_004b40cc(iVar2);
    }
    uVar5 = (uint)(iVar2 == 0);
    (&DAT_00644f78)[iVar4 * 0x11] = uVar5;
    if ((uVar5 == 0) && (iVar4 != 0)) {
      _DAT_006473d4 = 0;
    }
    iVar4 = iVar4 + 1;
    if (9 < iVar4) {
      DAT_00644f70 = 0xffffffff;
      if (DAT_00644f78 == 0) {
        thunk_FUN_00448530();
        uVar3 = FUN_004afee0(0);
        thunk_FUN_00448550();
        thunk_FUN_00448590(uVar3);
        return;
      }
      thunk_FUN_004af730();
      return;
    }
  } while( true );
}

