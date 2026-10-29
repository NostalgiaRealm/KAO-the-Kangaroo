/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10002957 FUN_10002957
 * Signature and identifiers may be inferred. Body: 10002957-100029a2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool __cdecl FUN_10002957(LPCSTR param_1)

{
  HFILE hFile;
  
  hFile = _lopen(param_1,0x10);
  if (hFile != -1) {
    _lclose(hFile);
  }
  else {
    _DAT_10015740 = 8;
  }
  return hFile == -1;
}

