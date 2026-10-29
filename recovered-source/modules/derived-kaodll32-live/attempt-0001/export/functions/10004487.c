/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004487 FUN_10004487
 * Signature and identifiers may be inferred. Body: 10004487-1000460d
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10004487(LPCSTR param_1,LPCSTR param_2)

{
  HFILE hFile;
  undefined4 uVar1;
  HFILE hFile_00;
  UINT UVar2;
  uint local_3f8;
  CHAR local_3f0 [1000];
  UINT local_8;
  
  hFile = _lopen(param_1,0);
  if (hFile == -1) {
    uVar1 = 0;
  }
  else {
    local_3f8 = _llseek(hFile,0,2);
    _llseek(hFile,0,0);
    hFile_00 = _lcreat(param_2,0);
    if (hFile_00 == -1) {
      uVar1 = 0;
    }
    else {
      for (; 1000 < (int)local_3f8; local_3f8 = local_3f8 - 1000) {
        local_8 = 1000;
        UVar2 = _lread(hFile,local_3f0,1000);
        if (UVar2 == 0xffffffff) {
          return 0;
        }
        UVar2 = _lwrite(hFile_00,local_3f0,local_8);
        if (UVar2 == 0xffffffff) {
          return 0;
        }
      }
      local_8 = local_3f8 & 0xffff;
      UVar2 = _lread(hFile,local_3f0,local_8);
      if (UVar2 == 0xffffffff) {
        uVar1 = 0;
      }
      else {
        UVar2 = _lwrite(hFile_00,local_3f0,local_8);
        if (UVar2 == 0xffffffff) {
          uVar1 = 0;
        }
        else {
          _lclose(hFile);
          _lclose(hFile_00);
          uVar1 = 1;
        }
      }
    }
  }
  return uVar1;
}

