/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424868 reviewed_launcher_00424868
 * Signature and identifiers may be inferred. Body: 00424868-0042488a
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00424868(int *param_1,undefined4 param_2,undefined4 param_3)

{
  HWND hWnd;
  UINT Msg;
  undefined4 *wParam;
  LPARAM lParam;
  undefined4 uStack_8;
  
  wParam = &uStack_8;
  lParam = 0;
  Msg = 0xb0;
  uStack_8 = param_3;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,(WPARAM)wParam,lParam);
  return uStack_8;
}

