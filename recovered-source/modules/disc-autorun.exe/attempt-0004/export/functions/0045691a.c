/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045691a gap_routine_0045691a
 * Signature and identifiers may be inferred. Body: 0045691a-00456941
 * Decompiler message: 
 */

LRESULT gap_routine_0045691a(int *param_1)

{
  bool bVar1;
  HWND hWnd;
  LRESULT LVar2;
  UINT Msg;
  WPARAM wParam;
  LPARAM lParam;
  
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    lParam = 0;
    wParam = 0;
    Msg = 0x41c;
    hWnd = (HWND)FUN_00432394(param_1);
    LVar2 = SendMessageA(hWnd,Msg,wParam,lParam);
    return LVar2;
  }
  return param_1[0x7f];
}

