/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004251d4 reviewed_launcher_004251d4
 * Signature and identifiers may be inferred. Body: 004251d4-00425222
 * Decompiler message: 
 */

void reviewed_launcher_004251d4(int param_1,byte param_2)

{
  bool bVar1;
  uint wParam;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  bVar1 = FUN_00432690(*(int *)(param_1 + 0xc));
  if (bVar1) {
    lParam = 0;
    wParam = (param_2 ^ 1) & 0x7f;
    Msg = 0xb;
    hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 0xc));
    SendMessageA(hWnd,Msg,wParam,lParam);
    if (param_2 != 1) {
      FUN_0042d260(*(int *)(param_1 + 0xc),0xb019,0,0);
      FUN_0042c798(*(int **)(param_1 + 0xc));
    }
  }
  return;
}

