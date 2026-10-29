/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00445814 reviewed_launcher_00445814
 * Signature and identifiers may be inferred. Body: 00445814-00445855
 * Decompiler message: 
 */

void reviewed_launcher_00445814(int *param_1)

{
  WPARAM wParam;
  LPARAM lParam;
  
  if ((*(byte *)(param_1 + 0xb3) & 0x10) == 0) {
    FUN_0042f7b8((int)param_1);
  }
  else {
    lParam = 0;
    wParam = FUN_00432394(param_1);
    SendMessageA(*(HWND *)(*(int *)(DAT_0047d7d0 + 0x38) + 0x23c),0x221,wParam,lParam);
  }
  param_1[0x8f] = 0;
  return;
}

