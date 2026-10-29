/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a770 FUN_0045a770
 * Signature and identifiers may be inferred. Body: 0045a770-0045a7af
 * Decompiler message: 
 */

void FUN_0045a770(void)

{
  HDC hdc;
  int iVar1;
  int iVar2;
  
  hdc = GetDC((HWND)0x0);
  iVar1 = GetDeviceCaps(hdc,0xc);
  iVar2 = GetDeviceCaps(hdc,0xe);
  DAT_0047bc43 = iVar1 * iVar2 < 9;
  ReleaseDC((HWND)0x0,hdc);
  return;
}

