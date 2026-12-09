/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004c52 FUN_10004c52
 * Signature and identifiers may be inferred. Body: 10004c52-10004c98;10004ca3-10004cc3;10004cce-10004d26
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10004c52(void)

{
  uint in_EAX;
  
  _DAT_10015714 = _DAT_10015714 + 1;
  if ((DAT_100157a8 == 5) && (DAT_10015718 != 0)) {
    if (DAT_10015700 != 0) {
      return in_EAX;
    }
    if (DAT_100156e8 != 0) {
      return in_EAX;
    }
    if ((DAT_10015784 + DAT_1001577c + _DAT_10015778 != 3) ||
       (DAT_100157ac + DAT_100157a0 + DAT_10015740 != 0)) {
      ExitWindowsEx(0,0xffffffff);
    }
    in_EAX = FUN_100030f6(2,0x10017d40);
  }
  return in_EAX & 0xffff0000;
}

