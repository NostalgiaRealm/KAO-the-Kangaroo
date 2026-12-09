/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004258d4 reviewed_launcher_004258d4
 * Signature and identifiers may be inferred. Body: 004258d4-004258f9
 * Decompiler message: 
 */

void reviewed_launcher_004258d4(int param_1,undefined *param_2)

{
  undefined *lParam;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  
  lParam = FUN_00403f2c(param_2);
  wParam = 0xffffffff;
  Msg = 0x158;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  return;
}

