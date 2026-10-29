/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424ddc reviewed_launcher_00424ddc
 * Signature and identifiers may be inferred. Body: 00424ddc-00424e1a
 * Decompiler message: 
 */

void reviewed_launcher_00424ddc(int *param_1)

{
  HWND pHVar1;
  uint uVar2;
  UINT Msg;
  WPARAM wParam;
  int nIndex;
  LPARAM lParam;
  
  (**(code **)(*param_1 + -0x10))();
  if (*PTR_DAT_0047cbc0 != '\0') {
    nIndex = -0x10;
    pHVar1 = (HWND)FUN_00432394(param_1);
    uVar2 = GetWindowLongA(pHVar1,nIndex);
    if ((uVar2 & 4) == 0) {
      lParam = 0;
      wParam = 3;
      Msg = 0xd3;
      pHVar1 = (HWND)FUN_00432394(param_1);
      SendMessageA(pHVar1,Msg,wParam,lParam);
    }
  }
  return;
}

