/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004d27 FUN_10004d27
 * Signature and identifiers may be inferred. Body: 10004d27-10004d98
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10004d27(void)

{
  uint uVar1;
  
  uVar1 = FUN_100030f6(1,0x10017d40);
  if ((DAT_100157a8 == 5) &&
     ((DAT_10015718 = DAT_10015718 + 1, DAT_10015784 + DAT_1001577c + _DAT_10015778 != 3 ||
      (uVar1 = 0, DAT_100157ac + DAT_100157a0 + DAT_10015740 != 0)))) {
    uVar1 = ExitWindowsEx(0,0xffffffff);
  }
  return uVar1 & 0xffff0000;
}

