/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004272bc reviewed_launcher_004272bc
 * Signature and identifiers may be inferred. Body: 004272bc-004272e4
 * Decompiler message: 
 */

void reviewed_launcher_004272bc(int *param_1)

{
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  FUN_0042f584(param_1);
  lParam = 0;
  wParam = (uint)*(byte *)((int)param_1 + 0x1f9);
  Msg = 0xf1;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,lParam);
  return;
}

