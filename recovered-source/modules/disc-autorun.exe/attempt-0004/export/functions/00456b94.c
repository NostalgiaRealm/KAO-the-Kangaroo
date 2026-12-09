/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456b94 FUN_00456b94
 * Signature and identifiers may be inferred. Body: 00456b94-00456bcc
 * Decompiler message: 
 */

void FUN_00456b94(int *param_1,int param_2)

{
  bool bVar1;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  int lParam;
  
  if (param_2 != param_1[0x7d]) {
    param_1[0x7d] = param_2;
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = param_1[0x7d];
      wParam = 0;
      Msg = 0x417;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
    }
  }
  return;
}

