/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100059bf FUN_100059bf
 * Signature and identifiers may be inferred. Body: 100059bf-10005a17
 * Decompiler message: 
 */

HGLOBAL __cdecl FUN_100059bf(LPCSTR param_1)

{
  _OFSTRUCT local_94;
  HFILE local_c;
  HGLOBAL local_8;
  
  local_c = OpenFile(param_1,&local_94,0);
  if (local_c == -1) {
    local_8 = (HGLOBAL)0x0;
  }
  else {
    local_8 = FUN_100057e0(local_c);
    _lclose(local_c);
  }
  return local_8;
}

