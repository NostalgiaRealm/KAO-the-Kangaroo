/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041e598 FUN_0041e598
 * Signature and identifiers may be inferred. Body: 0041e598-0041e5ce
 * Decompiler message: 
 */

void FUN_0041e598(void)

{
  if (DAT_0047d6b4 == (HMODULE)0x0) {
    DAT_0047d6b4 = GetModuleHandleA("comctl32.dll");
    if (DAT_0047d6b4 != (HMODULE)0x0) {
      DAT_0047d6b8 = GetProcAddress(DAT_0047d6b4,"InitCommonControlsEx");
    }
  }
  return;
}

