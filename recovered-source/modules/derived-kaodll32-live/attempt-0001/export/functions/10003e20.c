/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10003e20 FUN_10003e20
 * Signature and identifiers may be inferred. Body: 10003e20-10003eeb
 * Decompiler message: 
 */

void FUN_10003e20(void)

{
  int iVar1;
  HFILE hFile;
  uint unaff_EDI;
  
  DAT_100158f8 = 0;
  iVar1 = FUN_1000b570(PTR_s_C__DEBSCR_SP_100158f0,0,unaff_EDI);
  if (iVar1 != -1) {
    __close(iVar1);
    DAT_100158f8 = 1;
    DAT_100183dc = GetDC((HWND)0x0);
    DAT_100158fc = 0;
  }
  iVar1 = FUN_1000b570(PTR_s_C__DEBUG_SP_100158ec,0,unaff_EDI);
  if (iVar1 == -1) {
    DAT_100158f4 = 0;
  }
  else {
    __close(iVar1);
    DAT_100158f4 = 1;
    hFile = _lcreat(PTR_s_C__DEBUG_SP_100158ec,0);
    _lclose(hFile);
  }
  return;
}

