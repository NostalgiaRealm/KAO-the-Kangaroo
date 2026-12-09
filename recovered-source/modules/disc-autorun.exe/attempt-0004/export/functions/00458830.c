/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458830 reviewed_launcher_00458830
 * Signature and identifiers may be inferred. Body: 00458830-00458857
 * Decompiler message: 
 */

int reviewed_launcher_00458830(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  int *lParam;
  int iStack_c;
  int iStack_8;
  
  lParam = &iStack_c;
  wParam = 0;
  Msg = 0x434;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  return iStack_8 - iStack_c;
}

