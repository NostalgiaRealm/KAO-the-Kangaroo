/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008950 FUN_10008950
 * Signature and identifiers may be inferred. Body: 10008950-100089ca;10008a07-10008a0b
 * Decompiler message: 
 */

void FUN_10008950(void)

{
  uint local_20 [6];
  HFILE local_8;
  
  if (*PTR_DAT_100156cc == 'x') {
    FUN_10003483((uint *)s_AutoRunDrvLetNotFound_100163d4);
  }
  else {
    FUN_1000b080(local_20,(uint *)PTR_DAT_100156cc);
    FUN_1000b088(local_20,(uint *)s_autorun_inf_100163ec);
    local_8 = _lopen((LPCSTR)local_20,0);
    if (local_8 != -1) {
      _lclose(local_8);
      return;
    }
  }
  return;
}

