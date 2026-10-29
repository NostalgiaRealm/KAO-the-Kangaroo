/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00406dc8 FUN_00406dc8
 * Signature and identifiers may be inferred. Body: 00406dc8-00406dda
 * Decompiler message: 
 */

void FUN_00406dc8(LPCVOID param_1)

{
  HGLOBAL hMem;
  
  hMem = GlobalHandle(param_1);
  GlobalUnlock(hMem);
  GlobalFree(hMem);
  return;
}

