/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456d68 FUN_00456d68
 * Signature and identifiers may be inferred. Body: 00456d68-00456da4
 * Decompiler message: 
 */

void FUN_00456d68(int param_1,undefined4 *param_2)

{
  bool bVar1;
  uint wParam;
  HWND hWnd;
  UINT Msg;
  
  FUN_00456d4c(param_1,param_2);
  bVar1 = FUN_00432690(*(int *)(param_1 + 4));
  if (bVar1) {
    wParam = (uint)(*(char *)(param_1 + 8) == '\0');
    Msg = 0x43a;
    hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 4));
    SendMessageA(hWnd,Msg,wParam,(LPARAM)param_2);
  }
  return;
}

