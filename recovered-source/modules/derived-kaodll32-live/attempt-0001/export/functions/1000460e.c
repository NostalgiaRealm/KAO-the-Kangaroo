/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000460e FUN_1000460e
 * Signature and identifiers may be inferred. Body: 1000460e-10004730
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_1000460e(void)

{
  uint uVar1;
  HINSTANCE pHVar2;
  uint local_18 [5];
  
  _DAT_10015724 = _DAT_10015724 + 1;
  uVar1 = FUN_10003483((uint *)&DAT_10015f88);
  if (DAT_10015740 == 0) {
    if ((DAT_10015764 == 1) && (DAT_1001576c == 1)) {
      uVar1 = FUN_10002fad();
      uVar1 = uVar1 & 0xffff0000;
    }
    else {
      if (DAT_10015748 == 1) {
        DAT_10015764 = 1;
      }
      if ((DAT_1001574c == 1) && (DAT_10015750 == 0)) {
        DAT_10015750 = 1;
        pHVar2 = ShellExecuteA((HWND)0x0,(LPCSTR)0x0,PTR_s_NOMOUSE_COM_100156d0,(LPCSTR)0x0,
                               (LPCSTR)0x0,0);
        _sprintf((char *)local_18,s_SEx__lu__10015f90,pHVar2);
        uVar1 = FUN_10003483(local_18);
        if (pHVar2 < (HINSTANCE)0x20) {
          DAT_10015740 = 1;
        }
      }
      if (((DAT_10015748 == 0) && (DAT_10015750 == 1)) && (0x96 < DAT_10015710)) {
        DAT_10015740 = 4;
      }
      uVar1 = uVar1 & 0xffff0000;
    }
  }
  else {
    uVar1 = FUN_10002fad();
    uVar1 = uVar1 & 0xffff0000;
  }
  return uVar1;
}

