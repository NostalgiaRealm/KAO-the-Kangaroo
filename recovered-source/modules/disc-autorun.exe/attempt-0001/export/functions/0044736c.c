/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044736c FUN_0044736c
 * Signature and identifiers may be inferred. Body: 0044736c-00447386
 * Decompiler message: 
 */

void FUN_0044736c(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  lParam = 0;
  wParam = 0;
  Msg = 0xb021;
  hWnd = (HWND)FUN_00432394(param_1);
  PostMessageA(hWnd,Msg,wParam,lParam);
  return;
}

