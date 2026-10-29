/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004587b0 reviewed_launcher_004587b0
 * Signature and identifiers may be inferred. Body: 004587b0-004587cd
 * Decompiler message: 
 */

void reviewed_launcher_004587b0(int *param_1,LPARAM param_2)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  
  wParam = 0;
  Msg = 0x435;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,param_2);
  return;
}

