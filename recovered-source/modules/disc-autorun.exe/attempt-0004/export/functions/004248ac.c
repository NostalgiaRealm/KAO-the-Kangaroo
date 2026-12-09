/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004248ac reviewed_launcher_004248ac
 * Signature and identifiers may be inferred. Body: 004248ac-004248d8
 * Decompiler message: 
 */

int reviewed_launcher_004248ac(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  int *wParam;
  int *lParam;
  int iStack_c;
  int iStack_8;
  
  wParam = &iStack_c;
  lParam = &iStack_8;
  Msg = 0xb0;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,(WPARAM)wParam,(LPARAM)lParam);
  return iStack_8 - iStack_c;
}

