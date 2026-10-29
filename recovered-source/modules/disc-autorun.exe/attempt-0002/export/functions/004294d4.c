/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004294d4 FUN_004294d4
 * Signature and identifiers may be inferred. Body: 004294d4-004294ec
 * Decompiler message: 
 */

HANDLE FUN_004294d4(HWND param_1)

{
  HANDLE pvVar1;
  
  pvVar1 = (HANDLE)0x0;
  if (param_1 != (HWND)0x0) {
    pvVar1 = GetPropA(param_1,(LPCSTR)(uint)DAT_0047d756);
  }
  return pvVar1;
}

