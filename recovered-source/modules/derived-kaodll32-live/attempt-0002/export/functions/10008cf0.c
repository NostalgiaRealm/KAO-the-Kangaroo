/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008cf0 FUN_10008cf0
 * Signature and identifiers may be inferred. Body: 10008cf0-10008d4d
 * Decompiler message: 
 */

undefined4 FUN_10008cf0(void)

{
  int iVar1;
  uint local_c;
  
  local_c = 0;
  do {
    iVar1 = FUN_10008ab5(0x10);
    if (iVar1 != 0) {
      *PTR_s_E__LASERLOK_LASERLOK_IN_100156bc = DAT_10017e04;
      return 1;
    }
    local_c = local_c + 1;
  } while (local_c < 6);
  return 0;
}

