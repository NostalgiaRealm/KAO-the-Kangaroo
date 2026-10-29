/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042482c FUN_0042482c
 * Signature and identifiers may be inferred. Body: 0042482c-00424866
 * Decompiler message: 
 */

void FUN_0042482c(int *param_1,byte param_2)

{
  bool bVar1;
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  if (param_2 != *(byte *)((int)param_1 + 0x1f6)) {
    *(byte *)((int)param_1 + 0x1f6) = param_2;
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = 0;
      wParam = (uint)param_2;
      Msg = 0xcf;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
    }
  }
  return;
}

