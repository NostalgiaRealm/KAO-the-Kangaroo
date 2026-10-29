/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000431f FUN_1000431f
 * Signature and identifiers may be inferred. Body: 1000431f-10004370
 * Decompiler message: 
 */

bool FUN_1000431f(void)

{
  bool bVar1;
  
  DAT_10017f14 = 0;
  DAT_10017f14 = _lopen(PTR_s__LASERLOK_LASERLOK_IN_100156b8,0x10);
  bVar1 = DAT_10017f14 != -1;
  if (bVar1) {
    _lclose(DAT_10017f14);
  }
  return bVar1;
}

