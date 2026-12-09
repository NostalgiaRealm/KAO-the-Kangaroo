/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040254a thunk_FUN_004a1180
 * Signature and identifiers may be inferred. Body: 0040254a-0040254e
 * Decompiler message: 
 */

void thunk_FUN_004a1180(HWND param_1,undefined4 param_2)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  int iStack_428;
  undefined4 uStack_424;
  undefined4 uStack_420;
  int iStack_41c;
  int iStack_418;
  int iStack_414;
  uint uStack_410;
  int iStack_40c;
  undefined1 auStack_408 [4];
  undefined1 auStack_404 [4];
  undefined1 auStack_400 [1024];
  
  DAT_00635528 = param_2;
  (*DAT_005ccd84)(param_2,auStack_408,&iStack_40c);
  iVar3 = 0;
  if ((DAT_00635520 != 0) && (iStack_40c == 0)) {
    DAT_00635520 = 0;
  }
  iStack_418 = (*DAT_005ccd70)(param_2);
  pcVar1 = SendDlgItemMessageA_exref;
  iStack_428 = 0;
  if (iStack_418 < 1) {
    FUN_004b364e(auStack_400,s_Not_compatibile_device_004df728);
    pcVar1 = SendDlgItemMessageA_exref;
  }
  else {
    iVar2 = 0;
    if (0 < iStack_418) {
      do {
        (*DAT_005ccd7c)(&iStack_414,&uStack_420,&uStack_424,auStack_404,&iStack_41c,&uStack_410,
                        iVar2,param_2);
        if ((iStack_41c == DAT_00635520) &&
           ((uStack_410 == (DAT_004dfb58 == 2) || (DAT_004dfb58 != 2)))) {
          if (iStack_414 == 0x280) {
            iStack_428 = iVar3;
          }
          FUN_004b364e(auStack_400,s__ix_i_x__i_bpp_004df760,iStack_414,uStack_420,uStack_424);
          SendDlgItemMessageA(param_1,0x3e9,0x143,0,(LPARAM)auStack_400);
          iVar3 = iVar3 + 1;
          if (iVar3 == 1) {
            DAT_005ef398 = iVar2;
          }
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < iStack_418);
      if (iVar3 != 0) goto LAB_004a12ce;
    }
    FUN_004b364e(auStack_400,s_Valid_modes_not_found___004df744);
  }
  (*pcVar1)(param_1,0x3e9,0x143,0,auStack_400);
LAB_004a12ce:
  if (DAT_005ef39c == 0) {
    DAT_00635524 = iStack_428;
  }
  else {
    DAT_00635524 = DAT_00635524 - DAT_005ef398;
  }
  (*pcVar1)(param_1,0x3e9,0x14e,DAT_00635524,0);
  return;
}

