/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456b30 FUN_00456b30
 * Signature and identifiers may be inferred. Body: 00456b30-00456b68
 * Decompiler message: 
 */

void FUN_00456b30(int *param_1,int param_2)

{
  bool bVar1;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  if (param_2 != param_1[0x83]) {
    param_1[0x83] = param_2;
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = 1;
      wParam = param_1[0x83];
      Msg = 0x414;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
    }
  }
  return;
}

