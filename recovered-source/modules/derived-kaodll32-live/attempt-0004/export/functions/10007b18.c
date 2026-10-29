/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10007b18 FUN_10007b18
 * Signature and identifiers may be inferred. Body: 10007b18-10007bce
 * Decompiler message: 
 */

undefined4 FUN_10007b18(void)

{
  UINT UVar1;
  HFILE hFile;
  int local_14;
  undefined4 local_10;
  
  FUN_10003483((uint *)s___TryFile__10016218);
  UVar1 = SetErrorMode(0x8001);
  hFile = _lopen(PTR_s_E__LASERLOK_LASERLOK_IN_100156bc,0x10);
  SetErrorMode(UVar1);
  if (hFile == -1) {
    local_10 = 1;
  }
  else {
    local_10 = 0;
    for (local_14 = 0; local_14 < 5; local_14 = local_14 + 1) {
      UVar1 = _lread(hFile,&DAT_100183f0,0x800);
      if (UVar1 != 0x800) {
        local_10 = 1;
        break;
      }
    }
    _lclose(hFile);
  }
  return local_10;
}

