/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100032f6 FUN_100032f6
 * Signature and identifiers may be inferred. Body: 100032f6-1000334f
 * Decompiler message: 
 */

bool __cdecl FUN_100032f6(LPCSTR param_1)

{
  UINT uMode;
  HFILE hFile;
  
  uMode = SetErrorMode(0x8001);
  hFile = _lopen(param_1,0x10);
  SetErrorMode(uMode);
  if (hFile != -1) {
    _lclose(hFile);
  }
  return hFile == -1;
}

