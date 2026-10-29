/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425ad8 FUN_00425ad8
 * Signature and identifiers may be inferred. Body: 00425ad8-00425af2
 * Decompiler message: 
 */

void FUN_00425ad8(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  lParam = 0;
  wParam = 0;
  Msg = 0x147;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,lParam);
  return;
}

