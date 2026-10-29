/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f8b thunk_FUN_00441610
 * Signature and identifiers may be inferred. Body: 00402f8b-00402f8f
 * Decompiler message: 
 */

void thunk_FUN_00441610(char *param_1)

{
  char cVar1;
  bool bVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  char *pcVar9;
  size_t _Count;
  char *pcVar10;
  int iVar11;
  int *piVar12;
  char *pcVar13;
  char *pcVar14;
  char *pcVar15;
  int iStack_814;
  int iStack_808;
  char acStack_800 [2048];
  
  do {
    iVar11 = 0;
    bVar2 = false;
    iStack_814 = 0;
    pcVar10 = param_1;
    if (*param_1 != '\0') {
LAB_00441635:
      iVar5 = FUN_004b32c2((int)*pcVar10);
      pcVar9 = pcVar10;
      if ((iVar5 != 0) || (*pcVar10 == '_')) {
        do {
          do {
            pcVar9 = pcVar9 + 1;
            iVar11 = FUN_004b33e5((int)*pcVar9);
          } while (iVar11 != 0);
        } while (*pcVar9 == '_');
        _Count = (int)pcVar9 - (int)pcVar10;
        iVar11 = 0;
        piVar12 = &DAT_005475c0;
        iStack_808 = 0;
        if (0 < DAT_005495d8) {
          do {
            iVar5 = FUN_004c0fb0(*piVar12,pcVar10,_Count);
            if ((iVar5 == 0) && (*(char *)(*piVar12 + _Count) == '\0')) {
              pcVar15 = (char *)piVar12[1];
              uVar7 = 0xffffffff;
              pcVar13 = pcVar15;
              goto code_r0x004416d3;
            }
            piVar12 = piVar12 + 2;
            iVar11 = iVar11 + 1;
            iStack_808 = iVar11;
          } while (iVar11 < DAT_005495d8);
        }
        goto LAB_0044170f;
      }
      goto LAB_0044173c;
    }
LAB_0044186a:
    uVar7 = 0xffffffff;
    acStack_800[iVar11] = '\0';
    pcVar10 = acStack_800;
    do {
      pcVar9 = pcVar10;
      if (uVar7 == 0) break;
      uVar7 = uVar7 - 1;
      pcVar9 = pcVar10 + 1;
      cVar3 = *pcVar10;
      pcVar10 = pcVar9;
    } while (cVar3 != '\0');
    uVar7 = ~uVar7;
    pcVar10 = pcVar9 + -uVar7;
    pcVar9 = param_1;
    for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
      *(undefined4 *)pcVar9 = *(undefined4 *)pcVar10;
      pcVar10 = pcVar10 + 4;
      pcVar9 = pcVar9 + 4;
    }
    for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
      *pcVar9 = *pcVar10;
      pcVar10 = pcVar10 + 1;
      pcVar9 = pcVar9 + 1;
    }
    if (!bVar2) {
      return;
    }
  } while( true );
  while( true ) {
    uVar7 = uVar7 - 1;
    pcVar14 = pcVar13 + 1;
    cVar3 = *pcVar13;
    pcVar13 = pcVar14;
    if (cVar3 == '\0') break;
code_r0x004416d3:
    pcVar14 = pcVar13;
    if (uVar7 == 0) break;
  }
  uVar7 = ~uVar7;
  bVar2 = true;
  pcVar13 = pcVar14 + -uVar7;
  pcVar14 = acStack_800 + iStack_814;
  for (uVar8 = uVar7 >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
    *(undefined4 *)pcVar14 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar14 = pcVar14 + 4;
  }
  for (uVar7 = uVar7 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
    *pcVar14 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar14 = pcVar14 + 1;
  }
  uVar7 = 0xffffffff;
  do {
    if (uVar7 == 0) break;
    uVar7 = uVar7 - 1;
    cVar3 = *pcVar15;
    pcVar15 = pcVar15 + 1;
  } while (cVar3 != '\0');
  iStack_814 = iStack_814 + (~uVar7 - 1);
  iStack_808 = iVar11;
LAB_0044170f:
  iVar11 = iStack_814;
  if (iStack_808 == DAT_005495d8) {
    _strncpy(acStack_800 + iStack_814,pcVar10,_Count);
    iVar11 = iStack_814 + _Count;
    iStack_814 = iVar11;
  }
LAB_0044173c:
  if (*pcVar9 == '\0') goto LAB_0044186a;
  if (*pcVar9 == '\"') {
    acStack_800[iVar11] = '\"';
    cVar3 = pcVar9[1];
    while( true ) {
      if (cVar3 == '\"') break;
      acStack_800[iVar11 + 1] = cVar3;
      cVar3 = pcVar9[2];
      iVar11 = iVar11 + 1;
      pcVar9 = pcVar9 + 1;
    }
    acStack_800[iVar11 + 1] = pcVar9[1];
    iVar11 = iVar11 + 2;
    pcVar10 = pcVar9 + 2;
    iStack_814 = iVar11;
  }
  else {
    iVar5 = _strncmp(pcVar9,&DAT_004d251c,2);
    if (iVar5 == 0) {
      bVar2 = true;
      pcVar10 = pcVar9 + 2;
    }
    else {
      cVar3 = *pcVar9;
      iVar5 = FUN_004b32c2((int)cVar3);
      if ((iVar5 == 0) && (cVar3 != '_')) {
        iVar5 = FUN_004b3340((int)cVar3);
        if (iVar5 == 0) {
          if ((cVar3 == '#') || (cVar3 == '\"')) {
            cVar3 = '\x02';
          }
          else {
            cVar3 = '\x03';
          }
        }
        else {
          cVar3 = '\x01';
        }
      }
      else {
        cVar3 = '\0';
      }
      cVar1 = pcVar9[1];
      acStack_800[iVar11] = *pcVar9;
      iVar5 = iVar11;
      while( true ) {
        pcVar10 = pcVar9 + 1;
        iVar11 = iVar5 + 1;
        iStack_814 = iVar11;
        if (cVar1 == '\0') break;
        iVar6 = FUN_004b32c2((int)cVar1);
        if ((iVar6 == 0) && (cVar1 != '_')) {
          iVar6 = FUN_004b3340((int)cVar1);
          if (iVar6 == 0) {
            if ((cVar1 == '#') || (cVar1 == '\"')) break;
            cVar4 = '\x03';
          }
          else {
            cVar4 = '\x01';
          }
        }
        else {
          cVar4 = '\0';
        }
        if ((cVar3 == '\x03') && (cVar4 == '\0')) break;
        cVar1 = pcVar9[2];
        acStack_800[iVar5 + 1] = *pcVar10;
        cVar3 = cVar4;
        iVar5 = iVar11;
        pcVar9 = pcVar10;
      }
    }
  }
  if (*pcVar10 == '\0') goto LAB_0044186a;
  goto LAB_00441635;
}

