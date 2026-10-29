/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441a8c FUN_00441a8c
 * Signature and identifiers may be inferred. Body: 00441a8c-00441ac5
 * Decompiler message: 
 */

int FUN_00441a8c(undefined4 param_1)

{
  DWORD dwThreadId;
  code *lpfn;
  LPARAM lParam;
  
  DAT_0047b92c = 0;
  DAT_0047b930 = 0;
  lParam = 0;
  lpfn = FUN_00441a28;
  DAT_0047b928 = param_1;
  dwThreadId = GetCurrentThreadId();
  EnumThreadWindows(dwThreadId,lpfn,lParam);
  if (DAT_0047b92c != 0) {
    return DAT_0047b92c;
  }
  return DAT_0047b930;
}

