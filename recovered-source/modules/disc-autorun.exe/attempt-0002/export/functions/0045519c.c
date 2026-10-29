/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045519c FUN_0045519c
 * Signature and identifiers may be inferred. Body: 0045519c-004551da
 * Decompiler message: 
 */

void FUN_0045519c(int *param_1)

{
  bool bVar1;
  LPARAM lParam;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  
  if ((char)param_1[0x86] == '\0') {
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      lParam = CONCAT22((short)param_1[0xf],(short)param_1[0xe]);
      wParam = 0;
      Msg = 5;
      hWnd = (HWND)FUN_00432394(param_1);
      SendMessageA(hWnd,Msg,wParam,lParam);
    }
    FUN_0042ee8c(param_1);
  }
  return;
}

