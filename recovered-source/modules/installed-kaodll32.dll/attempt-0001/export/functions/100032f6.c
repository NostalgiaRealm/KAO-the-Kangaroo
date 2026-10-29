/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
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

