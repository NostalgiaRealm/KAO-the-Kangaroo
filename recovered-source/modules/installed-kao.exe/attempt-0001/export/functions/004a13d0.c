/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a13d0 FUN_004a13d0
 * Signature and identifiers may be inferred. Body: 004a13d0-004a17c1
 * Decompiler message: 
 */

undefined4 FUN_004a13d0(HWND param_1,int param_2,uint param_3)

{
  WPARAM WVar1;
  LRESULT LVar2;
  int iVar3;
  HWND pHVar4;
  HWND pHVar5;
  undefined4 uVar6;
  uint uVar7;
  short sVar8;
  uint uVar9;
  code *pcVar10;
  BOOL bEnable;
  int local_408;
  int local_404 [257];
  
  if (param_2 == 3) {
    return 1;
  }
  if (param_2 == 0x110) {
    thunk_FUN_004a1180(param_1);
    (*DAT_005ccd84)(DAT_00635528,&local_408,local_404);
    uVar9 = 0;
    if (local_404[0] == 0) {
      pHVar5 = GetDlgItem(param_1,0x3ea);
      CallDLL(pHVar5);
      pcVar10 = EnableWindow_exref;
    }
    else {
      bEnable = 1;
      pHVar5 = GetDlgItem(param_1,0x3ea);
      pcVar10 = EnableWindow_exref;
      EnableWindow(pHVar5,bEnable);
    }
    if (local_408 == 0) {
      pHVar5 = GetDlgItem(param_1,0x3ed);
      (*pcVar10)(pHVar5);
    }
    else {
      pHVar5 = GetDlgItem(param_1,0x3ed);
      (*pcVar10)(pHVar5);
    }
    uVar7 = (uint)(local_408 != 0);
    pHVar5 = GetDlgItem(param_1,0x3ec);
    (*pcVar10)(pHVar5,uVar7);
    DAT_005ef39c = 0;
    iVar3 = (*DAT_005ccd78)();
    if (iVar3 != 0) {
      do {
        uVar6 = (*DAT_005ccd74)(uVar9);
        FUN_004b364e(&stack0xfffffbe4,&DAT_004d29e4,uVar6);
        SendDlgItemMessageA(param_1,1000,0x143,0,(LPARAM)&stack0xfffffbe4);
        uVar9 = uVar9 + 1;
        uVar7 = (*DAT_005ccd78)();
      } while (uVar9 < uVar7);
    }
    SendDlgItemMessageA(param_1,1000,0x14e,DAT_00635528,0);
    SendDlgItemMessageA(param_1,0x3ea,0xf1,DAT_00635520,0);
    SendDlgItemMessageA(param_1,0x3e9,0x14e,DAT_00635524,0);
    SendDlgItemMessageA(param_1,0x3eb,0xf1,0,0);
    SendDlgItemMessageA(param_1,0x3ec,0x406,1,0xa0000);
    thunk_FUN_0042ebd0(s_Dev___d__Vmode___d__004df6ec,DAT_00635528,DAT_00635524);
    pHVar5 = (HWND)0x0;
    pHVar4 = GetDlgItem(param_1,0x3ec);
    goto LAB_004a17a9;
  }
  if (param_2 != 0x111) {
    return 0;
  }
  if ((param_3 & 0xffff) == 1) {
    DAT_00635524 = DAT_00635524 + DAT_005ef398;
LAB_004a1438:
    CallDLL(param_1);
  }
  else if ((param_3 & 0xffff) == 2) goto LAB_004a1438;
  sVar8 = (short)param_3;
  if (param_3 >> 0x10 != 0) {
    if (param_3 >> 0x10 != 1) {
      return 0;
    }
    WVar1 = SendDlgItemMessageA(param_1,1000,0x147,0,0);
    if (sVar8 != 1000) {
      if (sVar8 != 0x3e9) {
        return 1;
      }
      DAT_00635524 = SendDlgItemMessageA(param_1,0x3e9,0x147,0,0);
      return 1;
    }
    SendDlgItemMessageA(param_1,0x3e9,0x14b,0,0);
    thunk_FUN_004a1180(param_1);
    SendDlgItemMessageA(param_1,1000,0x14e,WVar1,0);
    return 1;
  }
  if (sVar8 == 0x3ea) {
    WVar1 = SendDlgItemMessageA(param_1,1000,0x147,0,0);
    SendDlgItemMessageA(param_1,0x3e9,0x14b,0,0);
    DAT_00635520 = SendDlgItemMessageA(param_1,0x3ea,0xf0,0,0);
  }
  else {
    if (sVar8 != 0x3eb) {
      if (sVar8 != 0x3ed) {
        if (sVar8 != 0x3ee) {
          return 1;
        }
        DAT_00635530 = CallDLL(param_1,0x3ee,0xf0,0);
        return 1;
      }
      iVar3 = CallDLL(param_1,0x3ed,0xf0,0);
      if (iVar3 == 0) {
        pHVar4 = (HWND)CallDLL(param_1,0x3ec,0);
        pHVar5 = param_1;
      }
      else {
        pHVar4 = (HWND)CallDLL(param_1,0x3ec,1);
        pHVar5 = param_1;
      }
LAB_004a17a9:
      CallDLL(pHVar4,pHVar5);
      return 1;
    }
    WVar1 = SendDlgItemMessageA(param_1,1000,0x147,0,0);
    SendDlgItemMessageA(param_1,0x3e9,0x14b,0,0);
    LVar2 = SendDlgItemMessageA(param_1,0x3eb,0xf0,0,0);
    DAT_004dfb58 = (LVar2 != 0) + 1;
  }
  thunk_FUN_004a1180(param_1);
  SendDlgItemMessageA(param_1,1000,0x14e,WVar1,0);
  return 1;
}

