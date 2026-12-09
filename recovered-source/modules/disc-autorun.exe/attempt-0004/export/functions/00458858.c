/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458858 reviewed_launcher_00458858
 * Signature and identifiers may be inferred. Body: 00458858-0045887b
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00458858(int *param_1)

{
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  undefined4 *lParam;
  undefined4 auStack_c [2];
  
  lParam = auStack_c;
  wParam = 0;
  Msg = 0x434;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,wParam,(LPARAM)lParam);
  return auStack_c[0];
}

