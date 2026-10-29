/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458a44 reviewed_launcher_00458a44
 * Signature and identifiers may be inferred. Body: 00458a44-00458a6c
 * Decompiler message: 
 */

void reviewed_launcher_00458a44(int *param_1)

{
  LPARAM lParam;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  
  FUN_0043196c(param_1);
  lParam = FUN_004169e8(param_1[0x18]);
  wParam = 0;
  Msg = 0x443;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,lParam);
  return;
}

