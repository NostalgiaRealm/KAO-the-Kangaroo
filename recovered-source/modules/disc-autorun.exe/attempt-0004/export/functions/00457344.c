/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457344 FUN_00457344
 * Signature and identifiers may be inferred. Body: 00457344-00457377
 * Decompiler message: 
 */

void FUN_00457344(int param_1,undefined4 *param_2)

{
  bool bVar1;
  HWND hWnd;
  UINT Msg;
  WPARAM wParam;
  
  FUN_00457328(param_1,param_2);
  bVar1 = FUN_00432690(*(int *)(param_1 + 4));
  if (bVar1) {
    wParam = 0;
    Msg = 0x43d;
    hWnd = (HWND)FUN_00432394(*(int **)(param_1 + 4));
    SendMessageA(hWnd,Msg,wParam,(LPARAM)param_2);
  }
  return;
}

