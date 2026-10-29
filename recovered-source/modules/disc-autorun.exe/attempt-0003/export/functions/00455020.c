/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455020 FUN_00455020
 * Signature and identifiers may be inferred. Body: 00455020-0045503d
 * Decompiler message: 
 */

void FUN_00455020(int *param_1,WPARAM param_2)

{
  HWND hWnd;
  UINT Msg;
  LPARAM lParam;
  
  lParam = 0;
  Msg = 0x130c;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,param_2,lParam);
  return;
}

