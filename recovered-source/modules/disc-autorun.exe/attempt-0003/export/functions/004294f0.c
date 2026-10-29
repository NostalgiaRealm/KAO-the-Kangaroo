/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004294f0 FUN_004294f0
 * Signature and identifiers may be inferred. Body: 004294f0-00429516
 * Decompiler message: 
 */

LRESULT FUN_004294f0(UINT param_1,WPARAM param_2,LPARAM param_3)

{
  LRESULT LVar1;
  
  if (*(HWND *)(*(int *)PTR_DAT_0047cc8c + 0x24) != (HWND)0x0) {
    LVar1 = SendMessageA(*(HWND *)(*(int *)PTR_DAT_0047cc8c + 0x24),param_1,param_2,param_3);
    return LVar1;
  }
  return 0;
}

