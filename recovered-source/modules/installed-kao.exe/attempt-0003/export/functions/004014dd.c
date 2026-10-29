/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014dd thunk_FUN_00440950
 * Signature and identifiers may be inferred. Body: 004014dd-004014e1
 * Decompiler message: 
 */

undefined4 thunk_FUN_00440950(undefined1 *param_1,char *param_2,byte *param_3,uint param_4)

{
  char *pcVar1;
  byte bVar2;
  bool bVar3;
  char cVar4;
  undefined4 uVar5;
  int iVar6;
  char *pcVar7;
  undefined *puVar8;
  uint uVar9;
  char *pcVar10;
  uint uVar11;
  uint uVar12;
  char *pcVar13;
  uint uStack_a8;
  uint uStack_a4;
  uint uStack_9c;
  uint uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  uint uStack_88;
  undefined4 uStack_84;
  char acStack_80 [128];
  
  cVar4 = *param_2;
  pcVar13 = param_2;
  while (((cVar4 != '\0' && (cVar4 != '.')) && (cVar4 != '('))) {
    pcVar7 = pcVar13 + 1;
    pcVar13 = pcVar13 + 1;
    cVar4 = *pcVar7;
  }
  if (*pcVar13 == '.') {
    *pcVar13 = '\0';
    uVar5 = thunk_FUN_0042ef00(param_2);
    param_2 = (char *)thunk_FUN_0042ef00(pcVar13 + 1);
    iVar6 = FUN_00441100(&uStack_9c,&uStack_8c,uVar5,0);
    if (iVar6 == 2) {
      thunk_FUN_0043ffd0(s__s__instance_not_found__004d24a8,uVar5);
      return 2;
    }
    if (iVar6 == 1) {
      return 1;
    }
  }
  else {
    uStack_9c = 5;
    uStack_8c = 0;
  }
  cVar4 = *param_2;
  bVar3 = false;
  pcVar13 = param_2;
  if (cVar4 == '\0') {
LAB_00440a38:
    thunk_FUN_0043ffd0(s_____not_found_in___s___004d248c,param_2);
    return 2;
  }
  do {
    if (cVar4 == '\"') {
      bVar3 = !bVar3;
    }
    else if ((cVar4 == '(') && (!bVar3)) {
      if (pcVar13 == (char *)0x0) goto LAB_00440a38;
      *pcVar13 = '\0';
      pcVar7 = (char *)thunk_FUN_0042ef00(param_2);
      pcVar13 = pcVar13 + 1;
      if (*pcVar13 == '\0') {
        thunk_FUN_0043ffd0(s_____expected__004d247c);
        return 2;
      }
      uVar9 = 0xffffffff;
      pcVar10 = pcVar13;
      goto code_r0x00440a92;
    }
    cVar4 = pcVar13[1];
    pcVar13 = pcVar13 + 1;
    if (cVar4 == '\0') {
      thunk_FUN_0043ffd0(s_____not_found_in___s___004d248c,param_2);
      return 2;
    }
  } while( true );
  while( true ) {
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
    if (cVar4 == '\0') break;
code_r0x00440c5f:
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
  }
  uVar9 = ~uVar9;
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = acStack_80;
  for (uVar11 = uVar9 >> 2; uVar11 != 0; uVar11 = uVar11 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  bVar2 = param_3[2];
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23e8;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar11 = uVar9 >> 2; uVar11 != 0; uVar11 = uVar11 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  if (uVar12 == 1) {
    pcVar13 = (&PTR_DAT_004d1408)[(uint)bVar2 * 3];
  }
  else {
    if (uVar12 != 2) goto LAB_00440d8f;
    uVar9 = 0xffffffff;
    pcVar13 = (&PTR_DAT_004d1408)[(uint)bVar2 * 3];
    do {
      pcVar7 = pcVar13;
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      pcVar7 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar7;
    } while (cVar4 != '\0');
    uVar9 = ~uVar9;
    iVar6 = -1;
    pcVar13 = acStack_80;
    do {
      pcVar10 = pcVar13;
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pcVar10 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar10;
    } while (cVar4 != '\0');
    pcVar13 = pcVar7 + -uVar9;
    pcVar7 = pcVar10 + -1;
    for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
      pcVar13 = pcVar13 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
      *pcVar7 = *pcVar13;
      pcVar13 = pcVar13 + 1;
      pcVar7 = pcVar7 + 1;
    }
    uVar9 = 0xffffffff;
    pcVar13 = &DAT_004d23e0;
    do {
      pcVar7 = pcVar13;
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      pcVar7 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar7;
    } while (cVar4 != '\0');
    uVar9 = ~uVar9;
    iVar6 = -1;
    pcVar13 = acStack_80;
    do {
      pcVar10 = pcVar13;
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pcVar10 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar10;
    } while (cVar4 != '\0');
    pcVar13 = pcVar7 + -uVar9;
    pcVar7 = pcVar10 + -1;
    for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
      pcVar13 = pcVar13 + 4;
      pcVar7 = pcVar7 + 4;
    }
    bVar2 = param_3[3];
    for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
      *pcVar7 = *pcVar13;
      pcVar13 = pcVar13 + 1;
      pcVar7 = pcVar7 + 1;
    }
    pcVar13 = (&PTR_DAT_004d1408)[(uint)bVar2 * 3];
  }
  uVar9 = 0xffffffff;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23d8;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
LAB_00440d8f:
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23d4;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  thunk_FUN_0043ffd0(s__s_expected__004d2410,acStack_80);
  return 2;
  while( true ) {
    uVar9 = uVar9 - 1;
    cVar4 = *pcVar10;
    pcVar10 = pcVar10 + 1;
    if (cVar4 == '\0') break;
code_r0x00440a92:
    if (uVar9 == 0) break;
  }
  if (pcVar13[~uVar9 - 2] != ')') {
    thunk_FUN_0043ffd0(s_____not_found_in___s___004d2460,pcVar13);
    return 2;
  }
  pcVar13[~uVar9 - 2] = '\0';
  cVar4 = *pcVar13;
  uStack_a8 = 0;
  uStack_a4 = 0;
  uStack_98 = 0;
  uStack_84 = 0;
  uStack_90 = 0;
  while (cVar4 != '\0') {
    if (1 < uStack_a8) {
      thunk_FUN_0043ffd0(s_More_than_2_params__004d2448);
      break;
    }
    bVar3 = false;
    pcVar10 = pcVar13;
    while (cVar4 != '\0') {
      if (cVar4 == '\"') {
        bVar3 = !bVar3;
      }
      else if ((cVar4 == ',') && (!bVar3)) {
        if (pcVar10 != (char *)0x0) {
          *pcVar10 = '\0';
        }
        goto LAB_00440b22;
      }
      pcVar1 = pcVar10 + 1;
      pcVar10 = pcVar10 + 1;
      cVar4 = *pcVar1;
    }
    pcVar10 = (char *)0x0;
LAB_00440b22:
    puVar8 = (undefined *)thunk_FUN_0042ef00(pcVar13);
    iVar6 = FUN_00441100(&uStack_88,&uStack_94,puVar8,1);
    if (iVar6 == 0) {
      pcVar13 = (char *)(uStack_a8 + 1);
      pcVar7 = s__s__instance_not_found__param__i_004d2420;
      goto LAB_00440f57;
    }
    if (uStack_a8 == 0) {
      uStack_a4 = uStack_88;
      uStack_84 = uStack_94;
    }
    else {
      uStack_98 = uStack_88;
      uStack_90 = uStack_94;
    }
    uStack_a8 = uStack_a8 + 1;
    if (pcVar10 == (char *)0x0) break;
    pcVar13 = pcVar10 + 1;
    cVar4 = pcVar10[1];
  }
  uVar9 = 0;
  if (param_4 != 0) {
    do {
      iVar6 = __strcmpi(pcVar7,*(char **)(param_3 + 4));
      if ((iVar6 == 0) && (uStack_9c == *param_3)) {
        uVar12 = (uint)param_3[1];
        if ((uStack_a8 == uVar12) && ((uStack_a4 == param_3[2] && (uStack_98 == param_3[3])))) {
          *(undefined2 *)(param_1 + 2) = (undefined2)uStack_8c;
          *param_1 = (char)uStack_9c;
          param_1[1] = (param_1[1] ^ (byte)uVar9) & 0x7f ^ param_1[1];
          *(undefined4 *)(param_1 + 4) = uStack_84;
          *(undefined4 *)(param_1 + 8) = uStack_90;
          return 3;
        }
        uVar9 = 0xffffffff;
        pcVar13 = *(char **)(param_3 + 4);
        goto code_r0x00440c5f;
      }
      uVar9 = uVar9 + 1;
      param_3 = param_3 + 0xc;
    } while (uVar9 < param_4);
  }
  uVar9 = 0xffffffff;
  do {
    pcVar13 = pcVar7;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar13 = pcVar7 + 1;
    cVar4 = *pcVar7;
    pcVar7 = pcVar13;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  pcVar13 = pcVar13 + -uVar9;
  pcVar7 = acStack_80;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23e8;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  if (uStack_a8 != 1) {
    if (uStack_a8 != 2) goto LAB_00440f14;
    uVar9 = 0xffffffff;
    pcVar13 = (&PTR_DAT_004d1408)[uStack_a4 * 3];
    do {
      pcVar7 = pcVar13;
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      pcVar7 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar7;
    } while (cVar4 != '\0');
    uVar9 = ~uVar9;
    iVar6 = -1;
    pcVar13 = acStack_80;
    do {
      pcVar10 = pcVar13;
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pcVar10 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar10;
    } while (cVar4 != '\0');
    pcVar13 = pcVar7 + -uVar9;
    pcVar7 = pcVar10 + -1;
    for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
      pcVar13 = pcVar13 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
      *pcVar7 = *pcVar13;
      pcVar13 = pcVar13 + 1;
      pcVar7 = pcVar7 + 1;
    }
    uVar9 = 0xffffffff;
    pcVar13 = &DAT_004d23e0;
    do {
      pcVar7 = pcVar13;
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      pcVar7 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar7;
    } while (cVar4 != '\0');
    uVar9 = ~uVar9;
    iVar6 = -1;
    pcVar13 = acStack_80;
    do {
      pcVar10 = pcVar13;
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      pcVar10 = pcVar13 + 1;
      cVar4 = *pcVar13;
      pcVar13 = pcVar10;
    } while (cVar4 != '\0');
    pcVar13 = pcVar7 + -uVar9;
    pcVar7 = pcVar10 + -1;
    for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
      pcVar13 = pcVar13 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar9 = uVar9 & 3; uStack_a4 = uStack_98, uVar9 != 0; uVar9 = uVar9 - 1) {
      *pcVar7 = *pcVar13;
      pcVar13 = pcVar13 + 1;
      pcVar7 = pcVar7 + 1;
    }
  }
  uVar9 = 0xffffffff;
  pcVar13 = (&PTR_DAT_004d1408)[uStack_a4 * 3];
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23d8;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar13 = pcVar7 + -uVar9;
  pcVar7 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar7 = *(undefined4 *)pcVar13;
    pcVar13 = pcVar13 + 4;
    pcVar7 = pcVar7 + 4;
  }
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar7 = *pcVar13;
    pcVar13 = pcVar13 + 1;
    pcVar7 = pcVar7 + 1;
  }
LAB_00440f14:
  uVar9 = 0xffffffff;
  pcVar13 = &DAT_004d23d4;
  do {
    pcVar7 = pcVar13;
    if (uVar9 == 0) break;
    uVar9 = uVar9 - 1;
    pcVar7 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar7;
  } while (cVar4 != '\0');
  uVar9 = ~uVar9;
  iVar6 = -1;
  pcVar13 = acStack_80;
  do {
    pcVar10 = pcVar13;
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar10 = pcVar13 + 1;
    cVar4 = *pcVar13;
    pcVar13 = pcVar10;
  } while (cVar4 != '\0');
  pcVar7 = pcVar7 + -uVar9;
  pcVar10 = pcVar10 + -1;
  for (uVar12 = uVar9 >> 2; uVar12 != 0; uVar12 = uVar12 - 1) {
    *(undefined4 *)pcVar10 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pcVar10 = pcVar10 + 4;
  }
  pcVar13 = acStack_80;
  for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
    *pcVar10 = *pcVar7;
    pcVar7 = pcVar7 + 1;
    pcVar10 = pcVar10 + 1;
  }
  puVar8 = (&PTR_DAT_004d1408)[uStack_9c * 3];
  pcVar7 = s_Member__stype___s_not_found__004d23ec;
LAB_00440f57:
  thunk_FUN_0043ffd0(pcVar7,puVar8,pcVar13);
  return 2;
}

