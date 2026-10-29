/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004142b8 FUN_004142b8
 * Signature and identifiers may be inferred. Body: 004142b8-004142d3
 * Decompiler message: 
 */

void FUN_004142b8(void)

{
  if (DAT_0047d648 != (HWND)0x0) {
    DestroyWindow(DAT_0047d648);
    DAT_0047d648 = (HWND)0x0;
  }
  return;
}

