/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00449b50 FUN_00449b50
 * Signature and identifiers may be inferred. Body: 00449b50-0044a1cf
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00449b50(int param_1,int param_2,int param_3,int param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  float10 fVar8;
  
  iVar3 = DAT_0055ac20;
  if (param_3 != 0) {
    if (param_3 == 2) {
      if (param_1 == 0x15) {
        DAT_005581b8 = 0;
        thunk_FUN_004070e0(DAT_004d5da4);
        return 1;
      }
      if (param_1 == 0x16) {
        DAT_005581b8 = 0;
        if (DAT_0055ac28 == 0) {
          iVar2 = __ftol();
        }
        else {
          iVar2 = __ftol();
          if (0xffff < iVar2) {
            iVar2 = 0xffff;
          }
        }
        if (iVar3 == 0) {
          iVar3 = __ftol();
        }
        else {
          iVar3 = __ftol();
          if (0xffff < iVar3) {
            iVar3 = 0xffff;
          }
        }
        thunk_FUN_0045c400(0,iVar3,iVar2);
        return 1;
      }
      if (param_1 == 0x17) {
        DAT_005581b8 = 0;
        fVar8 = (float10)thunk_FUN_0045a410(DAT_004d5da8);
        DAT_004d2d4c = (float)fVar8;
        (*DAT_005ccd80)(DAT_004d2d4c);
        return 1;
      }
      return 0;
    }
    if ((param_3 != 1) && (param_3 != 3)) {
      if (param_3 != 4) {
        return 0;
      }
      if (param_1 == 0x15) {
        thunk_FUN_0042ebd0(s_MENU_UNSELECT__MNU_MSXCTRL___i____004d30a8,DAT_0055ace8,DAT_006473cc,
                           DAT_004d2d60);
        if (((DAT_0055ace8 == 0) && (DAT_006473cc == 0)) && (DAT_004d2d60 == 0)) {
          DAT_004d2d60 = -1;
          thunk_FUN_00406fb0();
        }
        return 1;
      }
      if (param_1 == 0x16) {
        if (-1 < DAT_004d2d5c) {
          thunk_FUN_0049e950(DAT_004d2d5c,0);
          DAT_004d2d5c = -1;
        }
        return 1;
      }
      return 0;
    }
    switch(param_1) {
    case 10:
    case 0xb:
      if (param_4 == 2) {
        if (DAT_006473cc == 0) {
          thunk_FUN_0042ebd0(s_show_map_004d309c);
          DAT_006473cc = 1;
          DAT_00632cb4 = DAT_00632cb4 | 4;
          thunk_FUN_004a4d50();
          thunk_FUN_0045a340(0);
        }
        if (((&DAT_00644f78)[param_2 * 0x11] != 0) ||
           (iVar3 = thunk_FUN_004af120(param_2), iVar3 == 0)) {
          thunk_FUN_004af730();
        }
      }
      return 1;
    default:
      return 0;
    case 0xe:
      if (DAT_006473cc < 1) {
        return 1;
      }
      DAT_006473cc = 0;
      DAT_00632cb4 = DAT_00632cb4 & 0xfffffffb;
      thunk_FUN_004a4dc0();
      thunk_FUN_0045a340(1);
      if (param_3 != 3) {
        return 1;
      }
switchD_0044a0ad_caseD_f:
      thunk_FUN_004af120(0);
      return 1;
    case 0xf:
      goto switchD_0044a0ad_caseD_f;
    case 0x15:
      thunk_FUN_0042ebd0(s_MENU_SELECT___MENU_ESCAPE__MNU_M_004d305c,DAT_0055ace8,DAT_006473cc,
                         DAT_004d2d60);
      if (((DAT_0055ace8 == 0) && (DAT_006473cc == 0)) && (DAT_004d2d60 < 0)) {
        thunk_FUN_00407040();
        DAT_004d2d60 = 0;
      }
      return 1;
    case 0x16:
      if (DAT_004d2d5c < 0) {
        DAT_004d2d5c = thunk_FUN_0049e620(DAT_004d2d64,0,0,0,0,0);
      }
      return 1;
    }
  }
  switch(param_1) {
  case 1:
    DAT_00557d38 = 1;
    DAT_004d2d48 = 1 << ((byte)param_2 & 0x1f);
    DAT_0056600c = 3;
    DAT_005581ac = 0;
    DAT_0055819c = thunk_FUN_004b1a50();
    uVar4 = 0xffffffff;
    pcVar6 = (char *)(&DAT_00557760)[DAT_0055819c];
    do {
      pcVar7 = pcVar6;
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      pcVar7 = pcVar6 + 1;
      cVar1 = *pcVar6;
      pcVar6 = pcVar7;
    } while (cVar1 != '\0');
    uVar4 = ~uVar4;
    pcVar6 = pcVar7 + -uVar4;
    pcVar7 = (char *)&DAT_00557cd4;
    for (uVar5 = uVar4 >> 2; uVar5 != 0; uVar5 = uVar5 - 1) {
      *(undefined4 *)pcVar7 = *(undefined4 *)pcVar6;
      pcVar6 = pcVar6 + 4;
      pcVar7 = pcVar7 + 4;
    }
    for (uVar4 = uVar4 & 3; uVar4 != 0; uVar4 = uVar4 - 1) {
      *pcVar7 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
    }
    thunk_FUN_004af730();
    thunk_FUN_004af0e0(0);
    return 1;
  case 2:
    DAT_00557d38 = 2;
    return 1;
  case 3:
    thunk_FUN_004a79b0();
    return 1;
  case 4:
  case 5:
  case 0x13:
    if (param_1 == 0x13) {
      thunk_FUN_0042ebd0(s_MNU_MAPCONT_004d30dc);
    }
    DAT_005581b8 = 1;
    return 1;
  case 6:
    DAT_005581b8 = 1;
    DAT_00557d38 = 2;
    return 1;
  case 7:
    if ((0 < (int)DAT_0055819c) && ((DAT_00632cb4 & 5) == 0)) {
      DAT_005581b8 = 1;
      DAT_0055819c = DAT_0055819c - 1;
      DAT_005581ac = 0;
      DAT_00557d38 = 1;
    }
    return 1;
  case 8:
    if ((DAT_00632cb4 & 5) == 0) {
      DAT_005581b8 = 1;
      DAT_005581ac = 0;
      DAT_00557d38 = 1;
      DAT_0055819c = (DAT_0055819c + 1) % DAT_005581c0;
    }
    return 1;
  case 9:
    DAT_005581b8 = 1;
    DAT_00557d38 = 6;
    return 1;
  case 10:
  case 0xb:
    if ((&DAT_00644f78)[param_2 * 0x11] == 0) {
      _DAT_00557d28 = param_2;
      DAT_006473cc = 2;
    }
    DAT_005581b8 = (uint)((&DAT_00644f78)[param_2 * 0x11] == 0);
    if (((param_2 == 0) && (param_1 == 10)) && (0 < DAT_006473cc)) {
      thunk_FUN_004a4dc0();
      DAT_00632cb4 = DAT_00632cb4 & 0xfffffffb;
      DAT_006473cc = 0;
      DAT_005581b8 = 0;
      thunk_FUN_0045a340(1);
    }
    thunk_FUN_004af0e0(0);
    return 1;
  case 0xc:
    if ((param_4 == 0) && (DAT_004d2d68 < 0)) {
      DAT_005581b8 = 1;
      thunk_FUN_004af0e0(param_2);
      DAT_006473b8 = 0;
    }
    return 1;
  case 0xd:
    DAT_006473cc = 2;
    DAT_005581b8 = 1;
    thunk_FUN_0041b6e0();
    goto LAB_00449e84;
  case 0x11:
    DAT_00632cb4 = DAT_00632cb4 | 1;
    DAT_006473cc = 2;
    DAT_005581b8 = 1;
    thunk_FUN_004a4d50();
    thunk_FUN_0049fde0();
LAB_00449e84:
    if (DAT_004da468 != 0x65) {
      DAT_004da468 = 0x65;
      thunk_FUN_0045d210(0x65);
      thunk_FUN_0045d2a0();
    }
    return 1;
  case 0x12:
    DAT_00557d38 = 6;
    DAT_005581b8 = 1;
    DAT_006473cc = 0;
    thunk_FUN_004a4dc0();
    DAT_00632cb4 = DAT_00632cb4 & 0xfffffffb;
    return 1;
  case 0x19:
    if (DAT_0055ace8 == 0) {
      DAT_005581b8 = 1;
    }
    thunk_FUN_004a4f00();
    return 1;
  case 0x1a:
    DAT_004d8ef8 = param_2;
    if (DAT_0055acd8 == 0) {
      thunk_FUN_0045a1a0(&PTR_s__UseVibPack__004d9210);
      return 1;
    }
  case 0x1b:
    return 1;
  case 0x1c:
    DAT_005581b8 = 1;
    break;
  case 0x1d:
    if (param_4 == 2) {
      DAT_006473b8 = param_4;
      return 0;
    }
    if (param_4 == 0) {
      thunk_FUN_004af0e0(DAT_004d2d68);
      DAT_006473b8 = 0;
      DAT_005581b8 = 1;
      DAT_004d2d68 = 0xffffffff;
      return 0;
    }
    break;
  case 0x1e:
    _DAT_004d8a0c = 1;
    return 0;
  case 0x1f:
    _DAT_004d8a0c = 0;
    return 0;
  }
  return 0;
}

