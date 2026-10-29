/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10002957 FUN_10002957
 * Signature and identifiers may be inferred. Body: 10002957-100029a2
 * Decompiler message: 
 */

bool __cdecl FUN_10002957(LPCSTR param_1)

{
  HFILE hFile;
  
  hFile = _lopen(param_1,0x10);
  if (hFile != -1) {
    _lclose(hFile);
  }
  else {
    DAT_10015740 = 8;
  }
  return hFile == -1;
}

