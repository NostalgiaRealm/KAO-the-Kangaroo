/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004258a0 reviewed_launcher_004258a0
 * Signature and identifiers may be inferred. Body: 004258a0-004258d1
 * Decompiler message: 
 */

void reviewed_launcher_004258a0(int param_1,byte param_2)

{
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  lParam = 0;
  wParam = (param_2 ^ 1) & 0x7f;
  Msg = 0xb;
  hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
  SendMessageA(hWnd,Msg,wParam,lParam);
  if (param_2 != 1) {
    FUN_0042c798(*(int **)(param_1 + 0xc));
  }
  return;
}

