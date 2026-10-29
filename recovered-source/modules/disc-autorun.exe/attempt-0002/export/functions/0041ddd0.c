/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041ddd0 FUN_0041ddd0
 * Signature and identifiers may be inferred. Body: 0041ddd0-0041de04
 * Decompiler message: 
 */

void FUN_0041ddd0(void)

{
  HDC hdc;
  
  hdc = GetDC((HWND)0x0);
  DAT_0047d654 = GetDeviceCaps(hdc,0x5a);
  ReleaseDC((HWND)0x0,hdc);
  DAT_0047d64c = FUN_0041885c((undefined4 *)&DAT_0047b5d8);
  return;
}

