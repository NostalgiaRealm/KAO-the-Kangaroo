/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458a80 reviewed_launcher_00458a80
 * Signature and identifiers may be inferred. Body: 00458a80-00458aa7
 * Decompiler message: 
 */

void reviewed_launcher_00458a80(int *param_1,undefined4 param_2)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  undefined4 *lParam;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  lParam = &uStack_c;
  wParam = 0;
  Msg = 0x437;
  uStack_c = param_2;
  uStack_8 = param_2;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  return;
}

