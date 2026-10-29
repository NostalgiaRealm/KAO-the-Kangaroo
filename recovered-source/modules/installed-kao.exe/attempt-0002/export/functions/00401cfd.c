/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cfd thunk_FUN_004a6f20
 * Signature and identifiers may be inferred. Body: 00401cfd-00401d01
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_004a6f20(undefined4 param_1,int param_2)

{
  char cVar1;
  bool bVar2;
  short sVar3;
  HWND pHVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  HWND _Str1;
  HANDLE pvVar8;
  uint uVar9;
  uint uVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iVar13;
  HWND nCmdShow;
  int iVar14;
  char *pcVar15;
  HWND pHVar16;
  HWND pHVar17;
  int iStack_48c;
  char acStack_488 [16];
  undefined4 uStack_478;
  undefined4 uStack_474;
  undefined4 *puStack_470;
  undefined4 uStack_46c;
  undefined4 uStack_468;
  undefined4 uStack_464;
  undefined1 auStack_450 [4];
  undefined4 uStack_44c;
  CHAR aCStack_448 [4];
  undefined4 uStack_444;
  undefined4 auStack_438 [2];
  undefined4 uStack_430;
  undefined4 uStack_42c;
  code *pcStack_428;
  undefined4 uStack_420;
  undefined4 uStack_41c;
  char *pcStack_414;
  char *pcStack_408;
  char *pcStack_40;
  undefined4 uStack_30;
  
  uVar11 = 0;
  uStack_444 = 0;
  uStack_44c = 0;
  DAT_00635514 = param_1;
  uStack_464 = 0x4a6f47;
  CallDLL();
  if (param_2 != 0) {
    return 0;
  }
  uStack_464 = 0x72;
  uStack_468 = param_1;
  pcStack_408 = s_xxxxxxxx_004dfb6c;
  uStack_41c = param_1;
  pcStack_428 = reviewed_ilt_target_004a6bf0;
  pcStack_414 = (char *)0x0;
  uStack_46c = 0x4a6f75;
  uStack_420 = CallDLL();
  uStack_46c = 4;
  pcStack_414 = s_xxxxxxxx_004dfb78;
  puStack_470 = (undefined4 *)0x4a6f89;
  uStack_41c = CallDLL();
  auStack_438[0] = 3;
  uStack_430 = 0;
  puStack_470 = auStack_438;
  uStack_42c = 0;
  uStack_474 = 0x4a6fa8;
  sVar3 = CallDLL();
  if (sVar3 == 0) {
    return 0;
  }
  uStack_474 = 0;
  uStack_478 = param_1;
  acStack_488[0xc] = '\0';
  acStack_488[0xd] = '\0';
  acStack_488[0xe] = '\0';
  acStack_488[0xf] = '\0';
  acStack_488[8] = '\0';
  acStack_488[9] = '\0';
  acStack_488[10] = '\0';
  acStack_488[0xb] = '\0';
  acStack_488[4] = '\x01';
  acStack_488[5] = '\0';
  acStack_488[6] = '\0';
  acStack_488[7] = '\0';
  acStack_488[0] = '\x01';
  acStack_488[1] = '\0';
  acStack_488[2] = '\0';
  acStack_488[3] = '\0';
  iStack_48c = 0;
  pcVar15 = s_xxxxxxxx_004dfb6c;
  iVar14 = 0;
  pHVar4 = (HWND)CallDLL(0,s_xxxxxxxx_004dfb6c,s__kao__004dfcbc,0xcf0000,0);
  pHVar16 = pHVar4;
  CallDLL(pHVar4,uStack_30);
  nCmdShow = pHVar4;
  CallDLL();
  DAT_00634ce8 = pHVar4;
  thunk_FUN_0044d440(s_kao_ini_004dfcb0);
  bVar2 = false;
  DAT_00635110 = DAT_0055a0c0;
  DAT_00557d44 = DAT_0055a0c0;
  if (DAT_0055a0c0 == 0) {
    DAT_00632c9c = 0;
    _strncpy((char *)&DAT_00635114,pcStack_40,0x3ff);
    pcVar5 = (char *)thunk_FUN_0042ef00(&DAT_00635114);
    pHVar17 = pHVar16;
    while (pHVar16 = pHVar17, *pcVar5 != '\0') {
      pcVar7 = _strchr(pcVar5,0x20);
      if (pcVar7 != (char *)0x0) {
        *pcVar7 = '\0';
      }
      _Str1 = (HWND)thunk_FUN_0042ef00(pcVar5);
      iVar6 = __strcmpi((char *)_Str1,s__nodebug_004dfc70);
      if (iVar6 == 0) {
        uVar11 = 3;
        pHVar4 = (HWND)pcVar15;
        pHVar16 = pHVar17;
      }
      else {
        iVar6 = __strcmpi((char *)_Str1,&DAT_004dfc68);
        if (iVar6 == 0) {
          uVar11 = 0;
          pHVar4 = (HWND)pcVar15;
          pHVar16 = pHVar17;
        }
        else {
          iVar6 = __strcmpi((char *)_Str1,s__close_004dfc60);
          if (iVar6 == 0) {
            uVar11 = 2;
            pHVar4 = (HWND)pcVar15;
            pHVar16 = pHVar17;
          }
          else {
            iVar6 = __strcmpi((char *)_Str1,&DAT_004dfc5c);
            pHVar4 = (HWND)pcVar15;
            pHVar16 = pHVar17;
            if (((iVar6 != 0) &&
                (iVar6 = __strcmpi((char *)_Str1,&DAT_004dfc58), pHVar4 = (HWND)pcVar15,
                pHVar16 = pHVar17, iVar6 != 0)) &&
               (iVar6 = __strcmpi((char *)_Str1,&DAT_004dfc54), pHVar4 = (HWND)pcVar15,
               pHVar16 = pHVar17, iVar6 != 0)) {
              iVar6 = __strcmpi((char *)_Str1,s__demsave_004dfc48);
              if (iVar6 == 0) {
                DAT_0063552c = 1;
                pHVar4 = (HWND)pcVar15;
                pHVar16 = pHVar17;
              }
              else {
                iVar6 = __strcmpi((char *)_Str1,s__noprglog_004dfc3c);
                if (iVar6 == 0) {
                  DAT_00635110 = 1;
                  pHVar4 = (HWND)pcVar15;
                  pHVar16 = pHVar17;
                }
                else {
                  iVar6 = __strcmpi((char *)_Str1,s__noidedebug_004dfc2c);
                  if (iVar6 == 0) {
                    DAT_004dfb64 = 0;
                    pHVar4 = (HWND)pcVar15;
                    pHVar16 = pHVar17;
                  }
                  else {
                    iVar6 = FUN_004c0fb0();
                    if (iVar6 == 0) {
                      DAT_005581c8 = 1;
                      FUN_004b361a(_Str1 + 2,s__f__f__f_004dc758,&DAT_005581cc,&DAT_005581d0,
                                   &DAT_005581d4);
                      pHVar4 = (HWND)pcVar15;
                      pHVar16 = pHVar17;
                    }
                    else {
                      iVar6 = __strcmpi((char *)_Str1,s__loadtest_004dfc88);
                      if (iVar6 == 0) {
                        DAT_00557d90 = 1;
                        pHVar4 = (HWND)pcVar15;
                        pHVar16 = pHVar17;
                      }
                      else {
                        iVar6 = __strcmpi((char *)_Str1,s__dumpid_004dfc7c);
                        pHVar4 = (HWND)pcVar15;
                        pHVar16 = _Str1;
                        if (iVar6 == 0) {
                          bVar2 = true;
                          pHVar16 = pHVar17;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      pcVar15 = (char *)pHVar4;
      if (pcVar7 == (char *)0x0) break;
      pcVar5 = (char *)thunk_FUN_0042ef00(pcVar7 + 1);
      pcVar15 = (char *)pHVar4;
      pHVar17 = pHVar16;
    }
  }
  else {
    uVar9 = 0xffffffff;
    uVar11 = 3;
    do {
      pcVar5 = pcStack_40;
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      pcVar5 = pcStack_40 + 1;
      cVar1 = *pcStack_40;
      pcStack_40 = pcVar5;
    } while (cVar1 != '\0');
    uVar9 = ~uVar9;
    pcVar5 = pcVar5 + -uVar9;
    pcVar7 = (char *)&DAT_00635114;
    for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar9 = uVar9 & 3; uVar9 != 0; uVar9 = uVar9 - 1) {
      *pcVar7 = *pcVar5;
      pcVar5 = pcVar5 + 1;
      pcVar7 = pcVar7 + 1;
    }
    pcVar5 = (char *)thunk_FUN_0042ef00(&DAT_00635114);
    pHVar4 = (HWND)pcVar15;
    iVar6 = __strcmpi(pcVar5,s__tatedebug_004dfca0);
    if (iVar6 == 0) {
      uVar9 = 0xffffffff;
      pcVar15 = &DAT_00522c90;
      do {
        pcVar5 = pcVar15;
        if (uVar9 == 0) break;
        uVar9 = uVar9 - 1;
        pcVar5 = pcVar15 + 1;
        cVar1 = *pcVar15;
        pcVar15 = pcVar5;
      } while (cVar1 != '\0');
      uVar9 = ~uVar9;
      uVar11 = 2;
      _DAT_00635538 = 1;
      pcVar5 = pcVar5 + -uVar9;
      pcVar7 = (char *)&DAT_00635114;
      for (uVar10 = uVar9 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
        *(undefined4 *)pcVar7 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        pcVar7 = pcVar7 + 4;
      }
      for (uVar9 = uVar9 & 3; pcVar15 = (char *)pHVar4, uVar9 != 0; uVar9 = uVar9 - 1) {
        *pcVar7 = *pcVar5;
        pcVar5 = pcVar5 + 1;
        pcVar7 = pcVar7 + 1;
      }
    }
    else {
      iVar6 = __strcmpi(pcVar5,s__loadtest_004dfc88);
      if (iVar6 == 0) {
        DAT_00557d90 = 1;
        pcVar15 = (char *)pHVar4;
      }
      else {
        iVar6 = __strcmpi(pcVar5,s__dumpid_004dfc7c);
        pcVar15 = (char *)pHVar4;
        if (iVar6 == 0) {
          bVar2 = true;
          uVar11 = 2;
        }
      }
    }
  }
  thunk_FUN_0042e980(s_kao_log_004dfc94,DAT_00557d44,DAT_004dfb64,uVar11);
  if (bVar2) {
    acStack_488[0] = s_idididididididi_004dfbac[0];
    acStack_488[1] = s_idididididididi_004dfbac[1];
    acStack_488[2] = s_idididididididi_004dfbac[2];
    acStack_488[3] = s_idididididididi_004dfbac[3];
    acStack_488[8] = s_idididididididi_004dfbac[8];
    acStack_488[9] = s_idididididididi_004dfbac[9];
    acStack_488[10] = s_idididididididi_004dfbac[10];
    acStack_488[0xb] = s_idididididididi_004dfbac[0xb];
    acStack_488[4] = s_idididididididi_004dfbac[4];
    acStack_488[5] = s_idididididididi_004dfbac[5];
    acStack_488[6] = s_idididididididi_004dfbac[6];
    acStack_488[7] = s_idididididididi_004dfbac[7];
    acStack_488[0xc] = s_idididididididi_004dfbac[0xc];
    acStack_488[0xd] = s_idididididididi_004dfbac[0xd];
    acStack_488[0xe] = s_idididididididi_004dfbac[0xe];
    acStack_488[0xf] = s_idididididididi_004dfbac[0xf];
    iVar6 = 0;
    do {
      acStack_488[iVar6] = acStack_488[iVar6] + -0x12;
      iVar6 = iVar6 + 1;
    } while (iVar6 < 0xf);
    thunk_FUN_0042ebd0(s_UniqueId____s__004dfb98,acStack_488);
  }
  thunk_FUN_0044b880();
  iVar6 = thunk_FUN_00495f40();
  while (iVar6 == 0) {
    thunk_FUN_00451800();
    ShowWindow((HWND)0x0,(int)nCmdShow);
    iVar6 = MessageBoxA(DAT_00634ce8,aCStack_448,&DAT_004dfc0c,0x15);
    if (iVar6 != 4) {
      FUN_004b4287(1);
      goto LAB_004a73e2;
    }
    nCmdShow = (HWND)0x5;
    ShowWindow(DAT_00634ce8,5);
    iVar6 = thunk_FUN_00495f40();
  }
  thunk_FUN_00499540();
  if ((DAT_0055a0a8 == 0) && (DAT_0055a0b0 == 0)) {
    uVar11 = 1;
  }
  else {
LAB_004a73e2:
    uVar11 = 0;
  }
  thunk_FUN_0049e510(pHVar4,uVar11);
  if (DAT_0055a0a8 == 0) {
    DAT_00635520 = DAT_0055a0a0;
    DAT_00635528 = DAT_0055a0a4;
    DAT_00635524 = thunk_FUN_004a69a0(DAT_004d344c,DAT_004d3450,DAT_004d3454,DAT_0055a0a0,
                                      DAT_0055a0ac,&DAT_00635528);
    if (DAT_00635524 < 0) {
      thunk_FUN_00451800();
      thunk_FUN_0042ec60(&uStack_44c);
    }
    DAT_004dfb58 = (DAT_0055a0ac != 0) + 1;
  }
  else {
    DAT_004dfb54 = 0;
    iVar6 = thunk_FUN_004a18d0(DAT_00635514,pHVar4);
    if (iVar6 == 0) goto LAB_004a76d1;
    DAT_004dfb54 = 1;
  }
  if (DAT_00635530 == 0) {
    _DAT_005ccf8c = (uint)(DAT_0055a0b8 != 0);
    DAT_005ccf78 = DAT_0055a0b0;
    DAT_005ccf7c = (DAT_0055a0b4 != 0) + 1;
    _DAT_005ccf84 = DAT_004d3458;
    DAT_005ccf80 = DAT_004d345c;
    thunk_FUN_0049e480(pHVar4,&DAT_005ccf78);
    thunk_FUN_004065d0();
    pHVar4 = (HWND)pcVar15;
  }
  else {
    _DAT_005ccf8c = (uint)(DAT_0055a0b8 != 0);
    DAT_005ccf78 = 0;
    DAT_005ccf7c = (DAT_0055a0b4 != 0) + 1;
    _DAT_005ccf84 = DAT_004d3458;
    DAT_005ccf80 = DAT_004d345c;
    pHVar4 = (HWND)pcVar15;
  }
  (*DAT_005ccd40)(DAT_00635528);
  iVar6 = DAT_004dfb58;
  iVar13 = DAT_00635524;
  (*DAT_005ccd44)();
  (*DAT_005ccd84)(DAT_00635528,&iStack_48c,auStack_450,iVar13,iVar6);
  if ((iStack_48c == 0) || (_DAT_0055ac68 = 0, DAT_00635520 != 0)) {
    _DAT_0055ac68 = 1;
  }
  (*DAT_005ccd80)(0x3f800000);
  puVar12 = &DAT_0055a6b4;
  for (iVar6 = 0x45; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar12 = 0;
    puVar12 = puVar12 + 1;
  }
  pvVar8 = GetCurrentProcess();
  DAT_00635518 = CallDLL(pvVar8);
  pvVar8 = GetCurrentThread();
  DAT_00634d0c = CallDLL(pvVar8);
  if (iVar14 == 1) {
    pvVar8 = GetCurrentProcess();
    CallDLL(pvVar8);
  }
  else if (iVar14 == 2) {
    pvVar8 = GetCurrentProcess();
    CallDLL(pvVar8);
  }
  pvVar8 = GetCurrentThread();
  CallDLL(pvVar8);
  thunk_FUN_0045c3e0(DAT_00634ce8,0);
  thunk_FUN_0045c440();
  DAT_004d5da0 = (float)(uint)(DAT_0055ac20 + DAT_0055ac28) * 7.629511e-06;
  if (1.0 < DAT_004d5da0) {
    DAT_004d5da0 = 1.0;
  }
  DAT_0055ab34 = DAT_004d5da0;
  thunk_FUN_0042ebd0(s_Init__Mixer__WaveOut__Start___6__004dfbc0,(double)DAT_004d5da0,DAT_0055ac28,
                     DAT_0055ac20);
  thunk_FUN_0044c1e0(pHVar16);
  thunk_FUN_0042eb90();
LAB_004a76d1:
  CallDLL(pHVar4);
  return 0;
}

