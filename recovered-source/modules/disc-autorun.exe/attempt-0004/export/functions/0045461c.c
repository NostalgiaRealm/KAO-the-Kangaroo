/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045461c reviewed_launcher_0045461c
 * Signature and identifiers may be inferred. Body: 0045461c-00454637
 * Decompiler message: 
 */

void reviewed_launcher_0045461c(int param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  lParam = 0;
  wParam = 0;
  Msg = 0x1304;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(hWnd,Msg,wParam,lParam);
  return;
}

