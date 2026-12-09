/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042488c reviewed_launcher_0042488c
 * Signature and identifiers may be inferred. Body: 0042488c-004248a8
 * Decompiler message: 
 */

void reviewed_launcher_0042488c(int *param_1,WPARAM param_2)

{
  HWND hWnd;
  UINT Msg;
  WPARAM lParam;
  
  Msg = 0xb1;
  lParam = param_2;
  hWnd = (HWND)FUN_00432394(param_1);
  SendMessageA(hWnd,Msg,param_2,lParam);
  return;
}

