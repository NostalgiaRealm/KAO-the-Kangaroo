/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425af4 FUN_00425af4
 * Signature and identifiers may be inferred. Body: 00425af4-00425b1c
 * Decompiler message: 
 */

void FUN_00425af4(int *param_1,WPARAM param_2)

{
  WPARAM WVar1;
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  WVar1 = FUN_00425ad8(param_1);
  if (param_2 != WVar1) {
    lParam = 0;
    Msg = 0x14e;
    hWnd = (HWND)FUN_00432394(param_1);
    SendMessageA(hWnd,Msg,param_2,lParam);
  }
  return;
}

