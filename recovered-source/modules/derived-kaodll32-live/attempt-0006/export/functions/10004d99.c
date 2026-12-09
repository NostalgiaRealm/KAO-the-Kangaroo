/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004d99 FUN_10004d99
 * Signature and identifiers may be inferred. Body: 10004d99-10004e69;10004e74-10004e82
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_10004d99(void)

{
  HGLOBAL pvVar1;
  
  if (DAT_100157a8 == 5) {
    DAT_1001571c = DAT_1001571c + 1;
  }
  if ((DAT_10015784 + DAT_1001577c + _DAT_10015778 == 3) && (DAT_100157a4 + DAT_10015740 == 0)) {
    pvVar1 = (HGLOBAL)0x0;
    if ((3 < DAT_1001571c) && (DAT_10015704 != 0)) {
      return 0;
    }
  }
  else {
    pvVar1 = GlobalAlloc(0x40,DAT_100157b8);
    if ((pvVar1 == (HGLOBAL)0x0) && (100000 < DAT_100157b8)) {
      DAT_100157b8 = DAT_100157b8 - 100000;
    }
    if ((DAT_100157b8 < 0x186a1) && (10000 < DAT_100157b8)) {
      DAT_100157b8 = DAT_100157b8 - 10000;
    }
  }
  return (uint)pvVar1 & 0xffff0000;
}

