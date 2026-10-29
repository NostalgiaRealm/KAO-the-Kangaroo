/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000569d FUN_1000569d
 * Signature and identifiers may be inferred. Body: 1000569d-100056e3
 * Decompiler message: 
 */

HPALETTE __cdecl FUN_1000569d(HGLOBAL param_1)

{
  HPALETTE pHVar1;
  ushort *puVar2;
  
  if (param_1 == (HGLOBAL)0x0) {
    pHVar1 = (HPALETTE)0x0;
  }
  else {
    puVar2 = GlobalLock(param_1);
    pHVar1 = FUN_10005408(puVar2);
    GlobalUnlock(param_1);
  }
  return pHVar1;
}

