/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426fd8 reviewed_launcher_00426fd8
 * Signature and identifiers may be inferred. Body: 00426fd8-00427000
 * Decompiler message: 
 */

void reviewed_launcher_00426fd8(int *param_1)

{
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  FUN_0042f584(param_1);
  lParam = 0;
  wParam = (uint)*(byte *)((int)param_1 + 0x1fa);
  Msg = 0xf1;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,lParam);
  return;
}

