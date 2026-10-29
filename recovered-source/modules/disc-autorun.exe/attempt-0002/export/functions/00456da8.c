/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456da8 FUN_00456da8
 * Signature and identifiers may be inferred. Body: 00456da8-00456de2
 * Decompiler message: 
 */

void FUN_00456da8(int param_1,LPARAM param_2)

{
  bool bVar1;
  HWND hWnd;
  uint wParam;
  UINT Msg;
  
  wParam = (uint)(*(char *)(param_1 + 8) == '\0');
  bVar1 = FUN_00432690(*(int *)(param_1 + 4));
  if (bVar1) {
    Msg = 0x444;
    hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 4));
    SendMessageA(hWnd,Msg,wParam,param_2);
  }
  return;
}

